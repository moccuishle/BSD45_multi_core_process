/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * operations to ktrace system call  (KTROP(op))
 */
#define KTROP_SET		0	/* set trace points */
#define KTROP_CLEAR		1	/* clear trace points */
#define KTROP_CLEARFILE		2	/* stop all tracing to file */
#define	KTROP(o)		((o)&3)	/* macro to extract operation */
/*
 * flags (ORed in with operation)
 */
#define KTRFLAG_DESCEND		4	/* perform op on all children too */

/*
 * ktrace record header
 */
/* 作用：ktr_header 的数据首部，定义报文/记录头部的字段布局 */
struct ktr_header {
	/* ktr_len：内核跟踪：数据长度（字节） */
	int	ktr_len;		/* length of buf */
	/* ktr_type：内核跟踪：类型 */
	short	ktr_type;		/* trace record type */
	/* pid_t/ktr_pid：进程 ID：t；内核跟踪：进程 ID */
	pid_t	ktr_pid;		/* process id */
	/* ktr_comm/MAXCOMLEN：内核跟踪：comm；系统接口定义字段 MAXCOMLEN（类型 char） */
	char	ktr_comm[MAXCOMLEN+1];	/* command name */
	/* timeval/ktr_time：系统接口定义字段 timeval（类型 struct）；内核跟踪：时间戳 */
	struct	timeval ktr_time;	/* timestamp */
	/* caddr_t/ktr_buf：系统接口定义字段 caddr_t（类型 caddr_t）；内核跟踪：数据缓冲区 */
	caddr_t	ktr_buf;
};

/*
 * Test for kernel trace point
 */
#define KTRPOINT(p, type)	\
	(((p)->p_traceflag & ((1<<(type))|KTRFAC_ACTIVE)) == (1<<(type)))

/*
 * ktrace record types
 */

/*
 * KTR_SYSCALL - system call record
 */
#define KTR_SYSCALL	1
/* 作用：内核跟踪（ktrace）记录：syscall */
struct ktr_syscall {
	/* ktr_code：内核跟踪：code */
	int	ktr_code;		/* syscall number */
	/* ktr_argsize：内核跟踪：argsize */
	int	ktr_argsize;		/* size of arguments */
	/*
	 * followed by ktr_argsize/sizeof(register_t) 'register_t's
	 */
};

/*
 * KTR_SYSRET - return from system call record
 */
#define KTR_SYSRET	2
/* 作用：内核跟踪（ktrace）记录：sysret */
struct ktr_sysret {
	/* ktr_code：内核跟踪：code */
	short	ktr_code;
	/* ktr_eosys：内核跟踪：eosys */
	short	ktr_eosys;
	/* ktr_error：内核跟踪：错误码 */
	int	ktr_error;
	/* ktr_retval：内核跟踪：retval */
	int	ktr_retval;
};

/*
 * KTR_NAMEI - namei record
 */
#define KTR_NAMEI	3
	/* record contains pathname */

/*
 * KTR_GENIO - trace generic process i/o
 */
#define KTR_GENIO	4
/* 作用：内核跟踪（ktrace）记录：genio */
struct ktr_genio {
	/* ktr_fd：内核跟踪：文件描述符 */
	int	ktr_fd;
	/* uio_rw/ktr_rw：系统接口定义字段 uio_rw（类型 enum）；内核跟踪：rw */
	enum	uio_rw ktr_rw;
	/*
	 * followed by data successfully read/written
	 */
};

/*
 * KTR_PSIG - trace processed signal
 */
#define	KTR_PSIG	5
/* 作用：内核跟踪（ktrace）记录：psig */
struct ktr_psig {
	/* signo：信号编号 */
	int	signo;
	/* sig_t/action：信号编号：t；系统接口定义字段 action（类型 sig_t） */
	sig_t	action;
	/* mask：位掩码 */
	int	mask;
	/* code：系统接口定义字段 code（类型 int） */
	int	code;
};

/*
 * KTR_CSW - trace context switches
 */
#define KTR_CSW		6
/* 作用：内核跟踪（ktrace）记录：csw */
struct ktr_csw {
	/* out：系统接口定义字段 out（类型 int） */
	int	out;	/* 1 if switch out, 0 if switch in */
	/* user：系统接口定义字段 user（类型 int） */
	int	user;	/* 1 if usermode (ivcsw), 0 if kernel (vcsw) */
};

/*
 * kernel trace points (in p_traceflag)
 */
#define KTRFAC_MASK	0x00ffffff
#define KTRFAC_SYSCALL	(1<<KTR_SYSCALL)
#define KTRFAC_SYSRET	(1<<KTR_SYSRET)
#define KTRFAC_NAMEI	(1<<KTR_NAMEI)
#define KTRFAC_GENIO	(1<<KTR_GENIO)
#define	KTRFAC_PSIG	(1<<KTR_PSIG)
#define KTRFAC_CSW	(1<<KTR_CSW)
/*
 * trace flags (also in p_traceflags)
 */
#define KTRFAC_ROOT	0x80000000	/* root set this trace */
#define KTRFAC_INHERIT	0x40000000	/* pass trace flags to children */
#define KTRFAC_ACTIVE	0x20000000	/* ktrace logging in progress, ignore */

#ifndef	KERNEL

#include <sys/cdefs.h>

__BEGIN_DECLS
int	ktrace __P((const char *, int, int, pid_t));
__END_DECLS

#endif	/* !KERNEL */
