/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * pthread.c - pthread_create/pthread_join on top of BSD45 user threads.
 *
 * The kernel ABI is:
 *	440 thread_create(entry, arg, stack) -> tid
 *	441 thread_exit(code)
 *	442 thread_join(tid) -> code
 *	443 thread_self() -> tid
 *	444 thread_yield()
 *
 * Each new thread gets a static user stack and a small start record; the
 * kernel enters at pthread_tramp with eax = &start, so the trampoline calls
 * start->fn(start->arg) and then thread_exit().
 */
#include <pthread.h>
#include <syscall_arch.h>

/*
 * S444: the slot count used to be 4, which silently capped every process at
 * four threads - `fdbench t 8` failed at "thread create 4 failed" while the
 * kernel was perfectly willing (UTHREAD_STACKS is 16, so 15 extra threads
 * plus the main one).  The kernel is the authority on the limit; this table
 * just has to be large enough not to be the smaller one.
 * 中文：槽位数原来是 4，等于给每个进程悄悄加了"最多四个线程"的上限——
 * `fdbench t 8` 在第五个线程就报 "thread create 4 failed"，而内核本身是允许的
 * （UTHREAD_STACKS 为 16，即 15 个额外线程加主线程）。上限以内核为准，这里只要
 * 不比内核更小就行。
 */
#define	NTHREADS	16
/* S533/A4: pointers must travel full width on LP64. */
#define	sc(n, a, b, c)	__syscall3((n), (long)(a), (long)(b), (long)(c))

static int	used[NTHREADS];
static pthread_t tids[NTHREADS];
static volatile int done[NTHREADS];
static void	*retv[NTHREADS];
static int	detached[NTHREADS];

/*
 * S576/PAL: cooperative suspend state and cleanup-handler stacks.
 * A suspended thread parks inside pthread_yield() (which every mutex/condvar
 * wait in this libc calls); it cannot be frozen in the middle of pure user
 * code, because BSD45 has no kernel suspend primitive for user kthreads.
 */
static volatile int	pt_suspended[NTHREADS];
#define	PT_CLEANUP_DEPTH 8
static void	(*pt_cleanup_fn[NTHREADS + 1][PT_CLEANUP_DEPTH])(void *);
static void	*pt_cleanup_arg[NTHREADS + 1][PT_CLEANUP_DEPTH];
static int	pt_cleanup_top[NTHREADS + 1];
static void	pt_tls_destruct(int slot);

static int
pt_slot(pthread_t tid)
{
	int i;

	for (i = 0; i < NTHREADS; i++)
		if (tids[i] == tid)
			return (i);
	return (-1);
}

/*
 * S438: the start record now carries a gate.
 *
 * thread_create(2) hands the TCB a run queue *inside the syscall*, and the
 * syscall-exit safe point may dispatch the brand-new thread before
 * pthread_create() has even returned to user mode.  The tid is not in
 * tids[i] yet at that moment, so a worker that finished its 1000 iterations
 * before the creator resumed ran pthread_exit(), found no slot with its own
 * tid, set no done[i], and exited.  The creator then published a dead tid
 * and pthread_join() spun on done[i] forever:
 *
 *	pthreadtest: created 4 threads, self=4
 *	（之后 90 秒无输出；停机转储里 pid 4 nthreads 1，两个 worker 是 zombie）
 *
 * The worker now waits at the gate until the creator has published tids[i]
 * (and `used[i]`), so the tid lookup in pthread_exit() can never miss.
 * 中文：启动记录里加一道闸门。thread_create(2) 在系统调用内部就把 TCB 挂上
 * 运行队列，而系统调用出口的安全点可能在 pthread_create() 还没返回用户态时
 * 就派发这个新线程——那一刻 tid 还没写进 tids[i]，于是"1000 次自增已经跑完"
 * 的 worker 在 pthread_exit() 里找不到自己的槽位、不置 done[i] 就退出，创建者
 * 随后发布的是一个已死的 tid，pthread_join() 永远等 done[i]：
 *	pthreadtest: created 4 threads, self=4
 *	（之后 90 秒无输出；转储显示 pid 4 nthreads 1，两个 worker 已 zombie）
 * 现在 worker 在闸门口等到创建者写完 tids[i]（和 used[i]）才进入函数，
 * pthread_exit() 的 tid 查找就不会再落空。
 */
struct pstart {
	void	*(*fn)(void *);
	void	*arg;
	volatile int gate;	/* S438: creator sets to 1 after publishing tid */
};

static struct pstart pss[NTHREADS];

extern void pthread_tramp(void);

static int
stack_alloc(void)
{
	int i;

	for (i = 0; i < NTHREADS; i++)
		if (!used[i]) {
			used[i] = 1;
			pt_suspended[i] = 0;
			return (i);
		}
	return (-1);
}

int
pthread_create(pthread_t *tid, const pthread_attr_t *attr,
    void *(*start)(void *), void *arg)
{
	struct pstart *ps;
	int i, r;

	(void)attr;
	if (tid == 0 || start == 0)
		return (-1);
	i = stack_alloc();
	if (i < 0)
		return (-1);
	ps = &pss[i];
	ps->gate = 0;			/* S438: worker must wait for tids[i] */
	ps->fn = start;
	ps->arg = arg;
	r = sc(440, pthread_tramp, ps, 0);
	if (r < 0) {
		used[i] = 0;
		return (-1);
	}
	tids[i] = r;
	*tid = r;
	ps->gate = 1;			/* S438: publish, now the worker may run */
	return (0);
}

int
pthread_join(pthread_t tid, void **retval)
{
	int i;

	for (i = 0; i < NTHREADS; i++)
		if (tids[i] == tid)
			break;
	if (i == NTHREADS)
		return (-1);
	/*
	 * S463: block in the kernel instead of spinning on pthread_yield().
	 *
	 * The spin was not free: fdbench `t 1 300000` (one worker, one joiner)
	 * measured the *joining* thread at 94 795 syscalls and 94 739 context
	 * switches in 0.86 s - one yield round trip per iteration of the wait
	 * loop.  With N workers plus a spinning joiner the run queue holds
	 * N+1 runnable flows on N CPUs, so the joiner also steals CPU from the
	 * threads it is waiting for; that is part of why `cpubench` and
	 * `fdbench t 6` did not scale.
	 *
	 * The kernel already provides the blocking form (442: t_join_tid +
	 * kthread_block_tcb, woken by thread_exit_current()), so use it.  The
	 * loop below stays as a fallback for the "join returned but the worker
	 * has not published done[i] yet" window - it must never spin forever.
	 */
	if (!done[i])
		(void)sc(442, (int)tid, 0, 0);
	while (!done[i])
		pthread_yield();
	if (retval != 0)
		*retval = retv[i];
	used[i] = 0;
	tids[i] = 0;
	done[i] = 0;
	retv[i] = 0;
	pt_suspended[i] = 0;
	return (0);
}

int
pthread_detach(pthread_t tid)
{
	int i;

	for (i = 0; i < NTHREADS; i++)
		if (tids[i] == tid)
			break;
	if (i == NTHREADS)
		return (-1);
	detached[i] = 1;
	(void)sc(445, tid, 0, 0);
	return (0);
}

pthread_t
pthread_self(void)
{

	return (sc(443, 0, 0, 0));
}

void
pthread_exit(void *retval)
{
	pthread_t self = pthread_self();
	int i, s;

	s = NTHREADS;
	for (i = 0; i < NTHREADS; i++)
		if (tids[i] == self) {
			s = i;
			retv[i] = retval;
			done[i] = 1;
			if (detached[i])
				used[i] = 0;
			break;
		}
	pt_tls_destruct(s);	/* run key destructors for this thread's slot */
	sc(441, (int)retval, 0, 0);
	for (;;)
		;
}

int
pthread_yield(void)
{
	int s;

	/*
	 * A thread suspended by pthread_suspend() parks here: it keeps issuing
	 * thread_yield while the flag is set, so other threads make progress
	 * and the thread does not run user code past this point.
	 */
	s = pt_slot(pthread_self());
	if (s >= 0) {
		while (pt_suspended[s])
			(void)sc(444, 0, 0, 0);
	}
	return (sc(444, 0, 0, 0));
}

int
sched_setprio(int prio)
{

	return (sc(446, prio, 0, 0));
}

int
sched_getprio(void)
{

	return (sc(447, 0, 0, 0));
}

/* ==================================================================== */
/* S400: 用户态同步原语 mutex / condition variable                       */
/* S400: user-space mutex / condition variable                           */
/* ==================================================================== */
/*
 * 中文：BSD45 是单核协作式调度，线程只在 syscall/时钟 tick 让出 CPU，不会真正
 * 并行。因此 mutex 用 volatile 状态 + sched_yield 自旋即可正确互斥，无需内核
 * futex。condvar 用 generation 计数防止 signal 丢失：wait 记录进入时的 gen，
 * 释放 mutex 后 yield 直到 gen 变化或 predicate 由调用方复查。
 * EN: BSD45 is a single-core cooperative scheduler: threads yield only at
 * syscalls/ticks and never run truly in parallel.  A volatile flag plus
 * sched_yield is therefore a correct mutex without a kernel futex.  The condvar
 * uses a generation counter to avoid lost wakeups: wait snapshots gen, drops
 * the mutex, yields until gen changes (caller rechecks its predicate).
 */

int
pthread_mutex_init(pthread_mutex_t *m, const void *attr)
{
	(void)attr;
	if (m == 0)
		return (-1);
	m->locked = 0;
	return (0);
}

int
pthread_mutex_lock(pthread_mutex_t *m)
{
	if (m == 0)
		return (-1);
	/*
	 * S437: the old test-then-set was only correct on one CPU.  With APs
	 * dispatching user threads, two threads can both observe locked == 0
	 * and both enter the critical section (pthreadtest's counter lost
	 * 833 of 4000 increments on 8 CPUs).  __sync_lock_test_and_set is a
	 * single `xchg` on i386, so it needs no libatomic call.
	 * 中文：原来的"先读后写"只在单核成立。AP 真正并行后，两个线程可以
	 * 同时看到 locked==0 并一起进入临界区（8 核下 pthreadtest 的 4000 次
	 * 自增丢了 833 次）。__sync_lock_test_and_set 在 i386 上就是一条
	 * `xchg`，不会引入 libatomic 调用。
	 */
	while (__sync_lock_test_and_set(&m->locked, 1))
		pthread_yield();	/* 协作式让出 / cooperative yield */
	return (0);
}

int
pthread_mutex_trylock(pthread_mutex_t *m)
{
	if (m == 0)
		return (-1);
	/* S437: atomic test-and-set, see pthread_mutex_lock(). */
	if (__sync_lock_test_and_set(&m->locked, 1))
		return (1);		/* 忙碌 / busy */
	return (0);
}

int
pthread_mutex_unlock(pthread_mutex_t *m)
{
	if (m == 0)
		return (-1);
	/* S437: release store; x86 keeps it ordered after the critical section. */
	__sync_lock_release(&m->locked);
	return (0);
}

int
pthread_mutex_destroy(pthread_mutex_t *m)
{
	if (m == 0 || m->locked)
		return (-1);
	return (0);
}

int
pthread_cond_init(pthread_cond_t *c, const void *attr)
{
	(void)attr;
	if (c == 0)
		return (-1);
	c->gen = 0;
	c->waiters = 0;
	return (0);
}

int
pthread_cond_wait(pthread_cond_t *c, pthread_mutex_t *m)
{
	unsigned gen;

	if (c == 0 || m == 0)
		return (-1);
	gen = c->gen;
	c->waiters++;
	pthread_mutex_unlock(m);
	while (c->gen == gen)	/* 等 signal 递增 gen / wait for signal */
		pthread_yield();
	c->waiters--;
	return (pthread_mutex_lock(m));
}

int
pthread_cond_signal(pthread_cond_t *c)
{
	if (c == 0)
		return (-1);
	if (c->waiters > 0)
		c->gen++;		/* 只唤醒一个语义由调用方 predicate 保证 */
	return (0);
}

int
pthread_cond_broadcast(pthread_cond_t *c)
{
	if (c == 0)
		return (-1);
	c->gen++;
	return (0);
}

int
pthread_cond_destroy(pthread_cond_t *c)
{
	if (c == 0 || c->waiters > 0)
		return (-1);
	return (0);
}

/*
 * Thread-specific data keys.
 *
 * SSCLI's PAL keeps one key (thObjKey) pointing at the current PAL THREAD
 * object; TlsGetValue/TlsSetValue then index THREAD.tlsSlots, and the CLR
 * itself stores its Thread* through a second key.  That only works when each
 * thread has its own value per key.
 *
 * The table used to be ONE process-wide array, so the first thread that called
 * pthread_setspecific overwrote every other thread's value.  The CLR crashed
 * in AppDomain::LoadDomainFile right after spawning its third thread: the main
 * thread read the new thread's THREAD object, whose tlsSlots still held the
 * Thread* slot as NULL (GetThread() == NULL, fault at Thread+0x94).
 *
 * Now each thread has a row: rows 0..NTHREADS-1 map to the pthread slots in
 * tids[] (same slot space as the cleanup stacks), the main thread uses the
 * extra row NTHREADS.  The worker's gate in pthread_tramp guarantees tids[i]
 * is published before any user code runs on the new thread, so
 * pthread_self() -> row lookup is always valid.
 */
static void	*key_value[NTHREADS + 1][PTHREAD_KEYS_MAX];
static void	(*key_destructor[PTHREAD_KEYS_MAX])(void *);
static int	key_used[PTHREAD_KEYS_MAX];

static int
pt_tls_slot(void)
{
	int s;

	s = pt_slot(pthread_self());
	return (s >= 0 ? s : NTHREADS);	/* main thread uses the extra row */
}

/*
 * Run key destructors for one thread's row and clear it.  Called from
 * pthread_exit(); up to four passes so a destructor that re-sets a key gets a
 * chance to clean it up, matching POSIX PTHREAD_DESTRUCTOR_ITERATIONS.
 */
static void
pt_tls_destruct(int slot)
{
	int k, pass, ran;
	void (*fn)(void *);
	void *v;

	for (pass = 0; pass < 4; pass++) {
		ran = 0;
		for (k = 0; k < PTHREAD_KEYS_MAX; k++) {
			if (!key_used[k] || key_destructor[k] == 0)
				continue;
			v = key_value[slot][k];
			if (v == 0)
				continue;
			fn = key_destructor[k];
			key_value[slot][k] = 0;
			fn(v);
			ran = 1;
		}
		if (!ran)
			break;
	}
	for (k = 0; k < PTHREAD_KEYS_MAX; k++)
		key_value[slot][k] = 0;
}

int
pthread_key_create(pthread_key_t *key, void (*destructor)(void *))
{
	int i, s;

	if (key == 0)
		return (-1);
	for (i = 0; i < PTHREAD_KEYS_MAX; i++) {
		if (!key_used[i]) {
			key_used[i] = 1;
			for (s = 0; s <= NTHREADS; s++)
				key_value[s][i] = 0;
			key_destructor[i] = destructor;
			*key = i;
			return (0);
		}
	}
	return (-1);
}

int
pthread_key_delete(pthread_key_t key)
{
	int s;

	if (key < 0 || key >= PTHREAD_KEYS_MAX || !key_used[key])
		return (-1);
	key_used[key] = 0;
	for (s = 0; s <= NTHREADS; s++)
		key_value[s][key] = 0;
	key_destructor[key] = 0;
	return (0);
}

void *
pthread_getspecific(pthread_key_t key)
{
	if (key < 0 || key >= PTHREAD_KEYS_MAX || !key_used[key])
		return (0);
	return (key_value[pt_tls_slot()][key]);
}

int
pthread_setspecific(pthread_key_t key, const void *value)
{
	if (key < 0 || key >= PTHREAD_KEYS_MAX || !key_used[key])
		return (-1);
	key_value[pt_tls_slot()][key] = (void *)value;
	return (0);
}

/*
 * Reader/writer locks, implemented as a plain mutex.  Correct but not
 * concurrent: readers serialise.  Fine for the PAL's code-page table, which is
 * read once at startup; documented here so nobody assumes read parallelism.
 * ?????????????????????????????????? PAL
 * ???????????????????????????????
 */
int
pthread_rwlock_init(pthread_rwlock_t *rw, const void *attr)
{

	return (pthread_mutex_init(rw, attr));
}

int
pthread_rwlock_destroy(pthread_rwlock_t *rw)
{

	return (pthread_mutex_destroy(rw));
}

int
pthread_rwlock_rdlock(pthread_rwlock_t *rw)
{

	return (pthread_mutex_lock(rw));
}

int
pthread_rwlock_wrlock(pthread_rwlock_t *rw)
{

	return (pthread_mutex_lock(rw));
}

int
pthread_rwlock_unlock(pthread_rwlock_t *rw)
{

	return (pthread_mutex_unlock(rw));
}

int
pthread_rwlock_tryrdlock(pthread_rwlock_t *rw)
{

	return (pthread_mutex_trylock(rw));
}

int
pthread_rwlock_trywrlock(pthread_rwlock_t *rw)
{

	return (pthread_mutex_trylock(rw));
}

/* ==================================================================== */
/* S576/PAL: pthread attributes, cleanup, scheduling and suspension     */
/* ==================================================================== */

int
pthread_attr_init(pthread_attr_t *attr)
{
	if (attr == 0)
		return (-1);
	attr->stacksize = 0;
	attr->scope = PTHREAD_SCOPE_SYSTEM;
	return (0);
}

int
pthread_attr_destroy(pthread_attr_t *attr)
{
	(void)attr;
	return (0);
}

int
pthread_attr_setstacksize(pthread_attr_t *attr, unsigned long size)
{
	if (attr == 0)
		return (-1);
	attr->stacksize = size;
	return (0);
}

int
pthread_attr_getstacksize(const pthread_attr_t *attr, unsigned long *size)
{
	if (attr == 0 || size == 0)
		return (-1);
	*size = attr->stacksize;
	return (0);
}

int
pthread_attr_setscope(pthread_attr_t *attr, int scope)
{
	if (attr == 0)
		return (-1);
	attr->scope = scope;
	return (0);
}

int
pthread_attr_getscope(const pthread_attr_t *attr, int *scope)
{
	if (attr == 0 || scope == 0)
		return (-1);
	*scope = attr->scope;
	return (0);
}

int
pthread_cond_timedwait(pthread_cond_t *c, pthread_mutex_t *m,
    const struct timespec *abstime)
{
	unsigned gen;
	struct timeval tv;

	if (c == 0 || m == 0)
		return (-1);
	if (abstime == 0)
		return (pthread_cond_wait(c, m));
	gen = c->gen;
	c->waiters++;
	pthread_mutex_unlock(m);
	for (;;) {
		if (c->gen != gen)
			break;
		if (gettimeofday(&tv, 0) == 0) {
			if ((long)tv.tv_sec > (long)abstime->ts_sec ||
			    ((long)tv.tv_sec == (long)abstime->ts_sec &&
			     (unsigned long)tv.tv_usec * 1000UL >=
			     (unsigned long)abstime->ts_nsec)) {
				c->waiters--;
				pthread_mutex_lock(m);
				return (60);	/* ETIMEDOUT */
			}
		}
		pthread_yield();
	}
	c->waiters--;
	return (pthread_mutex_lock(m));
}

static int
pt_cleanup_slot(void)
{
	int s;

	s = pt_slot(pthread_self());
	return (s >= 0 ? s : NTHREADS);	/* main thread shares the extra slot */
}

void
pthread_cleanup_push(void (*routine)(void *), void *arg)
{
	int s = pt_cleanup_slot();
	int t = pt_cleanup_top[s];

	if (t < PT_CLEANUP_DEPTH) {
		pt_cleanup_fn[s][t] = routine;
		pt_cleanup_arg[s][t] = arg;
		pt_cleanup_top[s] = t + 1;
	}
}

void
pthread_cleanup_pop(int execute)
{
	int s = pt_cleanup_slot();
	int t = pt_cleanup_top[s];
	void (*fn)(void *);
	void *arg;

	if (t <= 0)
		return;
	t--;
	fn = pt_cleanup_fn[s][t];
	arg = pt_cleanup_arg[s][t];
	pt_cleanup_top[s] = t;
	if (execute && fn != 0)
		fn(arg);
}

int
pthread_getschedparam(pthread_t tid, int *policy, struct sched_param *param)
{
	(void)tid;
	if (policy != 0)
		*policy = SCHED_OTHER;
	if (param != 0)
		param->sched_priority = 0;
	return (0);
}

int
pthread_setschedparam(pthread_t tid, int policy,
    const struct sched_param *param)
{
	(void)tid;
	(void)policy;
	(void)param;
	return (0);
}

int
pthread_suspend(pthread_t tid)
{
	int s = pt_slot(tid);

	if (s < 0)
		return (-1);
	pt_suspended[s] = 1;
	return (0);
}

int
pthread_continue(pthread_t tid)
{
	int s = pt_slot(tid);

	if (s < 0)
		return (-1);
	pt_suspended[s] = 0;
	return (0);
}

int
pthread_resume(pthread_t tid)
{

	return (pthread_continue(tid));
}

int
sched_yield(void)
{

	return (pthread_yield());
}

int
sched_get_priority_max(int policy)
{
	(void)policy;
	return (0);
}

int
sched_get_priority_min(int policy)
{
	(void)policy;
	return (0);
}

int
sched_setscheduler(pid_t pid, int policy, const struct sched_param *param)
{
	(void)pid;
	(void)policy;
	(void)param;
	return (0);
}

int
sched_getscheduler(pid_t pid)
{
	(void)pid;
	return (SCHED_OTHER);
}

int
sched_setparam(pid_t pid, const struct sched_param *param)
{
	(void)pid;
	(void)param;
	return (0);
}

int
sched_getparam(pid_t pid, struct sched_param *param)
{
	(void)pid;
	if (param != 0)
		param->sched_priority = 0;
	return (0);
}
