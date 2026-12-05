/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * usermode_asm.s - tahoe user-mode entry, trap return and syscall stub.
 *
 * The VAX family does not "jump to user mode": user code is entered with REI,
 * which pops PC and PSL together from the stack frame.  These stubs are the
 * structural counterparts of the i386 ones; the frame they expect is the one
 * the generic code already builds into struct sysregs.
 *
 * 中文：VAX 家族不是"带标志跳进用户态"：用户代码用 REI 进入，它从栈帧里同时
 * 弹出 PC 与 PSL。这些桩是 i386 各桩的结构对应版本；它们假定的帧就是通用代码
 * 已经填进 struct sysregs 的那份。
 */

	.text

/* void enter_user(void (*pc)(void), unsigned stack) */
	.globl	_enter_user
_enter_user:
	/* %r0 = entry, %r1 = user stack */
	movl	%r1, %sp
	jmp	(%r0)			/* real port: build a frame and REI */

/*
 * CHMK dispatch: the kernel-mode entry installed by locore saves the frame
 * and calls here.  The saved frame sits at the top of the kernel stack.
 */
	.globl	_syscall_entry
_syscall_entry:
	jsb	_syscall
	rei				/* return: pops PC + PSL */

/* Resume a user context saved in struct sysregs (frame already built). */
	.globl	_resume_user
_resume_user:
	rei

/* IRQ0 / clock entry. */
	.globl	_irq0_entry
_irq0_entry:
	jsb	_irq0_handler
	rei

	.section	.note.GNU-stack,"",@progbits
