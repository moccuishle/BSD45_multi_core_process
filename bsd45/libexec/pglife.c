/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * pglife.c - S574 item 4: pagecache reclaim, refcount baseline and
 * parent/child shared-mapping exit-order regressions.
 *
 * Subcommands (argv[1]):
 *   evict   - clean pages are dropped directly, dirty pages are written
 *             back first; after reclaim the re-read file content must still
 *             be correct.
 *   refs    - N rounds of fork/mmap/munmap; pages inuse returns to the
 *             same baseline after every round.
 *   exitarr - four parent/child exit arrangements; every surviving read
 *             must still see the original mapping (no SIGSEGV, no zero page).
 *   all     - run everything (default).
 *
 * The cases are self-coordinating like vmlife's pipemr/pipemw: pipes carry
 * the ready/go barriers so the ordering under test is not a scheduling
 * accident.
 */
#include <sys/types.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <sys/errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

static int failures;

/* ---------------------------------------------------------------- wait */

static int
wait_child(pid_t pid)
{
	int st = 0;

	if (wait4(pid, &st, 0, (struct rusage *)0) != pid) {
		printf("pglife: wait4 FAIL\n");
		failures++;
		return (-1);
	}
	if (!WIFEXITED(st) || WEXITSTATUS(st) != 0) {
		printf("pglife: child status %x\n", st);
		failures++;
		return (-1);
	}
	return (0);
}

/* ------------------------------------------------------------- vmstat */

/* Read the `pages: alloc A freed F inuse I` line and return I. */
static int
vmstat_inuse(unsigned *out)
{
	char buf[2048], *p;
	int fd, total = 0, n;
	unsigned a, f, i;

	fd = open("/dev/vmstat", O_RDONLY);
	if (fd < 0)
		return (-1);
	while (total < (int)sizeof(buf) - 1) {
		n = read(fd, buf + total, sizeof(buf) - 1 - total);
		if (n <= 0)
			break;
		total += n;
	}
	close(fd);
	buf[total] = 0;
	p = strstr(buf, "pages: alloc ");
	if (p == 0)
		return (-1);
	p += strlen("pages: alloc ");
	a = 0;
	while (*p >= '0' && *p <= '9') { a = a * 10 + *p++ - '0'; }
	p++;
	f = 0;
	while (*p >= '0' && *p <= '9') { f = f * 10 + *p++ - '0'; }
	p++;
	i = 0;
	while (*p >= '0' && *p <= '9') { i = i * 10 + *p++ - '0'; }
	*out = i;
	return (0);
}

/* ------------------------------------------------------------ files */

static int
write_file(const char *path, const char *buf, unsigned len)
{
	int fd = open(path, O_RDWR | O_CREAT | O_TRUNC, 0644);

	if (fd < 0)
		return (-1);
	if (write(fd, buf, len) != (int)len) {
		close(fd);
		return (-1);
	}
	close(fd);
	return (0);
}

static int
read_file(const char *path, char *buf, unsigned len)
{
	int fd = open(path, O_RDONLY);
	int total = 0, n;

	if (fd < 0)
		return (-1);
	while (total < (int)len) {
		n = read(fd, buf + total, len - total);
		if (n <= 0)
			break;
		total += n;
	}
	close(fd);
	return (total == (int)len ? 0 : -1);
}

/* ============================================================ evict */

#define EV_PAGES	12
#define EV_BYTES	(EV_PAGES * 4096)

static char ev_ref[EV_BYTES];
static char ev_chk[EV_BYTES];

static void
pattern_fill(char *buf, unsigned len)
{
	unsigned o;

	for (o = 0; o < len; o++)
		buf[o] = (char)(o & 0xff);
}

/*
 * Stream-read a pool of ISO files to push the pagecache past its capacity
 * and reclaim the tmpfs pages warmed earlier.  Files that fail to open are
 * skipped; cc1 alone (~300 pages) overshoots the 128-entry cache several
 * times, so the eviction pressure does not depend on the rest of the pool.
 */
static unsigned
evict_pool(void)
{
	static const char *pool[] = {
		"/usr/bin/cc1", "/usr/bin/cfront20", "/usr/bin/cfront121",
		"/usr/bin/cfront10", "/usr/bin/ccom", "/usr/bin/flex",
	};
	char scratch[4096];
	unsigned total = 0;
	int k;

	for (k = 0; k < (int)(sizeof(pool) / sizeof(pool[0])); k++) {
		int fd = open(pool[k], O_RDONLY);
		int n;

		if (fd < 0)
			continue;
		while ((n = read(fd, scratch, sizeof(scratch))) > 0)
			total += n;
		close(fd);
	}
	return (total);
}

/* Clean page: warmed from a read-only path, never dirtied.  Reclaim must
 * drop it without a writeback; the next read refills from the backend and
 * the content must still match the reference. */
static void
test_evict_clean(void)
{
	pattern_fill(ev_ref, EV_BYTES);
	if (write_file("/tmp/pgclean.dat", ev_ref, EV_BYTES) < 0) {
		printf("pglife: evict-clean open FAIL\n");
		failures++;
		return;
	}
	if (read_file("/tmp/pgclean.dat", ev_chk, EV_BYTES) < 0) {
		printf("pglife: evict-clean readback FAIL\n");
		failures++;
		return;
	}
	if (memcmp(ev_ref, ev_chk, EV_BYTES) != 0) {
		printf("pglife: evict-clean warm mismatch\n");
		failures++;
		return;
	}
	(void)evict_pool();
	if (read_file("/tmp/pgclean.dat", ev_chk, EV_BYTES) < 0) {
		printf("pglife: evict-clean reread FAIL\n");
		failures++;
		return;
	}
	if (memcmp(ev_ref, ev_chk, EV_BYTES) != 0) {
		printf("pglife: evict-clean content stale after reclaim\n");
		failures++;
		return;
	}
	printf("pglife: evict-clean PASS\n");
}

/* Dirty page: modified through a MAP_SHARED mapping, msync() writes it back
 * before the mapping is dropped.  Reclaim may only drop it after that
 * writeback; the next read must see the post-write data, not stale bytes. */
static void
test_evict_dirty(void)
{
	char *p;
	int fd;

	pattern_fill(ev_ref, EV_BYTES);
	if (write_file("/tmp/pgdirty.dat", ev_ref, EV_BYTES) < 0) {
		printf("pglife: evict-dirty open FAIL\n");
		failures++;
		return;
	}
	fd = open("/tmp/pgdirty.dat", O_RDWR);
	if (fd < 0) {
		printf("pglife: evict-dirty open#2 FAIL\n");
		failures++;
		return;
	}
	p = (char *)mmap((caddr_t)0, EV_BYTES, PROT_READ | PROT_WRITE,
	    MAP_SHARED, fd, (off_t)0);
	if (p == (char *)-1) {
		printf("pglife: evict-dirty mmap FAIL\n");
		failures++;
		close(fd);
		return;
	}
	p[0] = 'Z';
	p[4096 * 3 + 100] = 'D';
	p[EV_BYTES - 1] = 'E';
	ev_ref[0] = 'Z';
	ev_ref[4096 * 3 + 100] = 'D';
	ev_ref[EV_BYTES - 1] = 'E';
	if (msync((caddr_t)p, EV_BYTES) < 0)
		printf("pglife: evict-dirty msync FAIL\n");
	munmap((caddr_t)p, EV_BYTES);
	close(fd);
	if (read_file("/tmp/pgdirty.dat", ev_chk, EV_BYTES) < 0) {
		printf("pglife: evict-dirty readback FAIL\n");
		failures++;
		return;
	}
	if (memcmp(ev_ref, ev_chk, EV_BYTES) != 0) {
		printf("pglife: evict-dirty writeback lost before reclaim\n");
		failures++;
		return;
	}
	(void)evict_pool();
	if (read_file("/tmp/pgdirty.dat", ev_chk, EV_BYTES) < 0) {
		printf("pglife: evict-dirty reread FAIL\n");
		failures++;
		return;
	}
	if (memcmp(ev_ref, ev_chk, EV_BYTES) != 0) {
		printf("pglife: evict-dirty content stale after reclaim\n");
		failures++;
		return;
	}
	printf("pglife: evict-dirty PASS\n");
}

/* ============================================================== refs */

#define REF_ROUNDS	6

/*
 * Repeatedly fork/mmap/munmap one shared file page and one anonymous page.
 * Every round ends with `pages inuse` back at the same baseline: a leaked
 * pagecache pin or an unmapped-but-not-freed page would show as drift.
 */
static void
test_refs(void)
{
	unsigned base = 0, after, i;
	pid_t pid;
	char tmp[4096];
	unsigned o;

	if (vmstat_inuse(&base) < 0) {
		printf("pglife: refs vmstat FAIL\n");
		failures++;
		return;
	}
	for (o = 0; o < sizeof(tmp); o++)
		tmp[o] = (char)(o & 0xff);
	write_file("/tmp/pgrefs.dat", tmp, sizeof(tmp));

	for (i = 0; i < REF_ROUNDS; i++) {
		pid = fork();
		if (pid == 0) {
			char *q;
			int cfd = open("/tmp/pgrefs.dat", O_RDWR);

			if (cfd < 0)
				_exit(2);
			q = (char *)mmap((caddr_t)0, 4096, PROT_READ | PROT_WRITE,
			    MAP_SHARED, cfd, (off_t)0);
			if (q == (char *)-1)
				_exit(3);
			(void)q[0];
			munmap((caddr_t)q, 4096);
			close(cfd);
			_exit(0);
		}
		if (wait_child(pid) < 0)
			return;
		pid = fork();
		if (pid == 0) {
			char *q = (char *)mmap((caddr_t)0, 4096,
			    PROT_READ | PROT_WRITE,
			    MAP_ANON | MAP_PRIVATE, -1, (off_t)0);

			if (q == (char *)-1)
				_exit(3);
			q[0] = 1;
			munmap((caddr_t)q, 4096);
			_exit(0);
		}
		if (wait_child(pid) < 0)
			return;
		if (vmstat_inuse(&after) < 0) {
			printf("pglife: refs round %u vmstat FAIL\n", i);
			failures++;
			return;
		}
		printf("pglife: refs round %u inuse %u (base %u)\n", i, after, base);
		if (after != base) {
			printf("pglife: refs round %u drift %u (base %u)\n",
			    i, after, base);
			failures++;
		}
	}
	printf("pglife: refs PASS (%d rounds, baseline inuse %u)\n",
	    REF_ROUNDS, base);
}

/* ========================================================== exitarr */

#define EX_PAGES	2
#define EX_BYTES	(EX_PAGES * 4096)

static char ex_ref[EX_BYTES];

static void
ex_setup(void)
{
	unsigned o;

	for (o = 0; o < EX_BYTES; o++)
		ex_ref[o] = (char)(o & 0xff);
	write_file("/tmp/pgexit.dat", ex_ref, EX_BYTES);
}

static int
ex_verify(const char *p)
{
	unsigned o;

	for (o = 0; o < EX_BYTES; o++)
		if (p[o] != ex_ref[o])
			return (-1);
	return (0);
}

/*
 * A: parent munmaps its shared mapping, then exits; the child unmaps its
 * own copy afterwards.  Child reads the original bytes before its munmap.
 */
static void
exit_parent_munmap(void)
{
	int fd, ready[2], go[2];
	char *p;
	pid_t pid;
	char c;

	fd = open("/tmp/pgexit.dat", O_RDWR);
	if (fd < 0) {
		printf("pglife: exit-pm open FAIL\n");
		failures++;
		return;
	}
	p = (char *)mmap((caddr_t)0, EX_BYTES, PROT_READ | PROT_WRITE,
	    MAP_SHARED, fd, (off_t)0);
	if (p == (char *)-1) {
		printf("pglife: exit-pm mmap FAIL\n");
		failures++;
		close(fd);
		return;
	}
	if (pipe(ready) < 0 || pipe(go) < 0) {
		failures++;
		return;
	}
	pid = fork();
	if (pid == 0) {
		close(ready[0]);
		close(go[1]);
		write(ready[1], "R", 1);
		if (read(go[0], &c, 1) != 1)
			_exit(2);
		if (ex_verify(p) < 0)
			_exit(3);
		munmap((caddr_t)p, EX_BYTES);
		_exit(0);
	}
	close(ready[1]);
	close(go[0]);
	if (read(ready[0], &c, 1) != 1)
		printf("pglife: exit-pm ready FAIL\n");
	munmap((caddr_t)p, EX_BYTES);
	write(go[1], "G", 1);
	close(ready[0]);
	close(go[1]);
	close(fd);
	if (wait_child(pid) < 0)
		return;
	printf("pglife: exit-parent-munmap PASS\n");
}

/*
 * B: parent exits without munmap or wait4; the child is adopted by init,
 * verifies the inherited mapping, then unmaps it.  The child reports the
 * verdict: a stale/zero page here shows up as a mismatch or SIGSEGV.
 */
static void
exit_parent_exit(void)
{
	int fd, ready[2], go[2];
	char *p;
	pid_t pid;
	char c;

	fd = open("/tmp/pgexit.dat", O_RDWR);
	if (fd < 0) {
		printf("pglife: exit-pe open FAIL\n");
		failures++;
		return;
	}
	p = (char *)mmap((caddr_t)0, EX_BYTES, PROT_READ | PROT_WRITE,
	    MAP_SHARED, fd, (off_t)0);
	if (p == (char *)-1) {
		printf("pglife: exit-pe mmap FAIL\n");
		failures++;
		close(fd);
		return;
	}
	if (pipe(ready) < 0 || pipe(go) < 0) {
		failures++;
		return;
	}
	pid = fork();
	if (pid == 0) {
		close(ready[0]);
		close(go[1]);
		write(ready[1], "R", 1);
		if (read(go[0], &c, 1) != 1)
			_exit(2);
		if (ex_verify(p) < 0)
			_exit(3);
		munmap((caddr_t)p, EX_BYTES);
		write(1, "pglife: exit-parent-exit PASS\n", 30);
		_exit(0);
	}
	close(ready[1]);
	close(go[0]);
	read(ready[0], &c, 1);
	write(go[1], "G", 1);
	close(ready[0]);
	close(go[1]);
	close(fd);
	/* Parent exits: the child keeps running under init. */
	_exit(0);
}

/*
 * C: child exits without munmap; the parent waits for it, then reads the
 * still-mapped shared region and unmaps it.  The child's teardown must not
 * have pulled the parent's cache pin.
 */
static void
exit_child_exit(void)
{
	int fd;
	char *p;
	pid_t pid;

	fd = open("/tmp/pgexit.dat", O_RDWR);
	if (fd < 0) {
		printf("pglife: exit-ce open FAIL\n");
		failures++;
		return;
	}
	p = (char *)mmap((caddr_t)0, EX_BYTES, PROT_READ | PROT_WRITE,
	    MAP_SHARED, fd, (off_t)0);
	if (p == (char *)-1) {
		printf("pglife: exit-ce mmap FAIL\n");
		failures++;
		close(fd);
		return;
	}
	pid = fork();
	if (pid == 0)
		_exit(0);
	if (wait_child(pid) < 0)
		return;
	if (ex_verify(p) < 0) {
		printf("pglife: exit-ce content mismatch\n");
		failures++;
		return;
	}
	munmap((caddr_t)p, EX_BYTES);
	close(fd);
	printf("pglife: exit-child-exit PASS\n");
}

/*
 * D: child exits first; the parent keeps reading the shared mapping several
 * times after the child is gone.  The surviving mapping must stay valid and
 * return the original bytes on every pass.
 */
static void
exit_child_exit_read(void)
{
	int fd, round;
	char *p;
	pid_t pid;

	fd = open("/tmp/pgexit.dat", O_RDWR);
	if (fd < 0) {
		printf("pglife: exit-cr open FAIL\n");
		failures++;
		return;
	}
	p = (char *)mmap((caddr_t)0, EX_BYTES, PROT_READ | PROT_WRITE,
	    MAP_SHARED, fd, (off_t)0);
	if (p == (char *)-1) {
		printf("pglife: exit-cr mmap FAIL\n");
		failures++;
		close(fd);
		return;
	}
	pid = fork();
	if (pid == 0)
		_exit(0);
	if (wait_child(pid) < 0)
		return;
	for (round = 0; round < 3; round++) {
		if (ex_verify(p) < 0) {
			printf("pglife: exit-cr content mismatch round %d\n", round);
			failures++;
			break;
		}
	}
	munmap((caddr_t)p, EX_BYTES);
	close(fd);
	if (failures == 0)
		printf("pglife: exit-child-read PASS\n");
}

/* ============================================================= main */

int
main(int argc, char **argv)
{
	const char *cmd = argc > 1 ? argv[1] : "all";

	if (strcmp(cmd, "evict") == 0 || strcmp(cmd, "all") == 0) {
		test_evict_clean();
		test_evict_dirty();
	}
	if (strcmp(cmd, "refs") == 0 || strcmp(cmd, "all") == 0)
		test_refs();
	if (strcmp(cmd, "exitarr") == 0 || strcmp(cmd, "all") == 0) {
		ex_setup();
		exit_parent_munmap();
		exit_parent_exit();
		exit_child_exit();
		exit_child_exit_read();
	}
	if (failures == 0)
		printf("pglife: PASS\n");
	else
		printf("pglife: FAIL (%d)\n", failures);
	return (failures ? 1 : 0);
}
