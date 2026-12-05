/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * kswitch.s - cooperative kernel context switch (S21), RISC-V (RV32) version.
 *
 *	void kswitch(unsigned *old_sp, unsigned new_sp);
 *
 * The RISC-V calling convention passes the two arguments in a0/a1.  Registers
 * s0-s11 are callee-saved; the switch saves them plus ra on the current stack,
 * stores the resulting sp in *old_sp, loads new_sp and pops them in reverse,
 * then returns via ra (resuming the restored thread).
 *
 * Symbols carry a leading underscore because the C side is compiled with
 * -fleading-underscore (tools-find.sh), matching the i386 ELF build.
 */
	.text
	.align	2
	.globl	_kswitch
	.type	_kswitch,@function
_kswitch:
	/* 14 callee-saved words: ra, s0-s11, tp */
	addi	sp, sp, -56
	sw	ra, 52(sp)
	sw	tp, 48(sp)
	sw	s11, 44(sp)
	sw	s10, 40(sp)
	sw	s9, 36(sp)
	sw	s8, 32(sp)
	sw	s7, 28(sp)
	sw	s6, 24(sp)
	sw	s5, 20(sp)
	sw	s4, 16(sp)
	sw	s3, 12(sp)
	sw	s2, 8(sp)
	sw	s1, 4(sp)
	sw	s0, 0(sp)
	sw	sp, 0(a0)		/* *old_sp = frame base */
	mv	sp, a1			/* switch to the new stack */
	lw	s0, 0(sp)
	lw	s1, 4(sp)
	lw	s2, 8(sp)
	lw	s3, 12(sp)
	lw	s4, 16(sp)
	lw	s5, 20(sp)
	lw	s6, 24(sp)
	lw	s7, 28(sp)
	lw	s8, 32(sp)
	lw	s9, 36(sp)
	lw	s10, 40(sp)
	lw	s11, 44(sp)
	lw	tp, 48(sp)
	lw	ra, 52(sp)
	addi	sp, sp, 56
	ret
	.size	_kswitch, .-_kswitch
	.section	.note.GNU-stack,"",@progbits
