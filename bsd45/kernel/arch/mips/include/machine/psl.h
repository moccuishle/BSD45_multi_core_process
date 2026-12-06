/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * psl.h - MIPS32 CP0 Status register bits.
 *
 * P2: there is no EFLAGS and no PSL_ALLCC on MIPS.  CP0 Status carries the
 * interrupt-enable, exception level, kernel/user mode and the eight interrupt
 * mask bits.  The 4.3BSD wait compatibility path in sys/kern_exit.c is guarded
 * by #ifdef PSL_ALLCC, so leaving it undefined is correct here.
 */
#ifndef _MACHINE_PSL_H_
#define _MACHINE_PSL_H_

#define	SR_IE		0x00000001	/* global interrupt enable */
#define	SR_EXL		0x00000002	/* exception level */
#define	SR_ERL		0x00000004	/* error level */
#define	SR_KSU_MASK	0x00000018	/* kernel/user mode field */
#define	SR_KSU_K	0x00000000	/* kernel */
#define	SR_KSU_S	0x00000008	/* supervisor */
#define	SR_KSU_U	0x00000010	/* user */
#define	SR_IM_MASK	0x0000ff00	/* interrupt mask, IM0..IM7 */
#define	SR_IM0		0x00000100
#define	SR_IM1		0x00000200
#define	SR_IM2		0x00000400
#define	SR_IM3		0x00000800
#define	SR_IM4		0x00001000
#define	SR_IM5		0x00002000
#define	SR_IM6		0x00004000
#define	SR_IM7		0x00008000
#define	SR_SR		0x00100000	/* soft reset */
#define	SR_TS		0x00200000	/* TLB shutdown */
#define	SR_BEV		0x00400000	/* boot exception vectors */
#define	SR_CU0		0x10000000	/* coprocessor 0 usable */
#define	SR_CU1		0x20000000	/* FPU usable */
#define	SR_CU2		0x40000000
#define	SR_CU3		0x80000000

#endif /* _MACHINE_PSL_H_ */
