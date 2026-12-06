/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * reg.h - ARMv7-A register numbering for saved trap/context frames.
 *
 * P2: there is no eax/ebx/eflags on ARM.  A frame that saves the full ARM
 * state is indexed r0..r15 (pc = r15), plus CPSR and SPSR.  The cross-port
 * syscall ABI (struct sysregs) is deliberately a separate, shared layout and
 * lives in <machine/sysregs.h>; this file numbers the hardware registers.
 */
#ifndef _MACHINE_REG_H_
#define _MACHINE_REG_H_

#define	rR0	0
#define	rR1	1
#define	rR2	2
#define	rR3	3
#define	rR4	4
#define	rR5	5
#define	rR6	6
#define	rR7	7
#define	rR8	8
#define	rR9	9
#define	rR10	10
#define	rR11	11
#define	rR12	12
#define	rSP	13	/* r13 */
#define	rLR	14	/* r14 */
#define	rPC	15	/* r15 */

#define	rCPSR	16
#define	rSPSR	17

#define	NARMREG	18

#endif /* _MACHINE_REG_H_ */
