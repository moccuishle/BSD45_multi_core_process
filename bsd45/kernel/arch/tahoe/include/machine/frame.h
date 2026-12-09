/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * frame.h - Tahoe trap frame.
 *
 * VAX-family trap entry pushes PSL, PC, SP and the general registers.
 * 中文：VAX 家族陷阱入口压入 PSL、PC、SP 与通用寄存器。
 */
#ifndef _MACHINE_FRAME_H_
#define _MACHINE_FRAME_H_

/* 作用：陷阱帧，保存陷入内核时完整的用户态寄存器现场 */
struct trapframe {
	/* tf_psl：陷阱帧：psl */
	unsigned	tf_psl;
	/* tf_pc：陷阱帧：程序计数器 */
	unsigned	tf_pc;
	/* tf_sp：陷阱帧：栈指针 */
	unsigned	tf_sp;
	/* tf_r0/tf_r1/tf_r2/tf_r3/tf_r4/tf_r5：陷阱帧：r0；陷阱帧：r1；陷阱帧：r2；陷阱帧：r3；陷阱帧：r4；陷阱帧：r5 */
	unsigned	tf_r0, tf_r1, tf_r2, tf_r3, tf_r4, tf_r5;
	/* tf_r6/tf_r7/tf_r8/tf_r9/tf_r10/tf_r11：陷阱帧：r6；陷阱帧：r7；陷阱帧：r8；陷阱帧：r9；陷阱帧：r10；陷阱帧：r11 */
	unsigned	tf_r6, tf_r7, tf_r8, tf_r9, tf_r10, tf_r11;
	/* tf_ap：陷阱帧：参数指针 */
	unsigned	tf_ap;
	/* tf_fp：陷阱帧：帧指针/浮点状态 */
	unsigned	tf_fp;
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
