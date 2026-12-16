/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * Machine dependent trace commands.
 *
 * None for the i386 at this time.
 *
 * S576/PAL: the register-block requests are assigned here (FreeBSD numbers)
 * so portable callers compile; libc's ptrace() stub answers ENOSYS until the
 * kernel grows the requests.
 */
#ifndef	PT_GETREGS
#define	PT_GETREGS	(PT_FIRSTMACH + 1)
#endif
#ifndef	PT_SETREGS
#define	PT_SETREGS	(PT_FIRSTMACH + 2)
#endif
