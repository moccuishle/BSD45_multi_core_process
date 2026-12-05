/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * atomic.c - RISC-V (RV32) atomic operations and memory barriers.
 * Matches the i386 twin's API; RISC-V uses lr.w/sc.w and fence.
 */
#include "arch/riscv/atomic.h"

void atomic_set(atomic_t *v, int x) { *v = x; }
int atomic_read(atomic_t *v) { return (*v); }

void atomic_inc(atomic_t *v)
{
	unsigned t, s;
	__asm __volatile(
	    "1: lr.w %0, (%2)\n\t"
	    "addi %0, %0, 1\n\t"
	    "sc.w %1, %0, (%2)\n\t"
	    "bnez %1, 1b\n\t"
	    "fence rw, rw"
	    : "=&r"(t), "=&r"(s) : "r"(v) : "cc", "memory");
}

void atomic_dec(atomic_t *v)
{
	unsigned t, s;
	__asm __volatile(
	    "1: lr.w %0, (%2)\n\t"
	    "addi %0, %0, -1\n\t"
	    "sc.w %1, %0, (%2)\n\t"
	    "bnez %1, 1b\n\t"
	    "fence rw, rw"
	    : "=&r"(t), "=&r"(s) : "r"(v) : "cc", "memory");
}

int atomic_add(atomic_t *v, int x)
{
	unsigned t, r, s;
	__asm __volatile(
	    "1: lr.w %0, (%3)\n\t"
	    "add %1, %0, %4\n\t"
	    "sc.w %2, %1, (%3)\n\t"
	    "bnez %2, 1b\n\t"
	    "fence rw, rw"
	    : "=&r"(t), "=&r"(r), "=&r"(s) : "r"(v), "r"((unsigned)x) : "cc", "memory");
	return (int)(t + (unsigned)x);
}

int atomic_fetch_add(atomic_t *v, int x)
{
	unsigned t, r, s;
	__asm __volatile(
	    "1: lr.w %0, (%3)\n\t"
	    "add %1, %0, %4\n\t"
	    "sc.w %2, %1, (%3)\n\t"
	    "bnez %2, 1b\n\t"
	    "fence rw, rw"
	    : "=&r"(t), "=&r"(r), "=&r"(s) : "r"(v), "r"((unsigned)x) : "cc", "memory");
	return (int)t;
}

int atomic_cmpxchg(atomic_t *v, int old, int new)
{
	unsigned t, s;
	__asm __volatile(
	    "1: lr.w %0, (%3)\n\t"
	    "bne %0, %4, 2f\n\t"
	    "sc.w %1, %5, (%3)\n\t"
	    "bnez %1, 1b\n\t"
	    "2: fence rw, rw"
	    : "=&r"(t), "=&r"(s)
	    : "r"(v), "r"((unsigned)old), "r"((unsigned)new)
	    : "cc", "memory");
	return (int)t;
}

int atomic_xchg(atomic_t *v, int new)
{
	unsigned t, s;
	__asm __volatile(
	    "1: lr.w %0, (%3)\n\t"
	    "sc.w %1, %4, (%3)\n\t"
	    "bnez %1, 1b\n\t"
	    "fence rw, rw"
	    : "=&r"(t), "=&r"(s) : "r"(v), "r"((unsigned)new) : "cc", "memory");
	return (int)t;
}

int atomic_xadd16(unsigned short *v, int x)
{
	unsigned t, r, s;
	__asm __volatile(
	    "1: lr.w %0, (%3)\n\t"
	    "lhu %1, (%3)\n\t"
	    "add %1, %1, %4\n\t"
	    "sc.w %2, %1, (%3)\n\t"
	    "bnez %2, 1b\n\t"
	    "fence rw, rw"
	    : "=&r"(t), "=&r"(r), "=&r"(s) : "r"(v), "r"((unsigned)x) : "cc", "memory");
	return (int)(t & 0xffff);
}

void sync_mb(void)  { __asm __volatile("fence rw, rw" ::: "memory"); }
void sync_rmb(void) { __asm __volatile("fence r, r" ::: "memory"); }
void sync_wmb(void) { __asm __volatile("fence w, w" ::: "memory"); }
