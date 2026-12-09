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

/* 作用：陷阱帧，保存陷入内核时完整的用户态寄存器现场 */
struct trapframe {
	/* tf_zero/tf_at/tf_v0/tf_v1：陷阱帧：zero；陷阱帧：at；陷阱帧：v0；陷阱帧：v1 */
	int	tf_zero, tf_at, tf_v0, tf_v1;
	/* tf_a0/tf_a1/tf_a2/tf_a3：陷阱帧：a0；陷阱帧：a1；陷阱帧：a2；陷阱帧：a3 */
	int	tf_a0, tf_a1, tf_a2, tf_a3;
	/* tf_t0/tf_t1/tf_t2/tf_t3/tf_t4/tf_t5/tf_t6/tf_t7：陷阱帧：t0；陷阱帧：t1；陷阱帧：t2；陷阱帧
	 * ：t3；陷阱帧：t4；陷阱帧：t5；陷阱帧：t6；陷阱帧：t7
	 */
	int	tf_t0, tf_t1, tf_t2, tf_t3, tf_t4, tf_t5, tf_t6, tf_t7;
	/* tf_s0/tf_s1/tf_s2/tf_s3/tf_s4/tf_s5/tf_s6/tf_s7：陷阱帧：s0；陷阱帧：s1；陷阱帧：s2；陷阱帧
	 * ：s3；陷阱帧：s4；陷阱帧：s5；陷阱帧：s6；陷阱帧：s7
	 */
	int	tf_s0, tf_s1, tf_s2, tf_s3, tf_s4, tf_s5, tf_s6, tf_s7;
	/* tf_t8/tf_t9/tf_k0/tf_k1/tf_gp/tf_sp/tf_fp/tf_ra：陷阱帧：t8；陷阱帧：t9；陷阱帧：k0；陷阱帧
	 * ：k1；陷阱帧：gp；陷阱帧：栈指针；陷阱帧：帧指针/浮点状态；陷阱帧：ra
	 */
	int	tf_t8, tf_t9, tf_k0, tf_k1, tf_gp, tf_sp, tf_fp, tf_ra;
	/* tf_hi/tf_lo：陷阱帧：hi；陷阱帧：lo */
	int	tf_hi, tf_lo;
	/* tf_pc：陷阱帧：程序计数器 */
	int	tf_pc;		/* CP0 EPC */
	/* tf_status：陷阱帧：状态 */
	int	tf_status;	/* CP0 Status */
	/* tf_cause：陷阱帧：cause */
	int	tf_cause;	/* CP0 Cause */
	/* tf_badvaddr：陷阱帧：badvaddr */
	int	tf_badvaddr;	/* CP0 BadVAddr */
	/* tf_trapno：陷阱帧：trapno */
	int	tf_trapno;	/* T_* from machine/trap.h */
};

/* 作用：中断帧，保存中断发生时的寄存器现场 */
struct intrframe {
	/* trapframe/if_tf：中断/陷阱帧字段 trapframe（类型 struct）；网络接口：陷阱帧 */
	struct trapframe if_tf;
};

#endif /* !_MACHINE_FRAME_H_ */
