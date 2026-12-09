/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

#ifndef	_SYS_SIGNALVAR_H_		/* tmp for user.h */
#define	_SYS_SIGNALVAR_H_

/*
 * Kernel signal definitions and data structures,
 * not exported to user programs.
 */

/*
 * Process signal actions and state, needed only within the process
 * (not necessarily resident).
 */
/* 作用：进程信号处理动作、掩码与信号栈配置 */
struct	sigacts {
	/* sig_t/ps_sigact/NSIG：信号编号：t；处理器状态字：sigact；系统接口定义字段 NSIG（类型 sig_t） */
	sig_t	ps_sigact[NSIG];	/* disposition of signals */
	/* sigset_t/ps_catchmask/NSIG：系统接口定义字段 sigset_t（类型
	 * sigset_t）；处理器状态字：catchmask；系统接口定义字段 NSIG（类型 sigset_t）
	 */
	sigset_t ps_catchmask[NSIG];	/* signals to be blocked */
	/* sigset_t/ps_sigonstack：系统接口定义字段 sigset_t（类型 sigset_t）；处理器状态字：sigonstack */
	sigset_t ps_sigonstack;		/* signals to take on sigstack */
	/* sigset_t/ps_sigintr：系统接口定义字段 sigset_t（类型 sigset_t）；处理器状态字：sigintr */
	sigset_t ps_sigintr;		/* signals that interrupt syscalls */
	/* sigset_t/ps_oldmask：系统接口定义字段 sigset_t（类型 sigset_t）；处理器状态字：oldmask */
	sigset_t ps_oldmask;		/* saved mask from before sigpause */
	/* ps_flags：处理器状态字：标志位集合 */
	int	ps_flags;		/* signal flags, below */
	/* sigaltstack/ps_sigstk：系统接口定义字段 sigaltstack（类型 struct）；处理器状态字：sigstk */
	struct	sigaltstack ps_sigstk;	/* sp & on stack state variable */
	/* ps_sig：处理器状态字：信号编号 */
	int	ps_sig;			/* for core dump/debugger XXX */
	/* ps_code：处理器状态字：code */
	long	ps_code;		/* for core dump/debugger XXX */
	/* ps_addr：处理器状态字：地址 */
	long	ps_addr;		/* for core dump/debugger XXX */
	/* sigset_t/ps_usertramp：系统接口定义字段 sigset_t（类型 sigset_t）；处理器状态字：usertramp */
	sigset_t ps_usertramp;		/* SunOS compat; libc sigtramp XXX */
};

/* signal flags */
#define	SAS_OLDMASK	0x01		/* need to restore mask before pause */
#define	SAS_ALTSTACK	0x02		/* have alternate signal stack */

/* additional signal action values, used only temporarily/internally */
#define	SIG_CATCH	(void (*)())2
#define	SIG_HOLD	(void (*)())3

/*
 * get signal action for process and signal; currently only for current process
 */
#define SIGACTION(p, sig)	(p->p_sigacts->ps_sigact[(sig)])

/*
 * Determine signal that should be delivered to process p, the current
 * process, 0 if none.  If there is a pending stop signal with default
 * action, the process stops in issignal().
 */
#define	CURSIG(p)							\
	(((p)->p_siglist == 0 ||					\
	    ((p)->p_flag & P_TRACED) == 0 &&				\
	    ((p)->p_siglist & ~(p)->p_sigmask) == 0) ?			\
	    0 : issignal(p))

/*
 * Clear a pending signal from a process.
 */
#define	CLRSIG(p, sig)	{ (p)->p_siglist &= ~sigmask(sig); }

/*
 * Signal properties and actions.
 * The array below categorizes the signals and their default actions
 * according to the following properties:
 */
#define	SA_KILL		0x01		/* terminates process by default */
#define	SA_CORE		0x02		/* ditto and coredumps */
#define	SA_STOP		0x04		/* suspend process */
#define	SA_TTYSTOP	0x08		/* ditto, from tty */
#define	SA_IGNORE	0x10		/* ignore by default */
#define	SA_CONT		0x20		/* continue if suspended */
#define	SA_CANTMASK	0x40		/* non-maskable, catchable */

#ifdef	SIGPROP
int sigprop[NSIG + 1] = {
	0,			/* unused */
	SA_KILL,		/* SIGHUP */
	SA_KILL,		/* SIGINT */
	SA_KILL|SA_CORE,	/* SIGQUIT */
	SA_KILL|SA_CORE,	/* SIGILL */
	SA_KILL|SA_CORE,	/* SIGTRAP */
	SA_KILL|SA_CORE,	/* SIGABRT */
	SA_KILL|SA_CORE,	/* SIGEMT */
	SA_KILL|SA_CORE,	/* SIGFPE */
	SA_KILL,		/* SIGKILL */
	SA_KILL|SA_CORE,	/* SIGBUS */
	SA_KILL|SA_CORE,	/* SIGSEGV */
	SA_KILL|SA_CORE,	/* SIGSYS */
	SA_KILL,		/* SIGPIPE */
	SA_KILL,		/* SIGALRM */
	SA_KILL,		/* SIGTERM */
	SA_IGNORE,		/* SIGURG */
	SA_STOP,		/* SIGSTOP */
	SA_STOP|SA_TTYSTOP,	/* SIGTSTP */
	SA_IGNORE|SA_CONT,	/* SIGCONT */
	SA_IGNORE,		/* SIGCHLD */
	SA_STOP|SA_TTYSTOP,	/* SIGTTIN */
	SA_STOP|SA_TTYSTOP,	/* SIGTTOU */
	SA_IGNORE,		/* SIGIO */
	SA_KILL,		/* SIGXCPU */
	SA_KILL,		/* SIGXFSZ */
	SA_KILL,		/* SIGVTALRM */
	SA_KILL,		/* SIGPROF */
	SA_IGNORE,		/* SIGWINCH  */
	SA_IGNORE,		/* SIGINFO */
	SA_KILL,		/* SIGUSR1 */
	SA_KILL,		/* SIGUSR2 */
};

#define	contsigmask	(sigmask(SIGCONT))
#define	stopsigmask	(sigmask(SIGSTOP) | sigmask(SIGTSTP) | \
			    sigmask(SIGTTIN) | sigmask(SIGTTOU))

#endif /* SIGPROP */

#define	sigcantmask	(sigmask(SIGKILL) | sigmask(SIGSTOP))

#ifdef KERNEL
/*
 * Machine-independent functions:
 */
int	coredump __P((struct process *p));
void	execsigs __P((struct process *p));
void	gsignal __P((int pgid, int sig));
int	issignal __P((struct process *p));
void	pgsignal __P((struct pgrp *pgrp, int sig, int checkctty));
void	postsig __P((int sig));
void	psignal __P((struct process *p, int sig));
void	setsigvec __P((struct process *p, int signum, struct sigaction *sa));
void	sigexit __P((struct process *p, int signum));
void	siginit __P((struct process *p));
void	trapsignal __P((struct process *p, int sig, u_long code));

/*
 * Machine-dependent functions:
 */
void	sendsig __P((sig_t action, int sig, int returnmask, u_long code));
#endif	/* KERNEL */
#endif	/* !_SYS_SIGNALVAR_H_ */
