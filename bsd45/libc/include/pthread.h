/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * pthread.h - user-space threads backed by BSD45 kernel kthreads (S26).
 */
#ifndef _PTHREAD_H_
#define _PTHREAD_H_

typedef int pthread_t;
/*
 * Attributes are accepted and stored, not acted on: thread_create(2) always
 * asks the kernel for its own user stack, so a requested stack size cannot be
 * honoured yet.  SSCLI's PAL fills one in via pthread_attr_init() /
 * pthread_attr_setstacksize() before pthread_create().
 */
typedef struct {
	unsigned long	stacksize;
	int		scope;
} pthread_attr_t;
#define	PTHREAD_SCOPE_SYSTEM	1
#define	PTHREAD_SCOPE_PROCESS	0
#include <sched.h>
#include <sys/time.h>

/* S400: 用户态同步原语。单核协作式调度下 mutex 用 volatile 状态 + yield；
 * condvar 用 generation 计数防丢唤醒。
 * S400: user sync primitives.  Under single-core cooperative scheduling the
 * mutex is a volatile flag + yield; condvar uses a generation counter. */
typedef struct {
	volatile int	locked;
} pthread_mutex_t;
typedef struct {
	volatile unsigned	gen;
	volatile unsigned	waiters;
} pthread_cond_t;
typedef int pthread_mutexattr_t;
typedef int pthread_condattr_t;

#define PTHREAD_MUTEX_INITIALIZER	{ 0 }
#define PTHREAD_COND_INITIALIZER	{ 0, 0 }

#ifdef __cplusplus
extern "C" {
#endif

int	pthread_create(pthread_t *tid, const pthread_attr_t *attr,
	    void *(*start)(void *), void *arg);
int	pthread_join(pthread_t tid, void **retval);
int	pthread_detach(pthread_t tid);
pthread_t pthread_self(void);
void	pthread_exit(void *retval);
int	pthread_yield(void);
/* S400 mutex / condition variable */
int	pthread_mutex_init(pthread_mutex_t *m, const void *attr);
int	pthread_mutex_lock(pthread_mutex_t *m);
int	pthread_mutex_trylock(pthread_mutex_t *m);
int	pthread_mutex_unlock(pthread_mutex_t *m);
int	pthread_mutex_destroy(pthread_mutex_t *m);
int	pthread_cond_init(pthread_cond_t *c, const void *attr);
int	pthread_cond_wait(pthread_cond_t *c, pthread_mutex_t *m);
int	pthread_cond_signal(pthread_cond_t *c);
int	pthread_cond_broadcast(pthread_cond_t *c);
int	pthread_cond_destroy(pthread_cond_t *c);
/*
 * Thread-specific data keys.  SSCLI's PAL reaches for pthread_key_create() in
 * dbgmsg.c (per-thread ENTRY indent) and in thread.h, so the type has to exist
 * for the port to compile at all.  The implementation in pthread.c is a single
 * process-wide table, not真 per-thread storage: see the note there.
 * 中文：线程私有数据键。SSCLI 的 PAL 在 dbgmsg.c（每线程 ENTRY 缩进）和
 * thread.h 里都要 pthread_key_create()，没有这个类型移植根本编不过。
 * pthread.c 里的实现是一张进程内共享表，并非真正的每线程存储，见那里的说明。
 */
typedef int pthread_key_t;
int	pthread_key_create(pthread_key_t *key, void (*destructor)(void *));
int	pthread_key_delete(pthread_key_t key);
void   *pthread_getspecific(pthread_key_t key);
int	pthread_setspecific(pthread_key_t key, const void *value);
#define	PTHREAD_KEYS_MAX 64
/*
 * Reader/writer locks.  SSCLI's PAL locale code guards its code-page table with
 * one (include/pal/locale.h picks the CP_MAPPING shape from
 * HAVE_PTHREAD_RWLOCK_T), and a shared library would only need the API to
 * exist.  The implementation in pthread.c is a mutex in disguise: correct, just
 * without reader concurrency.
 * 中文：读写锁。SSCLI PAL 的 locale 代码用它保护码页表（include/pal/locale.h
 * 依据 HAVE_PTHREAD_RWLOCK_T 选择 CP_MAPPING 的形态），共享库只需要这套 API
 * 存在。pthread.c 里的实现本质是一个互斥锁：语义正确，只是没有读并发。
 */
typedef pthread_mutex_t pthread_rwlock_t;
#define	PTHREAD_RWLOCK_INITIALIZER	{ 0 }
int	pthread_rwlock_init(pthread_rwlock_t *rw, const void *attr);
int	pthread_rwlock_destroy(pthread_rwlock_t *rw);
int	pthread_rwlock_rdlock(pthread_rwlock_t *rw);
int	pthread_rwlock_wrlock(pthread_rwlock_t *rw);
int	pthread_rwlock_unlock(pthread_rwlock_t *rw);
int	pthread_rwlock_tryrdlock(pthread_rwlock_t *rw);
int	pthread_rwlock_trywrlock(pthread_rwlock_t *rw);
/* scheduling: 0 = lowest, 19 = highest */
int	sched_setprio(int prio);
int	sched_getprio(void);

/*
 * S576/PAL: interfaces SSCLI's PAL calls while building librotor_pal.a.
 *   - attr_*: stored only (see pthread_attr_t above).
 *   - cond_timedwait: pthread_cond_wait with a real gettimeofday() deadline
 *     (returns ETIMEDOUT = 60 when it expires; S583).
 *   - cleanup_push/pop: plain functions backed by a per-thread stack, so the
 *     PAL's statement-style use compiles (POSIX normally uses macros).
 *   - getschedparam/setschedparam: single SCHED_OTHER priority, always 0.
 *   - suspend/continue/resume: cooperative -- the target parks at its next
 *     pthread_yield()/mutex wait (see the note in pthread.c).
 */
int	pthread_attr_init(pthread_attr_t *attr);
int	pthread_attr_destroy(pthread_attr_t *attr);
int	pthread_attr_setstacksize(pthread_attr_t *attr, unsigned long size);
int	pthread_attr_getstacksize(const pthread_attr_t *attr, unsigned long *size);
int	pthread_attr_setscope(pthread_attr_t *attr, int scope);
int	pthread_attr_getscope(const pthread_attr_t *attr, int *scope);
int	pthread_cond_timedwait(pthread_cond_t *c, pthread_mutex_t *m,
	    const struct timespec *abstime);
void	pthread_cleanup_push(void (*routine)(void *), void *arg);
void	pthread_cleanup_pop(int execute);
int	pthread_getschedparam(pthread_t tid, int *policy,
	    struct sched_param *param);
int	pthread_setschedparam(pthread_t tid, int policy,
	    const struct sched_param *param);
int	pthread_suspend(pthread_t tid);
int	pthread_continue(pthread_t tid);
int	pthread_resume(pthread_t tid);

#ifdef __cplusplus
}
#endif

#endif
