/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * pthread.asm - i386 thread trampoline for libc pthread_create.
 *
 * S438: wait for the creator's gate before calling the start routine.
 * thread_create(2) queues the TCB inside the syscall, and the syscall-exit
 * safe point can dispatch it before pthread_create() returns to user mode -
 * at which point tids[i] has not been published yet.  A short-lived worker
 * then finished, called pthread_exit() with a tid nobody knew, left done[i]
 * clear for ever and pthread_join() spun on it.  pstart.gate (offset 8) is
 * set by the creator right after tids[i]; until then the worker yields.
 * %ebx is callee-saved, so it survives the pthread_yield() call.
 * 中文：调用用户函数之前先等创建者的闸门。thread_create(2) 在系统调用内部就
 * 把 TCB 挂上队列，出口安全点可能在 pthread_create() 返回用户态之前就派发它
 * ——那时 tids[i] 还没发布。短命的 worker 于是带着没人认识的 tid 调
 * pthread_exit()，done[i] 永远不置位，pthread_join() 就死等。pstart.gate
 * （偏移 8）由创建者在写完 tids[i] 后置 1，之前 worker 主动让出。
 * %ebx 是 callee-saved，跨 pthread_yield() 调用不会丢。
 */
	.text

	.globl	_pthread_tramp
	.align	4
_pthread_tramp:
	movl	%eax, %ebx		/* &pstart (callee-saved) */
1:	cmpl	$0, 8(%ebx)		/* S438: gate published? */
	jne	2f
	call	_pthread_yield		/* not yet: let the creator run */
	jmp	1b
2:	pushl	4(%ebx)			/* arg */
	call	*(%ebx)			/* fn(arg) */
	pushl	%eax
	call	_pthread_exit
	addl	$4, %esp
	ret
