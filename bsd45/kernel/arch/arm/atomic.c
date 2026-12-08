/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * atomic.c - ARM (AArch32) atomic operations and memory barriers.
 *
 * Matches the i386 twin's API exactly; ARM uses ldrex/strex exclusive
 * accesses and dmb barriers.  Kept under arch/arm per asmble.md.
 */
#include "arch/arm/atomic.h"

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
	unsigned t, s;
	__asm __volatile(
	    "1: ldrex %0, [%2]\n\t"
	    "add %0, %0, #1\n\t"
	    "strex %1, %0, [%2]\n\t"
	    "cmp %1, #0\n\t"
	    "bne 1b\n\t"
	    "dmb sy"
	    : "=&r"(t), "=&r"(s) : "r"(v) : "cc", "memory");
}

void
atomic_dec(atomic_t *v)
{
	unsigned t, s;
	__asm __volatile(
	    "1: ldrex %0, [%2]\n\t"
	    "sub %0, %0, #1\n\t"
	    "strex %1, %0, [%2]\n\t"
	    "cmp %1, #0\n\t"
	    "bne 1b\n\t"
	    "dmb sy"
	    : "=&r"(t), "=&r"(s) : "r"(v) : "cc", "memory");
}

int
atomic_add(atomic_t *v, int x)
{
	unsigned t, r, s;
	__asm __volatile(
	    "1: ldrex %0, [%3]\n\t"
	    "add %1, %0, %4\n\t"
	    "strex %2, %1, [%3]\n\t"
	    "cmp %2, #0\n\t"
	    "bne 1b\n\t"
	    "dmb sy"
	    : "=&r"(t), "=&r"(r), "=&r"(s) : "r"(v), "r"(x) : "cc", "memory");
	return (int)(t + (unsigned)x);
}

int
atomic_fetch_add(atomic_t *v, int x)
{
	unsigned t, r, s;
	__asm __volatile(
	    "1: ldrex %0, [%3]\n\t"
	    "add %1, %0, %4\n\t"
	    "strex %2, %1, [%3]\n\t"
	    "cmp %2, #0\n\t"
	    "bne 1b\n\t"
	    "dmb sy"
	    : "=&r"(t), "=&r"(r), "=&r"(s) : "r"(v), "r"(x) : "cc", "memory");
	return (int)t;
}

int
atomic_cmpxchg(atomic_t *v, int old, int new)
{
	unsigned t, s;
	/*
	 * Return the value that was in *v (the compare operand's partner), not
	 * the value we stored.  Returning `new' made every caller that compares
	 * the result against `old' conclude the exchange failed; qspin_lock()
	 * then walked all eight node bits and reported "no free node" on its
	 * first acquisition.
	 * 返回 *v 里原来的值，而不是刚写进去的新值。原来返回 new，所有拿结果与
	 * old 比较的调用者都判定"交换失败"；qspin_lock() 因此把 8 个节点位全
	 * 扫完并在第一次取锁时就报 "no free node"。
	 */
	__asm __volatile(
	    "1: ldrex %0, [%2]\n\t"
	    "cmp %0, %3\n\t"
	    "bne 2f\n\t"
	    "strex %1, %4, [%2]\n\t"
	    "cmp %1, #0\n\t"
	    "bne 1b\n\t"
	    "2: dmb sy"
	    : "=&r"(t), "=&r"(s)
	    : "r"(v), "r"((unsigned)old), "r"((unsigned)new)
	    : "cc", "memory");
	return (int)t;
}

int
atomic_xchg(atomic_t *v, int new)
{
	unsigned t, s;
	__asm __volatile(
	    "1: ldrex %0, [%2]\n\t"
	    "strex %1, %3, [%2]\n\t"
	    "cmp %1, #0\n\t"
	    "bne 1b\n\t"
	    "dmb sy"
	    : "=&r"(t), "=&r"(s) : "r"(v), "r"((unsigned)new) : "cc", "memory");
	return (int)t;
}

int
atomic_xadd16(unsigned short *v, int x)
{
	unsigned t, r, s;
	__asm __volatile(
	    "1: ldrex %0, [%3]\n\t"
	    "ldrsh %1, [%3]\n\t"
	    "add %1, %1, %4\n\t"
	    "strexh %2, %1, [%3]\n\t"
	    "cmp %2, #0\n\t"
	    "bne 1b\n\t"
	    "dmb sy"
	    : "=&r"(t), "=&r"(r), "=&r"(s) : "r"(v), "r"(x) : "cc", "memory");
	return (int)(r & 0xffff);	/* return the new halfword, not the old */
}

void
sync_mb(void)  { __asm __volatile("dmb sy" ::: "memory"); }
void
sync_rmb(void) { __asm __volatile("dmb sy" ::: "memory"); }
void
sync_wmb(void) { __asm __volatile("dmb sy" ::: "memory"); }
