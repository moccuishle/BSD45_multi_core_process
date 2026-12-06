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
	__asm __volatile(
	    "1: ldrex %0, [%2]\n\t"
	    "cmp %0, %3\n\t"
	    "moveq %0, %4\n\t"
	    "strexeq %1, %0, [%2]\n\t"
	    "cmp %1, #0\n\t"
	    "bne 1b\n\t"
	    "dmb sy"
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
	return (int)(t & 0xffff);
}

void
sync_mb(void)  { __asm __volatile("dmb sy" ::: "memory"); }
void
sync_rmb(void) { __asm __volatile("dmb sy" ::: "memory"); }
void
sync_wmb(void) { __asm __volatile("dmb sy" ::: "memory"); }
