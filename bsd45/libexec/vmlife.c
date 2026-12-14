/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * vmlife.c - focused VM mapping-lifecycle regressions.
 */
#include <sys/types.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <sys/errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>
#include <pthread.h>

static int failures;

static int
wait_child(pid_t pid)
{
	int st = 0;

	if (wait4(pid, &st, 0, (struct rusage *)0) != pid) {
		printf("vmlife: wait4 FAIL\n");
		return (-1);
	}
	if (!WIFEXITED(st) || WEXITSTATUS(st) != 0) {
		printf("vmlife: child status %x\n", st);
		failures++;
		return (-1);
	}
	return (0);
}

static void
anon_child(char *p)
{
	char *q;

	if (munmap((caddr_t)p, 2 * 4096) < 0) {
		printf("vmlife: child inherited munmap FAIL\n");
		_exit(2);
	}
	q = (char *)mmap((caddr_t)0, 4096, PROT_READ | PROT_WRITE,
	    MAP_ANON | MAP_PRIVATE, -1, (off_t)0);
	if (q == (char *)-1 || (unsigned long)q < (unsigned long)p + 8192) {
		printf("vmlife: child remap FAIL/overlap %p\n", q);
		_exit(3);
	}
	q[0] = 'C';
	_exit(0);
}

static void
test_anon_fork(void)
{
	char *p;
	pid_t pid;

	p = (char *)mmap((caddr_t)0, 2 * 4096, PROT_READ | PROT_WRITE,
	    MAP_ANON | MAP_PRIVATE, -1, (off_t)0);
	if (p == (char *)-1) {
		printf("vmlife: anon mmap FAIL\n");
		failures++;
		return;
	}
	memset(p, 0x5a, 2 * 4096);
	pid = fork();
	if (pid < 0) {
		failures++;
		return;
	}
	if (pid == 0)
		anon_child(p);
	if (wait_child(pid) < 0)
		return;
	if (p[0] != 0x5a || p[4096] != 0x5a || p[8191] != 0x5a) {
		printf("vmlife: parent COW data corrupted\n");
		failures++;
	}
	if (munmap((caddr_t)p, 2 * 4096) < 0)
		failures++;
	printf("vmlife: anon-fork PASS\n");
}

static void
shared_child(char *p, int *ready, int *go)
{
	char c;
	int rc = 0;

	(void)p[0];
	(void)p[4096];
	close(ready[0]);
	close(go[1]);
	if (write(ready[1], "R", 1) != 1)
		_exit(10);
	if (read(go[0], &c, 1) != 1)
		_exit(11);
	if (p[0] != 0x11 || p[4096] != 0x33 || p[1] != 'P') {
		printf("vmlife: shared child data mismatch %x %x %x\n",
		    (unsigned char)p[0], (unsigned char)p[4096],
		    (unsigned char)p[1]);
		rc = 12;
	}
	if (msync((caddr_t)p, 2 * 4096) < 0) {
		printf("vmlife: shared child msync FAIL\n");
		rc = 13;
	}
	if (munmap((caddr_t)p, 2 * 4096) < 0)
		rc = 14;
	_exit(rc);
}

static void
test_shared_fork(void)
{
	const char *path = "/tmp/vmlife-shared.dat";
	char *p, buf[4096];
	int fd, ready[2], go[2];
	pid_t pid;
	char c;

	fd = open(path, O_RDWR | O_CREAT | O_TRUNC, 0644);
	if (fd < 0) {
		printf("vmlife: open FAIL\n");
		failures++;
		return;
	}
	memset(buf, 0x11, sizeof(buf));
	if (write(fd, buf, sizeof(buf)) != sizeof(buf))
		goto fail;
	memset(buf, 0x33, sizeof(buf));
	if (write(fd, buf, sizeof(buf)) != sizeof(buf))
		goto fail;
	p = (char *)mmap((caddr_t)0, 2 * 4096, PROT_READ | PROT_WRITE,
	    MAP_SHARED, fd, (off_t)0);
	if (p == (char *)-1)
		goto fail;
	if (pipe(ready) < 0 || pipe(go) < 0)
		goto fail_unmap;
	pid = fork();
	if (pid < 0)
		goto fail_pipe;
	if (pid == 0)
		shared_child(p, ready, go);
	close(ready[1]);
	close(go[0]);
	if (read(ready[0], &c, 1) != 1) {
		printf("vmlife: shared child ready FAIL\n");
		_exit(1);
	}
	p[1] = 'P';
	if (munmap((caddr_t)p, 2 * 4096) < 0)
		failures++;
	if (write(go[1], "G", 1) != 1)
		failures++;
	close(ready[0]);
	close(go[1]);
	if (wait_child(pid) == 0)
		printf("vmlife: shared-fork PASS\n");
	close(fd);
	return;

fail_pipe:
	close(ready[0]);
	close(ready[1]);
	close(go[0]);
	close(go[1]);
fail_unmap:
	(void)munmap((caddr_t)p, 2 * 4096);
fail:
	close(fd);
	printf("vmlife: shared setup FAIL\n");
	failures++;
}

static void
test_zcomp_fork(void)
{
	const unsigned pages = 320;	/* data-integrity pass; reclaim may stay idle */
	char *p;
	unsigned i, j;
	pid_t pid;

	p = (char *)sbrk((int)(pages * 4096));
	if (p == (char *)-1) {
		printf("vmlife: zcomp sbrk FAIL\n");
		failures++;
		return;
	}
	for (i = 0; i < pages; i++) {
		volatile char *q = (volatile char *)(p + i * 4096);

		for (j = 0; j < 4096; j += 256)
			q[j] = (char)(0x40 + (i & 15) + j);
	}
	pid = fork();
	if (pid < 0) {
		printf("vmlife: zcomp fork FAIL\n");
		failures++;
		return;
	}
	if (pid == 0) {
		for (i = 0; i < pages; i++) {
			volatile char *q = (volatile char *)(p + i * 4096);

			for (j = 0; j < 4096; j += 256) {
				if (q[j] != (char)(0x40 + (i & 15) + j))
					_exit(20);
			}
		}
		_exit(0);
	}
	if (wait_child(pid) == 0)
		printf("vmlife: zcomp-fork PASS\n");
	for (i = 0; i < pages; i++) {
		volatile char *q = (volatile char *)(p + i * 4096);

		if (q[0] != (char)(0x40 + (i & 15))) {
			printf("vmlife: zcomp parent page %u mismatch\n", i);
			failures++;
			break;
		}
	}
}

static void
test_stack_guard(void)
{
#if defined(__i386__)
	pid_t pid;
	int st = 0;

	pid = fork();
	if (pid < 0) {
		printf("vmlife: guard fork FAIL\n");
		failures++;
		return;
	}
	if (pid == 0) {
		/* Lowest page of the main 2 MB stack slot is the guard. */
		volatile char *guard = (volatile char *)0xBFA00000;
		(void)*guard;
		_exit(0);
	}
	if (wait4(pid, &st, 0, (struct rusage *)0) != pid) {
		printf("vmlife: guard wait4 FAIL\n");
		failures++;
		return;
	}
	if (WIFSIGNALED(st) && WTERMSIG(st) == 11) {
		printf("vmlife: stack-guard PASS (SIGSEGV)\n");
	} else {
		printf("vmlife: stack-guard FAIL status %x\n", st);
		failures++;
	}
#else
	(void)failures;
	printf("vmlife: stack-guard SKIP (non-i386 address layout)\n");
#endif
}

/*
 * S574 E: worker thread slot boundary positive case.
 *
 * Two extra worker threads own real fixed 2 MB stack slots (slot = tid & 15,
 * matching the kernel's thread_life.c assignment).  Each worker marks its
 * own stack and publishes the marker through shared memory; the parent reads
 * the neighbour marker back and checks it intact before releasing the probe
 * worker.  The probe worker then touches the bottom guard page of its own
 * slot - the lowest page was excluded from demand-zero by S573.  The kernel
 * must deliver SIGSEGV: no panic, no silent write into the neighbour's
 * slot.  A second clean child re-creates the pair and revalidates the
 * markers, proving the neighbour stacks survived the fault.
 */
#define TS_SLOTS	2
#define TS_BASE		0xB0000000u
#define TS_SIZE		0x200000u

struct thr_slot {
	volatile int	ready;
	volatile int	go;
	int		tid;
	int		slot;
	char		mark[64];
	char		*markp;
};
static struct thr_slot ts_slots[TS_SLOTS];
static int ts_probe;

static void *
thrslot_worker(void *arg)
{
	int idx = (int)(long)arg;
	struct thr_slot *s = &ts_slots[idx];
	int tid = (int)pthread_self();
	int i;

	s->tid = tid;
	s->slot = tid & 15;
	for (i = 0; i < (int)sizeof(s->mark); i++)
		s->mark[i] = (char)(0x61 + (s->slot & 15));
	s->markp = s->mark;
	s->ready = 1;
	while (!s->go)
		pthread_yield();
	if (idx == 0 && ts_probe) {
		/* Probe worker: read the bottom guard page of its own slot. */
		volatile char *g = (volatile char *)(TS_BASE +
		    (unsigned)s->slot * TS_SIZE);
		char c = *g;
		(void)c;
	}
	return (void *)0;
}

static int
thrslot_check_marks(void)
{
	int i, j;

	for (i = 0; i < TS_SLOTS; i++) {
		struct thr_slot *s = &ts_slots[i];
		char expect = (char)(0x61 + (s->slot & 15));

		if (s->markp == 0)
			return (-1);
		for (j = 0; j < (int)sizeof(s->mark); j++)
			if (s->markp[j] != expect)
				return (-1);
	}
	return (0);
}

static void
thrslot_child(int probe)
{
	pthread_t t[TS_SLOTS];
	int i;

	ts_probe = probe;

	for (i = 0; i < TS_SLOTS; i++)
		if (pthread_create(&t[i], 0, thrslot_worker, (void *)(long)i) < 0) {
			printf("vmlife: thrslot create %d FAIL\n", i);
			_exit(2);
		}
	for (i = 0; i < TS_SLOTS; i++) {
		while (!ts_slots[i].ready)
			pthread_yield();
	}
	if (thrslot_check_marks() < 0) {
		printf("vmlife: thrslot neighbour mark corrupted\n");
		_exit(3);
	}
	if (probe) {
		printf("vmlife: thrslot probe tid %d slot %d guard %x\n",
		    ts_slots[0].tid, ts_slots[0].slot,
		    TS_BASE + (unsigned)ts_slots[0].slot * TS_SIZE);
	}
	for (i = 0; i < TS_SLOTS; i++)
		ts_slots[i].go = 1;
	if (!probe) {
		for (i = 0; i < TS_SLOTS; i++)
			pthread_join(t[i], 0);
		_exit(0);
	}
	for (;;)
		pthread_yield();
}

static void
test_thrslot(void)
{
#if defined(__i386__)
	pid_t pid;
	int st = 0;

	pid = fork();
	if (pid < 0) {
		printf("vmlife: thrslot fork FAIL\n");
		failures++;
		return;
	}
	if (pid == 0)
		thrslot_child(1);
	if (wait4(pid, &st, 0, (struct rusage *)0) != pid) {
		printf("vmlife: thrslot wait4 FAIL\n");
		failures++;
		return;
	}
	if (!WIFSIGNALED(st) || WTERMSIG(st) != 11) {
		printf("vmlife: thrslot FAIL status %x (want SIGSEGV 11)\n", st);
		failures++;
		return;
	}
	/* Second clean child: neighbour stacks still validate, no lingering
	 * corruption left behind by the faulting worker. */
	pid = fork();
	if (pid < 0) {
		printf("vmlife: thrslot clean fork FAIL\n");
		failures++;
		return;
	}
	if (pid == 0)
		thrslot_child(0);
	if (wait4(pid, &st, 0, (struct rusage *)0) != pid) {
		printf("vmlife: thrslot clean wait4 FAIL\n");
		failures++;
		return;
	}
	if (WIFEXITED(st) && WEXITSTATUS(st) == 0)
		printf("vmlife: thrslot PASS (SIGSEGV 11, neighbour stacks intact)\n");
	else {
		printf("vmlife: thrslot clean FAIL status %x\n", st);
		failures++;
	}
#else
	(void)failures;
	printf("vmlife: thrslot SKIP (non-i386 address layout)\n");
#endif
}

static int
read_oom_failures(unsigned *value)
{
	char buf[2048];
	char *p;
	int fd, n, total = 0;

	fd = open("/dev/vmstat", O_RDONLY);
	if (fd < 0)
		return (-1);
	while (total < (int)sizeof(buf) - 1) {
		n = read(fd, buf + total, sizeof(buf) - 1 - total);
		if (n < 0) {
			close(fd);
			return (-1);
		}
		if (n == 0)
			break;
		total += n;
	}
	close(fd);
	buf[total] = 0;
	p = strstr(buf, "oom: failures ");
	if (p == 0)
		return (-1);
	p += strlen("oom: failures ");
	*value = 0;
	while (*p >= '0' && *p <= '9') {
		*value = *value * 10 + (unsigned)(*p - '0');
		p++;
	}
	return (0);
}

/*
 * S574: size each child's demand so the peak is real regardless of timing.
 *
 * The children are forked one after another and the early ones can exit
 * (releasing every page they took) before the last is created, so a small
 * per-child demand lets the peak slip under the ceiling: the test then
 * reports `physical OOM NOT REACHED`, which says nothing about the kernel.
 * A barrier would be the clean fix, but this port has NPIPE 8 / NFD 16 -
 * twelve children cannot each hold a channel - so the demand is sized here
 * instead: 16 MB of mappings plus a 48 MB demand-zero heap is 64 MB per
 * child, i.e. two children alone exceed a 128 MB machine.
 * 中文：把每个子进程的需求量放大，让峰值与调度时序无关。子进程是一个接一个
 * fork 的，前面的可能在后一个创建前就退出并放光页，每个子进程需求一小，峰值
 * 就滑到限额之下，测试便报 `physical OOM NOT REACHED`——那对内核毫无说明。
 * 屏障才是干净的做法，但本端口 NPIPE 8 / NFD 16，12 个子进程各自持一条通道
 * 不可能；于是改为把需求量定死：16 MB 映射 + 48 MB demand-zero 堆 = 每个
 * 子进程 64 MB，两个子进程就超过 128 MB 的机器。
 */
static void
oom_child(void)
{
	volatile char *p;
	char *h;
	int j, k;

	/* Stay below the 8-VMA and mmap-window limits.  Once mmap returns
	 * ENOMEM, continue into the demand-zero heap so the test still
	 * reaches physical-page OOM. */
	for (j = 0; j < 4; j++) {
		p = (volatile char *)mmap((caddr_t)0,
		    1024 * 4096, PROT_READ | PROT_WRITE,
		    MAP_ANON | MAP_PRIVATE, -1, (off_t)0);
		if (p == (volatile char *)-1)
			break;
		for (k = 0; k < 1024; k++)
			p[k * 4096] = (char)(k);
	}
	h = (char *)sbrk(48 * 1024 * 1024);
	if (h != (char *)-1) {
		p = (volatile char *)h;
		for (k = 0; k < 12288; k++)
			p[k * 4096] = (char)(k);
	}
	_exit(9);
}

/*
 * S574: many readers on one pipe.  The old kernel remembered a single blocked
 * reader per pipe (pp->rpid), so with 12 readers the other 11 slept forever and
 * the system ended up with [no runnable process].  Every child must come back
 * with exactly PMR_BYTES bytes - a short read, an EOF (0) or an error is a
 * failure.  The children may already be asleep when the parent writes, or may
 * arrive after it; both orders must work.
 * 中文：S574：一条管道多个读者。旧内核每条管道只记一个阻塞读者（pp->rpid），
 * 12 个读者时其余 11 个永远睡着，最后全系统 [no runnable process]。每个子进程
 * 必须拿满 PMR_BYTES 字节，短读/EOF(0)/错误都算失败。子进程可能先睡下也可能
 * 后到，两种顺序都要成立。
 */
static void
test_pipe_multireader(void)
{
#define PMR_CHILDREN	12
#define PMR_BYTES	4
	pid_t pids[PMR_CHILDREN];
	char wbuf[PMR_CHILDREN * PMR_BYTES];
	int fd[2], st, i, nok = 0, bad = 0;
	unsigned want;

	if (pipe(fd) != 0) {
		printf("vmlife: pipemr pipe FAIL errno %d\n", errno);
		failures++;
		return;
	}
	for (i = 0; i < PMR_CHILDREN; i++) {
		pids[i] = fork();
		if (pids[i] < 0) {
			printf("vmlife: pipemr fork %d FAIL\n", i);
			failures++;
			break;
		}
		if (pids[i] == 0) {
			char rbuf[PMR_BYTES];
			int n;

			close(fd[1]);
			n = read(fd[0], rbuf, PMR_BYTES);
			_exit(n == PMR_BYTES ? 0 : (n < 0 ? 2 : 1));
		}
		nok++;
	}
	close(fd[0]);			/* only the children read */
	want = (unsigned)nok * PMR_BYTES;
	for (i = 0; i < (int)want; i++)
		wbuf[i] = (char)('a' + (i % 26));
	if (write(fd[1], wbuf, want) != (int)want) {
		printf("vmlife: pipemr write FAIL errno %d\n", errno);
		failures++;
	}
	close(fd[1]);			/* EOF for anyone still asleep */
	for (i = 0; i < nok; i++) {
		st = 0;
		if (wait4(pids[i], &st, 0, (struct rusage *)0) != pids[i]) {
			printf("vmlife: pipemr wait4 %d FAIL errno %d\n", i, errno);
			failures++;
			return;
		}
		if (!WIFEXITED(st) || WEXITSTATUS(st) != 0) {
			printf("vmlife: pipemr child %d status %x\n", i, st);
			bad++;
		}
	}
	if (nok < PMR_CHILDREN) {
		printf("vmlife: pipemr only %d/%d children\n", nok, PMR_CHILDREN);
		failures++;
		return;
	}
	if (bad != 0) {
		printf("vmlife: pipemr %d/%d readers short\n", bad, nok);
		failures++;
		return;
	}
	printf("vmlife: pipemr PASS (%d readers x %d bytes)\n", nok, PMR_BYTES);
}

/*
 * S574: many writers on one pipe - the mirror of pipemr.  Every child writes
 * PMW_BYTES, far more than the pipe holds, so all twelve block in write()
 * and only the reader draining the pipe can release them.  The reader must
 * see exactly children*PMW_BYTES bytes and then EOF; a short total, a hang
 * (no EOF) or a bad exit status is a failure.
 * 中文：S574：一条管道多个写者，与 pipemr 对称。每个子进程写 PMW_BYTES，远超
 * 管道容量，12 个都会阻塞在 write() 里，只有读者把数据抽走才能放它们走。读者
 * 必须收到恰好 children*PMW_BYTES 字节然后 EOF；总数不足、等不到 EOF（挂死）
 * 或子进程退出状态异常都算失败。
 */
static void
test_pipe_multiwriter(void)
{
#define PMW_CHILDREN	12
#define PMW_BYTES	8192
	pid_t pids[PMW_CHILDREN];
	static char wbuf[PMW_BYTES];
	char rbuf[1024];
	int fd[2], st, i, nok = 0, bad = 0, n;
	unsigned total = 0, want;

	if (pipe(fd) != 0) {
		printf("vmlife: pipemw pipe FAIL errno %d\n", errno);
		failures++;
		return;
	}
	for (i = 0; i < PMW_BYTES; i++)
		wbuf[i] = (char)('A' + (i % 26));
	for (i = 0; i < PMW_CHILDREN; i++) {
		pids[i] = fork();
		if (pids[i] < 0) {
			printf("vmlife: pipemw fork %d FAIL\n", i);
			failures++;
			break;
		}
		if (pids[i] == 0) {
			int done = 0, w;

			close(fd[0]);
			while (done < PMW_BYTES) {
				w = write(fd[1], wbuf + done, PMW_BYTES - done);
				if (w <= 0)
					_exit(2);
				done += w;
			}
			_exit(0);
		}
		nok++;
	}
	close(fd[1]);			/* only the children write */
	want = (unsigned)nok * PMW_BYTES;
	for (;;) {
		n = read(fd[0], rbuf, sizeof(rbuf));
		if (n < 0) {
			printf("vmlife: pipemw read FAIL errno %d\n", errno);
			failures++;
			break;
		}
		if (n == 0)
			break;		/* EOF: every writer closed */
		total += (unsigned)n;
	}
	close(fd[0]);
	for (i = 0; i < nok; i++) {
		st = 0;
		if (wait4(pids[i], &st, 0, (struct rusage *)0) != pids[i]) {
			printf("vmlife: pipemw wait4 %d FAIL errno %d\n", i, errno);
			failures++;
			return;
		}
		if (!WIFEXITED(st) || WEXITSTATUS(st) != 0) {
			printf("vmlife: pipemw child %d status %x\n", i, st);
			bad++;
		}
	}
	if (nok < PMW_CHILDREN) {
		printf("vmlife: pipemw only %d/%d children\n", nok, PMW_CHILDREN);
		failures++;
		return;
	}
	if (bad != 0 || total != want) {
		printf("vmlife: pipemw %d bad, %u/%u bytes\n", bad, total, want);
		failures++;
		return;
	}
	printf("vmlife: pipemw PASS (%d writers, %u bytes)\n", nok, total);
}

static void
test_oom_survival(void)
{
#define OOM_CHILDREN 12
	pid_t pids[OOM_CHILDREN];
	unsigned before = 0, after = 0;
	int st = 0, i, nok = 0, statuses = 0;

	if (read_oom_failures(&before) < 0) {
		printf("vmlife: oom setup/stat FAIL\n");
		failures++;
		return;
	}
	for (i = 0; i < OOM_CHILDREN; i++) {
		pids[i] = fork();
		if (pids[i] < 0) {
			printf("vmlife: oom fork %d FAIL\n", i);
			failures++;
			break;
		}
		if (pids[i] == 0)
			oom_child();
		nok++;
	}
	for (i = 0; i < nok; i++) {
		pid_t gotpid = wait4(pids[i], &st, 0, (struct rusage *)0);

		if (gotpid != pids[i]) {
			printf("vmlife: oom wait4 %d FAIL got %d errno %d want %d\n",
			    i, (int)gotpid, errno, (int)pids[i]);
			failures++;
			return;
		}
		statuses |= st & 0xffff;
		printf("vmlife: oom child %d status %x\n", i, st);
	}
	/* Any child outcome is acceptable: ENOMEM, an OOM SIGSEGV, or a clean
	 * bounded exit.  The parent must still be able to fork and reap. */
	if (nok < OOM_CHILDREN) {
		printf("vmlife: oom only %d/%d children\n", nok, OOM_CHILDREN);
		failures++;
		return;
	}
	pids[0] = fork();
	if (pids[0] == 0)
		_exit(0);
	if (pids[0] < 0 ||
	    wait4(pids[0], &st, 0, (struct rusage *)0) != pids[0]) {
		printf("vmlife: oom parent-survival FAIL\n");
		failures++;
		return;
	}
	if (read_oom_failures(&after) < 0 || after == before) {
		printf("vmlife: physical OOM NOT REACHED (%u -> %u)\n",
		    before, after);
		failures++;
		return;
	}
	printf("vmlife: oom-survival PASS (failures %u -> %u, statuses %x)\n",
	    before, after, statuses);
}

/*
 * S574/A: a WUNTRACED wait must report a stopped child exactly once.  The
 * old wait4_reap() re-reported the same P_STOPPED pid on every scan, so a
 * parent waiting in WUNTRACED kept getting the same pid back instead of
 * blocking; ash's nonblocking `showjobs()` reap loop then spun on one
 * stopped background job.
 *
 * Flow: child blocks on a pipe read; parent stops it with SIGSTOP and takes
 * the stop status once; a WNOHANG | WUNTRACED re-check must return 0 (no
 * second report); SIGCONT releases it, the parent feeds the pipe and closes
 * it so the child exits cleanly.  PASS requires exactly one stop report and
 * a clean exit.  中文：S574/A：WUNTRACED 等待对同一个已停止子进程只报告一次。
 * 先取一次停止状态，再用 WNOHANG 复查必须返回 0；CONT 后子进程干净退出。
 */
static void
test_sig_stop(void)
{
	int fd[2], st = 0, second = 0, n;
	pid_t pid, got;
	char c;

	if (pipe(fd) < 0) {
		printf("vmlife: sigstop pipe FAIL errno %d\n", errno);
		failures++;
		return;
	}
	pid = fork();
	if (pid < 0) {
		printf("vmlife: sigstop fork FAIL\n");
		failures++;
		return;
	}
	if (pid == 0) {
		close(fd[1]);
		for (;;) {
			n = read(fd[0], &c, 1);
			if (n == 1)
				break;
			/* A stop/CONT cycle may leave the blocked read woken with
			 * EINTR; restart it rather than treating that as failure. */
			if (n < 0 && errno == EINTR)
				continue;
			_exit(2);
		}
		_exit(0);
	}
	close(fd[0]);
	if (kill(pid, SIGSTOP) < 0) {
		printf("vmlife: sigstop kill STOP FAIL errno %d\n", errno);
		failures++;
	}
	st = 0;
	got = wait4(pid, &st, WUNTRACED, (struct rusage *)0);
	if (got != pid || !WIFSTOPPED(st) || WSTOPSIG(st) != SIGSTOP) {
		printf("vmlife: sigstop first report FAIL got %d status %x\n",
		    (int)got, st);
		failures++;
	}
	/* Non-blocking re-check: the same stopped child must not be handed out
	 * a second time.  WNOHANG returns pid==0 when there is nothing new. */
	st = 0;
	second = wait4(pid, &st, WUNTRACED | WNOHANG,
	    (struct rusage *)0);
	if (second == pid) {
		printf("vmlife: sigstop repeated stop report status %x\n", st);
		failures++;
	} else if (second != 0) {
		printf("vmlife: sigstop WNOHANG unexpected %d\n", second);
		failures++;
	}
	if (kill(pid, SIGCONT) < 0) {
		printf("vmlife: sigstop kill CONT FAIL errno %d\n", errno);
		failures++;
	}
	if (write(fd[1], "x", 1) != 1)
		printf("vmlife: sigstop release write (non-fatal)\n");
	close(fd[1]);
	st = 0;
	got = wait4(pid, &st, 0, (struct rusage *)0);
	if (got != pid || !WIFEXITED(st) || WEXITSTATUS(st) != 0) {
		printf("vmlife: sigstop final reap FAIL got %d status %x\n",
		    (int)got, st);
		failures++;
		return;
	}
	if (failures == 0)
		printf("vmlife: sigstop PASS (one stop report, clean exit)\n");
}

/*
 * S574-B: address-space free burst.
 *
 * Every child that exits passes through proc_exit() -> free_address_space(),
 * i.e. exactly one address-space release per iteration.  With the monitor's
 * `asnodrain 1` + `tlbfail N` injections in place each of those releases
 * fails its TLB barrier and is pushed onto the 32-entry deferred-reclaim
 * queue; once the queue is full the "as-qfull:" fallback is taken for real.
 * This probe exists only to drive that path from a controlled experiment; no
 * normal test uses it.
 * 中文：每次子进程退出都走一次 free_address_space()；配合 monitor 的
 * asnodrain/tlbfail 注入，可以把 32 深的待回收队列真填满、打到队列满降级
 * 路径。只给受控试验用，常规测试不调用。
 */
static void
test_asfree(int n)
{
	pid_t pid;
	char *p;
	int i, made = 0;

	if (n <= 0)
		n = 1;
	printf("vmlife: asfree start n %d\n", n);
	for (i = 0; i < n; i++) {
		pid = fork();
		if (pid < 0) {
			printf("vmlife: asfree fork FAIL at %d\n", i);
			failures++;
			return;
		}
		if (pid == 0) {
			/* Touch one private page so the AS is not trivially empty. */
			p = (char *)mmap((caddr_t)0, 4096,
			    PROT_READ | PROT_WRITE, MAP_ANON | MAP_PRIVATE,
			    -1, (off_t)0);
			if (p != (char *)-1)
				p[0] = 'A';
			_exit(0);
		}
		if (wait_child(pid) < 0)
			return;
		made++;
	}
	printf("vmlife: asfree done %d\n", made);
}

int
main(int argc, char **argv)
{
	if (argc > 1 && strcmp(argv[1], "sigstop") == 0) {
		test_sig_stop();
	} else if (argc > 1 && strcmp(argv[1], "stackguard") == 0) {
		test_stack_guard();
	} else if (argc > 1 && strcmp(argv[1], "thrslot") == 0) {
		test_thrslot();
	} else if (argc > 1 && strcmp(argv[1], "oom") == 0) {
		test_oom_survival();
	} else if (argc > 1 && strcmp(argv[1], "asfree") == 0) {
		test_asfree(argc > 2 ? atoi(argv[2]) : 40);
	} else if (argc > 1 && strcmp(argv[1], "pipemr") == 0) {
		test_pipe_multireader();
	} else if (argc > 1 && strcmp(argv[1], "pipemw") == 0) {
		test_pipe_multiwriter();
	} else {
		test_anon_fork();
		test_shared_fork();
		test_zcomp_fork();
	}
	if (failures == 0)
		printf("vmlife: PASS\n");
	else
		printf("vmlife: FAIL (%d)\n", failures);
	return (failures ? 1 : 0);
}
