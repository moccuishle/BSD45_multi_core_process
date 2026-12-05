/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * locore.s - SPARC V8 kernel entry point.
 *
 * Provides the `start` symbol required by ENTRY(start) in boot/sparc/kernel.ld.
 * The stage-2 loader has already placed the ELF segments at their physical
 * addresses and entered `e_entry`; this stub installs a stack, clears BSS and
 * calls the C main.  As on every other port in this tree the C side is built
 * with -fleading-underscore, so `main` is `_main` here while `start` itself
 * keeps its plain name for the linker script.
 *
 * 中文：linker script 的 ENTRY(start) 需要 `start` 符号。stage2 已把 ELF 段放到
 * 物理地址并跳到 e_entry；本桩建栈、清 BSS、调 C 的 main。C 侧用
 * -fleading-underscore 编译，所以这里 `main` 写作 `_main`，而 `start` 保持原名。
 */

	.section	".text"
	.align	4
	.globl	start
	.globl	tmpstk

start:
	/* the PROM hands over with an arbitrary window; take our own stack */
	set	tmpstk, %sp
	set	tmpstk, %fp

	/* clear BSS: _bss .. _ebss (defined by kernel.ld) */
	set	_bss, %o1
	set	_ebss, %o2
	call	clear_bss
	nop

	call	_main
	nop

	/* main is not supposed to return */
1:	ba	1b
	nop

/* clear_bss - leaf, %o1 = first byte, %o2 = end. */
clear_bss:
	cmp	%o1, %o2
	bge	2f
	nop
1:
	stb	%g0, [%o1]
	inc	%o1
	cmp	%o1, %o2
	bl	1b
	nop
2:
	retl
	nop

	.section	".bss"
	.align	4
tmpstk:		.space	16384

	.section	".note.GNU-stack","",@progbits
