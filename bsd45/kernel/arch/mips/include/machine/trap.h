/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * trap.h - MIPS32 exception codes.
 *
 * P2: the i386 trap numbers were never MIPS's.  MIPS reports the exception in
 * CP0 Cause.ExcCode (bits 6:2); the values below are those codes.  The arch
 * trap entry (arch/mips/trap.c) decodes Cause/EPC/BadVAddr with them.
 */
#ifndef _MACHINE_TRAP_H_
#define _MACHINE_TRAP_H_

#define	T_INT		0	/* interrupt */
#define	T_MOD		1	/* TLB modified */
#define	T_TLBL		2	/* TLB load miss */
#define	T_TLBS		3	/* TLB store miss */
#define	T_ADEL		4	/* address error on load */
#define	T_ADES		5	/* address error on store */
#define	T_IBE		6	/* instruction bus error */
#define	T_DBE		7	/* data bus error */
#define	T_SYS		8	/* system call */
#define	T_BP		9	/* breakpoint */
#define	T_RI		10	/* reserved instruction */
#define	T_CPU		11	/* coprocessor unusable */
#define	T_OV		12	/* arithmetic overflow */
#define	T_TR		13	/* trap instruction */
#define	T_FPE		15	/* floating point exception */
#define	T_WATCH		23	/* watch exception */
#define	T_MCHECK	24	/* machine check */

/* Trap coming from user mode (mirrors the i386 convention). */
#define	T_USER	0x100

#endif /* _MACHINE_TRAP_H_ */
