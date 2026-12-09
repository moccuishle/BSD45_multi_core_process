/*
 * jmp.s - setjmp/longjmp for the amd64 ELF userland.
 *
 * jmp_buf is int[16] (64 bytes) on this port:
 *	0 %rbx   8 %rbp   16 %r12  24 %r13  32 %r14  40 %r15
 *	48 %rsp  56 return address
 * The 4.4BSD version also saved the signal mask; this kernel has no
 * signals, so the save/restore calls are dropped.
 * 中文：jmp_buf 在本端口是 int[16]（64 字节）：依次保存 rbx/rbp/r12-r15、
 * rsp 与返回地址。4.4BSD 还会保存信号掩码，本内核没有信号，故省略。
 */
	.text

	.globl	_setjmp
	.globl	__setjmp
	.type	_setjmp,@function
	.align	16
_setjmp:
__setjmp:
	movq	%rdi, %rax		/* jmp_buf * */
	movq	%rbx, 0(%rax)
	movq	%rbp, 8(%rax)
	movq	%r12, 16(%rax)
	movq	%r13, 24(%rax)
	movq	%r14, 32(%rax)
	movq	%r15, 40(%rax)
	leaq	8(%rsp), %rcx		/* rsp after ret */
	movq	%rcx, 48(%rax)
	movq	(%rsp), %rcx		/* return address */
	movq	%rcx, 56(%rax)
	xorl	%eax, %eax
	ret

	.globl	_longjmp
	.globl	__longjmp
	.type	_longjmp,@function
	.align	16
_longjmp:
__longjmp:
	movl	%esi, %eax		/* value; 0 becomes 1 */
	testl	%eax, %eax
	jne	1f
	movl	$1, %eax
1:	movq	0(%rdi), %rbx
	movq	8(%rdi), %rbp
	movq	16(%rdi), %r12
	movq	24(%rdi), %r13
	movq	32(%rdi), %r14
	movq	40(%rdi), %r15
	movq	56(%rdi), %rcx		/* return address */
	movq	48(%rdi), %rsp
	jmp	*%rcx
	.section	.note.GNU-stack,"",@progbits
