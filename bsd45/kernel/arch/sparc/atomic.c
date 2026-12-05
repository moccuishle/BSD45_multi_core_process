/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * atomic.c - SPARC V8 atomic operations and memory barriers.
 *
 * The generic kernel calls the same twelve entry points on every port; only
 * the instruction sequences below differ.  SPARC V8 gives us exactly two
 * atomic primitives, so the implementation is built on them:
 *
 *   ldstub [addr], %reg   atomically reads a byte and stores 0xFF  -> TAS
 *   swap   [addr], %reg   atomically exchanges a word              -> XCHG
 *   stbar                 StoreStore barrier (V8; V9 uses membar)
 *
 * Word-sized read-modify-write sequences (add/inc/dec/cmpxchg) are serialised
 * on one coarse arch-wide lock.  That is deliberately conservative: it is
 * correct on a single CPU and on sun4m SMP, and it keeps the code readable.
 * A later pass can replace it with per-word CAS loops once the port has a
 * real %tick-based spin backoff.
 *
 * 中文：通用内核在每个端口上都调同样的十二个入口，区别只在下方的指令序列。
 * SPARC V8 只有两条原子原语，所以整体建在它们之上：ldstub（TAS）、swap（XCHG）、
 * stbar（V8 的 StoreStore 屏障，V9 是 membar）。
 * 读-改-写序列（add/inc/dec/cmpxchg）用一把核内全局锁串行化。这是刻意保守的
 * 选择：单 CPU 与 sun4m SMP 上都正确，且代码可读；等端口有了真正的 %tick 退避，
 * 再换成按字的 CAS 循环。
 */
#include "arch/sparc/atomic.h"

/* One byte of scratch used as the arch-wide TAS lock. */
static volatile unsigned char atomic_lock;

static void
alock(void)
{
	unsigned char taken;

	do {
		__asm __volatile("ldstub [%1], %0"
		    : "=r" (taken) : "r" (&atomic_lock) : "memory");
	} while (taken != 0);
}

static void
aunlock(void)
{
	__asm __volatile("stb %%g0, [%0]" : : "r" (&atomic_lock) : "memory");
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

/* Returns the OLD value; the exchange only happens when it matches. */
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

/*
 * Returns the previous value.  `swap [addr], %reg` puts the memory contents
 * into the register and the register's old contents into memory, so after the
 * instruction `new` holds the previous value.
 */
int
atomic_xchg(atomic_t *v, int new)
{
	__asm __volatile("swap [%1], %0"
	    : "+r" (new) : "r" (v) : "memory");
	return (new);
}

/*
 * 16-bit COW refcount add.  SPARC has no 16-bit atomic, so the same lock
 * serialises it; the caller only ever needs the sum, not the old value.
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
 * V8 has a store barrier only.  stbar orders stores against each other, which
 * is what the SMP code needs; there is no load-load barrier instruction
 * before V9's membar, so sync_rmb is just a compiler barrier.
 */
void
sync_mb(void)
{
	__asm __volatile("stbar" : : : "memory");
}

void
sync_rmb(void)
{
	__asm __volatile("" : : : "memory");
}

void
sync_wmb(void)
{
	__asm __volatile("stbar" : : : "memory");
}
