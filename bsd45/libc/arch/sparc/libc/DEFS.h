/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

#ifdef PROF
#define	FUNC(x) \
	.align 4; .globl x; .proc 1; x:; .data; .align 4; 1: .long 0; \
	.text; save %sp,-96,%sp; sethi %hi(1b),%o0; call mcount; \
	or %lo(1b),%o0,%o0; restore
#else
#define	FUNC(x) \
	.align 4; .globl x; .proc 1; x:
#endif

#define	ENTRY(x) FUNC(_##x)
