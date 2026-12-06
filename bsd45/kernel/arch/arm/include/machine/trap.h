/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * trap.h - ARMv7-A exception types.
 *
 * P2: the i386 trap numbers were never ARM's.  ARMv7-A has a fixed exception
 * vector table (VBAR base + 0x00/0x04/...), selected by the exception kind,
 * not by an x86 vector number.  The values below name those kinds; the arch
 * trap entry (arch/arm/trap.c) decodes the saved frame with them.
 */
#ifndef _MACHINE_TRAP_H_
#define _MACHINE_TRAP_H_

#define	T_RESET		0	/* reset */
#define	T_UNDEF		1	/* undefined instruction */
#define	T_SWI		2	/* supervisor call (SVC) */
#define	T_PREFETCHABT	3	/* prefetch abort */
#define	T_DATAABT	4	/* data abort */
#define	T_IRQ		5	/* IRQ */
#define	T_FIQ		6	/* FIQ */
#define	T_BREAK		7	/* BKPT / debug entry */
#define	T_SMC		8	/* secure monitor call */

/* Fault status from DFSR/IFSR (short-descriptor format). */
#define	FSR_FS_MASK	0x000003ff	/* fault status, bits 0..9 */
#define	FSR_FS_ALIGN	0x001
#define	FSR_FS_ICACHE	0x002
#define	FSR_FS_WALK	0x003		/* translation walk external abort */
#define	FSR_FS_ACCESS	0x00d		/* permission fault (section) */
#define	FSR_FS_TRANS	0x00f		/* translation fault (section) */

/* Trap coming from user mode (mirrors the i386 convention). */
#define	T_USER	0x100

#endif /* _MACHINE_TRAP_H_ */
