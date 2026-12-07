/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * frame.h - MIPS32 exception stack frames.
 *
 * S512: replaces the i386 copy.  MIPS has no ds/es/eip; an exception saves the
 * 32 general registers, HI/LO and the CP0 state the handler needs (EPC in
 * tf_pc, Status, Cause, BadVAddr).
 * 中文：替换 i386 拷贝。MIPS 没有 ds/es/eip；异常保存 32 个通用寄存器、HI/LO
 * 以及处理程序需要的 CP0 状态（EPC 放 tf_pc，另有 Status、Cause、BadVAddr）。
 */
#ifndef _MACHINE_FRAME_H_
#define _MACHINE_FRAME_H_

struct trapframe {
	int	tf_zero, tf_at, tf_v0, tf_v1;
	int	tf_a0, tf_a1, tf_a2, tf_a3;
	int	tf_t0, tf_t1, tf_t2, tf_t3, tf_t4, tf_t5, tf_t6, tf_t7;
	int	tf_s0, tf_s1, tf_s2, tf_s3, tf_s4, tf_s5, tf_s6, tf_s7;
	int	tf_t8, tf_t9, tf_k0, tf_k1, tf_gp, tf_sp, tf_fp, tf_ra;
	int	tf_hi, tf_lo;
	int	tf_pc;		/* CP0 EPC */
	int	tf_status;	/* CP0 Status */
	int	tf_cause;	/* CP0 Cause */
	int	tf_badvaddr;	/* CP0 BadVAddr */
	int	tf_trapno;	/* T_* from machine/trap.h */
};

struct intrframe {
	struct trapframe if_tf;
};

#endif /* !_MACHINE_FRAME_H_ */
