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

/* 作用：陷阱帧，保存陷入内核时完整的用户态寄存器现场 */
struct trapframe {
	/* tf_psr：陷阱帧：psr */
	unsigned	tf_psr;
	/* tf_pc：陷阱帧：程序计数器 */
	unsigned	tf_pc;
	/* tf_npc：陷阱帧：npc */
	unsigned	tf_npc;
	/* tf_y：陷阱帧：Y 坐标 */
	unsigned	tf_y;
	/* tf_g1/tf_g2/tf_g3/tf_g4/tf_g5/tf_g6/tf_g7：陷阱帧：g1；陷阱帧：g2；陷阱帧：g3；陷阱帧：g4；陷阱帧：g5；陷阱帧：g6；陷阱帧：g7 */
	unsigned	tf_g1, tf_g2, tf_g3, tf_g4, tf_g5, tf_g6, tf_g7;
	/* tf_o0/tf_o1/tf_o2/tf_o3/tf_o4/tf_o5/tf_o6/tf_o7：陷阱帧：o0；陷阱帧：o1；陷阱帧：o2；陷阱帧
	 * ：o3；陷阱帧：o4；陷阱帧：o5；陷阱帧：o6；陷阱帧：o7
	 */
	unsigned	tf_o0, tf_o1, tf_o2, tf_o3, tf_o4, tf_o5, tf_o6, tf_o7;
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
