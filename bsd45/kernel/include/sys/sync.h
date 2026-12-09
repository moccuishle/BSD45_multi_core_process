/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * sync.h - kernel synchronization primitives for BSD45 (S200).
 *
 * This layer sits on top of the existing kthread block/wake machinery and
 * the i386 atomic instructions.  It is deliberately self-contained: enabling
 * it does not change any existing scheduler behaviour.  On a uniprocessor
 * build (the default) spinlocks degenerate to preemption disable, while
 * mutex/semaphore/condvar still work via the blocking path.
 *
 * Lock ordering (acquire in this order, release in reverse):
 *   spinlock  ->  mutex  ->  semaphore/condvar
 */
#ifndef _SYS_SYNC_H_
#define _SYS_SYNC_H_

#ifndef ASSEMBLER

#include "sys/smp.h"		/* struct spinlock, spin_lock/unlock */
#include "thread/kthread.h"

/*
 * Atomic operations and barriers are architecture-specific and therefore
 * live under kernel/arch/<arch>/ (see asmble.md); this header calls the
 * plain C functions and contains no inline assembly.
 *
 * S432: the ARCH gate that used to sit here moved into sys/smp.h, because
 * kthread.c needs the atomics too and every such file already includes
 * smp.h.  sys/smp.h pulls in the port's atomic.h for the target
 * out for any other ARCH, so the include above is enough.
 * S432：原先这里的 ARCH 选择移到了 sys/smp.h（kthread.c 也要用原子，
 * 而它已经包含 smp.h），本头文件不再重复选择。
 */

/* ------------------------------------------------------------------ */
/* spinlock - defined in the port's smp.c (struct spinlock in sys/smp.h) */
/* ------------------------------------------------------------------ */

/* ------------------------------------------------------------------ */
/* wait channel - the common blocking substrate                       */
/* ------------------------------------------------------------------ */
/* 作用：等待队列，保存阻塞在该条件上的内核线程 */
struct waitq {
	/* kthread/wq_head：系统接口定义字段 kthread（类型 struct）；wq：链表头 */
	struct kthread	*wq_head;	/* blocked TCB list */
	/* spinlock/wq_lock：系统接口定义字段 spinlock（类型 struct）；wq：锁 */
	struct spinlock	 wq_lock;
};

void	waitq_init(struct waitq *wq, const char *name);
void	waitq_sleep(struct waitq *wq);
int	waitq_timed_sleep(struct waitq *wq, int ticks);
void	waitq_wakeone(struct waitq *wq);
void	waitq_wakeall(struct waitq *wq);
int	waitq_waiters(struct waitq *wq);

/* ------------------------------------------------------------------ */
/* mutex - sleeping lock with priority inheritance                    */
/* ------------------------------------------------------------------ */
/* 作用：内核互斥锁，包含持锁线程与等待队列 */
struct kmutex {
	/* spinlock/m_lock：系统接口定义字段 spinlock（类型 struct）；mbuf：锁 */
	struct spinlock	 m_lock;	/* protects m_owner + waitq */
	/* kthread/m_owner：系统接口定义字段 kthread（类型 struct）；mbuf：所有者 */
	struct kthread	*m_owner;	/* current holder, 0 = free */
	/* waitq/m_waitq：系统接口定义字段 waitq（类型 struct）；mbuf：waitq */
	struct waitq	 m_waitq;
	/* m_inited：mbuf：inited */
	int		 m_inited;
};

void	mutex_init(struct kmutex *m, const char *name);
void	mutex_enter(struct kmutex *m);
int	mutex_try(struct kmutex *m);
void	mutex_exit(struct kmutex *m);
int	mutex_owned(struct kmutex *m);

/* ------------------------------------------------------------------ */
/* semaphore - counting synchronizer                                  */
/* ------------------------------------------------------------------ */
/* 作用：内核信号量 */
struct ksem {
	/* spinlock/s_lock：系统接口定义字段 spinlock（类型 struct）；套接字/文件描述符参数：锁 */
	struct spinlock	 s_lock;
	/* s_count：套接字/文件描述符参数：计数 */
	int		 s_count;
	/* waitq/s_waitq：系统接口定义字段 waitq（类型 struct）；套接字/文件描述符参数：waitq */
	struct waitq	 s_waitq;
};

void	sem_init(struct ksem *s, int count, const char *name);
void	sem_wait(struct ksem *s);
int	sem_trywait(struct ksem *s);
void	sem_post(struct ksem *s);
int	sem_value(struct ksem *s);

/* ------------------------------------------------------------------ */
/* condition variable - always used together with a kmutex            */
/* ------------------------------------------------------------------ */
/* 作用：内核条件变量 */
struct kcondvar {
	/* waitq/cv_waitq：系统接口定义字段 waitq（类型 struct）；条件变量：waitq */
	struct waitq	 cv_waitq;
};

void	cv_init(struct kcondvar *cv, const char *name);
void	cv_wait(struct kcondvar *cv, struct kmutex *m);
void	cv_signal(struct kcondvar *cv);
void	cv_broadcast(struct kcondvar *cv);

/* ------------------------------------------------------------------ */
/* self test                                                          */
/* ------------------------------------------------------------------ */
int	sync_selftest(void);

#endif /* !ASSEMBLER */
#endif /* _SYS_SYNC_H_ */
