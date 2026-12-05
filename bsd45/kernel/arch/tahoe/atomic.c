/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * atomic.c - tahoe atomic operations and memory barriers.
 *
 * Tahoe is VAX-family, so the only hardware locking primitive available is
 * the interlocked bit pair:
 *
 *   BBSSI  branch on bit set and set interlocked
 *   BBCCI  branch on bit clear and clear interlocked
 *
 * Both are single instructions that cannot be interrupted mid-way, which is
 * what a test-and-set spinlock needs.  Word read-modify-write sequences are
 * serialised on one coarse arch-wide lock, exactly like the SPARC port: it is
 * correct on a uniprocessor and on a shared-memory multiprocessor, and it
 * keeps the code small.
 *
 * 中文：Tahoe 属 VAX 家族，硬件上只有一对互锁位指令可用：BBSSI（置位并互锁，
 * 若原值为 1 则分支）与 BBCCI（清位并互锁）。两条都是不可被打断的单指令，正好
 * 用来做 test-and-set 自旋锁。按字的读-改-写序列用一把核内全局锁串行化，与
 * SPARC 端口同策略：单处理器与共享内存多处理器上都正确，代码也小。
 */
#include "arch/tahoe/atomic.h"

/* Bit 0 of this word is the arch-wide interlocked lock bit. */
static volatile unsigned atomic_lock;

/* Returns 1 when the lock was already held (caller must retry). */
static int
try_lock(void)
{
	int busy;

	__asm __volatile(
	    "bbssi #0, (%1), 1f\n\t"
	    "movl $0, %0\n\t"
	    "brb 2f\n"
	    "1:\tmovl $1, %0\n"
	    "2:"
	    : "=r" (busy) : "r" (&atomic_lock) : "memory");
	return (busy);
}

static void
alock(void)
{
	while (try_lock() != 0)
		;
}

static void
aunlock(void)
{
	__asm __volatile(
	    "bbcci #0, (%0), 1f\n"
	    "1:"
	    : : "r" (&atomic_lock) : "memory");
}

void
atomic_set(atomic_t *v, int x)
{
	*v = x;
}

int
atomic_read(atomic_t *v)
{
	return (*v);
}

void
atomic_inc(atomic_t *v)
{
	alock();
	*v += 1;
	aunlock();
}

void
atomic_dec(atomic_t *v)
{
	alock();
	*v -= 1;
	aunlock();
}

/* Returns the NEW value. */
int
atomic_add(atomic_t *v, int x)
{
	int n;

	alock();
	*v += x;
	n = *v;
	aunlock();
	return (n);
}

/* Returns the OLD value. */
int
atomic_fetch_add(atomic_t *v, int x)
{
	int o;

	alock();
	o = *v;
	*v = o + x;
	aunlock();
	return (o);
}

/* Returns the OLD value; the exchange only happens on a match. */
int
atomic_cmpxchg(atomic_t *v, int old, int new)
{
	int o;

	alock();
	o = *v;
	if (o == old)
		*v = new;
	aunlock();
	return (o);
}

/* Returns the previous value. */
int
atomic_xchg(atomic_t *v, int new)
{
	int o;

	alock();
	o = *v;
	*v = new;
	aunlock();
	return (o);
}

/*
 * 16-bit COW refcount add.  There is no 16-bit interlocked primitive, so the
 * same lock serialises it; callers only need the sum.
 */
int
atomic_xadd16(unsigned short *v, int x)
{
	int n;

	alock();
	*v = (unsigned short)(*v + x);
	n = *v;
	aunlock();
	return (n);
}

/*
 * VAX orders memory accesses per processor; the interlocked bit instructions
 * already imply the ordering the SMP code relies on, so the barriers only
 * have to stop the compiler from reordering.
 */
void
sync_mb(void)
{
	__asm __volatile("" : : : "memory");
}

void
sync_rmb(void)
{
	__asm __volatile("" : : : "memory");
}

void
sync_wmb(void)
{
	__asm __volatile("" : : : "memory");
}
