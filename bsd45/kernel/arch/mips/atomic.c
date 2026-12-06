/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * atomic.c - MIPS32 atomic operations and memory barriers.
 * Matches the i386 twin's API; MIPS uses ll/sc and a sync barrier.
 *
 * Operand numbering: outputs are %0/%1, the memory operand is %2, the
 * remaining inputs follow.  The original port used the x86-style numbering
 * (%3 for the address, %4+ for inputs) with only two outputs, which is why
 * every multi-input primitive failed to compile.
 */
#include "arch/mips/atomic.h"

void atomic_set(atomic_t *v, int x) { *v = x; }
int atomic_read(atomic_t *v) { return (*v); }

void atomic_inc(atomic_t *v)
{
	unsigned t, r;
	__asm __volatile(
	    "1: ll %0, %2\n\t"
	    "addiu %1, %0, 1\n\t"
	    "sc %1, %2\n\t"
	    "beqz %1, 1b\n\t"
	    "sync"
	    : "=&r"(t), "=&r"(r), "+m"(*v) : : "cc", "memory");
}

void atomic_dec(atomic_t *v)
{
	unsigned t, r;
	__asm __volatile(
	    "1: ll %0, %2\n\t"
	    "addiu %1, %0, -1\n\t"
	    "sc %1, %2\n\t"
	    "beqz %1, 1b\n\t"
	    "sync"
	    : "=&r"(t), "=&r"(r), "+m"(*v) : : "cc", "memory");
}

int atomic_add(atomic_t *v, int x)
{
	unsigned t, r;
	__asm __volatile(
	    "1: ll %0, %2\n\t"
	    "addu %1, %0, %3\n\t"
	    "sc %1, %2\n\t"
	    "beqz %1, 1b\n\t"
	    "sync"
	    : "=&r"(t), "=&r"(r), "+m"(*v) : "r"((unsigned)x)
	    : "cc", "memory");
	return (int)(t + (unsigned)x);
}

int atomic_fetch_add(atomic_t *v, int x)
{
	unsigned t, r;
	__asm __volatile(
	    "1: ll %0, %2\n\t"
	    "addu %1, %0, %3\n\t"
	    "sc %1, %2\n\t"
	    "beqz %1, 1b\n\t"
	    "sync"
	    : "=&r"(t), "=&r"(r), "+m"(*v) : "r"((unsigned)x)
	    : "cc", "memory");
	return (int)t;
}

int atomic_cmpxchg(atomic_t *v, int old, int new)
{
	unsigned t, r;
	__asm __volatile(
	    "1: ll %0, %2\n\t"
	    "bne %0, %3, 2f\n\t"
	    "move %1, %4\n\t"
	    "sc %1, %2\n\t"
	    "beqz %1, 1b\n\t"
	    "2: sync"
	    : "=&r"(t), "=&r"(r), "+m"(*v)
	    : "r"((unsigned)old), "r"((unsigned)new)
	    : "cc", "memory");
	return (int)t;
}

int atomic_xchg(atomic_t *v, int new)
{
	unsigned t, r;
	__asm __volatile(
	    "1: ll %0, %2\n\t"
	    "move %1, %3\n\t"
	    "sc %1, %2\n\t"
	    "beqz %1, 1b\n\t"
	    "sync"
	    : "=&r"(t), "=&r"(r), "+m"(*v) : "r"((unsigned)new)
	    : "cc", "memory");
	return (int)t;
}

int atomic_xadd16(unsigned short *v, int x)
{
	unsigned t, r;
	__asm __volatile(
	    "1: ll %0, %2\n\t"
	    "addu %1, %0, %3\n\t"
	    "sc %1, %2\n\t"
	    "beqz %1, 1b\n\t"
	    "sync"
	    : "=&r"(t), "=&r"(r), "+m"(*v) : "r"((unsigned)x)
	    : "cc", "memory");
	return (int)(t & 0xffff);
}

void sync_mb(void)  { __asm __volatile("sync" ::: "memory"); }
void sync_rmb(void) { __asm __volatile("sync" ::: "memory"); }
void sync_wmb(void) { __asm __volatile("sync" ::: "memory"); }
