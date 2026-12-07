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

struct trapframe {
	unsigned long	tf_r15, tf_r14, tf_r13, tf_r12;
	unsigned long	tf_r11, tf_r10, tf_r9, tf_r8;
	unsigned long	tf_rdi, tf_rsi, tf_rbp, tf_rbx;
	unsigned long	tf_rdx, tf_rcx, tf_rax;
	unsigned long	tf_trapno;
	unsigned long	tf_err;
	unsigned long	tf_rip;
	unsigned long	tf_cs;
	unsigned long	tf_rflags;
	unsigned long	tf_rsp;
	unsigned long	tf_ss;
};

struct intrframe {
	struct trapframe if_tf;
};

struct clockframe {
	struct trapframe cf_tf;
};

#endif /* _MACHINE_FRAME_H_ */
