/*
 * crt0.s - C runtime start-up for BSD45-ELF-amd64 user programs.
 *
 * The kernel enters the image with the SysV initial stack
 *	argc, argv[0..argc-1], NULL, envp[0..], NULL, strings...
 * in 8-byte slots and with RSP 16-byte aligned.
 * 中文：内核按 SysV 初始栈进入：8 字节槽的 argc/argv/envp，RSP 16 字节对齐。
 */
	.text
	.globl	_start
	.type	_start,@function
	.align	16
_start:
	/* __progname = basename(argv[0]); err(3) prints it as the prefix. */
	movq	8(%rsp), %rdi		/* argv[0] */
	call	__bsd45_setprogname

	movq	(%rsp), %rdi		/* argc */
	leaq	8(%rsp), %rsi		/* argv */
	leaq	16(%rsp,%rdi,8), %rdx	/* envp = rsp + 8 + 8*(argc+1) */
	movq	%rdx, environ(%rip)
	/*
	 * The C ABI wants RSP % 16 == 0 at the call instruction; RSP is
	 * 16-byte aligned here, so pad by 8 before pushing three 8-byte
	 * arguments (8 + 24 == 32).
	 * 中文：调用点要求 RSP % 16 == 0；入口已 16 字节对齐，先补 8 再压三个
	 * 8 字节实参（8 + 24 == 32）。
	 */
	subq	$8, %rsp
	pushq	%rdx			/* envp */
	pushq	%rsi			/* argv */
	pushq	%rdi			/* argc */
	call	main
	movl	%eax, %edi
	call	exit
1:	jmp	1b
	.size	_start,.-_start
	.section	.note.GNU-stack,"",@progbits
