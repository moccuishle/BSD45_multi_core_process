/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * usermode_asm.s - SPARC V8 user-mode entry, trap return and syscall stub.
 *
 * SPARC does not "jump to user mode" with a flag: user code is entered by
 * restoring a trap frame with `rett`, which loads PSR and PC together.  These
 * are the structural counterparts of the i386 stubs; the frame layout they
 * assume is the one the generic code already builds into struct sysregs.
 *
 * 中文：SPARC 不是"带标志跳进用户态"：用户代码靠 `rett` 恢复陷阱帧进入，它同时
 * 装载 PSR 与 PC。这里是 i386 各桩的结构对应版本；它们假定的帧布局就是通用代码
 * 已经填进 struct sysregs 的那份。
 */

	.section	".text"
	.align	4

/* void enter_user(void (*pc)(void), unsigned stack) */
	.globl	_enter_user
_enter_user:
	mov	%o0, %g1		/* target PC */
	mov	%o1, %sp		/* user stack */
	set	0x00000020, %g2		/* PSR.ET, supervisor bit cleared */
	wr	%g2, %psr
	nop
	nop
	nop
	jmp	%g1
	nop

/*
 * System call entry: `ta 0` from user mode lands in the trap table built by
 * locore, which saves the window and calls here.  %l1 holds the trap frame.
 */
	.globl	_syscall_entry
_syscall_entry:
	call	_syscall
	nop
	rett	%l1			/* return from trap: restores PSR+PC */
	nop

/* Resume a user context saved in struct sysregs. */
	.globl	_resume_user
_resume_user:
	/* %l1 = trap frame assembled by the caller */
	rett	%l1
	nop

/* IRQ0 / clock trap entry. */
	.globl	_irq0_entry
_irq0_entry:
	call	_irq0_handler
	nop
	rett	%l1
	nop

	.section	".note.GNU-stack","",@progbits
