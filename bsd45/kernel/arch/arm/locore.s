/*
 * locore.s - ARM (AArch32) kernel entry point.
 *
 * Provides the `start` symbol required by ENTRY(start) in the linker script.
 * The loader has placed the kernel at KERNBASE in SVC mode with the MMU off;
 * this stub sets up the stack, clears BSS, then calls the C main.  Symbols
 * carry a leading underscore because the C side uses -fleading-underscore.
 */
	.text
	.align	2
	.globl	start
	.type	start,%function
start:
	/* mask interrupts, SVC mode */
	cpsid	iaf

	/* clear BSS */
	ldr	r0, =__bss_start
	ldr	r1, =__bss_end
	mov	r2, #0
1:	cmp	r0, r1
	strlo	r2, [r0], #4
	blo	1b

	/* kernel stack */
	ldr	sp, =tmpstk
	bl	_main
1:	b	1b
	.size	start, .-start

	.bss
	.align	2
	.globl	tmpstk
tmpstk:	.space	16384
	.section	.note.GNU-stack,"",%progbits
