/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * sigframe.h - SPARC signal frame.
 *
 * SPARC delivers signal arguments in o0-o2 and returns through a `ta 0x10`
 * (software trap) trampoline.
 * 中文：SPARC 用 o0-o2 传信号参数，经 `ta 0x10`（软件陷阱）trampoline 返回。
 */
#ifndef _MACHINE_SIGFRAME_H_
#define _MACHINE_SIGFRAME_H_

struct sigframe {
	unsigned	magic;
	unsigned	sig;
	unsigned	mask;
	unsigned	psr, pc, npc, y;
	unsigned	g1, g2, g3, g4, g5, g6, g7;
	unsigned	o0, o1, o2, o3, o4, o5, o6, o7;
};

#define	SIGFRAME_MAGIC	0x53494746
#define	SIGFRAME_SIZE	(sizeof(struct sigframe))

/* ta 0x10; nop */
#define	SIGTRAMP_LEN	8
#define	SIGTRAMP_BYTES	{ 0x91, 0xd0, 0x20, 0x10, 0x01, 0x00, 0x00, 0x00 }

/* S533/A4: sigreturn finds the frame past the 4-byte argument slot. */
#define	SIGFRAME_SP_OFFSET	(4 + SIGTRAMP_LEN)

#define	sf_ret(f)	((f)->o0)
#define	sf_arg1(f)	((f)->o0)
#define	sf_arg2(f)	((f)->o1)
#define	sf_arg3(f)	((f)->o2)
#define	sf_arg4(f)	((f)->o3)
#define	sf_arg5(f)	((f)->o4)
#define	sf_pc(f)	((f)->pc)
#define	sf_sp(f)	((f)->o6)

#endif /* !_MACHINE_SIGFRAME_H_ */
