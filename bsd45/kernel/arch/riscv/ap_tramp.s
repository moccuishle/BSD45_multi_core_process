/*
 * ap_tramp.s - RISC-V (RV32) secondary CPU startup trampoline.
 *
 * Linked as a RAW blob at physical 0x7000 (same placement as the i386 twin).
 * On RISC-V the BSP releases harts from a WFI loop via CLINT MSIP; they then
 * load the page table and jump through the patched entry pointer.
 *
 * Data block (patched by smp.c):
 *   0x7300  release flag (0 -> 1)
 *   0x7304  page table (SATP) physical address
 *   0x7308  AP stack top (virtual)
 *   0x730c  hart id
 *   0x7310  ap_start() virtual address
 */
	.text
	.align	2
	.globl	_ap_tramp_start
	.type	_ap_tramp_start,@function
_ap_tramp_start:
	/* wait for the BSP to publish the page table and set the release flag */
1:	lui	t0, 0x7300 >> 12
	lw	t1, 0(t0)
	beqz	t1, 1b

	/* load SATP */
	lw	t2, 4(t0)
	csrw	satp, t2

	/* set up the AP stack */
	lw	sp, 8(t0)

	/* hart id and entry pointer */
	lw	a0, 12(t0)
	lw	t3, 16(t0)
	jr	t3

2:	wfi
	j	2b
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
	.section	.note.GNU-stack,"",@progbits
