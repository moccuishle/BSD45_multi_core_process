/*
 * pthread.asm - amd64 thread trampoline for libc pthread_create.
 *
 * S438: wait for the creator's gate before calling the start routine.
 * thread_create(2) enters at pthread_tramp with rax = &pstart; pstart is
 * { fn, arg, gate } and on LP64 the gate sits at offset 16.  %rbx is
 * callee-saved, so it survives the pthread_yield() call.
 * 中文：S438 的创建者闸门。thread_create(2) 在 rax 传入 &pstart，LP64 下
 * pstart 为 { fn, arg, gate }，gate 在偏移 16；%rbx 是 callee-saved，
 * 跨 pthread_yield() 调用不会丢。
 */
	.text

	.globl	pthread_tramp
	.type	pthread_tramp,@function
	.align	16
pthread_tramp:
	movq	%rax, %rbx		/* &pstart */
1:	cmpl	$0, 16(%rbx)		/* S438: gate published? */
	jne	2f
	call	pthread_yield		/* not yet: let the creator run */
	jmp	1b
2:	movq	8(%rbx), %rdi		/* arg */
	call	*(%rbx)			/* fn(arg) */
	movl	%eax, %edi
	call	pthread_exit
	ret
	.section	.note.GNU-stack,"",@progbits
