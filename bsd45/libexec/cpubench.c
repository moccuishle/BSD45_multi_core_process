/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * cpubench.c - user-mode compute scaling benchmark (S444).
 *
 * Why this exists: fdbench measures the syscall path, so a bad number from it
 * can mean two very different things - "the scheduler never put the threads on
 * two CPUs" or "the threads ran in parallel and fought over a global lock".
 * This program removes every syscall from the measured region: N threads each
 * run a fixed number of dependent integer iterations, and nothing else.  If
 * this does not scale, the scheduler is the problem; if it scales and fdbench
 * does not, the locks are.
 *
 * The loop body is a dependent LCG step plus a shift and an add, so the
 * compiler cannot hoist it and the CPU cannot overlap iterations - the count
 * is a real measure of executed work, not of superscalar luck.  The result is
 * folded into a volatile sink so -O2 cannot delete the loop.
 *
 * Timing: read the wall clock on the host (qdrive's verbose log).  The
 * kernel's gettimeofday comes from the CMOS RTC with one-second resolution
 * (see fdbench.c), which is useless at this scale, so the program prints the
 * work it did and lets the harness time it.
 *
 * Usage: cpubench <threads> <iterations> [<seed>]
 *
 * cpubench.c - 用户态纯计算扩展性基准（S444）。fdbench 测的是系统调用路径，
 * 数字不好时分不清是"调度器没把线程放两个核"还是"真并行了但在抢全局锁"。
 * 这个程序把测量区间里的系统调用全部去掉：N 个线程各自跑固定次数的相关整数
 * 迭代，别的什么都不做。它不随核数涨，问题就在调度；它涨而 fdbench 不涨，
 * 问题就在锁。
 *
 * 循环体是相关的 LCG 步进加一次移位与加法，编译器无法提出循环、CPU 也无法
 * 重叠迭代，所以次数是真实执行量。结果汇进 volatile 变量，-O2 删不掉。
 *
 * 计时：墙钟在宿主侧读（qdrive 的 verbose 日志）。内核 gettimeofday 来自 CMOS
 * RTC、一秒分辨率（见 fdbench.c），这个尺度上没用，所以程序只打印干了多少活，
 * 由测试框架计时。
 */
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define	MAXT	16

static volatile unsigned long sink;
static int iters;

static void *
worker(void *arg)
{
	unsigned long x = (unsigned long)(long)arg * 2654435761UL + 1UL;
	int i;

	for (i = 0; i < iters; i++) {
		x = x * 1103515245UL + 12345UL;
		x ^= x >> 7;
		x += (unsigned long)i;
	}
	sink ^= x;
	return ((void *)0);
}

int
main(int argc, char **argv)
{
	pthread_t th[MAXT];
	int nthread = 4, i, bad = 0;

	if (argc > 1)
		nthread = atoi(argv[1]);
	if (argc > 2)
		iters = atoi(argv[2]);
	if (nthread < 1)
		nthread = 1;
	if (nthread > MAXT)
		nthread = MAXT;
	if (iters < 1)
		iters = 1000000;

	printf("cpubench: %d threads x %d iters\n", nthread, iters);
	for (i = 0; i < nthread; i++) {
		if (pthread_create(&th[i], 0, worker, (void *)(long)i) < 0) {
			printf("cpubench: thread create %d failed\n", i);
			bad++;
			nthread = i;
			break;
		}
	}
	for (i = 0; i < nthread; i++)
		if (pthread_join(th[i], (void **)0) < 0)
			bad++;
	printf("cpubench: %d threads done, checksum %lu\n", nthread,
	    sink & 0xffffffffUL);
	printf("cpubench: %s\n", bad ? "FAIL" : "PASS");
	return (bad ? 1 : 0);
}
