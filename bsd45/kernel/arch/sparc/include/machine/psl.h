/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * psl.h - SPARC processor status register bits.
 */
#ifndef _MACHINE_PSL_H_
#define _MACHINE_PSL_H_

#define	PSL_C		0x00000001	/* carry */
#define	PSL_V		0x00000002	/* overflow */
#define	PSL_Z		0x00000004	/* zero */
#define	PSL_N		0x00000008	/* negative */
#define	PSL_T		0x00000010	/* trap enable */
#define	PSL_S		0x00000020	/* supervisor */
#define	PSL_PS		0x00000040	/* previous supervisor */
#define	PSL_ET		0x00000080	/* enable traps */
#define	PSL_PIL		0x00000F00	/* interrupt level */
#define	PSL_EF		0x00001000	/* enable floating point */
#define	PSL_EC		0x00002000	/* enable coprocessor */

#define	PSL_USER	0
#define	PSL_IPL_NONE	0
#define	PSL_IPL_SOFTCLOCK	1
#define	PSL_IPL_BIO	2
#define	PSL_IPL_NET	3
#define	PSL_IPL_TTY	4
#define	PSL_IPL_CLOCK	10
#define	PSL_IPL_HIGH	15

#endif /* !_MACHINE_PSL_H_ */
