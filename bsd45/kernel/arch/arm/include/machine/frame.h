/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * frame.h - ARMv7-A (AArch32) exception stack frames.
 *
 * S512: this replaces the i386 copy that stood in as the P2 placeholder.  An
 * ARM frame has no ds/es/edi/eip: the hardware banks r13/r14 per mode and the
 * exception entry saves r0-r12, the return address and SPSR itself, so the
 * layout is the port's own.
 * 中文：本文件替换 P2 时期的 i386 拷贝。ARM 帧里没有 ds/es/edi/eip：硬件按模式
 * 分组 r13/r14，异常入口自己保存 r0-r12、返回地址与 SPSR，布局由本端口决定。
 */
#ifndef _MACHINE_FRAME_H_
#define _MACHINE_FRAME_H_

/*
 * Exception/trap stack frame.  Field order is the order the ARM exception
 * entry stores them; trap() receives a pointer to this struct.
 */
/* 作用：陷阱帧，保存陷入内核时完整的用户态寄存器现场 */
struct trapframe {
	/* tf_r0/tf_r1/tf_r2/tf_r3：陷阱帧：r0；陷阱帧：r1；陷阱帧：r2；陷阱帧：r3 */
	int	tf_r0, tf_r1, tf_r2, tf_r3;
	/* tf_r4/tf_r5/tf_r6/tf_r7：陷阱帧：r4；陷阱帧：r5；陷阱帧：r6；陷阱帧：r7 */
	int	tf_r4, tf_r5, tf_r6, tf_r7;
	/* tf_r8/tf_r9/tf_r10/tf_r11：陷阱帧：r8；陷阱帧：r9；陷阱帧：r10；陷阱帧：r11 */
	int	tf_r8, tf_r9, tf_r10, tf_r11;
	/* tf_r12：陷阱帧：r12 */
	int	tf_r12;
	/* tf_sp：陷阱帧：栈指针 */
	int	tf_sp;		/* r13 at the time of the exception */
	/* tf_lr：陷阱帧：链接寄存器 */
	int	tf_lr;		/* r14 at the time of the exception */
	/* tf_pc：陷阱帧：程序计数器 */
	int	tf_pc;		/* r15: faulting/return address */
	/* tf_spsr：陷阱帧：保存的程序状态寄存器 */
	int	tf_spsr;	/* saved CPSR (mode + interrupt masks + flags) */
	/* tf_trapno：陷阱帧：trapno */
	int	tf_trapno;	/* T_* from machine/trap.h */
	/* tf_far：陷阱帧：far */
	int	tf_far;		/* DFAR/IFAR fault address when applicable */
	/* tf_dfsr：陷阱帧：dfsr */
	int	tf_dfsr;	/* data/prefetch fault status */
};

/* Interrupt entry uses the same register set; kept as a distinct name so the
 * generic clock code can say which one it means. */
/* 作用：中断帧，保存中断发生时的寄存器现场 */
struct intrframe {
	/* trapframe/if_tf：中断/陷阱帧字段 trapframe（类型 struct）；网络接口：陷阱帧 */
	struct trapframe if_tf;
};

#endif /* !_MACHINE_FRAME_H_ */
