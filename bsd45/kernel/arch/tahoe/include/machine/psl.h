/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * psl.h - Tahoe processor status longword bits.
 */
#ifndef _MACHINE_PSL_H_
#define _MACHINE_PSL_H_

#define	PSL_C		0x00000001	/* carry */
#define	PSL_V		0x00000002	/* overflow */
#define	PSL_Z		0x00000004	/* zero */
#define	PSL_N		0x00000008	/* negative */
#define	PSL_T		0x00000010	/* trace */
#define	PSL_IV		0x00000020	/* integer overflow enable */
#define	PSL_FU		0x00000040	/* floating underflow */
#define	PSL_DV		0x00000080	/* decimal overflow */
#define	PSL_IPL		0x001F0000	/* interrupt priority level */
#define	PSL_IS		0x00400000	/* interrupt stack */
#define	PSL_CM		0x01000000	/* compatibility mode */
#define	PSL_PM		0x02000000	/* previous mode */
#define	PSL_S		0		/* no supervisor bit; kernel is mode 0 */

#define	PSL_USER	PSL_CM
#define	PSL_IPL_NONE	0
#define	PSL_IPL_SOFTCLOCK	1
#define	PSL_IPL_BIO	2
#define	PSL_IPL_NET	3
#define	PSL_IPL_TTY	4
#define	PSL_IPL_CLOCK	5
#define	PSL_IPL_HIGH	7

#endif /* !_MACHINE_PSL_H_ */
