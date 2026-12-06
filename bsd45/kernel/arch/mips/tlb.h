/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * tlb.h - MIPS32 TLB maintenance (arch-private).
 */
#ifndef _ARCH_MIPS_TLB_H_
#define _ARCH_MIPS_TLB_H_

/*
 * Invalidate the TLB entry that maps `va`.
 *
 * MIPS32 has no single "invalidate VA" instruction.  The software sequence
 * is: put the VPN in EntryHi, probe (tlbp), and, if an entry matched, write
 * it back with EntryLo0/1 = 0 (tlbwi).  tlbp reports "no match" by setting
 * the P bit of the Index register, so Index < 0 means nothing to do.
 */
static __inline__ void
mips_tlb_invalidate(unsigned va)
{
	unsigned idx;

	__asm __volatile(
	    "mtc0 %1, $10\n\t"		/* EntryHi = va */
	    "nop\n\t"
	    "tlbp\n\t"
	    "nop\n\t"			/* probe result is read after the slot */
	    "mfc0 %0, $0\n\t"		/* Index */
	    "bltz %0, 1f\n\t"
	    "nop\n\t"
	    "mtc0 $0, $2\n\t"		/* EntryLo0 = 0 */
	    "mtc0 $0, $3\n\t"		/* EntryLo1 = 0 */
	    "nop\n\t"
	    "tlbwi\n\t"
	    "nop\n\t"
	    "1:"
	    : "=&r" (idx) : "r" (va) : "memory");
}

#endif /* _ARCH_MIPS_TLB_H_ */
