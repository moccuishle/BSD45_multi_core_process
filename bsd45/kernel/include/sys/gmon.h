/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

#ifndef _SYS_GMON_H_
#define _SYS_GMON_H_

#include <machine/profile.h>

/*
 * Structure prepended to gmon.out profiling data file.
 */
/* 作用：gprof 性能分析数据头 */
struct gmonhdr {
	/* u_long/lpc：u：超长名称计数；系统接口定义字段 lpc（类型 u_long） */
	u_long	lpc;		/* base pc address of sample buffer */
	/* u_long/hpc：u：超长名称计数；系统接口定义字段 hpc（类型 u_long） */
	u_long	hpc;		/* max pc address of sampled buffer */
	/* ncnt：系统接口定义字段 ncnt（类型 int） */
	int	ncnt;		/* size of sample buffer (plus this header) */
	/* version：系统接口定义字段 version（类型 int） */
	int	version;	/* version number */
	/* profrate：系统接口定义字段 profrate（类型 int） */
	int	profrate;	/* profiling clock rate */
	/* spare：系统接口定义字段 spare（类型 int） */
	int	spare[3];	/* reserved */
};
#define GMONVERSION	0x00051879

/*
 * histogram counters are unsigned shorts (according to the kernel).
 */
#define	HISTCOUNTER	unsigned short

/*
 * fraction of text space to allocate for histogram counters here, 1/2
 */
#define	HISTFRACTION	2

/*
 * Fraction of text space to allocate for from hash buckets.
 * The value of HASHFRACTION is based on the minimum number of bytes
 * of separation between two subroutine call points in the object code.
 * Given MIN_SUBR_SEPARATION bytes of separation the value of
 * HASHFRACTION is calculated as:
 *
 *	HASHFRACTION = MIN_SUBR_SEPARATION / (2 * sizeof(short) - 1);
 *
 * For example, on the VAX, the shortest two call sequence is:
 *
 *	calls	$0,(r0)
 *	calls	$0,(r0)
 *
 * which is separated by only three bytes, thus HASHFRACTION is 
 * calculated as:
 *
 *	HASHFRACTION = 3 / (2 * 2 - 1) = 1
 *
 * Note that the division above rounds down, thus if MIN_SUBR_FRACTION
 * is less than three, this algorithm will not work!
 *
 * In practice, however, call instructions are rarely at a minimal 
 * distance.  Hence, we will define HASHFRACTION to be 2 across all
 * architectures.  This saves a reasonable amount of space for 
 * profiling data structures without (in practice) sacrificing
 * any granularity.
 */
#define	HASHFRACTION	2

/*
 * percent of text space to allocate for tostructs with a minimum.
 */
#define ARCDENSITY	2
#define MINARCS		50
#define MAXARCS		((1 << (8 * sizeof(HISTCOUNTER))) - 2)

/* 作用：系统接口定义中使用的 tostruct 结构，字段含义见各成员注释 */
struct tostruct {
	/* u_long/selfpc：u：超长名称计数；系统接口定义字段 selfpc（类型 u_long） */
	u_long	selfpc;
	/* count：计数 */
	long	count;
	/* u_short/link：系统接口定义字段 u_short（类型 u_short）；任务链接字段 */
	u_short	link;
	/* u_short/pad：系统接口定义字段 u_short（类型 u_short）；系统接口定义字段 pad（类型 u_short） */
	u_short pad;
};

/*
 * a raw arc, with pointers to the calling site and 
 * the called site and a count.
 */
/* 作用：raw  arc 设备的归档头 */
struct rawarc {
	/* u_long/raw_frompc：u：超长名称计数；系统接口定义字段 raw_frompc（类型 u_long） */
	u_long	raw_frompc;
	/* u_long/raw_selfpc：u：超长名称计数；系统接口定义字段 raw_selfpc（类型 u_long） */
	u_long	raw_selfpc;
	/* raw_count：raw：计数 */
	long	raw_count;
};

/*
 * general rounding functions.
 */
#define ROUNDDOWN(x,y)	(((x)/(y))*(y))
#define ROUNDUP(x,y)	((((x)+(y)-1)/(y))*(y))

/*
 * The profiling data structures are housed in this structure.
 */
/* 作用：gprof 采样参数与缓冲区 */
struct gmonparam {
	/* state：状态 */
	int		state;
	/* u_short/kcount：系统接口定义字段 u_short（类型 u_short）；系统接口定义字段 kcount（类型 u_short） */
	u_short		*kcount;
	/* u_long/kcountsize：u：超长名称计数；系统接口定义字段 kcountsize（类型 u_long） */
	u_long		kcountsize;
	/* u_short/froms：系统接口定义字段 u_short（类型 u_short）；系统接口定义字段 froms（类型 u_short） */
	u_short		*froms;
	/* u_long/fromssize：u：超长名称计数；系统接口定义字段 fromssize（类型 u_long） */
	u_long		fromssize;
	/* tostruct/tos：系统接口定义字段 tostruct（类型 struct）；系统接口定义字段 tos（类型 struct） */
	struct tostruct	*tos;
	/* u_long/tossize：u：超长名称计数；系统接口定义字段 tossize（类型 u_long） */
	u_long		tossize;
	/* tolimit：系统接口定义字段 tolimit（类型 long） */
	long		tolimit;
	/* u_long/lowpc：u：超长名称计数；系统接口定义字段 lowpc（类型 u_long） */
	u_long		lowpc;
	/* u_long/highpc：u：超长名称计数；系统接口定义字段 highpc（类型 u_long） */
	u_long		highpc;
	/* u_long/textsize：u：超长名称计数；系统接口定义字段 textsize（类型 u_long） */
	u_long		textsize;
	/* u_long/hashfraction：u：超长名称计数；系统接口定义字段 hashfraction（类型 u_long） */
	u_long		hashfraction;
};
extern struct gmonparam _gmonparam;

/*
 * Possible states of profiling.
 */
#define	GMON_PROF_ON	0
#define	GMON_PROF_BUSY	1
#define	GMON_PROF_ERROR	2
#define	GMON_PROF_OFF	3

/*
 * Sysctl definitions for extracting profiling information from the kernel.
 */
#define	GPROF_STATE	0	/* int: profiling enabling variable */
#define	GPROF_COUNT	1	/* struct: profile tick count buffer */
#define	GPROF_FROMS	2	/* struct: from location hash bucket */
#define	GPROF_TOS	3	/* struct: destination/count structure */
#define	GPROF_GMONPARAM	4	/* struct: profiling parameters (see above) */
#endif /* !_SYS_GMON_H_ */
