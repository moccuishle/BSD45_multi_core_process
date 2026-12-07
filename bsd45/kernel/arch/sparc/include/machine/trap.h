/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * trap.h - SPARC trap type numbers (TBR >> 4).
 */
#ifndef _MACHINE_TRAP_H_
#define _MACHINE_TRAP_H_

#define	T_RESET		0x00
#define	T_ILLINST	0x02
#define	T_PRIVINST	0x03
#define	T_FP_DISABLED	0x04
#define	T_WIN_OVF	0x05
#define	T_WIN_UNF	0x06
#define	T_ALIGN		0x07
#define	T_FP_EXC	0x08
#define	T_DATA_FAULT	0x09
#define	T_INST_FAULT	0x0a
#define	T_SYSCALL	0x88		/* ta 0x08 */
#define	T_BREAKPOINT	0x91		/* ta 0x01 */
#define	T_SIGRETURN	0x90		/* ta 0x10 */

#define	T_IRQ_BASE	0x10
#define	T_IRQ_1		0x11
#define	T_IRQ_10	0x1a
#define	T_IRQ_14	0x1e

#define	T_USER		0x100
#define	T_PAGE_FAULT	T_DATA_FAULT
#define	T_PROT_FAULT	T_DATA_FAULT

#endif /* !_MACHINE_TRAP_H_ */
