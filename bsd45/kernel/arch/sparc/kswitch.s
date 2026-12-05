/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * kswitch.s - SPARC V8 cooperative kernel stack switch.
 *
 * Called as kswitch(&old_sp, new_sp).  The i386 version pushes callee-saved
 * registers and pops them on the new stack; SPARC gets the same effect from
 * the register window: this leaf routine only has to remember %sp, because
 * the window contents belong to the frame below it.
 *
 * 中文：调用形式 kswitch(&old_sp, new_sp)。i386 版在栈上压/弹被调用者保存寄存器；
 * SPARC 靠寄存器窗口达到同样效果——本叶子例程只需记住 %sp，窗口内容属于下面那一帧。
 */

	.section	".text"
	.align	4
	.globl	_kswitch

/* void kswitch(unsigned *old_sp, unsigned new_sp) */
_kswitch:
	st	%sp, [%o0]		/* *old_sp = current sp */
	mov	%o1, %sp		/* switch to the new stack */
	retl
	nop

	.section	".note.GNU-stack","",@progbits
