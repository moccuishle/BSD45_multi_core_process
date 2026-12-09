/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * sigframe.h - the signal frame handed to a user handler, i386 definition.
 *
 * S491: this struct and the sigreturn trampoline bytes used to be written
 * inside the generic sys/usermode.c.  Both are pure i386:
 *
 *  - the struct mirrors the register set the kernel saves for the handler and
 *    the words `sigreturn` reads back to restore it, so its layout is fixed by
 *    that port's push/iret order, not by anything generic;
 *  - the trampoline is eight bytes of instruction encodings
 *    (movl $103,%eax ; int $0x80 ; hlt).  Opcode bytes are the least portable
 *    thing that can appear in a C file, so they live here.
 *
 * A port supplies its own file: a different struct layout, and its own
 * "call syscall 103 and return" sequence (on a port without `int 0x80` that is
 * whatever trap instruction it has).
 */
#ifndef _MACHINE_SIGFRAME_H_
#define _MACHINE_SIGFRAME_H_

/* 作用：用户栈上构造的信号处理帧，供信号返回时恢复现场 */
struct sigframe {
	/* magic：魔数（格式标识） */
	unsigned	magic;
	/* sig：信号编号 */
	unsigned	sig;
	/* mask：位掩码 */
	unsigned	mask;
	/* eax/ebx/ecx/edx/esi/edi/ebp：x86 累加器寄存器 EAX；x86 基址寄存器 EBX；x86 计数寄存器
	 * ECX；x86 数据寄存器 EDX；x86 源变址寄存器 ESI；x86 目的变址寄存器 EDI；x86 基址指针寄存器
	 * EBP
	 */
	unsigned	eax, ebx, ecx, edx, esi, edi, ebp;
	/* ds/es：数据段寄存器；附加段寄存器 */
	unsigned	ds, es;
	/* eip/cs/eflags/uesp/ss：x86 指令指针 EIP；代码段寄存器；进程/信号上下文字段 eflags（类型
	 * unsigned）；进程/信号上下文字段 uesp（类型 unsigned）；栈段寄存器
	 */
	unsigned	eip, cs, eflags, uesp, ss;
};

#define	SIGFRAME_MAGIC	0x53494746	/* "SIGF" - deliberately port-independent */
#define	SIGFRAME_SIZE	(sizeof(struct sigframe))

/*
 * The trampoline the handler returns into: sigreturn is syscall 103 on this
 * port, reached with `int $0x80`; `hlt` only runs if sigreturn ever returns.
 */
#define	SIGTRAMP_LEN	8
#define	SIGTRAMP_BYTES	{ 0xb8, 0x67, 0x00, 0x00, 0x00,	/* movl $103,%eax */ \
			  0xcd, 0x80,			/* int $0x80      */ \
			  0xf4 }			/* hlt            */

/*
 * Distance from the stack pointer seen by sigreturn to the frame.  On this
 * port the handler returns through the 4-byte argument slot and then the
 * trampoline, so tf_sp sits at tramp-4.
 * 中文：sigreturn 入口的栈指针到信号帧的距离：本端口要先越过 4 字节实参槽
 * 和跳板，tf_sp 位于 tramp-4。
 */
#define	SIGFRAME_SP_OFFSET	(4 + SIGTRAMP_LEN)

/*
 * S492: the same vocabulary as sysregs.h, for the frame as the *user handler*
 * sees it.  Generic code saves the running context into a sigframe and reads
 * it back on sigreturn; it should not have to know that the saved "argument 3"
 * happens to live in the word after "argument 2".
 *
 * Segment selectors and flags (ds, es, cs, ss, eflags, ebp) stay direct: they
 * are not part of the neutral up-to-5-arguments model, and a port without
 * segments usually drops them from its frame instead of renaming them.
 */
#define	sf_ret(f)	((f)->eax)	/* saved return value / call number */
#define	sf_arg1(f)	((f)->ebx)
#define	sf_arg2(f)	((f)->ecx)
#define	sf_arg3(f)	((f)->edx)
#define	sf_arg4(f)	((f)->esi)
#define	sf_arg5(f)	((f)->edi)
#define	sf_pc(f)	((f)->eip)	/* where the handler returns to */
#define	sf_sp(f)	((f)->uesp)	/* user stack the handler runs on */

#endif /* !_MACHINE_SIGFRAME_H_ */
