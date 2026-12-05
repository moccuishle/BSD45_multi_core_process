/*
 * ap_tramp.s - AMD64 AP startup trampoline for BSD45 SMP.
 *
 * Linked as a RAW binary at physical 0x7000 (like the i386 twin), because
 * the AP starts in real mode where absolute addresses are physical.  The BSP
 * copies the blob to 0x7000, patches the data block at 0x7300, then sends
 * INIT-SIPI-SIPI.
 *
 * Flow: real mode -> load BSP GDT -> protected mode -> long mode (PAE + LME)
 * -> load the kernel PML4 -> set RSP to a kernel stack -> call the patched
 * _ap_entry pointer with the CPU id.
 *
 * Data block offsets are part of the ABI with smp.c (same as i386):
 *   0x7300  gdtr: 2-byte limit + 8-byte physical base
 *   0x7308  page table (PML4) physical address
 *   0x7310  AP stack top (virtual)
 *   0x7318  cpu id
 *   0x7320  ap_start() virtual address
 */
	.code16
	.globl	_ap_tramp_start
_ap_tramp_start:
	cli
	cld
	xorl	%eax, %eax
	movw	%ax, %ds
	movw	%ax, %es
	movw	%ax, %ss

	lgdt	0x7300

	/* protected mode, paging off */
	movl	%cr0, %eax
	orl	$0x1, %eax
	movl	%eax, %cr0

	/* far jump to 32-bit stub: selector 0x08 */
	.byte	0x66, 0xea
	.long	_ap_prot32
	.word	0x0008

	.align	16, 0x90
_ap_prot32:
	.code32
	movw	$0x10, %ax
	movw	%ax, %ds
	movw	%ax, %es
	movw	%ax, %ss
	movw	%ax, %fs
	movw	%ax, %gs

	/* enable PAE */
	movl	%cr4, %eax
	orl	$0x20, %eax
	movl	%eax, %cr4

	/* load PML4 (physical, patched at 0x7308) */
	movl	0x7308, %eax
	movl	%eax, %cr3

	/* EFER.LME | SCE */
	movl	$0xc0000080, %ecx
	rdmsr
	orl	$0x101, %eax
	wrmsr

	/* paging | protected mode */
	movl	%cr0, %eax
	orl	$0x80000001, %eax
	movl	%eax, %cr0

	/* far jump into long mode: selector 0x08 (64-bit code) */
	.byte	0xea
	.long	_ap_long64
	.word	0x0008

	.align	16, 0x90
_ap_long64:
	.code64
	movw	$0x10, %ax
	movw	%ax, %ds
	movw	%ax, %es
	movw	%ax, %ss
	movw	%ax, %fs
	movw	%ax, %gs

	/* AP stack top (VA, patched at 0x7310) */
	movq	0x7310, %rsp

	/* ap_start(cpu_id) through the patched entry pointer at 0x7320 */
	movl	0x7318, %edi
	call	*0x7320

1:	hlt
	jmp	1b

	.org	0x200
	.globl	_ap_gdt
_ap_gdt:
	.quad	0			/* null */
	.quad	0x00af9a000000ffff	/* 64-bit code: base 0, limit 4G */
	.quad	0x00af92000000ffff	/* 64-bit data: base 0, limit 4G */

/*
 * Data block.  Offsets are patched by smp.c.
 */
	.org	0x300
	.globl	_ap_gdtr
_ap_gdtr:	.word	23
		.quad	0x7200
	.globl	_ap_pd
_ap_pd:		.quad	0
	.globl	_ap_stack
_ap_stack:	.quad	0
	.globl	_ap_cpuid
_ap_cpuid:	.long	0
	.globl	_ap_entry
_ap_entry:	.quad	0

	.globl	_ap_tramp_end
_ap_tramp_end:
	.section	.note.GNU-stack,"",@progbits
