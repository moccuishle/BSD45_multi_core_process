/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * ioapic.h - register layout of the IOAPIC window (S440).
 *
 * The MIPS port compiles the same routing backend as i386; the register
 * offsets are properties of the IOAPIC device, not of the CPU.
 */
#ifndef _ARCH_MIPS_IOAPIC_H_
#define _ARCH_MIPS_IOAPIC_H_

#define	IOREGSEL	0x00
#define	IOWIN		0x10
#define	IOAPICID	0x00
#define	IOAPICVER	0x01
#define	IOAPICARB	0x02
#define	IOREDTBL	0x10	/* first redirection entry (2 regs each) */

#endif /* _ARCH_MIPS_IOAPIC_H_ */
