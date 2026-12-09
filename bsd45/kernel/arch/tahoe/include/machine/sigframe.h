/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * sigframe.h - Tahoe signal frame.
 */
#ifndef _MACHINE_SIGFRAME_H_
#define _MACHINE_SIGFRAME_H_

struct sigframe {
	unsigned	magic;
	unsigned	sig;
	unsigned	mask;
	unsigned	psl, pc, sp;
	unsigned	r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11;
	unsigned	ap, fp;
};

#define	SIGFRAME_MAGIC	0x53494746
#define	SIGFRAME_SIZE	(sizeof(struct sigframe))

/* chmk $SIGRETURN; nop */
#define	SIGTRAMP_LEN	8
#define	SIGTRAMP_BYTES	{ 0xbc, 0x8f, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00 }

/* S533/A4: sigreturn finds the frame past the 4-byte argument slot. */
#define	SIGFRAME_SP_OFFSET	(4 + SIGTRAMP_LEN)

#define	sf_ret(f)	((f)->r0)
#define	sf_arg1(f)	((f)->r0)
#define	sf_arg2(f)	((f)->r1)
#define	sf_arg3(f)	((f)->r2)
#define	sf_arg4(f)	((f)->r3)
#define	sf_arg5(f)	((f)->r4)
#define	sf_pc(f)	((f)->pc)
#define	sf_sp(f)	((f)->sp)

#endif /* !_MACHINE_SIGFRAME_H_ */
