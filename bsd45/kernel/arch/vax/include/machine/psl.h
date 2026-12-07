/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * psl.h - VAX processor status longword bits.
 */
#ifndef _MACHINE_PSL_H_
#define _MACHINE_PSL_H_

#define	PSL_C		0x00000001
#define	PSL_V		0x00000002
#define	PSL_Z		0x00000004
#define	PSL_N		0x00000008
#define	PSL_T		0x00000010
#define	PSL_IV		0x00000020
#define	PSL_FU		0x00000040
#define	PSL_DV		0x00000080
#define	PSL_IPL		0x001F0000
#define	PSL_IS		0x00400000
#define	PSL_CM		0x01000000
#define	PSL_PM		0x02000000
#define	PSL_S		0

#define	PSL_USER	PSL_CM
#define	PSL_IPL_NONE	0
#define	PSL_IPL_SOFTCLOCK	1
#define	PSL_IPL_BIO	2
#define	PSL_IPL_NET	3
#define	PSL_IPL_TTY	4
#define	PSL_IPL_CLOCK	5
#define	PSL_IPL_HIGH	7

#endif /* !_MACHINE_PSL_H_ */
