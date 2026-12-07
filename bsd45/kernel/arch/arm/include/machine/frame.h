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
struct trapframe {
	int	tf_r0, tf_r1, tf_r2, tf_r3;
	int	tf_r4, tf_r5, tf_r6, tf_r7;
	int	tf_r8, tf_r9, tf_r10, tf_r11;
	int	tf_r12;
	int	tf_sp;		/* r13 at the time of the exception */
	int	tf_lr;		/* r14 at the time of the exception */
	int	tf_pc;		/* r15: faulting/return address */
	int	tf_spsr;	/* saved CPSR (mode + interrupt masks + flags) */
	int	tf_trapno;	/* T_* from machine/trap.h */
	int	tf_far;		/* DFAR/IFAR fault address when applicable */
	int	tf_dfsr;	/* data/prefetch fault status */
};

/* Interrupt entry uses the same register set; kept as a distinct name so the
 * generic clock code can say which one it means. */
struct intrframe {
	struct trapframe if_tf;
};

#endif /* !_MACHINE_FRAME_H_ */
