/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * kswitch.s - cooperative kernel context switch (S21), ARM (AArch32) version.
 *
 *	void kswitch(unsigned *old_sp, unsigned new_sp);
 *
 * AAPCS passes the two arguments in r0/r1.  Registers r4-r11 and lr are
 * callee-saved on ARM; the switch saves them on the current stack, stores the
 * resulting sp in *old_sp, loads new_sp and pops them in reverse.  Returning
 * via lr resumes the thread whose stack we just restored.
 *
 * Symbols carry a leading underscore because the C side is compiled with
 * -fleading-underscore (tools-find.sh), matching the i386 ELF build.
 */
	.text
	.align	2
	.global	_kswitch
	.type	_kswitch,%function
_kswitch:
	/* Save r4-r11 and lr below the current sp.  stmdb with sp! predecrements
	 * by 9 words and leaves sp pointing at the saved r4 (the frame base). */
	stmdb	sp!, {r4-r11, lr}
	str	sp, [r0]		/* *old_sp = saved frame base */
	mov	sp, r1			/* switch to the new stack */
	ldmia	sp!, {r4-r11, lr}	/* restore the incoming thread */
	bx	lr
	.size	_kswitch, .-_kswitch
	.section	.note.GNU-stack,"",%progbits
