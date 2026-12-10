/* @(#) signal.h 1.7 2/16/87 11:02:30 */
/*ident	"@(#)cfront:incl/signal.h	1.7"*/

#ifndef SIGNALH
#define SIGNALH


/* @(#)signal.h	$Revision: 1.13 $ */
/* $Date: 88/01/26 13:27:24 $ */

#ifndef	NSIG
#define NSIG	32
#define MAXSIG	32	/* (Sys V) size of u_signal[], NSIG-1 <= MAXSIG*/
			/* MAXSIG is larger than we need now. */
			/* In the future, we can add more signal */
			/* number without changing user.h */

#define	SIGHUP	1	/* hangup */
#define	SIGINT	2	/* interrupt */
#define	SIGQUIT	3	/* quit */
#define	SIGILL	4	/* illegal instruction (not reset when caught) */
#if	vax
#define	    ILL_RESAD_FAULT	0x0	/* reserved addressing fault */
#define	    ILL_PRIVIN_FAULT	0x1	/* privileged instruction fault */
#define	    ILL_RESOP_FAULT	0x2	/* reserved operand fault */
/* CHME, CHMS, CHMU are not yet given back to users reasonably */
#endif	vax
#define	SIGTRAP	5	/* trace trap (not reset when caught) */
#define	SIGIOT	6	/* IOT instruction */
#define	SIGABRT	6	/* used by abort, replace SIGIOT in the  future */
#define	SIGEMT	7	/* EMT instruction */
#define	SIGFPE	8	/* floating point exception */
#if	vax
#define	    FPE_INTOVF_TRAP	0x1	/* integer overflow */
#define	    FPE_INTDIV_TRAP	0x2	/* integer divide by zero */
#define	    FPE_FLTOVF_TRAP	0x3	/* floating overflow */
#define	    FPE_FLTDIV_TRAP	0x4	/* floating/decimal divide by zero */
#define	    FPE_FLTUND_TRAP	0x5	/* floating underflow */
#define	    FPE_DECOVF_TRAP	0x6	/* decimal overflow */
#define	    FPE_SUBRNG_TRAP	0x7	/* subscript out of range */
#define	    FPE_FLTOVF_FAULT	0x8	/* floating overflow fault */
#define	    FPE_FLTDIV_FAULT	0x9	/* divide by zero floating fault */
#define	    FPE_FLTUND_FAULT	0xa	/* floating underflow fault */
#endif	vax
#if	pyr
/* Pyramid 90x hardware is different, hence different names */
#define     FPE_INTOVF_EXC	0x0	/* integer overflow */
#define     FPE_INTDIV_EXC	0x1	/* integer divide by zero */
#define     FPE_FLTDIV_EXC	0x2	/* floating division by zero */
#define     FPE_FLTOVF_EXC	0x3	/* floating overflow */
#define     FPE_FLTUND_EXC	0x4	/* floating underflow */
#define     FPE_FLTINVALID_EXC	0x5	/* floating invalid operand */
#define     FPE_FLTINEXACT_EXC	0x6	/* floating inexact result */
#endif	pyr
#define	SIGKILL	9	/* kill (cannot be caught or ignored) */
#define	SIGBUS	10	/* bus error */
#define	SIGSEGV	11	/* segmentation violation */
#define	SIGSYS	12	/* bad argument to system call */
#define	SIGPIPE	13	/* write on a pipe with no one to read it */
#define	SIGALRM	14	/* alarm clock */
#define	SIGTERM	15	/* software termination signal from kill */

#define	SIGUSR1	28	/* user defined signal 1 */
#define	SIGUSR2	29	/* user defined signal 2 */
#define	SIGPWR	30	/* power-fail restart */

/* 4 BSD unique signals */
#define	SIGURG	16	/* urgent condition on IO channel */
#define	SIGSTOP	17	/* sendable stop signal not from tty */
#define	SIGTSTP	18	/* stop signal from tty */
#define	SIGCONT	19	/* continue a stopped process */
#define	SIGCHLD	20	/* to parent on child stop or exit */
#define	SIGTTIN	21	/* to readers pgrp upon background tty read */
#define	SIGTTOU	22	/* like TTIN for output if (tp->t_local&LTOSTOP) */
#define	SIGIO	23	/* input/output possible signal */
#define	SIGXCPU	24	/* exceeded CPU time limit */
#define	SIGXFSZ	25	/* exceeded file size limit */
#define	SIGVTALRM 26	/* virtual time alarm */
#define	SIGPROF	27	/* profiling time alarm */
#define	SIGLOST SIGURG	/* resource lost (eg. record-lock lost) w/ code arg */
#define SIGWINCH 31	/* window changed */

/* System V unique signals */

#define SIGCLD  SIGCHLD /* system V: death of a child */
#define SIGWIND SIGWINCH
#define SIGPOLL SIGIO

/*
 * Signal vector "template" used in sigvec call.
 */
struct	sigvec {
	int	(*sv_handler)();	/* signal handler */
	int	sv_mask;		/* signal mask to apply */
	int	sv_onstack;		/* if non-zero, take on signal stack */
};

/*
 * Structure used in sigstack call.
 */
struct	sigstack {
	char	*ss_sp;			/* signal stack pointer */
	int	ss_onstack;		/* current status */
};

/*
 * Information placed in third argument to a signal when delivered.
 * This is used by the kernel to restore state following
 * execution of the signal handler.  It is also made available
 * to the handler to allow it to properly restore state if
 * a non-standard exit is performed.
 */
struct	sigcontext {
	int	sc_onstack;		/* sigstack state to restore */
	int	sc_mask;		/* signal mask to restore */
	int	sc_sp;			/* sp to restore */
	int	sc_pc;			/* pc to restore */
	int	sc_ps;			/* psl to restore */
#if	pyr
	int	sc_csp;			/* control stack base to restore */
	union	sc_value {
		float	sc_float;	/* float value from fpe */
		double	sc_double;	/* double value from fpe */
	} *sc_value ;
	int	sc_cfp;			/* cfp to restore */
#endif	pyr
};

#define	BADSIG		(void (*)())-1
#define	SIG_DFL		(void (*)())0
#define	SIG_IGN		(void (*)())1
#define	SIG_CATCH	(void (*)())2
#define	SIG_HOLD	(void (*)())3

#define	SIG_ERR		BADSIG		/* att compatibility */
#endif

/* The following definitions are only used by kernel */
#ifdef KERNEL
#define SIGNO_MASK	0xff
#define SIGDEFER	0x100
#define SIGHOLD		0x200
#define SIGRELSE	0x400
#define SIGIGNORE	0x800
#define SIGPAUSE	0x1000
#endif

/*
 * Macro for converting signal number to a mask suitable for
 * sigblock().
 */
#define sigmask(m)	(1 << ((m)-1))
typedef int (*SIG_PF) (...);

extern SIG_PF signal(int, SIG_PF);
extern SIG_PF sigset(int, SIG_PF);
extern SIG_PF ssignal(int, SIG_PF);

extern int gsignal (int);
extern int kill (int, int);

#endif

