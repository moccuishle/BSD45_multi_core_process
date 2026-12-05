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
	/* disable interrupts */
	mfc0	$t0, $12
	li	$t1, 0xfffffffe
	and	$t0, $t0, $t1
	mtc0	$t0, $12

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
