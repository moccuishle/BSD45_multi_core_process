/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

#ifndef	_SYS_RESOURCEVAR_H_
#define	_SYS_RESOURCEVAR_H_

/*
 * Kernel per-process accounting / statistics
 * (not necessarily resident except when running).
 */
/* 作用：进程资源使用统计 */
struct pstats {
#define	pstat_startzero	p_ru
	struct	rusage p_ru;		/* stats for this proc */
	/* rusage/p_cru：系统接口定义字段 rusage（类型 struct）；指针：cru */
	struct	rusage p_cru;		/* sum of stats for reaped children */
#define	pstat_endzero	pstat_startcopy

#define	pstat_startcopy	p_timer
	struct	itimerval p_timer[3];	/* virtual-time timers */

	/* 作用：系统接口定义中使用的 uprof 结构，字段含义见各成员注释 */
	struct uprof {			/* profile arguments */
		/* caddr_t/pr_base：系统接口定义字段 caddr_t（类型 caddr_t）；pr：基址 */
		caddr_t	pr_base;	/* buffer base */
		/* u_long/pr_size：u：超长名称计数；pr：对象/缓冲区大小 */
		u_long	pr_size;	/* buffer size */
		/* u_long/pr_off：u：超长名称计数；pr：偏移量 */
		u_long	pr_off;		/* pc offset */
		/* u_long/pr_scale：u：超长名称计数；系统接口定义字段 pr_scale（类型 u_long） */
		u_long	pr_scale;	/* pc scaling */
		/* u_long/pr_addr：u：超长名称计数；pr：地址 */
		u_long	pr_addr;	/* temp storage for addr until AST */
		/* u_long/pr_ticks：u：超长名称计数；pr：时钟滴答数 */
		u_long	pr_ticks;	/* temp storage for ticks until AST */
	} p_prof;
#define	pstat_endcopy	p_start
	struct	timeval p_start;	/* starting time */
};

/*
 * Kernel shareable process resource limits.  Because this structure
 * is moderately large but changes infrequently, it is normally
 * shared copy-on-write after forks.  If a group of processes
 * ("threads") share modifications, the PL_SHAREMOD flag is set,
 * and a copy must be made for the child of a new fork that isn't
 * sharing modifications to the limits.
 */
/* 作用：进程资源限制，支持多进程共享 */
struct plimit {
	/* rlimit/pl_rlimit/RLIM_NLIMITS：系统接口定义字段 rlimit（类型 struct）；系统接口定义字段 pl_rlimit（类型 struct）；系统接口定义字段 RLIM_NLIMITS（类型 struct） */
	struct	rlimit pl_rlimit[RLIM_NLIMITS];
#define	PL_SHAREMOD	0x01		/* modifications are shared */
	int	p_lflags;
	/* p_refcnt：指针：引用计数 */
	int	p_refcnt;		/* number of references */
};

/* add user profiling from AST */
#define	ADDUPROF(p)							\
	addupc_task(p,							\
	    (p)->p_stats->p_prof.pr_addr, (p)->p_stats->p_prof.pr_ticks)

#ifdef KERNEL
void	 addupc_intr __P((struct process *p, u_long pc, u_int ticks));
void	 addupc_task __P((struct process *p, u_long pc, u_int ticks));
void	 calcru __P((struct process *p, struct timeval *up, struct timeval *sp,
	    struct timeval *ip));
struct plimit
	*limcopy __P((struct plimit *lim));
void	 ruadd __P((struct rusage *ru, struct rusage *ru2));
#endif
#endif	/* !_SYS_RESOURCEVAR_H_ */
