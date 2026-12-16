/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

#ifndef	_SYS_SIGNAL_H_
#define	_SYS_SIGNAL_H_

#if !defined(_ANSI_SOURCE) && !defined(_POSIX_SOURCE)
#define NSIG	32		/* counting 0; could be 33 (mask is 1-32) */
#endif

#include <machine/signal.h>	/* sigcontext; codes for SIGILL, SIGFPE */

#define	SIGHUP	1	/* hangup */
#define	SIGINT	2	/* interrupt */
#define	SIGQUIT	3	/* quit */
#define	SIGILL	4	/* illegal instruction (not reset when caught) */
#ifndef _POSIX_SOURCE
#define	SIGTRAP	5	/* trace trap (not reset when caught) */
#endif
#define	SIGABRT	6	/* abort() */
#ifndef _POSIX_SOURCE
#define	SIGIOT	SIGABRT	/* compatibility */
#define	SIGEMT	7	/* EMT instruction */
#endif
#define	SIGFPE	8	/* floating point exception */
#define	SIGKILL	9	/* kill (cannot be caught or ignored) */
#ifndef _POSIX_SOURCE
#define	SIGBUS	10	/* bus error */
#endif
#define	SIGSEGV	11	/* segmentation violation */
#ifndef _POSIX_SOURCE
#define	SIGSYS	12	/* bad argument to system call */
#endif
#define	SIGPIPE	13	/* write on a pipe with no one to read it */
#define	SIGALRM	14	/* alarm clock */
#define	SIGTERM	15	/* software termination signal from kill */
#ifndef _POSIX_SOURCE
#define	SIGURG	16	/* urgent condition on IO channel */
#endif
#define	SIGSTOP	17	/* sendable stop signal not from tty */
#define	SIGTSTP	18	/* stop signal from tty */
#define	SIGCONT	19	/* continue a stopped process */
#define	SIGCHLD	20	/* to parent on child stop or exit */
#define	SIGTTIN	21	/* to readers pgrp upon background tty read */
#define	SIGTTOU	22	/* like TTIN for output if (tp->t_local&LTOSTOP) */
#ifndef _POSIX_SOURCE
#define	SIGIO	23	/* input/output possible signal */
#define	SIGXCPU	24	/* exceeded CPU time limit */
#define	SIGXFSZ	25	/* exceeded file size limit */
#define	SIGVTALRM 26	/* virtual time alarm */
#define	SIGPROF	27	/* profiling time alarm */
#define SIGWINCH 28	/* window size changes */
#define SIGINFO	29	/* information request */
#endif
#define SIGUSR1 30	/* user defined signal 1 */
#define SIGUSR2 31	/* user defined signal 2 */

#if defined(_ANSI_SOURCE) || defined(__cplusplus)
/*
 * Language spec sez we must list exactly one parameter, even though we
 * actually supply three.  Ugh!
 */
#define	SIG_DFL		(void (*)(int))0
#define	SIG_IGN		(void (*)(int))1
#define	SIG_ERR		(void (*)(int))-1
#else
#define	SIG_DFL		(void (*)())0
#define	SIG_IGN		(void (*)())1
#define	SIG_ERR		(void (*)())-1
#endif

#ifndef _ANSI_SOURCE
typedef unsigned int sigset_t;

/*
 * siginfo_t and SA_SIGINFO: the 4.4BSD-Lite2 definitions, which this tree never
 * had.  Portable code -- SSCLI's PAL exception/signal.c is the reason we need
 * them -- registers three-argument handlers and reads `si_addr' to learn the
 * faulting address; with HAVE_SIGINFO_T 0 PAL degrades the type to `void *'
 * and then fails at `siginfo->si_addr' with "request for member in something
 * not a structure or union".
 * 中文：siginfo_t 与 SA_SIGINFO，取 4.4BSD-Lite2 的定义（本树一直没有）。
 * 需要它的是可移植代码——SSCLI PAL 的 exception/signal.c：它注册三参数处理
 * 函数并读 si_addr 拿故障地址；HAVE_SIGINFO_T 为 0 时 PAL 把类型退化成
 * `void *`，于是 `siginfo->si_addr` 报 "request for member ... in something
 * not a structure or union"。
 *
 * NOTE: the layout of struct sigaction below is byte-for-byte unchanged -- the
 * union replaces a single 4-byte function pointer with a 4-byte union of two
 * function pointers, so the kernel ABI (kernel/include/sys/signal.h) still
 * matches and sigaction(2) keeps working.
 * 中文：下面 struct sigaction 的布局逐字节不变——联合体只是把一个 4 字节函数
 * 指针换成两个 4 字节函数指针的联合体，所以与内核 ABI
 * （kernel/include/sys/signal.h）仍然一致，sigaction(2) 照旧可用。
 */
union sigval {
	int	sival_int;		/* integer value */
	void	*sival_ptr;		/* pointer value */
};

typedef struct __siginfo {
	int	si_signo;		/* signal number */
	int	si_errno;		/* errno association */
	int	si_code;		/* signal code */
	int	si_pid;			/* sending process */
	unsigned int si_uid;		/* sender's ruid */
	int	si_status;		/* exit value */
	void	*si_addr;		/* faulting instruction */
	union sigval si_value;		/* signal value */
	long	si_band;		/* band event for SIGPOLL */
	int	__spare__[7];		/* gimme some slack */
} siginfo_t;

/*
 * Signal vector "template" used in sigaction call.
 */
struct	sigaction {
	union {
		void	(*__sa_handler)(int);
		void	(*__sa_sigaction)(int, siginfo_t *, void *);
	} __sigaction_u;		/* signal handler */
	sigset_t sa_mask;		/* signal mask to apply */
	int	sa_flags;		/* see signal options below */
};
#define	sa_handler	__sigaction_u.__sa_handler
#define	sa_sigaction	__sigaction_u.__sa_sigaction
#ifndef _POSIX_SOURCE
#define SA_ONSTACK	0x0001	/* take signal on signal stack */
#define SA_RESTART	0x0002	/* restart system on signal return */
#define	SA_DISABLE	0x0004	/* disable taking signals on alternate stack */
#ifdef COMPAT_SUNOS
#define	SA_USERTRAMP	0x0100	/* do not bounce off kernel's sigtramp */
#endif
#endif
#define SA_NOCLDSTOP	0x0008	/* do not generate SIGCHLD on child stop */
/*
 * SA_SIGINFO: handler is the three-argument form.  The flag is accepted and
 * stored, but the kernel still delivers the one-argument form (see
 * docs/sscli-port.md, PAL SEH is stage-E work), so no handler should depend on
 * si_addr being filled yet.
 * 中文：SA_SIGINFO 表示三参数处理函数。标志位可被接受并保存，但内核目前仍
 * 按单参数形式投递（见 docs/sscli-port.md，PAL 的 SEH 属阶段 E），所以现在还
 * 没有处理函数能指望 si_addr 真的被填。
 */
#define SA_SIGINFO	0x0040	/* handler takes siginfo_t * */

/*
 * S576/PAL: POSIX si_code values for SIGFPE/SIGILL/SIGSEGV/SIGBUS/SIGTRAP.
 * 4.4BSD only shipped the TRAP_* machine-code aliases (machine/trap.h), but
 * portable C++ runtimes (SSCLI PAL's arch/i386/context.c) switch on the POSIX
 * FPE_* names.  Values follow POSIX/FreeBSD.
 */
#define	FPE_INTDIV	1	/* integer divide by zero */
#define	FPE_INTOVF	2	/* integer overflow */
#define	FPE_FLTDIV	3	/* floating-point divide by zero */
#define	FPE_FLTOVF	4	/* floating-point overflow */
#define	FPE_FLTUND	5	/* floating-point underflow */
#define	FPE_FLTRES	6	/* floating-point inexact result */
#define	FPE_FLTINV	7	/* floating-point invalid operation */
#define	FPE_FLTSUB	8	/* subscript out of range */
#define	ILL_ILLOPC	1	/* illegal opcode */
#define	ILL_ILLOPN	2	/* illegal operand */
#define	ILL_ILLADR	3	/* illegal addressing mode */
#define	ILL_ILLTRP	4	/* illegal trap */
#define	ILL_PRVOPC	5	/* privileged opcode */
#define	ILL_PRVREG	6	/* privileged register */
#define	ILL_COPROC	7	/* coprocessor error */
#define	ILL_BADSTK	8	/* internal stack error */
#define	SEGV_MAPERR	1	/* address not mapped to object */
#define	SEGV_ACCERR	2	/* invalid permissions for mapped object */
#define	BUS_ADRALN	1	/* invalid address alignment */
#define	BUS_ADRERR	2	/* nonexistent physical address */
#define	BUS_OBJERR	3	/* object-specific hardware error */
#define	TRAP_BRKPT	1	/* process breakpoint */
#define	TRAP_TRACE	2	/* process trace trap */
#define	SI_USER		0		/* sent by kill, sigsend, raise */
#define	SI_QUEUE	-1		/* sent by sigqueue */
#define	SI_TIMER	-2		/* timer expiration */
#define	SI_ASYNCIO	-3		/* I/O completed */
#define	SI_MESGQ	-4		/* message queue state change */
#define	SI_KERNEL	0x80		/* sent by the kernel (portable name) */

/*
 * Flags for sigprocmask:
 */
#define	SIG_BLOCK	1	/* block specified signal set */
#define	SIG_UNBLOCK	2	/* unblock specified signal set */
#define	SIG_SETMASK	3	/* set specified signal set */

#if !defined(_ANSI_SOURCE) && !defined(_POSIX_SOURCE)
#ifndef KERNEL
#include <sys/cdefs.h>
#endif
typedef	void (*sig_t) __P((int));	/* type of signal function */

/*
 * Structure used in sigaltstack call.
 */
struct	sigaltstack {
	char	*ss_base;		/* signal stack base */
	int	ss_size;		/* signal stack length */
	int	ss_flags;		/* SA_DISABLE and/or SA_ONSTACK */
};
#define	MINSIGSTKSZ	8192			/* minimum allowable stack */
#define	SIGSTKSZ	(MINSIGSTKSZ + 32768)	/* recommended stack size */

/*
 * 4.3 compatibility:
 * Signal vector "template" used in sigvec call.
 */
struct	sigvec {
	void	(*sv_handler)(int);	/* signal handler */
	int	sv_mask;		/* signal mask to apply */
	int	sv_flags;		/* see signal options below */
};

#define SV_ONSTACK	SA_ONSTACK
#define SV_INTERRUPT	SA_RESTART	/* same bit, opposite sense */
#define sv_onstack sv_flags	/* isn't compatibility wonderful! */

/*
 * Structure used in sigstack call.
 */
struct	sigstack {
	char	*ss_sp;			/* signal stack pointer */
	int	ss_onstack;		/* current status */
};

/*
 * Macro for converting signal number to a mask suitable for
 * sigblock().
 */
#define sigmask(m)	(1 << ((m)-1))

#define	BADSIG		SIG_ERR

#endif	/* !_POSIX_SOURCE */
#endif	/* !_ANSI_SOURCE */

/*
 * For historical reasons; programs expect signal's return value to be
 * defined by <sys/signal.h>.
 */
__BEGIN_DECLS
void	(*signal __P((int, void (*) __P((int))))) __P((int));
__END_DECLS
#endif	/* !_SYS_SIGNAL_H_ */
