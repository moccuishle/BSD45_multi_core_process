/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

#ifndef _SETJMP_H_
#define _SETJMP_H_

#if defined(hp300) || defined(__hp300__) || defined(luna68k) || defined(__luna68k__)
#define _JBLEN	17
#endif

#if defined(i386) || defined(__i386__)
#define _JBLEN	10
#endif

/*
 * S533/A4: the amd64 jmp_buf holds eight 64-bit words (rbx rbp r12 r13 r14
 * r15 rsp rip), i.e. 64 bytes = 16 int slots of the existing array type.
 * 中文：amd64 的 jmp_buf 保存八个 64 位字，占 64 字节，即现有 int 数组的 16 槽。
 */
#if defined(__amd64__)
#define _JBLEN	16
#endif

#if defined(mips) || defined(__mips__)
#define _JBLEN	83
#endif

#if defined(sparc) || defined(__sparc__)
#define _JBLEN	10
#endif

#if defined(tahoe) || defined(__tahoe__)
#define _JBLEN	10
#endif

#if defined(vax) || defined(__vax__)
#define _JBLEN	10
#endif

/*
 * Fallback for compilers that do not predefine an architecture macro
 * (EDG 3.0 cfe in C++ mode): the only target built here is 32-bit x86.
 */
#ifndef _JBLEN
#define _JBLEN	10
#endif

#ifndef _ANSI_SOURCE
/*
 * WARNING: sigsetjmp() isn't supported yet, this is a placeholder.
 */
typedef int sigjmp_buf[_JBLEN + 1];
#endif /* not ANSI */

typedef int jmp_buf[_JBLEN];

#include <sys/cdefs.h>

__BEGIN_DECLS
int	setjmp __P((jmp_buf));
void	longjmp __P((jmp_buf, int));

#ifndef _ANSI_SOURCE
/*
 * WARNING: sigsetjmp() isn't supported yet, this is a placeholder.
 */
int	sigsetjmp __P((sigjmp_buf, int));
void	siglongjmp __P((sigjmp_buf, int));
#endif /* not ANSI */

#if !defined(_ANSI_SOURCE) && !defined(_POSIX_SOURCE)
int	_setjmp __P((jmp_buf));
void	_longjmp __P((jmp_buf, int));
void	longjmperror __P((void));
#endif /* neither ANSI nor POSIX */
__END_DECLS

#endif /* !_SETJMP_H_ */
