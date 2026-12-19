/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * Machine dependent trace commands.
 *
 * S577/gdb: the register-block requests use the same numbers libc's
 * <machine/ptrace.h> already exposes (FreeBSD style): PT_GETREGS copies the
 * 16 i386 registers from the stopped tracee's saved context into the
 * tracer's buffer, PT_SETREGS writes them back.
 */
#ifndef	PT_GETREGS
#define	PT_GETREGS	33
#endif
#ifndef	PT_SETREGS
#define	PT_SETREGS	34
#endif
