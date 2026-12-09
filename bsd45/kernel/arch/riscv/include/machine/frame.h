/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * frame.h - RISC-V trap frame.
 *
 * On a trap the hart banks sp/tp and jumps through stvec; the entry saves the
 * integer register file plus sstatus/sepc/scause/stval.  The struct lists the
 * saved words in the order the entry stub stores them.
 * 中文：陷入时 hart 保存 sp/tp 并经 stvec 跳转；入口保存整数寄存器组与
 * sstatus/sepc/scause/stval。结构按入口桩的存储顺序排列。
 */
#ifndef _MACHINE_FRAME_H_
#define _MACHINE_FRAME_H_

/* 作用：陷阱帧，保存陷入内核时完整的用户态寄存器现场 */
struct trapframe {
	/* tf_ra：陷阱帧：ra */
	unsigned	tf_ra;		/* x1 */
	/* tf_sp：陷阱帧：栈指针 */
	unsigned	tf_sp;		/* x2 */
	/* tf_gp：陷阱帧：gp */
	unsigned	tf_gp;		/* x3 */
	/* tf_tp：陷阱帧：终端指针 */
	unsigned	tf_tp;		/* x4 */
	/* tf_t0/tf_t1/tf_t2：陷阱帧：t0；陷阱帧：t1；陷阱帧：t2 */
	unsigned	tf_t0, tf_t1, tf_t2;
	/* tf_s0/tf_s1：陷阱帧：s0；陷阱帧：s1 */
	unsigned	tf_s0, tf_s1;
	/* tf_a0/tf_a1/tf_a2/tf_a3/tf_a4/tf_a5/tf_a6/tf_a7：陷阱帧：a0；陷阱帧：a1；陷阱帧：a2；陷阱帧
	 * ：a3；陷阱帧：a4；陷阱帧：a5；陷阱帧：a6；陷阱帧：a7
	 */
	unsigned	tf_a0, tf_a1, tf_a2, tf_a3, tf_a4, tf_a5, tf_a6, tf_a7;
	/* tf_s2/tf_s3/tf_s4/tf_s5/tf_s6/tf_s7/tf_s8/tf_s9：陷阱帧：s2；陷阱帧：s3；陷阱帧：s4；陷阱帧
	 * ：s5；陷阱帧：s6；陷阱帧：s7；陷阱帧：s8；陷阱帧：s9
	 */
	unsigned	tf_s2, tf_s3, tf_s4, tf_s5, tf_s6, tf_s7, tf_s8, tf_s9;
	/* tf_s10/tf_s11：陷阱帧：s10；陷阱帧：s11 */
	unsigned	tf_s10, tf_s11;
	/* tf_t3/tf_t4/tf_t5/tf_t6：陷阱帧：t3；陷阱帧：t4；陷阱帧：t5；陷阱帧：t6 */
	unsigned	tf_t3, tf_t4, tf_t5, tf_t6;
	/* tf_sstatus：陷阱帧：sstatus */
	unsigned	tf_sstatus;
	/* tf_sepc：陷阱帧：sepc */
	unsigned	tf_sepc;
	/* tf_scause：陷阱帧：scause */
	unsigned	tf_scause;
	/* tf_stval：陷阱帧：stval */
	unsigned	tf_stval;
};

/* 作用：中断帧，保存中断发生时的寄存器现场 */
struct intrframe {
	/* trapframe/if_tf：中断/陷阱帧字段 trapframe（类型 struct）；网络接口：陷阱帧 */
	struct trapframe if_tf;
};

/* 作用：时钟中断帧，只保存时钟中断处理所需寄存器 */
struct clockframe {
	/* trapframe/cf_tf：中断/陷阱帧字段 trapframe（类型 struct）；cf：陷阱帧 */
	struct trapframe cf_tf;
};

#endif /* _MACHINE_FRAME_H_ */
