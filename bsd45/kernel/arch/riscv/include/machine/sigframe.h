/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * sigframe.h - RISC-V signal frame.
 *
 * The trampoline issues `li a7, 103; ecall` (sigreturn) and then spins.
 * 中文：trampoline 执行 `li a7, 103; ecall`（sigreturn），随后自旋。
 */
#ifndef _MACHINE_SIGFRAME_H_
#define _MACHINE_SIGFRAME_H_

struct sigframe {
	unsigned	magic;
	unsigned	sig;
	unsigned	mask;
	unsigned	ra, sp, gp, tp;
	unsigned	t0, t1, t2, s0, s1;
	unsigned	a0, a1, a2, a3, a4, a5, a6, a7;
	unsigned	s2, s3, s4, s5, s6, s7, s8, s9, s10, s11;
	unsigned	t3, t4, t5, t6;
	unsigned	sstatus, sepc;
};

#define	SIGFRAME_MAGIC	0x53494746
#define	SIGFRAME_SIZE	(sizeof(struct sigframe))

/* li a7,103; ecall; j . */
#define	SIGTRAMP_LEN	16
#define	SIGTRAMP_BYTES	{ 0x93, 0x08, 0x70, 0x06, 0x73, 0x00, 0x00, 0x00, \
			  0x6f, 0x00, 0x00, 0x00, 0x13, 0x00, 0x00, 0x00 }

/* S533/A4: sigreturn finds the frame past the 4-byte argument slot. */
#define	SIGFRAME_SP_OFFSET	(4 + SIGTRAMP_LEN)

#define	sf_ret(f)	((f)->a0)
#define	sf_arg1(f)	((f)->a0)
#define	sf_arg2(f)	((f)->a1)
#define	sf_arg3(f)	((f)->a2)
#define	sf_arg4(f)	((f)->a3)
#define	sf_arg5(f)	((f)->a4)
#define	sf_pc(f)	((f)->sepc)
#define	sf_sp(f)	((f)->sp)

#endif /* !_MACHINE_SIGFRAME_H_ */
