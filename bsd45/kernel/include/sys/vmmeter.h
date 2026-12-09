/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * System wide statistics counters.
 */
/* 作用：虚拟内存全局统计计数器 */
struct vmmeter {
	/*
	 * General system activity.
	 */
	/* v_swtch：系统接口定义字段 u_int（类型 u_int）；vnode：swtch */
	u_int v_swtch;		/* context switches */
	/* v_trap：系统接口定义字段 u_int（类型 u_int）；vnode：trap */
	u_int v_trap;		/* calls to trap */
	/* v_syscall：系统接口定义字段 u_int（类型 u_int）；vnode：syscall */
	u_int v_syscall;	/* calls to syscall() */
	/* v_intr：系统接口定义字段 u_int（类型 u_int）；vnode：中断 */
	u_int v_intr;		/* device interrupts */
	/* v_soft：系统接口定义字段 u_int（类型 u_int）；vnode：软限制 */
	u_int v_soft;		/* software interrupts */
	/* v_faults：系统接口定义字段 u_int（类型 u_int）；vnode：faults */
	u_int v_faults;		/* total faults taken */
	/*
	 * Virtual memory activity.
	 */
	/* v_lookups：系统接口定义字段 u_int（类型 u_int）；vnode：lookups */
	u_int v_lookups;	/* object cache lookups */
	/* v_hits：系统接口定义字段 u_int（类型 u_int）；vnode：hits */
	u_int v_hits;		/* object cache hits */
	/* v_vm_faults：系统接口定义字段 u_int（类型 u_int）；vnode：虚拟内存：faults */
	u_int v_vm_faults;	/* number of address memory faults */
	/* v_cow_faults：系统接口定义字段 u_int（类型 u_int）；vnode：cow：faults */
	u_int v_cow_faults;	/* number of copy-on-writes */
	/* v_swpin：系统接口定义字段 u_int（类型 u_int）；vnode：swpin */
	u_int v_swpin;		/* swapins */
	/* v_swpout：系统接口定义字段 u_int（类型 u_int）；vnode：swpout */
	u_int v_swpout;		/* swapouts */
	/* v_pswpin：系统接口定义字段 u_int（类型 u_int）；vnode：pswpin */
	u_int v_pswpin;		/* pages swapped in */
	/* v_pswpout：系统接口定义字段 u_int（类型 u_int）；vnode：pswpout */
	u_int v_pswpout;	/* pages swapped out */
	/* v_pageins：系统接口定义字段 u_int（类型 u_int）；vnode：pageins */
	u_int v_pageins;	/* number of pageins */
	/* v_pageouts：系统接口定义字段 u_int（类型 u_int）；vnode：pageouts */
	u_int v_pageouts;	/* number of pageouts */
	/* v_pgpgin：系统接口定义字段 u_int（类型 u_int）；vnode：pgpgin */
	u_int v_pgpgin;		/* pages paged in */
	/* v_pgpgout：系统接口定义字段 u_int（类型 u_int）；vnode：pgpgout */
	u_int v_pgpgout;	/* pages paged out */
	/* v_intrans：系统接口定义字段 u_int（类型 u_int）；vnode：intrans */
	u_int v_intrans;	/* intransit blocking page faults */
	/* v_reactivated：系统接口定义字段 u_int（类型 u_int）；vnode：reactivated */
	u_int v_reactivated;	/* number of pages reactivated from free list */
	/* v_rev：系统接口定义字段 u_int（类型 u_int）；vnode：rev */
	u_int v_rev;		/* revolutions of the hand */
	/* v_scan：系统接口定义字段 u_int（类型 u_int）；vnode：scan */
	u_int v_scan;		/* scans in page out daemon */
	/* v_dfree：系统接口定义字段 u_int（类型 u_int）；vnode：dfree */
	u_int v_dfree;		/* pages freed by daemon */
	/* v_pfree：系统接口定义字段 u_int（类型 u_int）；vnode：pfree */
	u_int v_pfree;		/* pages freed by exiting processes */
	/* v_zfod：系统接口定义字段 u_int（类型 u_int）；vnode：zfod */
	u_int v_zfod;		/* pages zero filled on demand */
	/* v_nzfod：系统接口定义字段 u_int（类型 u_int）；vnode：nzfod */
	u_int v_nzfod;		/* number of zfod's created */
	/*
	 * Distribution of page usages.
	 */
	/* v_page_size：系统接口定义字段 u_int（类型 u_int）；vnode：页指针：对象/缓冲区大小 */
	u_int v_page_size;	/* page size in bytes */
	/* v_kernel_pages：系统接口定义字段 u_int（类型 u_int）；vnode：kernel：页数 */
	u_int v_kernel_pages;	/* number of pages in use by kernel */
	/* v_free_target：系统接口定义字段 u_int（类型 u_int）；vnode：空闲标记：target */
	u_int v_free_target;	/* number of pages desired free */
	/* v_free_min：系统接口定义字段 u_int（类型 u_int）；vnode：空闲标记：最小值 */
	u_int v_free_min;	/* minimum number of pages desired free */
	/* v_free_count：系统接口定义字段 u_int（类型 u_int）；vnode：空闲标记：计数 */
	u_int v_free_count;	/* number of pages free */
	/* v_wire_count：系统接口定义字段 u_int（类型 u_int）；vnode：wire：计数 */
	u_int v_wire_count;	/* number of pages wired down */
	/* v_active_count：系统接口定义字段 u_int（类型 u_int）；vnode：active：计数 */
	u_int v_active_count;	/* number of pages active */
	/* v_inactive_target：系统接口定义字段 u_int（类型 u_int）；vnode：inactive：target */
	u_int v_inactive_target; /* number of pages desired inactive */
	/* v_inactive_count：系统接口定义字段 u_int（类型 u_int）；vnode：inactive：计数 */
	u_int v_inactive_count;  /* number of pages inactive */
};
#ifdef KERNEL
struct	vmmeter cnt;
#endif

/* systemwide totals computed every five seconds */
struct vmtotal
{
	int16_t	t_rq;		/* length of the run queue */
	int16_t	t_dw;		/* jobs in ``disk wait'' (neg priority) */
	int16_t	t_pw;		/* jobs in page wait */
	int16_t	t_sl;		/* jobs sleeping in core */
	int16_t	t_sw;		/* swapped out runnable/short block jobs */
	int32_t	t_vm;		/* total virtual memory */
	int32_t	t_avm;		/* active virtual memory */
	int32_t	t_rm;		/* total real memory in use */
	int32_t	t_arm;		/* active real memory */
	int32_t	t_vmshr;	/* shared virtual memory */
	int32_t	t_avmshr;	/* active shared virtual memory */
	int32_t	t_rmshr;	/* shared real memory */
	int32_t	t_armshr;	/* active shared real memory */
	int32_t	t_free;		/* free memory pages */
};
#ifdef KERNEL
struct	vmtotal total;
#endif

/*
 * Optional instrumentation.
 */
#ifdef PGINPROF

#define	NDMON	128
#define	NSMON	128

#define	DRES	20
#define	SRES	5

#define	PMONMIN	20
#define	PRES	50
#define	NPMON	64

#define	RMONMIN	130
#define	RRES	5
#define	NRMON	64

/* data and stack size distribution counters */
u_int	dmon[NDMON+1];
u_int	smon[NSMON+1];

/* page in time distribution counters */
u_int	pmon[NPMON+2];

/* reclaim time distribution counters */
u_int	rmon[NRMON+2];

int	pmonmin;
int	pres;
int	rmonmin;
int	rres;

u_int rectime;		/* accumulator for reclaim times */
u_int pgintime;		/* accumulator for page in times */
#endif
