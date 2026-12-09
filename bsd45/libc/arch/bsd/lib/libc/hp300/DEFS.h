/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

#ifdef __STDC__
#ifdef PROF
#if __GNUC__ >= 2
#define	ENTRY(x) \
	.globl _ ## x; .even; _ ## x:; .data; PROF ## x:; .long 0; .text; \
	link a6,\#0; lea PROF ## x,a0; jsr mcount; unlk a6
#else
#define	ENTRY(x) \
	.globl _ ## x; .even; _ ## x:; .data; PROF ## x:; .long 0; .text; \
	link a6,#0; lea PROF ## x,a0; jsr mcount; unlk a6
#endif
#else
#define	ENTRY(x) \
	.globl _ ## x; .even; _ ## x:
#endif
#else
#ifdef PROF
#define	ENTRY(x) \
	.globl _/**/x; .even; _/**/x:; .data; PROF/**/x:; .long 0; .text; \
	link a6,#0; lea PROF/**/x,a0; jsr mcount; unlk a6
#else
#define	ENTRY(x) \
	.globl _/**/x; .even; _/**/x:
#endif
#endif
