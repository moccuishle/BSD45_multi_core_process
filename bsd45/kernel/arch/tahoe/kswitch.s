/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * kswitch.s - tahoe cooperative kernel stack switch.
 *
 * Called as kswitch(&old_sp, new_sp) with the arguments in %r0 and %r1 under
 * the VAX calling convention.  The whole routine is three instructions
 * because RSB does the rest: it pops the return PC off the *current* stack,
 * and the current stack is the new one by then - which is exactly the effect
 * the i386 version reaches by popping callee-saved registers from the new
 * stack.
 *
 * 中文：按 VAX 调用约定，参数在 %r0（&old_sp）与 %r1（new_sp）。整个例程三条
 * 指令就够：RSB 从"当前"栈弹出返回 PC，而此时当前栈已经是新的那一支——这正是
 * i386 版从新栈弹出被调用者保存寄存器所要达到的效果。
 */

	.text
	.globl	_kswitch

_kswitch:
	movl	%sp, (%r0)		/* *old_sp = current sp */
	movl	%r1, %sp		/* switch to the new stack */
	rsb				/* return on the NEW stack */

	.section	.note.GNU-stack,"",@progbits
