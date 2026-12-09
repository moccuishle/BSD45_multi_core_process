/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

#ifndef _SYS_TIME_H_
#define _SYS_TIME_H_

#include <sys/types.h>

/*
 * Structure returned by gettimeofday(2) system call,
 * and used in other calls.
 */
/* 作用：时间值（秒 + 微秒） */
struct timeval {
	/* tv_sec：秒 */
	long	tv_sec;		/* seconds */
	/* tv_usec：微秒 */
	long	tv_usec;	/* and microseconds */
};

/*
 * Structure defined by POSIX.4 to be like a timeval.
 */
/* 作用：时间值（秒 + 纳秒） */
struct timespec {
	/* time_t/ts_sec：时间戳：t；ts：秒 */
	time_t	ts_sec;		/* seconds */
	/* ts_nsec：ts：纳秒 */
	long	ts_nsec;	/* and nanoseconds */
};

#define	TIMEVAL_TO_TIMESPEC(tv, ts) {					\
	(ts)->ts_sec = (tv)->tv_sec;					\
	(ts)->ts_nsec = (tv)->tv_usec * 1000;				\
}
#define	TIMESPEC_TO_TIMEVAL(tv, ts) {					\
	(tv)->tv_sec = (ts)->ts_sec;					\
	(tv)->tv_usec = (ts)->ts_nsec / 1000;				\
}

/* 作用：系统接口定义中使用的 timezone 结构，字段含义见各成员注释 */
struct timezone {
	/* tz_minuteswest：系统接口定义字段 tz_minuteswest（类型 int） */
	int	tz_minuteswest;	/* minutes west of Greenwich */
	/* tz_dsttime：系统接口定义字段 tz_dsttime（类型 int） */
	int	tz_dsttime;	/* type of dst correction */
};
#define	DST_NONE	0	/* not on dst */
#define	DST_USA		1	/* USA style dst */
#define	DST_AUST	2	/* Australian style dst */
#define	DST_WET		3	/* Western European dst */
#define	DST_MET		4	/* Middle European dst */
#define	DST_EET		5	/* Eastern European dst */
#define	DST_CAN		6	/* Canada */

/* Operations on timevals. */
#define	timerclear(tvp)		(tvp)->tv_sec = (tvp)->tv_usec = 0
#define	timerisset(tvp)		((tvp)->tv_sec || (tvp)->tv_usec)
#define	timercmp(tvp, uvp, cmp)						\
	(((tvp)->tv_sec == (uvp)->tv_sec) ?				\
	    ((tvp)->tv_usec cmp (uvp)->tv_usec) :			\
	    ((tvp)->tv_sec cmp (uvp)->tv_sec))

/*
 * Names of the interval timers, and structure
 * defining a timer setting.
 */
#define	ITIMER_REAL	0
#define	ITIMER_VIRTUAL	1
#define	ITIMER_PROF	2

/* 作用：间隔定时器值 */
struct	itimerval {
	/* timeval/it_interval：系统接口定义字段 timeval（类型 struct）；系统接口定义字段 it_interval（类型 struct） */
	struct	timeval it_interval;	/* timer interval */
	/* timeval/it_value：系统接口定义字段 timeval（类型 struct）；it：数值 */
	struct	timeval it_value;	/* current value */
};

/*
 * Getkerninfo clock information structure
 */
/* 作用：时钟信息（周期、精度等） */
struct clockinfo {
	/* hz：系统接口定义字段 hz（类型 int） */
	int	hz;		/* clock frequency */
	/* tick：系统接口定义字段 tick（类型 int） */
	int	tick;		/* micro-seconds per hz tick */
	/* stathz：系统接口定义字段 stathz（类型 int） */
	int	stathz;		/* statistics clock frequency */
	/* profhz：系统接口定义字段 profhz（类型 int） */
	int	profhz;		/* profiling clock frequency */
};

#ifdef KERNEL
int	itimerfix __P((struct timeval *tv));
int	itimerdecr __P((struct itimerval *itp, int usec));
void	microtime __P((struct timeval *tv));
#else /* !KERNEL */
#include <time.h>

#ifndef _POSIX_SOURCE
#include <sys/cdefs.h>

__BEGIN_DECLS
int	adjtime __P((const struct timeval *, struct timeval *));
int	getitimer __P((int, struct itimerval *));
int	gettimeofday __P((struct timeval *, struct timezone *));
int	setitimer __P((int, const struct itimerval *, struct itimerval *));
int	settimeofday __P((const struct timeval *, const struct timezone *));
int	utimes __P((const char *, const struct timeval *));
__END_DECLS
#endif /* !POSIX */

#endif /* !KERNEL */

#endif /* !_SYS_TIME_H_ */
