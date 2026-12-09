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

/* 作用：用户栈上构造的信号处理帧，供信号返回时恢复现场 */
struct sigframe {
	/* magic：魔数（格式标识） */
	unsigned	magic;
	/* sig：信号编号 */
	unsigned	sig;
	/* mask：位掩码 */
	unsigned	mask;
	/* ra/sp/gp/tp：进程/信号上下文字段 ra（类型 unsigned）；栈指针；进程/信号上下文字段 gp（类型 unsigned）；终端指针 */
	unsigned	ra, sp, gp, tp;
	/* t0/t1/t2/s0/s1：进程/信号上下文字段 t0（类型 unsigned）；进程/信号上下文字段 t1（类型
	 * unsigned）；进程/信号上下文字段 t2（类型 unsigned）；进程/信号上下文字段 s0（类型
	 * unsigned）；进程/信号上下文字段 s1（类型 unsigned）
	 */
	unsigned	t0, t1, t2, s0, s1;
	/* a0/a1/a2/a3/a4/a5/a6/a7：进程/信号上下文字段 a0（类型 unsigned）；进程/信号上下文字段
	 * a1（类型 unsigned）；进程/信号上下文字段 a2（类型 unsigned）；进程/信号上下文字段 a3（类型
	 * unsigned）；进程/信号上下文字段 a4（类型 unsigned）；进程/信号上下文字段 a5（类型
	 * unsigned）；进程/信号上下文字段 a6（类型 unsigned）；进程/信号上下文字段 a7（类型 unsigned）
	 */
	unsigned	a0, a1, a2, a3, a4, a5, a6, a7;
	/* s2/s3/s4/s5/s6/s7/s8/s9/s10/s11：进程/信号上下文字段 s2（类型
	 * unsigned）；进程/信号上下文字段 s3（类型 unsigned）；进程/信号上下文字段 s4（类型
	 * unsigned）；进程/信号上下文字段 s5（类型 unsigned）；进程/信号上下文字段 s6（类型
	 * unsigned）；进程/信号上下文字段 s7（类型 unsigned）；进程/信号上下文字段 s8（类型
	 * unsigned）；进程/信号上下文字段 s9（类型 unsigned）；进程/信号上下文字段 s10（类型
	 * unsigned）；进程/信号上下文字段 s11（类型 unsigned）
	 */
	unsigned	s2, s3, s4, s5, s6, s7, s8, s9, s10, s11;
	/* t3/t4/t5/t6：进程/信号上下文字段 t3（类型 unsigned）；进程/信号上下文字段 t4（类型
	 * unsigned）；进程/信号上下文字段 t5（类型 unsigned）；进程/信号上下文字段 t6（类型 unsigned）
	 */
	unsigned	t3, t4, t5, t6;
	/* sstatus/sepc：进程/信号上下文字段 sstatus（类型 unsigned）；进程/信号上下文字段 sepc（类型 unsigned） */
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
