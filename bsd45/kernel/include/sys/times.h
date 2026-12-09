/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

#ifndef	_SYS_TIMES_H_
#define	_SYS_TIMES_H_

#include <machine/ansi.h>

#ifdef	_BSD_CLOCK_T_
typedef	_BSD_CLOCK_T_	clock_t;
#undef	_BSD_CLOCK_T_
#endif

/* 作用：系统接口定义中使用的 tms 结构，字段含义见各成员注释 */
struct tms {
	/* clock_t/tms_utime：系统接口定义字段 clock_t（类型 clock_t）；系统接口定义字段 tms_utime（类型 clock_t） */
	clock_t tms_utime;	/* User CPU time */
	/* clock_t/tms_stime：系统接口定义字段 clock_t（类型 clock_t）；系统接口定义字段 tms_stime（类型 clock_t） */
	clock_t tms_stime;	/* System CPU time */
	/* clock_t/tms_cutime：系统接口定义字段 clock_t（类型 clock_t）；系统接口定义字段 tms_cutime（类型 clock_t） */
	clock_t tms_cutime;	/* User CPU time of terminated child procs */
	/* clock_t/tms_cstime：系统接口定义字段 clock_t（类型 clock_t）；系统接口定义字段 tms_cstime（类型 clock_t） */
	clock_t tms_cstime;	/* System CPU time of terminated child procs */
};

#ifndef KERNEL
#include <sys/cdefs.h>

__BEGIN_DECLS
clock_t	times __P((struct tms *));
__END_DECLS
#endif
#endif /* !_SYS_TIMES_H_ */
