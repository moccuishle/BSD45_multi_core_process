/*
 * locore.s - RISC-V (RV32) kernel entry point.
 *
 * Provides the `start` symbol required by ENTRY(start) in the linker script.
 * The loader has placed the kernel at KERNBASE in S-mode with the MMU off;
 * this stub sets up the stack, clears BSS, then calls the C main.  Symbols
 * carry a leading underscore because the C side uses -fleading-underscore.
 */
	.text
	.align	2
	.globl	start
	.type	start,@function
start:
	/* disable supervisor interrupts */
	csrc	sstatus, 0x00000002		/* SIE */

	/* clear BSS */
	la	t0, __bss_start
	la	t1, __bss_end
1:	bge	t0, t1, 2f
	sw	zero, 0(t0)
	addi	t0, t0, 4
	j	1b
2:
	/* kernel stack */
	la	sp, tmpstk
	call	_main
3:	wfi
	j	3b
	.size	start, .-start

	.bss
	.align	2
	.globl	tmpstk
tmpstk:	.space	16384
	.section	.note.GNU-stack,"",@progbits
