/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

#include <sys/syscall.h>
#include <machine/machAsmDefs.h>

#ifdef __STDC__
#define	RSYSCALL(x)	LEAF(x); li v0,SYS_ ## x; syscall; bne a3,zero,err; \
			j ra; err: j _cerror; END(x);
#define	PSEUDO(x,y)	LEAF(x); li v0,SYS_ ## y; syscall; bne a3,zero,err; \
			j ra; err: j _cerror; END(x);
#else
#define	RSYSCALL(x)	LEAF(x); li v0,SYS_/**/x; syscall; bne a3,zero,err; \
			j ra; err: j _cerror; END(x);
#define	PSEUDO(x,y)	LEAF(x); li v0,SYS_/**/y; syscall; bne a3,zero,err; \
			j ra; err: j _cerror; END(x);
#endif
