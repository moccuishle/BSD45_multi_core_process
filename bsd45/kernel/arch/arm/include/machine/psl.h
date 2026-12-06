/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * psl.h - ARMv7-A program status (CPSR) bits.
 *
 * P2: CPSR is not EFLAGS.  The mode field is bits[4:0], the interrupt masks
 * are A/I/F, and the condition flags sit in the top four bits.  There is no
 * PSL_ALLCC here: the 4.3BSD wait compatibility path that needs it is guarded
 * by #ifdef PSL_ALLCC in sys/kern_exit.c, so leaving it undefined is correct
 * for this port.
 */
#ifndef _MACHINE_PSL_H_
#define _MACHINE_PSL_H_

/* mode field, bits[4:0] */
#define	PSR_MODE_MASK	0x0000001f
#define	PSR_MODE_USR	0x00000010
#define	PSR_MODE_FIQ	0x00000011
#define	PSR_MODE_IRQ	0x00000012
#define	PSR_MODE_SVC	0x00000013
#define	PSR_MODE_ABT	0x00000017
#define	PSR_MODE_UND	0x0000001b
#define	PSR_MODE_SYS	0x0000001f

/* control bits */
#define	PSR_T		0x00000020	/* Thumb execution state */
#define	PSR_F		0x00000040	/* FIQ mask */
#define	PSR_I		0x00000080	/* IRQ mask */
#define	PSR_A		0x00000100	/* asynchronous abort mask */
#define	PSR_E		0x00000200	/* endianness (0 = little) */
#define	PSR_IT_MASK	0x0600fc00	/* IT state (Thumb) */
#define	PSR_JAZELLE	0x01000000	/* Jazelle state */
#define	PSR_Q		0x08000000	/* sticky saturation */
#define	PSR_V		0x10000000	/* overflow */
#define	PSR_C		0x20000000	/* carry / borrow */
#define	PSR_Z		0x40000000	/* zero */
#define	PSR_N		0x80000000	/* negative */

#define	PSR_CC_MASK	(PSR_N|PSR_Z|PSR_C|PSR_V)	/* all condition flags */
#define	PSR_INT_MASK	(PSR_A|PSR_I|PSR_F)

/* "interrupts enabled" means both IRQ and FIQ unmasked */
#define	PSR_INT_ENABLE	0

#endif /* _MACHINE_PSL_H_ */
