/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * psl.h - RISC-V sstatus bits used as the processor status word.
 */
#ifndef _MACHINE_PSL_H_
#define _MACHINE_PSL_H_

#define	PSL_SIE		0x00000002	/* supervisor interrupt enable */
#define	PSL_SPIE	0x00000020	/* previous SIE */
#define	PSL_SPP		0x00000100	/* previous privilege: 1 = S */
#define	PSL_SUM		0x00040000	/* permit S-mode access to U pages */
#define	PSL_MXR		0x00080000	/* make executable readable */
#define	PSL_FS		0x00006000	/* FPU state */
#define	PSL_VS		0x00000600	/* vector state */

#define	PSL_USER	0		/* SPP=0 means the trap came from U */
#define	PSL_S			PSL_SPP

#define	PSL_C		0		/* RISC-V has no carry flag */
#define	PSL_IPL_NONE	0
#define	PSL_IPL_SOFTCLOCK	1
#define	PSL_IPL_BIO	2
#define	PSL_IPL_NET	3
#define	PSL_IPL_TTY	4
#define	PSL_IPL_CLOCK	5
#define	PSL_IPL_HIGH	7

#endif /* !_MACHINE_PSL_H_ */
