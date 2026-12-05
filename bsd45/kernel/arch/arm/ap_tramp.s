/*
 * ap_tramp.s - ARM (AArch32) secondary CPU startup trampoline.
 *
 * Linked as a RAW blob at physical 0x7000 (same placement as the i386 twin).
 * On ARM the BSP releases secondary CPUs from a holding pen: they poll the
 * release address, then jump through the patched entry pointer with their
 * MPIDR (cpu id).  No real-mode transition is needed.
 *
 * Data block (patched by smp.c), kept at the same ABI offsets:
 *   0x7300  release flag (0 -> 1 when the secondary may start)
 *   0x7304  page table (TTBR0) physical address
 *   0x7308  AP stack top (virtual)
 *   0x730c  cpu id
 *   0x7310  ap_start() virtual address
 */
	.text
	.align	2
	.globl	_ap_tramp_start
_ap_tramp_start:
	/* wait for the BSP to publish the page table and set the release flag */
1:	ldr	r0, =0x7300
	ldr	r1, [r0]
	cmp	r1, #0
	beq	1b

	/* load TTBR0 */
	ldr	r2, [r0, #4]
	mcr	p15, 0, r2, c2, c0, 0
	isb

	/* set up the AP stack */
	ldr	sp, [r0, #8]

	/* cpu id and entry pointer */
	ldr	r0, [r0, #12]
	ldr	r3, =0x7310
	ldr	r3, [r3]
	blx	r3

2:	wfi
	b	2b

	.org	0x300
	.globl	_ap_release
_ap_release:	.word	0
	.globl	_ap_pd
_ap_pd:		.word	0
	.globl	_ap_stack
_ap_stack:	.word	0
	.globl	_ap_cpuid
_ap_cpuid:	.word	0
	.globl	_ap_entry
_ap_entry:	.word	0

	.globl	_ap_tramp_end
_ap_tramp_end:
	.ltorg
	.section	.note.GNU-stack,"",%progbits
