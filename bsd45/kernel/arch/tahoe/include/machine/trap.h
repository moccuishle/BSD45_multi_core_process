/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * trap.h - Tahoe (VAX-family) exception vectors.
 */
#ifndef _MACHINE_TRAP_H_
#define _MACHINE_TRAP_H_

#define	T_RESET		0x00
#define	T_MCHECK	0x01
#define	T_KSTACK	0x02
#define	T_RSVDINST	0x03
#define	T_BREAKPOINT	0x04
#define	T_ARITH		0x05
#define	T_CHMK		0x06
#define	T_CHME		0x07
#define	T_CHMS		0x08
#define	T_CHMU		0x09
#define	T_EMT		0x10
#define	T_TRAP		0x11
#define	T_FAULT		0x12

#define	T_IRQ_BASE	0x40
#define	T_CLOCK		0x40

#define	T_USER		0x100
#define	T_PAGE_FAULT	T_FAULT
#define	T_PROT_FAULT	T_FAULT

#endif /* !_MACHINE_TRAP_H_ */
