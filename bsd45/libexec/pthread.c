/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * pthreadtest.c - user-space pthread_create/pthread_join smoke test.
 */
#include <stdio.h>
#include <pthread.h>

static volatile int counter;

/*
 * S438: the counter is updated under a mutex.
 *
 * This test is a pthread_create/join smoke test - its assertion is "all four
 * workers ran all 1000 iterations", not "a plain ++ survives four concurrent
 * threads".  With APs dispatching user threads (the default since S432) the
 * four workers really do overlap, so `counter++` lost updates and the test
 * failed on a healthy kernel (`counter=3332`).  A lock makes the count
 * deterministic while still failing loudly if a thread is ever lost: a
 * missed wakeup shows up as counter < 4000, and a broken mutex as counter
 * != 4000.  Measured before the change: 90 runs with AP dispatch -> 10 FAIL;
 * 20 runs BSP-only -> 0 FAIL.
 * 中文：计数器改为在互斥量下更新。这个测试是 pthread_create/join 的冒烟测试，
 * 它的断言是"四个 worker 都跑满 1000 次"，而不是"裸 ++ 能扛住四个并发线程"。
 * 从 S432 起 AP 默认参与用户线程派发，四个 worker 真的会重叠，于是 counter++
 * 丢更新，健康的内核也会报错（counter=3332）。加锁后计数确定，同时仍能报警：
 * 丢唤醒会表现为 counter < 4000，互斥量坏掉则 counter != 4000。改前实测：
 * 开 AP 派发跑 90 次 → 10 次 FAIL；仅 BSP 跑 20 次 → 0 次 FAIL。
 */
static pthread_mutex_t counter_lock = PTHREAD_MUTEX_INITIALIZER;

static void *
worker(void *arg)
{
	int i;

	(void)arg;
	for (i = 0; i < 1000; i++) {
		pthread_mutex_lock(&counter_lock);
		counter++;
		pthread_mutex_unlock(&counter_lock);
	}
	return ((void *)42);
}

int
main(void)
{
	pthread_t t[4], d;
	void *ret;
	int i, ok = 1;

	counter = 0;
	for (i = 0; i < 4; i++)
		if (pthread_create(&t[i], 0, worker, 0) < 0) {
			printf("pthreadtest: create %d FAIL\n", i);
			return (1);
		}
	printf("pthreadtest: created 4 threads, self=%d\n",
	    (int)pthread_self());
	for (i = 0; i < 4; i++) {
		if (pthread_join(t[i], &ret) < 0 || (int)ret != 42)
			ok = 0;
	}
	printf("pthreadtest: counter=%d join=%s\n", counter,
	    ok ? "ok" : "FAIL");
	if (!ok || counter != 4000) {
		printf("pthreadtest: FAIL\n");
		return (1);
	}

	/* detached thread: nobody joins it, it must still run to exit */
	if (pthread_create(&d, 0, worker, 0) < 0 ||
	    pthread_detach(d) < 0) {
		printf("pthreadtest: detach create FAIL\n");
		return (1);
	}
	for (i = 0; i < 20000; i++)
		pthread_yield();
	printf("pthreadtest: detach counter=%d\n", counter);
	if (counter != 5000) {
		printf("pthreadtest: detach FAIL\n");
		return (1);
	}
	printf("pthreadtest: PASS\n");
	return (0);
}
