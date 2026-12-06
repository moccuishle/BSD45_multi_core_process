/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * reg.h - MIPS32 register numbering for saved trap/context frames.
 *
 * P2: there is no eax/ebx/eflags on MIPS.  The 32 general registers use the
 * standard o32 names; HI/LO and the PC are indexed after them.  The cross-port
 * syscall ABI (struct sysregs) is a separate, shared layout and lives in
 * <machine/sysregs.h>; this file numbers the hardware registers.
 */
#ifndef _MACHINE_REG_H_
#define _MACHINE_REG_H_

#define	rZERO	0
#define	rAT	1
#define	rV0	2
#define	rV1	3
#define	rA0	4
#define	rA1	5
#define	rA2	6
#define	rA3	7
#define	rT0	8
#define	rT1	9
#define	rT2	10
#define	rT3	11
#define	rT4	12
#define	rT5	13
#define	rT6	14
#define	rT7	15
#define	rS0	16
#define	rS1	17
#define	rS2	18
#define	rS3	19
#define	rS4	20
#define	rS5	21
#define	rS6	22
#define	rS7	23
#define	rT8	24
#define	rT9	25
#define	rK0	26
#define	rK1	27
#define	rGP	28
#define	rSP	29
#define	rFP	30
#define	rRA	31

#define	rHI	32
#define	rLO	33
#define	rPC	34

#define	NMIPSREG	35

#endif /* _MACHINE_REG_H_ */
