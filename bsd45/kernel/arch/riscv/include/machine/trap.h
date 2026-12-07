/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * trap.h - RISC-V exception and interrupt causes (scause).
 */
#ifndef _MACHINE_TRAP_H_
#define _MACHINE_TRAP_H_

#define	T_INSTR_MISALIGN	0
#define	T_INSTR_ACCESS		1
#define	T_ILLEGAL_INSTR		2
#define	T_BREAKPOINT		3
#define	T_LOAD_MISALIGN		4
#define	T_LOAD_ACCESS		5
#define	T_STORE_MISALIGN	6
#define	T_STORE_ACCESS		7
#define	T_ECALL_U		8
#define	T_ECALL_S		9
#define	T_ECALL_M		11
#define	T_INSTR_PAGE		12
#define	T_LOAD_PAGE		13
#define	T_STORE_PAGE		15

#define	T_IRQ_BASE		0x80000000	/* scause interrupt bit */
#define	T_IRQ_S_SOFT		(T_IRQ_BASE + 1)
#define	T_IRQ_S_TIMER		(T_IRQ_BASE + 5)
#define	T_IRQ_S_EXT		(T_IRQ_BASE + 9)
#define	T_IRQ_M_TIMER		(T_IRQ_BASE + 7)
#define	T_IRQ_M_EXT		(T_IRQ_BASE + 11)

#define	T_USER			0x100		/* not a cause: marker */
#define	T_PAGE_FAULT		T_LOAD_PAGE
#define	T_PROT_FAULT		T_STORE_PAGE

#endif /* !_MACHINE_TRAP_H_ */
