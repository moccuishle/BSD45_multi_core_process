/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * ioapic.h - register layout of the IOAPIC window (S440).
 */
#ifndef _ARCH_I386_IOAPIC_H_
#define _ARCH_I386_IOAPIC_H_

#define	IOREGSEL	0x00
#define	IOWIN		0x10
#define	IOAPICID	0x00
#define	IOAPICVER	0x01
#define	IOAPICARB	0x02
#define	IOREDTBL	0x10	/* first redirection entry (2 regs each) */

#endif /* _ARCH_I386_IOAPIC_H_ */
