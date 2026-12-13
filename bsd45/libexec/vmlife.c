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
#include <string.h>
#include <unistd.h>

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

int
main(int argc, char **argv)
{
	if (argc > 1 && strcmp(argv[1], "stackguard") == 0) {
		test_stack_guard();
	} else if (argc > 1 && strcmp(argv[1], "oom") == 0) {
		test_oom_survival();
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
