/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * vmlife.c - focused VM mapping-lifecycle regressions.
 *
 * Case 1: fork must inherit the parent's VMA records.  The child unmaps the
 * inherited region and allocates a fresh region through its own mmap cursor.
 * The parent's COW mapping must remain intact until the parent unmaps it.
 */
#include <sys/types.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

static int failures;

static void
child_case(void *p)
{
	char *q;
	int rc;

	rc = munmap((caddr_t)p, 2 * 4096);
	if (rc < 0) {
		printf("vmlife: child inherited munmap FAIL rc=%d\n", rc);
		_exit(2);
	}
	printf("vmlife: child munmap ok\n");
	q = (char *)mmap((caddr_t)0, 4096, PROT_READ | PROT_WRITE,
	    MAP_ANON | MAP_PRIVATE, -1, (off_t)0);
	if (q == (char *)-1) {
		printf("vmlife: child remap FAIL\n");
		_exit(3);
	}
	if ((unsigned long)q < (unsigned long)p + 2 * 4096) {
		printf("vmlife: child remap overlaps old region: %p\n", q);
		_exit(4);
	}
	q[0] = 'C';
	printf("vmlife: child remap ok\n");
	_exit(0);
}

int
main(void)
{
	char *p;
	pid_t pid;
	int st = 0;

	p = (char *)mmap((caddr_t)0, 2 * 4096, PROT_READ | PROT_WRITE,
	    MAP_ANON | MAP_PRIVATE, -1, (off_t)0);
	if (p == (char *)-1) {
		printf("vmlife: parent mmap FAIL\n");
		return (1);
	}
	memset(p, 0x5a, 2 * 4096);
	pid = fork();
	if (pid < 0) {
		printf("vmlife: fork FAIL\n");
		return (1);
	}
	if (pid == 0)
		child_case(p);
	if (wait4(pid, &st, 0, (struct rusage *)0) != pid) {
		printf("vmlife: wait4 FAIL\n");
		return (1);
	}
	if (!WIFEXITED(st) || WEXITSTATUS(st) != 0) {
		printf("vmlife: child status %x\n", st);
		failures++;
	}
	if (p[0] != 0x5a || p[4096] != 0x5a || p[8191] != 0x5a) {
		printf("vmlife: parent mapping corrupted\n");
		failures++;
	}
	if (munmap((caddr_t)p, 2 * 4096) < 0) {
		printf("vmlife: parent munmap FAIL\n");
		failures++;
	}
	if (failures == 0)
		printf("vmlife: PASS\n");
	else
		printf("vmlife: FAIL (%d)\n", failures);
	return (failures ? 1 : 0);
}
