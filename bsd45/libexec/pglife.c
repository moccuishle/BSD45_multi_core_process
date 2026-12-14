/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * pglife.c - S574 item D: pagecache reclaim, shared-mapping refcount
 * baseline and parent/child exit-order regressions.
 *
 * Subcommands (argv[1]):
 *   evict   - clean/dirty page reclaim: after pressure the re-read content
 *             must still match the reference.
 *   refs    - repeated fork/mmap/munmap round trips; `pages inuse` stays
 *             flat round over round (no leaked pin, no early free).
 *   shared  - the parent keeps one MAP_SHARED mapping across fork; both
 *             sides read the original bytes, and inuse returns to the prior
 *             level after the child is reaped.
 *   exitarr - four parent/child exit arrangements; every surviving read must
 *             still see the original mapping (no SIGSEGV, no zero page).
 *   all     - run everything (default).
 *
 * The cases are self-coordinating like vmlife's pipemr/pipemw: pipes carry
 * the ready/go barriers so the ordering under test is not a scheduling
 * accident.  Each case prints `pglife: PASS <case>` or
 * `pglife: FAIL <case>`; the final line is `pglife: PASS` / `pglife: FAIL`.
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
		printf("pglife: FAIL wait4 (pid %d)\n", (int)pid);
		failures++;
		return (-1);
	}
	if (!WIFEXITED(st) || WEXITSTATUS(st) != 0) {
		printf("pglife: FAIL child status %x (pid %d)\n", st, (int)pid);
		failures++;
		return (-1);
	}
	return (0);
}

/* ------------------------------------------------------------- vmstat */

static unsigned
read_num(char *p)
{
	unsigned v = 0;

	while (*p >= '0' && *p <= '9') {
		v = v * 10 + *p - '0';
		p++;
	}
	return (v);
}

/* Read the `pages: alloc A freed F inuse I` line and return I. */
static int
vmstat_inuse(unsigned *out)
{
	char buf[2048], *p;
	int fd, total = 0, n;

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
	p = strstr(p, " freed ");
	if (p == 0)
		return (-1);
	p += strlen(" freed ");
	p = strstr(p, " inuse ");
	if (p == 0)
		return (-1);
	p += strlen(" inuse ");
	*out = read_num(p);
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

static void
pattern_fill(char *buf, unsigned len)
{
	unsigned o;

	for (o = 0; o < len; o++)
		buf[o] = (char)(o & 0xff);
}

/* ============================================================ evict */

#define EV_PAGES	12
#define EV_BYTES	(EV_PAGES * 4096)

static char ev_ref[EV_BYTES];
static char ev_chk[EV_BYTES];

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
		printf("pglife: FAIL evict-clean open\n");
		failures++;
		return;
	}
	if (read_file("/tmp/pgclean.dat", ev_chk, EV_BYTES) < 0) {
		printf("pglife: FAIL evict-clean readback\n");
		failures++;
		return;
	}
	if (memcmp(ev_ref, ev_chk, EV_BYTES) != 0) {
		printf("pglife: FAIL evict-clean warm mismatch\n");
		failures++;
		return;
	}
	(void)evict_pool();
	if (read_file("/tmp/pgclean.dat", ev_chk, EV_BYTES) < 0) {
		printf("pglife: FAIL evict-clean reread\n");
		failures++;
		return;
	}
	if (memcmp(ev_ref, ev_chk, EV_BYTES) != 0) {
		printf("pglife: FAIL evict-clean content stale after reclaim\n");
		failures++;
		return;
	}
	printf("pglife: PASS evict-clean\n");
}

/* Dirty page: modified through a one-page MAP_SHARED mapping, msync() writes
 * it back before the mapping is dropped.  Reclaim may only drop it after
 * that writeback; the next read must see the post-write data, not stale
 * bytes.  One page matches the shared-writeback path mmaptest already
 * exercises; a multi-page dirty mapping is a separate known boundary. */
#define DY_BYTES	4096
static char dy_ref[DY_BYTES];
static char dy_chk[DY_BYTES];

static void
test_evict_dirty(void)
{
	char *p;
	int fd;

	pattern_fill(dy_ref, DY_BYTES);
	if (write_file("/tmp/pgdirty.dat", dy_ref, DY_BYTES) < 0) {
		printf("pglife: FAIL evict-dirty open\n");
		failures++;
		return;
	}
	fd = open("/tmp/pgdirty.dat", O_RDWR);
	if (fd < 0) {
		printf("pglife: FAIL evict-dirty open#2\n");
		failures++;
		return;
	}
	p = (char *)mmap((caddr_t)0, DY_BYTES, PROT_READ | PROT_WRITE,
	    MAP_SHARED, fd, (off_t)0);
	if (p == (char *)-1) {
		printf("pglife: FAIL evict-dirty mmap\n");
		failures++;
		close(fd);
		return;
	}
	p[0] = 'Z';
	p[100] = 'D';
	dy_ref[0] = 'Z';
	dy_ref[100] = 'D';
	if (msync((caddr_t)p, DY_BYTES) < 0)
		printf("pglife: WARN evict-dirty msync\n");
	munmap((caddr_t)p, DY_BYTES);
	close(fd);
	if (read_file("/tmp/pgdirty.dat", dy_chk, DY_BYTES) < 0) {
		printf("pglife: FAIL evict-dirty readback\n");
		failures++;
		return;
	}
	if (memcmp(dy_ref, dy_chk, DY_BYTES) != 0) {
		unsigned o;

		for (o = 0; o < DY_BYTES; o++) {
			if (dy_ref[o] != dy_chk[o]) {
				printf("pglife: FAIL evict-dirty mismatch @%u "
				    "ref %x got %x\n", o,
				    (unsigned char)dy_ref[o],
				    (unsigned char)dy_chk[o]);
				break;
			}
		}
		failures++;
		return;
	}
	(void)evict_pool();
	if (read_file("/tmp/pgdirty.dat", dy_chk, DY_BYTES) < 0) {
		printf("pglife: FAIL evict-dirty reread\n");
		failures++;
		return;
	}
	if (memcmp(dy_ref, dy_chk, DY_BYTES) != 0) {
		printf("pglife: FAIL evict-dirty content stale after reclaim\n");
		failures++;
		return;
	}
	printf("pglife: PASS evict-dirty\n");
}

/* ============================================================== refs */

#define REF_ROUNDS	6

/*
 * Every round forks a child that maps one shared file page and one anonymous
 * page, touches them, unmaps both and exits.  The shared file page belongs to
 * the preallocated pagecache (not the page allocator); the anonymous page
 * comes from page_alloc and must be returned on exit.  inuse is compared
 * round over round: the first round may absorb setup differences, so a leak
 * shows up as growth that does not flatten, not as a one-round delta.
 */
static void
test_refs(void)
{
	unsigned base = 0, prev = 0, after, i;
	unsigned f0 = failures;
	pid_t pid;
	char tmp[4096];
	unsigned o;

	if (vmstat_inuse(&base) < 0) {
		printf("pglife: FAIL refs vmstat baseline\n");
		failures++;
		return;
	}
	prev = base;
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
			printf("pglife: FAIL refs round %u vmstat\n", i);
			failures++;
			return;
		}
		printf("pglife: refs round %u inuse %u (baseline %u)\n",
		    i, after, base);
		if (i > 0 && after != prev) {
			printf("pglife: FAIL refs round %u drift %u -> %u\n",
			    i, prev, after);
			failures++;
		}
		prev = after;
	}
	if (failures == f0)
		printf("pglife: PASS refs (%d rounds, baseline inuse %u)\n",
		    REF_ROUNDS, base);
}

/* ============================================================ shared */

#define SFR_ROUNDS	3
#define EX_PAGES	2
#define EX_BYTES	(EX_PAGES * 4096)

static char ex_ref[EX_BYTES];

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
 * Parent holds one MAP_SHARED file mapping across fork.  The child inherits
 * the VMA and takes its own pagecache pin; it verifies the bytes and exits.
 * The parent reaps the child, verifies the surviving mapping, msyncs and
 * unmaps.  inuse before the fork and after cleanup must match round over
 * round: a pin leaked by either side, or a page dropped under the survivor,
 * shows up here.
 */
static void
test_shared_fork_refs(void)
{
	unsigned base = 0, before = 0, after = 0, i;
	unsigned f0 = failures;
	pid_t pid;
	char *p;
	int fd;

	if (vmstat_inuse(&base) < 0) {
		printf("pglife: FAIL shared vmstat baseline\n");
		failures++;
		return;
	}
	for (i = 0; i < SFR_ROUNDS; i++) {
		pattern_fill(ex_ref, EX_BYTES);
		write_file("/tmp/pgshare.dat", ex_ref, EX_BYTES);
		fd = open("/tmp/pgshare.dat", O_RDWR);
		if (fd < 0) {
			printf("pglife: FAIL shared round %u open\n", i);
			failures++;
			return;
		}
		p = (char *)mmap((caddr_t)0, EX_BYTES, PROT_READ | PROT_WRITE,
		    MAP_SHARED, fd, (off_t)0);
		if (p == (char *)-1) {
			printf("pglife: FAIL shared round %u mmap\n", i);
			close(fd);
			failures++;
			return;
		}
		(void)p[0];			/* fault the parent copy in */
		if (vmstat_inuse(&before) < 0) {
			printf("pglife: FAIL shared round %u vmstat pre\n", i);
			failures++;
			munmap((caddr_t)p, EX_BYTES);
			close(fd);
			return;
		}
		pid = fork();
		if (pid == 0) {
			if (ex_verify(p) < 0)
				_exit(3);
			munmap((caddr_t)p, EX_BYTES);
			_exit(0);
		}
		if (wait_child(pid) < 0) {
			munmap((caddr_t)p, EX_BYTES);
			close(fd);
			return;
		}
		if (ex_verify(p) < 0) {
			printf("pglife: FAIL shared round %u parent mismatch\n",
			    i);
			failures++;
		}
		if (msync((caddr_t)p, EX_BYTES) < 0)
			printf("pglife: WARN shared round %u msync\n", i);
		munmap((caddr_t)p, EX_BYTES);
		close(fd);
		if (vmstat_inuse(&after) < 0) {
			printf("pglife: FAIL shared round %u vmstat post\n", i);
			failures++;
			return;
		}
		printf("pglife: shared round %u inuse %u -> %u (baseline %u)\n",
		    i, before, after, base);
		if (after != before) {
			printf("pglife: FAIL shared round %u drift %u -> %u\n",
			    i, before, after);
			failures++;
		}
	}
	if (failures == f0)
		printf("pglife: PASS shared-fork-refs (%d rounds, baseline %u)\n",
		    SFR_ROUNDS, base);
}

/* ========================================================== exitarr */

static void
ex_setup(void)
{
	unsigned o;

	for (o = 0; o < EX_BYTES; o++)
		ex_ref[o] = (char)(o & 0xff);
	write_file("/tmp/pgexit.dat", ex_ref, EX_BYTES);
}

/*
 * A: parent munmaps its shared mapping, then signals the child; the child
 * still holds its own inherited reference and must read the original bytes
 * before it unmaps.  The page must not be released under the child.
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
		printf("pglife: FAIL exit-parent-munmap open\n");
		failures++;
		return;
	}
	p = (char *)mmap((caddr_t)0, EX_BYTES, PROT_READ | PROT_WRITE,
	    MAP_SHARED, fd, (off_t)0);
	if (p == (char *)-1) {
		printf("pglife: FAIL exit-parent-munmap mmap\n");
		failures++;
		close(fd);
		return;
	}
	if (pipe(ready) < 0 || pipe(go) < 0) {
		printf("pglife: FAIL exit-parent-munmap pipe\n");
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
		printf("pglife: FAIL exit-parent-munmap ready\n");
	munmap((caddr_t)p, EX_BYTES);
	write(go[1], "G", 1);
	close(ready[0]);
	close(go[1]);
	close(fd);
	if (wait_child(pid) < 0)
		return;
	printf("pglife: PASS exit-parent-munmap\n");
}

/*
 * C: child exits without munmap; the parent waits for it, then msyncs,
 * verifies the still-mapped shared region and unmaps.  The child's teardown
 * must not have pulled the parent's cache pin.
 */
static void
exit_child_exit(void)
{
	int fd;
	char *p;
	pid_t pid;

	fd = open("/tmp/pgexit.dat", O_RDWR);
	if (fd < 0) {
		printf("pglife: FAIL exit-child-exit open\n");
		failures++;
		return;
	}
	p = (char *)mmap((caddr_t)0, EX_BYTES, PROT_READ | PROT_WRITE,
	    MAP_SHARED, fd, (off_t)0);
	if (p == (char *)-1) {
		printf("pglife: FAIL exit-child-exit mmap\n");
		failures++;
		close(fd);
		return;
	}
	pid = fork();
	if (pid == 0)
		_exit(0);
	if (wait_child(pid) < 0)
		return;
	if (msync((caddr_t)p, EX_BYTES) < 0)
		printf("pglife: WARN exit-child-exit msync\n");
	if (ex_verify(p) < 0) {
		printf("pglife: FAIL exit-child-exit content mismatch\n");
		failures++;
		return;
	}
	munmap((caddr_t)p, EX_BYTES);
	close(fd);
	printf("pglife: PASS exit-child-exit\n");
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
	unsigned f0 = failures;
	char *p;
	pid_t pid;

	fd = open("/tmp/pgexit.dat", O_RDWR);
	if (fd < 0) {
		printf("pglife: FAIL exit-child-read open\n");
		failures++;
		return;
	}
	p = (char *)mmap((caddr_t)0, EX_BYTES, PROT_READ | PROT_WRITE,
	    MAP_SHARED, fd, (off_t)0);
	if (p == (char *)-1) {
		printf("pglife: FAIL exit-child-read mmap\n");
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
			printf("pglife: FAIL exit-child-read mismatch round %d\n",
			    round);
			failures++;
			break;
		}
	}
	munmap((caddr_t)p, EX_BYTES);
	close(fd);
	if (failures == f0)
		printf("pglife: PASS exit-child-read\n");
}

/*
 * B: the parent dies before the child.  An inner "actor" process plays the
 * dying parent: it opens the file, maps it, forks the real child, releases
 * the go barrier and exits without wait4; the child is then adopted by init.
 * The outer probe only reaps the actor, so this function returns instead of
 * terminating the whole probe.  The child verifies the inherited mapping,
 * unmaps it and reports its own PASS on the shared stdout.
 */
static void
exit_parent_exit(void)
{
	pid_t actor;

	actor = fork();
	if (actor < 0) {
		printf("pglife: FAIL exit-parent-exit fork\n");
		failures++;
		return;
	}
	if (actor == 0) {
		int fd, ready[2], go[2];
		char *p;
		pid_t cpid;
		char c;

		fd = open("/tmp/pgexit.dat", O_RDWR);
		if (fd < 0)
			_exit(2);
		p = (char *)mmap((caddr_t)0, EX_BYTES, PROT_READ | PROT_WRITE,
		    MAP_SHARED, fd, (off_t)0);
		if (p == (char *)-1)
			_exit(3);
		if (pipe(ready) < 0 || pipe(go) < 0)
			_exit(4);
		cpid = fork();
		if (cpid == 0) {
			close(ready[0]);
			close(go[1]);
			write(ready[1], "R", 1);
			if (read(go[0], &c, 1) != 1)
				_exit(5);
			if (ex_verify(p) < 0) {
				printf("pglife: FAIL exit-parent-exit mismatch\n");
				_exit(6);
			}
			munmap((caddr_t)p, EX_BYTES);
			printf("pglife: PASS exit-parent-exit\n");
			_exit(0);
		}
		close(ready[1]);
		close(go[0]);
		if (read(ready[0], &c, 1) != 1)
			_exit(7);
		write(go[1], "G", 1);
		close(ready[0]);
		close(go[1]);
		close(fd);
		/* Actor parent: die without waiting for the child. */
		_exit(0);
	}
	if (wait_child(actor) < 0)
		return;
	/* The adopted child reports its verdict on stdout; give it a brief
	 * moment so the line lands before the probe exits.  Its slot is
	 * reclaimed by the kernel when init eventually sheds it. */
	sleep(1);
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
	if (strcmp(cmd, "shared") == 0 || strcmp(cmd, "all") == 0)
		test_shared_fork_refs();
	if (strcmp(cmd, "exitarr") == 0 || strcmp(cmd, "all") == 0) {
		ex_setup();
		exit_parent_munmap();
		exit_child_exit();
		exit_child_exit_read();
		exit_parent_exit();
	}
	if (failures == 0)
		printf("pglife: PASS\n");
	else
		printf("pglife: FAIL (%d)\n", failures);
	return (failures ? 1 : 0);
}
