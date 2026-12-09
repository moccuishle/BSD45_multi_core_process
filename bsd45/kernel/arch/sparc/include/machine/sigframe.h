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

/* 作用：用户栈上构造的信号处理帧，供信号返回时恢复现场 */
struct sigframe {
	/* magic：魔数（格式标识） */
	unsigned	magic;
	/* sig：信号编号 */
	unsigned	sig;
	/* mask：位掩码 */
	unsigned	mask;
	/* psr/pc/npc/y：进程/信号上下文字段 psr（类型 unsigned）；程序计数器；进程/信号上下文字段 npc（类型 unsigned）；Y 坐标 */
	unsigned	psr, pc, npc, y;
	/* g1/g2/g3/g4/g5/g6/g7：进程/信号上下文字段 g1（类型 unsigned）；进程/信号上下文字段 g2（类型
	 * unsigned）；进程/信号上下文字段 g3（类型 unsigned）；进程/信号上下文字段 g4（类型
	 * unsigned）；进程/信号上下文字段 g5（类型 unsigned）；进程/信号上下文字段 g6（类型
	 * unsigned）；进程/信号上下文字段 g7（类型 unsigned）
	 */
	unsigned	g1, g2, g3, g4, g5, g6, g7;
	/* o0/o1/o2/o3/o4/o5/o6/o7：进程/信号上下文字段 o0（类型 unsigned）；进程/信号上下文字段
	 * o1（类型 unsigned）；进程/信号上下文字段 o2（类型 unsigned）；进程/信号上下文字段 o3（类型
	 * unsigned）；进程/信号上下文字段 o4（类型 unsigned）；进程/信号上下文字段 o5（类型
	 * unsigned）；进程/信号上下文字段 o6（类型 unsigned）；进程/信号上下文字段 o7（类型 unsigned）
	 */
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
