/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * sigframe.h - amd64 signal frame.
 *
 * Same logical words as the i386 frame, widened to 64 bits; the trampoline
 * uses the amd64 syscall instruction rather than `int $0x80`.
 * 中文：与 i386 帧相同的逻辑字，宽度改为 64 位；trampoline 用 amd64 的 syscall
 * 指令，而不是 `int $0x80`。
 */
#ifndef _MACHINE_SIGFRAME_H_
#define _MACHINE_SIGFRAME_H_

/* 作用：用户栈上构造的信号处理帧，供信号返回时恢复现场 */
struct sigframe {
	/* magic：魔数（格式标识） */
	unsigned long	magic;
	/* sig：信号编号 */
	unsigned long	sig;
	/* mask：位掩码 */
	unsigned long	mask;
	/* rax/rbx/rcx/rdx/rsi/rdi/rbp：x86 累加器寄存器 RAX；进程/信号上下文字段 rbx（类型
	 * unsigned）；x86 计数寄存器 RCX；x86 数据寄存器 RDX；x86 源变址寄存器 RSI；x86 目的变址寄存器
	 * RDI；x86 基址指针寄存器 RBP
	 */
	unsigned long	rax, rbx, rcx, rdx, rsi, rdi, rbp;
	/* r8/r9/r10/r11/r12/r13/r14/r15：进程/信号上下文字段 r8（类型 unsigned）；进程/信号上下文字段
	 * r9（类型 unsigned）；进程/信号上下文字段 r10（类型 unsigned）；进程/信号上下文字段 r11（类型
	 * unsigned）；进程/信号上下文字段 r12（类型 unsigned）；进程/信号上下文字段 r13（类型
	 * unsigned）；进程/信号上下文字段 r14（类型 unsigned）；进程/信号上下文字段 r15（类型
	 * unsigned）
	 */
	unsigned long	r8, r9, r10, r11, r12, r13, r14, r15;
	/* rip/cs/rflags/rsp/ss：x86 指令指针 RIP；代码段寄存器；进程/信号上下文字段 rflags（类型 unsigned）；x86 栈指针寄存器 RSP；栈段寄存器 */
	unsigned long	rip, cs, rflags, rsp, ss;
};

#define	SIGFRAME_MAGIC	0x53494746
#define	SIGFRAME_SIZE	(sizeof(struct sigframe))

/*
 * The trampoline runs `int $0x80` (this port has no SYSCALL/SYSRET wiring),
 * and the handler gets its argument in %rdi, so no argument slot is pushed.
 * tf_sp at sigreturn is the trampoline start and the frame begins SIGTRAMP
 * bytes above it.  SIGTRAMP_LEN is kept 16 so the return address slot below
 * the trampoline lands 8 mod 16, as the SysV entry convention requires.
 * 中文：跳板用 `int $0x80`（本端口没有接通 SYSCALL/SYSRET），处理函数的实参
 * 走 %rdi，因此不压实参槽；sigreturn 入口的 tf_sp 就是跳板起点，信号帧在
 * 其上方 SIGTRAMP 字节处。SIGTRAMP_LEN 取 16，使跳板下方的返回地址槽落在
 * 8 mod 16，符合 SysV 入口约定。
 */
#define	SIGTRAMP_LEN	16
#define	SIGTRAMP_BYTES	{ 0xb8, 0x67, 0x00, 0x00, 0x00,	/* movl $103,%eax */ \
			  0xcd, 0x80,			/* int $0x80      */ \
			  0xf4,				/* hlt            */ \
			  0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 }

#define	SIGFRAME_SP_OFFSET	SIGTRAMP_LEN

#define	sf_ret(f)	((f)->rax)
#define	sf_arg1(f)	((f)->rdi)
#define	sf_arg2(f)	((f)->rsi)
#define	sf_arg3(f)	((f)->rdx)
#define	sf_arg4(f)	((f)->rcx)
#define	sf_arg5(f)	((f)->r8)
#define	sf_pc(f)	((f)->rip)
#define	sf_sp(f)	((f)->rsp)

#endif /* !_MACHINE_SIGFRAME_H_ */
