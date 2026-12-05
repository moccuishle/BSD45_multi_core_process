/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * kswitch.s - cooperative kernel context switch (S21), MIPS32 version.
 *
 *	void kswitch(unsigned *old_sp, unsigned new_sp);
 *
 * o32 passes the two arguments in a0/a1.  Registers s0-s7 ($16-$23) and
 * gp/fp are callee-saved.  The switch saves them on the current stack, stores
 * the resulting sp in *old_sp, loads new_sp and pops them in reverse, then
 * jumps to ra (which resumes the restored thread).
 *
 * Symbols carry a leading underscore because the C side is compiled with
 * -fleading-underscore (tools-find.sh), matching the i386 ELF build.
 */
	.text
	.align	2
	.globl	_kswitch
	.ent	_kswitch
_kswitch:
	/* 12 callee-saved words: s0-s7, gp, fp, ra */
	addiu	$sp, $sp, -48
	sw	$ra, 44($sp)
	sw	$fp, 40($sp)
	sw	$gp, 36($sp)
	sw	$s7, 32($sp)
	sw	$s6, 28($sp)
	sw	$s5, 24($sp)
	sw	$s4, 20($sp)
	sw	$s3, 16($sp)
	sw	$s2, 12($sp)
	sw	$s1, 8($sp)
	sw	$s0, 4($sp)
	sw	$sp, 0($a0)		/* *old_sp = frame base */
	move	$sp, $a1		/* switch to the new stack */
	lw	$s0, 4($sp)
	lw	$s1, 8($sp)
	lw	$s2, 12($sp)
	lw	$s3, 16($sp)
	lw	$s4, 20($sp)
	lw	$s5, 24($sp)
	lw	$s6, 28($sp)
	lw	$s7, 32($sp)
	lw	$gp, 36($sp)
	lw	$fp, 40($sp)
	lw	$ra, 44($sp)
	addiu	$sp, $sp, 48
	jr	$ra
	nop
	.end	_kswitch
	.size	_kswitch, .-_kswitch
