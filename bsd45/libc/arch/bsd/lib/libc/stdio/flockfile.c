/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * flockfile.c - recursive per-FILE lock for the stdio streams.
 *
 * Why this exists: a BSD45 process may run several threads that share one
 * stream.  pthmain's two workers both printf() to stdout, and with no lock
 * they interleave inside the *buffer*: each __sfvwrite() advances the same
 * fp->_p, so one format's bytes land on top of another's.  The symptom was
 *
 *	pthmain: worker arts 2 workers, 0h done
 *
 * which is the main thread's "pthmain: main starts 2 workers, then
 * pthread_exit" with a worker's line written over its tail - not a UART
 * problem (the kernel write(2) is already one locked burst), a stdio
 * problem.  Serialising whole operations fixes it.
 *
 * The lock is recursive so the public entry points (vfprintf, fputs, puts,
 * fwrite, fflush) can lock unconditionally even though they call
 * __sfvwrite()/__swbuf(), which lock too.  It records the holder as the
 * kernel thread id (syscall 443, the same id pthread_self() returns) plus a
 * depth, so the second acquire on the same thread is just depth++.
 *
 * Design notes:
 *   - acquire is one __sync_lock_test_and_set (a single `xchg` on i386),
 *     so the uncontended case is cheaper than a syscall;
 *   - a contended acquire yields through thread_yield (444) instead of
 *     spinning on a CPU it does not own;
 *   - _funlockfile() by a thread that does not hold the lock is a no-op
 *     rather than a corruption, exactly like a mismatched pthread unlock.
 */
#include <stdio.h>
#include <syscall_arch.h>
#include "local.h"

#define	STDIO_TID()	__syscall0(443)
#define	STDIO_YIELD()	(void)__syscall3(444, 0, 0, 0)

void
_flockfile(FILE *fp)
{
	int me;

	if (fp == 0)
		return;
	me = STDIO_TID();
	if (fp->_lock != 0 && fp->_lockown == me) {	/* recursive acquire */
		fp->_lockdepth++;
		return;
	}
	while (__sync_lock_test_and_set(&fp->_lock, 1))
		STDIO_YIELD();
	fp->_lockown = me;
	fp->_lockdepth = 1;
}

void
_funlockfile(FILE *fp)
{

	if (fp == 0 || fp->_lock == 0)
		return;
	if (fp->_lockown != STDIO_TID())
		return;			/* not ours: ignore, do not corrupt */
	if (--fp->_lockdepth > 0)
		return;
	fp->_lockown = 0;
	__sync_lock_release(&fp->_lock);
}

/*
 * POSIX names, in case a program wants to bracket several stdio calls.
 * 中文：POSIX 名字，便于程序把多次 stdio 调用括在一起。
 */
void
flockfile(FILE *fp)
{

	_flockfile(fp);
}

int
ftrylockfile(FILE *fp)
{
	int me;

	if (fp == 0)
		return (0);
	me = STDIO_TID();
	if (fp->_lock != 0 && fp->_lockown == me) {
		fp->_lockdepth++;
		return (0);
	}
	if (__sync_lock_test_and_set(&fp->_lock, 1))
		return (-1);
	fp->_lockown = me;
	fp->_lockdepth = 1;
	return (0);
}

void
funlockfile(FILE *fp)
{

	_funlockfile(fp);
}
