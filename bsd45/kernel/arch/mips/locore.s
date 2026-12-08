/*
 * locore.s - MIPS32 kernel entry point.
 *
 * Provides the `start` symbol required by ENTRY(start) in the linker script.
 * The loader has placed the kernel at KERNBASE in kernel mode with the MMU
 * off; this stub sets up the stack, clears BSS, then calls the C main.
 * Symbols carry a leading underscore because the C side uses
 * -fleading-underscore.
 */
	.text
	.align	2
	.globl	start
	.ent	start
start:
	/* QEMU's loader starts us at the physical LMA (0x101000).  Both kuseg
	 * and kseg0 are unmapped while ERL=1, so hop to the kseg0 alias first;
	 * once ERL is cleared, fetching from 0x00101000 would be an address
	 * error. */
	la	$t0, 1f
	jr	$t0
	nop
1:
	/* Interrupts off, and out of ERL/EXL: mapped kseg2 windows (the KVA_*
	 * family) only go through the TLB when ERL=EXL=0. */
	mfc0	$t0, $12
	li	$t1, 0xfffffff8		/* clear IE(0), EXL(1), ERL(2) */
	and	$t0, $t0, $t1
	mtc0	$t0, $12
	mtc0	$zero, $6		/* Wired = 0: all 32 TLB slots usable */
	mtc0	$zero, $5		/* PageMask = 0: 4 KB pages */

	/* Early marker on the PIIX COM1 at physical 0x100003f8 (kseg1
	 * 0xb00003f8).  Proves the loader reached the kernel before any C
	 * console probe runs.  QEMU connects -serial to this UART. */
	li	$t0, 0xb00003f8
	li	$t1, 'B'
	sb	$t1, 0($t0)

	/* clear BSS */
	la	$t0, __bss_start
	la	$t1, __bss_end
1:	slt	$t2, $t0, $t1
	beq	$t2, $zero, 2f
	nop
	sw	$zero, 0($t0)
	addiu	$t0, $t0, 4
	b	1b
	nop
2:
	/* kernel stack */
	la	$sp, tmpstk

	/* The i386 port calls cninit() and vm_set_page_size() from machdep
	 * before main(); this port has no machdep layer, so do both here.
	 * PAGE_SIZE is cnt.v_page_size, which is 0 until vm_set_page_size()
	 * runs, and main() divides by it before any VM init. */
	jal	_cninit
	nop
	jal	_vm_set_page_size
	nop

	/*
	 * main(firstaddr) wants the first physical page after the image plus
	 * the bootstrap pages.  _end is a kseg0 virtual address, so subtract
	 * KERNBASE to hand the bump allocator a physical address.
	 */
	la	$a0, _end
	li	$t0, 0x80000000
	subu	$a0, $a0, $t0
	addiu	$a0, $a0, (4096 - 1) + (7 * 4096)
	li	$t0, -4096
	and	$a0, $a0, $t0
	jal	_main
	nop
3:	b	3b
	nop
	.end	start
	.size	start, .-start

	.bss
	.align	2
	.globl	tmpstk
tmpstk:	.space	16384
