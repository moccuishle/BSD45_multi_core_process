/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * kswitch.s - cooperative kernel context switch (S21), AMD64 version.
 *
 *	void kswitch(unsigned long *old_rsp, unsigned long new_rsp);
 *
 * Same ABI as the i386 twin: save the callee-saved registers on the current
 * kernel stack, store the resulting stack pointer in *old_rsp, switch to
 * new_rsp and pop the saved registers there.  Symbols carry a leading
 * underscore because the C side is compiled with -fleading-underscore (see
 * tools-find.sh), exactly like the i386 ELF build.
 *
 * System V AMD64 passes the two arguments in RDI/RSI.  RBX, RBP and R12-R15
 * are callee-saved; those are the registers preserved across a switch.
 */
	.text

	.globl	_kswitch
	.type	_kswitch,@function
	.align	16
_kswitch:
	pushq	%rbp
	pushq	%rbx
	pushq	%r12
	pushq	%r13
	pushq	%r14
	pushq	%r15
	movq	%rdi, %rax		/* old_rsp */
	movq	%rsi, %rdx		/* new_rsp */
	movq	%rsp, (%rax)
	movq	%rdx, %rsp
	popq	%r15
	popq	%r14
	popq	%r13
	popq	%r12
	popq	%rbx
	popq	%rbp
	ret
	.size	_kswitch,.-_kswitch
	.section	.note.GNU-stack,"",@progbits
