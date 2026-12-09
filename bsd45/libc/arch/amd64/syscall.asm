/*
 * syscall.asm - AMD64 int 0x80 stubs for libc.
 *
 * C calls __syscallN(n, a, b, c, d) with the SysV argument registers
 * (rdi rsi rdx rcx r8 r9).  The kernel's int 0x80 ABI reads
 *	eax = call number, edi = arg1, esi = arg2, edx = arg3,
 *	ecx = arg4, ebx = arg5
 * so each stub permutes the registers in place.  movl zero-extends, which
 * is what a 32-bit user address space wants.
 * 中文：C 侧按 SysV 传参（rdi rsi rdx rcx r8 r9），内核 int 0x80 ABI 读
 * eax=号、edi/esi/edx/ecx/ebx=参数，故各桩就地重排寄存器；movl 零扩展到
 * 64 位，正符合 4GB 以内的用户地址空间。
 */
	.text

	.globl	__syscall0
	.type	__syscall0,@function
	.align	16
__syscall0:
	movl	%edi, %eax
	int	$0x80
	ret

	.globl	__syscall1
	.type	__syscall1,@function
	.align	16
__syscall1:
	movl	%edi, %eax		/* n */
	movl	%esi, %edi		/* a */
	int	$0x80
	ret

	.globl	__syscall2
	.type	__syscall2,@function
	.align	16
__syscall2:
	movl	%edi, %eax		/* n */
	movl	%esi, %edi		/* a */
	movl	%edx, %esi		/* b */
	int	$0x80
	ret

	.globl	__syscall3
	.type	__syscall3,@function
	.align	16
__syscall3:
	movl	%edi, %eax		/* n */
	movl	%esi, %edi		/* a */
	movl	%edx, %esi		/* b */
	movl	%ecx, %edx		/* c */
	int	$0x80
	ret

	.globl	__syscall4
	.type	__syscall4,@function
	.align	16
__syscall4:
	movl	%edi, %eax		/* n */
	movl	%esi, %edi		/* a */
	movl	%edx, %esi		/* b */
	movl	%ecx, %edx		/* c */
	movl	%r8d, %ecx		/* d */
	int	$0x80
	ret

	.globl	__syscall5
	.type	__syscall5,@function
	.align	16
__syscall5:
	pushq	%rbx
	movl	%edi, %eax		/* n */
	movl	%esi, %edi		/* a */
	movl	%edx, %esi		/* b */
	movl	%ecx, %edx		/* c */
	movl	%r8d, %ecx		/* d */
	movl	%r9d, %ebx		/* e */
	int	$0x80
	popq	%rbx
	ret
	.section	.note.GNU-stack,"",@progbits
