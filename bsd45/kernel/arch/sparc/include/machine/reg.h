/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * reg.h - SPARC register-window numbers.
 */
#ifndef _MACHINE_REG_H_
#define _MACHINE_REG_H_

#define	R_G0	0
#define	R_G1	1
#define	R_G7	7
#define	R_O0	8
#define	R_SP	14	/* o6 */
#define	R_O7	15
#define	R_L0	16
#define	R_I0	24
#define	R_FP	30	/* i6 */

#define	PC	32	/* saved in tf_pc, not a general register */
#define	NPC	33
#define	PSR	34
#define	Y	35
#define	SP	R_SP
#define	FP	R_FP

#endif /* !_MACHINE_REG_H_ */
