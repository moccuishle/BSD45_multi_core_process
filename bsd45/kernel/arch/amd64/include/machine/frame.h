/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * frame.h - amd64 trap/interrupt stack frame.
 *
 * Hardware pushes SS, RSP, RFLAGS, CS and RIP (plus an error code for some
 * exceptions); the entry stubs push the general registers on top.  The struct
 * lists them low-to-high in stack order so a pointer cast works.
 * 中文：硬件压入 SS、RSP、RFLAGS、CS、RIP（部分异常还有错误码），入口桩再把
 * 通用寄存器压在上面。结构按栈地址从低到高排列，可直接指针转换。
 */
#ifndef _MACHINE_FRAME_H_
#define _MACHINE_FRAME_H_

/* 作用：陷阱帧，保存陷入内核时完整的用户态寄存器现场 */
struct trapframe {
	/* tf_r15/tf_r14/tf_r13/tf_r12：陷阱帧：r15；陷阱帧：r14；陷阱帧：r13；陷阱帧：r12 */
	unsigned long	tf_r15, tf_r14, tf_r13, tf_r12;
	/* tf_r11/tf_r10/tf_r9/tf_r8：陷阱帧：r11；陷阱帧：r10；陷阱帧：r9；陷阱帧：r8 */
	unsigned long	tf_r11, tf_r10, tf_r9, tf_r8;
	/* tf_rdi/tf_rsi/tf_rbp/tf_rbx：陷阱帧：x86 目的变址寄存器 RDI；陷阱帧：x86 源变址寄存器
	 * RSI；陷阱帧：x86 基址指针寄存器 RBP；陷阱帧：rbx
	 */
	unsigned long	tf_rdi, tf_rsi, tf_rbp, tf_rbx;
	/* tf_rdx/tf_rcx/tf_rax：陷阱帧：x86 数据寄存器 RDX；陷阱帧：x86 计数寄存器 RCX；陷阱帧：x86 累加器寄存器 RAX */
	unsigned long	tf_rdx, tf_rcx, tf_rax;
	/* tf_trapno：陷阱帧：trapno */
	unsigned long	tf_trapno;
	/* tf_err：陷阱帧：错误码 */
	unsigned long	tf_err;
	/* tf_rip：陷阱帧：x86 指令指针 RIP */
	unsigned long	tf_rip;
	/* tf_cs：陷阱帧：代码段寄存器 */
	unsigned long	tf_cs;
	/* tf_rflags：陷阱帧：rflags */
	unsigned long	tf_rflags;
	/* tf_rsp：陷阱帧：x86 栈指针寄存器 RSP */
	unsigned long	tf_rsp;
	/* tf_ss：陷阱帧：栈段寄存器 */
	unsigned long	tf_ss;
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
