/*
 * fdbench.c - fd-table / vnode-pool contention benchmark (S433).
 *
 * Why this exists: soak_p1.sh proves the machine does not hang, but it
 * cannot show whether a lock change made the kernel scale - one loop is six
 * short commands, and the shell's own wait loop dominates the wall clock.
 * The queued spinlock's whole point is that N cores stop trading one cache
 * line, and that only shows up when N processes are inside the same
 * critical section at the same time.
 *
 * One cycle touches exactly the five paths that take fd_lock and the vnode
 * pool lock (§7.2: read/lseek/fstat, §6.2.16 close, §7.2.1 item 7 open):
 *
 *	open("/bin/ls")   fd_lock -> vfs_lock (namei, vn_ref)
 *	fstat(fd)         fd_lock (pin the vnode, copy the stat)
 *	lseek(SEEK_END)   fd_lock
 *	lseek(SEEK_SET)   fd_lock
 *	read(fd, 16)      fd_lock (pin), then the page cache without it
 *	close(fd)         fd_lock -> vfs_lock (vn_put)
 *
 * Every child verifies the size, the seek results and the bytes it read, so
 * a descriptor table that mixed up two of them, or a vnode handed out twice,
 * fails the run instead of just being slow.
 *
 * Output is deterministic in the work done (children x cycles); the elapsed
 * time comes from gettimeofday, which this kernel serves from the CMOS RTC
 * with one-second resolution, so run it for several seconds (the A/B in
 * RESUME-TASK §7.7 uses 8 x 20000) and read the host-side timing from
 * qdrive's verbose log as well.
 *
 * fdbench.c - fd 表 / vnode 池争抢基准（S433）。soak_p1.sh 只能证明"不挂"，
 * 证明不了"扩展性"：一轮只有六条短命令，墙钟时间还被 shell 自己的等待循环
 * 占满。排队锁的收益只会在 N 个进程同时进入同一临界区时出现，所以这里让
 * N 个子进程各自反复走同一条 fd 路径（open/fstat/lseek/read/close，正是
 * 每个周期取 fd_lock 与 vnode 池锁的五处），并逐次校验读到的字节。
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <sys/time.h>

#define	MAXCHILD	16
#define	DEFCHILD	8
#define	DEFITER		2000
#define	BUFSZ		16

static unsigned char ref[BUFSZ];

struct targ {
	int		ta_iters;
	volatile int   *ta_bad;
};

/* EN: Load the reference bytes every child compares against. */
static int
fill_ref(void)
{
	int fd, n;

	fd = open("/bin/ls", O_RDONLY);
	if (fd < 0)
		return (-1);
	n = read(fd, ref, BUFSZ);
	close(fd);
	return (n == BUFSZ ? 0 : -1);
}

/* EN: One full descriptor cycle; 0 on success, negative on the first
 * mismatch so the failure code names the step. */
static int
cycle(void)
{
	struct stat st;
	unsigned char buf[BUFSZ];
	int fd, n;

	fd = open("/bin/ls", O_RDONLY);
	if (fd < 0)
		return (-1);
	if (fstat(fd, &st) < 0) {
		close(fd);
		return (-2);
	}
	if ((long)st.st_size <= BUFSZ) {
		close(fd);
		return (-3);
	}
	if (lseek(fd, 0, SEEK_END) != (long)st.st_size) {
		close(fd);
		return (-4);
	}
	if (lseek(fd, 0, SEEK_SET) != 0) {
		close(fd);
		return (-5);
	}
	n = read(fd, buf, BUFSZ);
	if (n != BUFSZ) {
		close(fd);
		return (-6);
	}
	if (memcmp(buf, ref, BUFSZ) != 0) {
		close(fd);
		return (-7);
	}
	if (close(fd) < 0)
		return (-8);
	return (0);
}

/* EN: Thread body: same cycle, shared fd table -> the contention case. */
static void *
tworker(void *p)
{
	struct targ *a = p;
	int k;

	for (k = 0; k < a->ta_iters; k++)
		if (cycle() != 0) {
			(*a->ta_bad)++;
			break;
		}
	return ((void *)0);
}

/*
 * EN: Thread mode.  A process per child does not work as a contention test
 * on this port: fork() places the child on the parent's run queue and the
 * idle APs are halted, so the children end up serialised on one CPU (8
 * children x 1000 cycles measured 1.2x over the single-child run).  Threads
 * of one process share the fd table - one lock, one cache line - and the
 * spawn path does spread them over the APs, which is exactly the shape the
 * queued lock is meant to fix.
 * 中文：线程模式。用进程做争抢测试在这个移植上不成立：fork 出来的子进程
 * 被放在父进程的运行队列里，空闲 AP 又在 halt，结果全串行在一个核上（8 子
 * 进程 x1000 周期只比单子进程快 1.2 倍）。同一进程的线程共享 fd 表——一把
 * 锁、一条缓存行——而且线程创建确实会被摊到 AP 上，正是排队锁要解决的形状。
 */
static int
run_threads(int nthread, int niter)
{
	pthread_t th[MAXCHILD];
	struct targ args[MAXCHILD];
	struct timeval t0, t1;
	volatile int bad = 0;
	unsigned long ops;
	long ms;
	int i;

	printf("fdbench: %d threads x %d cycles x 6 syscalls\n", nthread, niter);
	gettimeofday(&t0, 0);
	for (i = 0; i < nthread; i++) {
		args[i].ta_iters = niter;
		args[i].ta_bad = &bad;
		if (pthread_create(&th[i], 0, tworker, &args[i]) < 0) {
			printf("fdbench: thread create %d failed\n", i);
			return (1);
		}
	}
	for (i = 0; i < nthread; i++)
		if (pthread_join(th[i], (void **)0) < 0)
			bad++;
	gettimeofday(&t1, 0);
	ms = (long)(t1.tv_sec - t0.tv_sec) * 1000L +
	    (long)(t1.tv_usec - t0.tv_usec) / 1000L;
	ops = (unsigned long)nthread * (unsigned long)niter;
	if (ms > 0)
		printf("fdbench: %lu cycles in %ld ms (%lu cycles/s)\n", ops,
		    ms, ops * 1000UL / (unsigned long)ms);
	else
		printf("fdbench: %lu cycles in <1 ms\n", ops);
	printf("fdbench: %s\n", bad ? "FAIL" : "PASS");
	return (bad ? 1 : 0);
}

int
main(int argc, char **argv)
{
	pid_t kids[MAXCHILD];
	struct timeval t0, t1;
	unsigned long ops;
	long ms;
	int nchild = DEFCHILD, niter = DEFITER;
	int i, k, bad = 0, st, threads = 0;

	if (argc > 1 && argv[1][0] == 't') {
		threads = 1;
		nchild = (argc > 2) ? atoi(argv[2]) : DEFCHILD;
		niter = (argc > 3) ? atoi(argv[3]) : DEFITER;
	} else {
		if (argc > 1)
			nchild = atoi(argv[1]);
		if (argc > 2)
			niter = atoi(argv[2]);
	}
	if (nchild < 1)
		nchild = 1;
	if (nchild > MAXCHILD)
		nchild = MAXCHILD;
	if (niter < 1)
		niter = 1;
	if (fill_ref() < 0) {
		printf("fdbench: cannot read /bin/ls\n");
		return (1);
	}
	if (threads)
		return (run_threads(nchild, niter));
	printf("fdbench: %d children x %d cycles x 6 syscalls\n", nchild,
	    niter);
	gettimeofday(&t0, 0);
	for (i = 0; i < nchild; i++) {
		pid_t p = fork();

		if (p == 0) {
			for (k = 0; k < niter; k++)
				if (cycle() != 0)
					_exit(1);
			_exit(0);
		}
		if (p < 0) {
			printf("fdbench: fork failed at child %d\n", i);
			return (1);
		}
		kids[i] = p;
	}
	for (i = 0; i < nchild; i++) {
		st = 0;
		if (wait4(kids[i], &st, 0, (struct rusage *)0) < 0 || st != 0) {
			printf("fdbench: child %d failed (status %d)\n", i, st);
			bad++;
		}
	}
	gettimeofday(&t1, 0);
	ms = (long)(t1.tv_sec - t0.tv_sec) * 1000L +
	    (long)(t1.tv_usec - t0.tv_usec) / 1000L;
	ops = (unsigned long)nchild * (unsigned long)niter;
	if (ms > 0)
		printf("fdbench: %lu cycles in %ld ms (%lu cycles/s)\n", ops,
		    ms, ops * 1000UL / (unsigned long)ms);
	else
		printf("fdbench: %lu cycles in <1 ms\n", ops);
	printf("fdbench: %s\n", bad ? "FAIL" : "PASS");
	return (bad ? 1 : 0);
}
