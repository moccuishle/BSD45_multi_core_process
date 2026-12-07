/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * frame.h - SPARC trap/interrupt frame.
 *
 * The trap table saves PSR/PC/nPC and the global/output registers; the
 * window registers are spilled by the entry code.
 * 中文：陷阱表保存 PSR/PC/nPC 与全局/输出寄存器；窗口寄存器由入口代码写出。
 */
#ifndef _MACHINE_FRAME_H_
#define _MACHINE_FRAME_H_

struct trapframe {
	unsigned	tf_psr;
	unsigned	tf_pc;
	unsigned	tf_npc;
	unsigned	tf_y;
	unsigned	tf_g1, tf_g2, tf_g3, tf_g4, tf_g5, tf_g6, tf_g7;
	unsigned	tf_o0, tf_o1, tf_o2, tf_o3, tf_o4, tf_o5, tf_o6, tf_o7;
};

struct intrframe {
	struct trapframe if_tf;
};

struct clockframe {
	struct trapframe cf_tf;
};

#endif /* _MACHINE_FRAME_H_ */
