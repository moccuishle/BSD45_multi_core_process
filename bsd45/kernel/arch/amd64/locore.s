/*
 * locore.s - AMD64 kernel entry point.
 *
 * Provides the `start` symbol required by ENTRY(start) in the linker script.
 * The stage-2 loader has already placed the ELF at KERNBASE and set up a
 * flat 64-bit environment; this stub sets up the kernel data segments and
 * stack, clears BSS, then calls the C main.  Symbols carry a leading
 * underscore because the C side is compiled with -fleading-underscore.
 */
	.section .text
	.globl	start
	.type	start,@function
	.align	16
start:
	/* set up kernel data segments */
	mov	$0x10, %ax
	mov	%ax, %ds
	mov	%ax, %es
	mov	%ax, %ss
	mov	%ax, %fs
	mov	%ax, %gs

	/* clear BSS */
	lea	_bss(%rip), %rdi
	lea	_ebss(%rip), %rcx
	xor	%eax, %eax
	rep stosb

	/* kernel stack */
	lea	tmpstk(%rip), %rsp
	cld
	call	_main
1:	hlt
	jmp	1b
	.size	start, .-start

	.section .bss
	.align	16
	.globl	tmpstk
tmpstk:	.space	16384

	.section .note.GNU-stack,"",@progbits
