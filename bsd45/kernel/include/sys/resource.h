/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

#ifndef _SYS_RESOURCE_H_
#define	_SYS_RESOURCE_H_

/*
 * Process priority specifications to get/setpriority.
 */
#define	PRIO_MIN	-20
#define	PRIO_MAX	20

#define	PRIO_PROCESS	0
#define	PRIO_PGRP	1
#define	PRIO_USER	2

/*
 * Resource utilization information.
 */

#define	RUSAGE_SELF	0
#define	RUSAGE_CHILDREN	-1

/* 作用：资源使用统计（时间、内存、I/O 等） */
struct	rusage {
	/* timeval/ru_utime：系统接口定义字段 timeval（类型 struct）；系统接口定义字段 ru_utime（类型 struct） */
	struct timeval ru_utime;	/* user time used */
	/* timeval/ru_stime：系统接口定义字段 timeval（类型 struct）；系统接口定义字段 ru_stime（类型 struct） */
	struct timeval ru_stime;	/* system time used */
	/* ru_maxrss：系统接口定义字段 ru_maxrss（类型 long） */
	long	ru_maxrss;		/* max resident set size */
#define	ru_first	ru_ixrss
	long	ru_ixrss;		/* integral shared memory size */
	/* ru_idrss：系统接口定义字段 ru_idrss（类型 long） */
	long	ru_idrss;		/* integral unshared data " */
	/* ru_isrss：系统接口定义字段 ru_isrss（类型 long） */
	long	ru_isrss;		/* integral unshared stack " */
	/* ru_minflt：系统接口定义字段 ru_minflt（类型 long） */
	long	ru_minflt;		/* page reclaims */
	/* ru_majflt：系统接口定义字段 ru_majflt（类型 long） */
	long	ru_majflt;		/* page faults */
	/* ru_nswap：系统接口定义字段 ru_nswap（类型 long） */
	long	ru_nswap;		/* swaps */
	/* ru_inblock：系统接口定义字段 ru_inblock（类型 long） */
	long	ru_inblock;		/* block input operations */
	/* ru_oublock：系统接口定义字段 ru_oublock（类型 long） */
	long	ru_oublock;		/* block output operations */
	/* ru_msgsnd：系统接口定义字段 ru_msgsnd（类型 long） */
	long	ru_msgsnd;		/* messages sent */
	/* ru_msgrcv：系统接口定义字段 ru_msgrcv（类型 long） */
	long	ru_msgrcv;		/* messages received */
	/* ru_nsignals：系统接口定义字段 ru_nsignals（类型 long） */
	long	ru_nsignals;		/* signals received */
	/* ru_nvcsw：系统接口定义字段 ru_nvcsw（类型 long） */
	long	ru_nvcsw;		/* voluntary context switches */
	/* ru_nivcsw：系统接口定义字段 ru_nivcsw（类型 long） */
	long	ru_nivcsw;		/* involuntary " */
#define	ru_last		ru_nivcsw
};

/*
 * Resource limits
 */
#define	RLIMIT_CPU	0		/* cpu time in milliseconds */
#define	RLIMIT_FSIZE	1		/* maximum file size */
#define	RLIMIT_DATA	2		/* data size */
#define	RLIMIT_STACK	3		/* stack size */
#define	RLIMIT_CORE	4		/* core file size */
#define	RLIMIT_RSS	5		/* resident set size */
#define	RLIMIT_MEMLOCK	6		/* locked-in-memory address space */
#define	RLIMIT_NPROC	7		/* number of processes */
#define	RLIMIT_NOFILE	8		/* number of open files */

#define	RLIM_NLIMITS	9		/* number of resource limits */

#define	RLIM_INFINITY	(((u_quad_t)1 << 63) - 1)

/* 作用：系统接口定义中使用的 orlimit 结构，字段含义见各成员注释 */
struct orlimit {
	/* int32_t/rlim_cur：系统接口定义字段 int32_t（类型 int32_t）；rlim：当前值 */
	int32_t	rlim_cur;		/* current (soft) limit */
	/* int32_t/rlim_max：系统接口定义字段 int32_t（类型 int32_t）；rlim：最大值 */
	int32_t	rlim_max;		/* maximum value for rlim_cur */
};

/* 作用：资源限制（软/硬上限） */
struct rlimit {
	/* quad_t/rlim_cur：系统接口定义字段 quad_t（类型 quad_t）；rlim：当前值 */
	quad_t	rlim_cur;		/* current (soft) limit */
	/* quad_t/rlim_max：系统接口定义字段 quad_t（类型 quad_t）；rlim：最大值 */
	quad_t	rlim_max;		/* maximum value for rlim_cur */
};

/* Load average structure. */
/* 作用：系统平均负载 */
struct loadavg {
	/* fixpt_t/ldavg：系统接口定义字段 fixpt_t（类型 fixpt_t）；系统接口定义字段 ldavg（类型 fixpt_t） */
	fixpt_t	ldavg[3];
	/* fscale：系统接口定义字段 fscale（类型 long） */
	long	fscale;
};

#ifdef KERNEL
extern struct loadavg averunnable;

#else
#include <sys/cdefs.h>

__BEGIN_DECLS
int	getpriority __P((int, int));
int	getrlimit __P((int, struct rlimit *));
int	getrusage __P((int, struct rusage *));
int	setpriority __P((int, int, int));
int	setrlimit __P((int, const struct rlimit *));
__END_DECLS

#endif	/* KERNEL */
#endif	/* !_SYS_RESOURCE_H_ */
