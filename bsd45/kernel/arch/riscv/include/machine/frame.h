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

struct trapframe {
	unsigned	tf_ra;		/* x1 */
	unsigned	tf_sp;		/* x2 */
	unsigned	tf_gp;		/* x3 */
	unsigned	tf_tp;		/* x4 */
	unsigned	tf_t0, tf_t1, tf_t2;
	unsigned	tf_s0, tf_s1;
	unsigned	tf_a0, tf_a1, tf_a2, tf_a3, tf_a4, tf_a5, tf_a6, tf_a7;
	unsigned	tf_s2, tf_s3, tf_s4, tf_s5, tf_s6, tf_s7, tf_s8, tf_s9;
	unsigned	tf_s10, tf_s11;
	unsigned	tf_t3, tf_t4, tf_t5, tf_t6;
	unsigned	tf_sstatus;
	unsigned	tf_sepc;
	unsigned	tf_scause;
	unsigned	tf_stval;
};

struct intrframe {
	struct trapframe if_tf;
};

struct clockframe {
	struct trapframe cf_tf;
};

#endif /* _MACHINE_FRAME_H_ */
