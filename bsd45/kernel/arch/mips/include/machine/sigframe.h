/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * sigframe.h - the signal frame handed to a user handler, MIPS32 definition.
 *
 * S512: replaces the i386 copy.  The frame mirrors the MIPS register file the
 * handler is entered with; the trampoline re-enters sigreturn (syscall 103)
 * with v0 = 103 and `syscall`.
 * 中文：替换 i386 拷贝。帧对应处理器进入信号处理函数时的 MIPS 寄存器组；跳板以
 * v0 = 103 加 `syscall` 重入 sigreturn（系统调用 103）。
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
	/* zero/at/v0/v1：进程/信号上下文字段 zero（类型 unsigned）；进程/信号上下文字段 at（类型
	 * unsigned）；进程/信号上下文字段 v0（类型 unsigned）；进程/信号上下文字段 v1（类型 unsigned）
	 */
	unsigned	zero, at, v0, v1;
	/* a0/a1/a2/a3：进程/信号上下文字段 a0（类型 unsigned）；进程/信号上下文字段 a1（类型
	 * unsigned）；进程/信号上下文字段 a2（类型 unsigned）；进程/信号上下文字段 a3（类型 unsigned）
	 */
	unsigned	a0, a1, a2, a3;
	/* t0/t1/t2/t3/t4/t5/t6/t7：进程/信号上下文字段 t0（类型 unsigned）；进程/信号上下文字段
	 * t1（类型 unsigned）；进程/信号上下文字段 t2（类型 unsigned）；进程/信号上下文字段 t3（类型
	 * unsigned）；进程/信号上下文字段 t4（类型 unsigned）；进程/信号上下文字段 t5（类型
	 * unsigned）；进程/信号上下文字段 t6（类型 unsigned）；进程/信号上下文字段 t7（类型 unsigned）
	 */
	unsigned	t0, t1, t2, t3, t4, t5, t6, t7;
	/* s0/s1/s2/s3/s4/s5/s6/s7：进程/信号上下文字段 s0（类型 unsigned）；进程/信号上下文字段
	 * s1（类型 unsigned）；进程/信号上下文字段 s2（类型 unsigned）；进程/信号上下文字段 s3（类型
	 * unsigned）；进程/信号上下文字段 s4（类型 unsigned）；进程/信号上下文字段 s5（类型
	 * unsigned）；进程/信号上下文字段 s6（类型 unsigned）；进程/信号上下文字段 s7（类型 unsigned）
	 */
	unsigned	s0, s1, s2, s3, s4, s5, s6, s7;
	/* t8/t9/k0/k1/gp/sp/fp/ra：进程/信号上下文字段 t8（类型 unsigned）；进程/信号上下文字段
	 * t9（类型 unsigned）；进程/信号上下文字段 k0（类型 unsigned）；进程/信号上下文字段 k1（类型
	 * unsigned）；进程/信号上下文字段 gp（类型
	 * unsigned）；栈指针；帧指针/浮点状态；进程/信号上下文字段 ra（类型 unsigned）
	 */
	unsigned	t8, t9, k0, k1, gp, sp, fp, ra;
	/* hi/lo/pc/status：进程/信号上下文字段 hi（类型 unsigned）；进程/信号上下文字段 lo（类型 unsigned）；程序计数器；状态 */
	unsigned	hi, lo, pc, status;
	/* arg5：进程/信号上下文字段 arg5（类型 unsigned） */
	unsigned	arg5;
};

#define	SIGFRAME_MAGIC	0x53494746	/* "SIGF" - deliberately port-independent */
#define	SIGFRAME_SIZE	(sizeof(struct sigframe))

/*
 * addiu v0, zero, 103 ; syscall ; break 0
 * 0x24020067           0x0000000c   0x0000000d  (little-endian bytes below)
 */
#define	SIGTRAMP_LEN	12
#define	SIGTRAMP_BYTES	{ 0x67, 0x00, 0x02, 0x24,	/* addiu v0,zero,103 */ \
			  0x0c, 0x00, 0x00, 0x00,	/* syscall          */ \
			  0x0d, 0x00, 0x00, 0x00 }	/* break 0          */

/* S533/A4: sigreturn finds the frame past the 4-byte argument slot. */
#define	SIGFRAME_SP_OFFSET	(4 + SIGTRAMP_LEN)

#define	sf_ret(f)	((f)->v0)
#define	sf_arg1(f)	((f)->a0)
#define	sf_arg2(f)	((f)->a1)
#define	sf_arg3(f)	((f)->a2)
#define	sf_arg4(f)	((f)->a3)
#define	sf_arg5(f)	((f)->arg5)
#define	sf_pc(f)	((f)->pc)
#define	sf_sp(f)	((f)->sp)

#endif /* !_MACHINE_SIGFRAME_H_ */
