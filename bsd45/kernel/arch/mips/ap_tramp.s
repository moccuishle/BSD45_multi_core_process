/*
 * ap_tramp.s - MIPS32 secondary CPU startup trampoline.
 *
 * Linked as a RAW blob at physical 0x7000 (same placement as the i386 twin).
 * On MIPS the BSP releases secondary CPUs from a low-power loop: they poll
 * the release flag then jump through the patched entry pointer.
 *
 * Data block (patched by smp.c):
 *   0x7300  release flag (0 -> 1)
 *   0x7304  page table (Context) physical address
 *   0x7308  AP stack top (virtual)
 *   0x730c  cpu id
 *   0x7310  ap_start() virtual address
 */
	.text
	.align	2
	.globl	_ap_tramp_start
	.ent	_ap_tramp_start
_ap_tramp_start:
	/* wait for the BSP to publish the page table and set the release flag */
1:	lui	$t0, 0x7300 & 0xffff0000
	ori	$t0, $t0, 0x7300 & 0xffff
	lw	$t1, 0($t0)
	beq	$t1, $zero, 1b
	nop

	/* load Context register */
	lw	$t2, 4($t0)
	mtc0	$t2, $4

	/* set up the AP stack */
	lw	$sp, 8($t0)

	/* cpu id and entry pointer */
	lw	$a0, 12($t0)
	lw	$t3, 16($t0)
	jalr	$t3
	nop

2:	b	2b
	nop
	.end	_ap_tramp_start
	.size	_ap_tramp_start, .-_ap_tramp_start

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
