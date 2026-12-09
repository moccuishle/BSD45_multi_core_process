/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/* The ftime(2) system call structure -- deprecated. */
/* 作用：系统接口定义中使用的 timeb 结构，字段含义见各成员注释 */
struct timeb {
	/* time_t/time：时间戳：t；时间戳 */
	time_t	time;			/* seconds since the Epoch */
	/* millitm：系统接口定义字段 millitm（类型 unsigned） */
	unsigned short millitm;		/* + milliseconds since the Epoch */
	/* timezone：系统接口定义字段 timezone（类型 short） */
	short	timezone;		/* minutes west of CUT */
	/* dstflag：系统接口定义字段 dstflag（类型 short） */
	short	dstflag;		/* DST == non-zero */
};
