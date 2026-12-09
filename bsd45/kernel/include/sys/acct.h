/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * Accounting structures; these use a comp_t type which is a 3 bits base 8
 * exponent, 13 bit fraction ``floating point'' number.  Units are 1/AHZ
 * seconds.
 */
typedef u_int16_t comp_t;

/* 作用：进程记账记录 */
struct acct {
	/* ac_comm：浮点累加器控制字：comm */
	char	  ac_comm[10];	/* command name */
	/* comp_t/ac_utime：系统接口定义字段 comp_t（类型 comp_t）；浮点累加器控制字：utime */
	comp_t	  ac_utime;	/* user time */
	/* comp_t/ac_stime：系统接口定义字段 comp_t（类型 comp_t）；浮点累加器控制字：stime */
	comp_t	  ac_stime;	/* system time */
	/* comp_t/ac_etime：系统接口定义字段 comp_t（类型 comp_t）；浮点累加器控制字：etime */
	comp_t	  ac_etime;	/* elapsed time */
	/* time_t/ac_btime：时间戳：t；浮点累加器控制字：btime */
	time_t	  ac_btime;	/* starting time */
	/* uid_t/ac_uid：用户 ID：t；浮点累加器控制字：用户 ID */
	uid_t	  ac_uid;	/* user id */
	/* gid_t/ac_gid：组 ID：t；浮点累加器控制字：组 ID */
	gid_t	  ac_gid;	/* group id */
	/* u_int16_t/ac_mem：系统接口定义字段 u_int16_t（类型 u_int16_t）；浮点累加器控制字：mem */
	u_int16_t ac_mem;	/* average memory usage */
	/* comp_t/ac_io：系统接口定义字段 comp_t（类型 comp_t）；浮点累加器控制字：io */
	comp_t	  ac_io;	/* count of IO blocks */
	/* dev_t/ac_tty：设备号：t；浮点累加器控制字：控制终端 */
	dev_t	  ac_tty;	/* controlling tty */

#define	AFORK	0x01		/* fork'd but not exec'd */
#define	ASU	0x02		/* used super-user permissions */
#define	ACOMPAT	0x04		/* used compatibility mode */
#define	ACORE	0x08		/* dumped core */
#define	AXSIG	0x10		/* killed by a signal */
	u_int8_t  ac_flag;	/* accounting flags */
};

/*
 * 1/AHZ is the granularity of the data encoded in the comp_t fields.
 * This is not necessarily equal to hz.
 */
#define	AHZ	64

#ifdef KERNEL
struct vnode	*acctp;

int	acct_process __P((struct process *p));
#endif
