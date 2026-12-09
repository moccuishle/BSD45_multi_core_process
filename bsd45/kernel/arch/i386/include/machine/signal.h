/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * Machine-dependent signal definitions
 */

typedef int sig_atomic_t;

#if !defined(_POSIX_SOURCE) && !defined(_ANSI_SOURCE)
#include <machine/trap.h>	/* codes for SIGILL, SIGFPE */

/*
 * Information pushed on stack when a signal is delivered.
 * This is used by the kernel to restore state following
 * execution of the signal handler.  It is also made available
 * to the handler to allow it to restore state properly if
 * a non-standard exit is performed.
 */
/* 作用：信号上下文，保存被信号中断时的寄存器与信号掩码，供信号处理返回时恢复现场 */
struct	sigcontext {
	/* sc_onstack：信号上下文：使用备用信号栈 */
	int	sc_onstack;	/* sigstack state to restore */
	/* sc_mask：信号上下文：位掩码 */
	int	sc_mask;	/* signal mask to restore */
	/* sc_sp：信号上下文：栈指针 */
	int	sc_sp;		/* sp to restore */
	/* sc_fp：保存的浮点状态指针 */
	int	sc_fp;		/* fp to restore */
	/* sc_ap：保存的参数指针 */
	int	sc_ap;		/* ap to restore */
	/* sc_pc：信号上下文：程序计数器 */
	int	sc_pc;		/* pc to restore */
	/* sc_ps：信号上下文：处理器状态字 */
	int	sc_ps;		/* psl to restore */
};
#endif
