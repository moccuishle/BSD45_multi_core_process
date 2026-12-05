/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * locore.s - tahoe kernel entry point.
 *
 * Provides the `start` symbol required by ENTRY(start) in boot/tahoe/kernel.ld.
 * The stage-2 loader has placed the ELF segments at their physical addresses
 * and jumped to e_entry; this stub installs a stack, clears BSS and calls the
 * C main.  The C side is built with -fleading-underscore, so `main` is
 * `_main` while `start` keeps its plain name for the linker script.
 *
 * 中文：linker script 的 ENTRY(start) 需要 `start` 符号。stage2 已把 ELF 段放到
 * 物理地址并跳到 e_entry；本桩建栈、清 BSS、调 C 的 main。C 侧用
 * -fleading-underscore 编译，故 `main` 写作 `_main`，`start` 保持原名。
 */

	.text
	.globl	start
	.globl	tmpstk

start:
	movl	$tmpstk, %sp
	movl	$tmpstk, %fp

	/* clear BSS: _bss .. _ebss (defined by kernel.ld) */
	movl	$_bss, %r0
	movl	$_ebss, %r1
1:
	cmpl	%r1, %r0
	bgeq	2f
	clrb	(%r0)
	incl	%r0
	brb	1b

2:
	jsb	_main

	/* main must not return */
3:
	halt
	brb	3b

	.bss
	.align	2
tmpstk:	.space	16384
