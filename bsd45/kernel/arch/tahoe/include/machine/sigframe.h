/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * sigframe.h - Tahoe signal frame.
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
	/* psl/pc/sp：进程/信号上下文字段 psl（类型 unsigned）；程序计数器；栈指针 */
	unsigned	psl, pc, sp;
	/* r0/r1/r2/r3/r4/r5/r6/r7/r8/r9/r10/r11：进程/信号上下文字段 r0（类型
	 * unsigned）；进程/信号上下文字段 r1（类型 unsigned）；进程/信号上下文字段 r2（类型
	 * unsigned）；进程/信号上下文字段 r3（类型 unsigned）；进程/信号上下文字段 r4（类型
	 * unsigned）；进程/信号上下文字段 r5（类型 unsigned）；进程/信号上下文字段 r6（类型
	 * unsigned）；进程/信号上下文字段 r7（类型 unsigned）；进程/信号上下文字段 r8（类型
	 * unsigned）；进程/信号上下文字段 r9（类型 unsigned）；进程/信号上下文字段 r10（类型
	 * unsigned）；进程/信号上下文字段 r11（类型 unsigned）
	 */
	unsigned	r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11;
	/* ap/fp：参数指针；帧指针/浮点状态 */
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
