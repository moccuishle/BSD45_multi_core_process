/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * trap.c - amd64 trap/exception entry.
 *
 * The iretq frame belongs to this port (machine/frame.h).  A fault taken in
 * user mode goes through the generic page-fault handler first (COW, demand
 * zero, mmap, compressed refill) and is otherwise delivered as a signal;
 * only a kernel-mode fault halts the machine.
 *
 * S533/A2: tf_trapno is the *hardware vector* (the entry stubs in system.asm
 * push it), not the i386 T_* trap-type numbering - this port has no reason
 * to translate one into the other.  The VEC_* names below are those vectors.
 * 中文：amd64 陷阱/异常入口。帧由本端口定义（machine/frame.h）。用户态故障先
 * 走通用缺页处理（COW、按需零页、mmap、压缩重填），否则交付为信号；只有内核态
 * 故障才停机。S533/A2：tf_trapno 是硬件向量号（system.asm 的入口桩压入），不是
 * i386 的 T_* 陷阱类型编号——本端口没有理由在两套编号间翻译。下面的 VEC_* 就是
 * 这些向量。
 */
#include <sys/param.h>
#include <sys/systm.h>
#include <sys/signal.h>

#include <machine/frame.h>

#include "sys/smp.h"		/* kern_enter/kern_leave, cpu_id() */

#define	VEC_DE	0		/* divide error */
#define	VEC_DB	1		/* debug */
#define	VEC_BP	3		/* breakpoint */
#define	VEC_OF	4		/* overflow */
#define	VEC_UD	6		/* invalid opcode */
#define	VEC_NM	7		/* device not available */
#define	VEC_MF	16		/* x87 floating-point error */
#define	VEC_PF	14		/* page fault */

extern unsigned long	cpu_read_cr2(void);
extern void		console_emergency(void);
int	user_page_fault(unsigned va, unsigned err);
void	user_fault(int sig, unsigned pc, unsigned va, unsigned sp,
	    unsigned err);

void
trap(struct trapframe *frame)
{
	static const char *trapname[] = {
		"divide", "debug", "nmi", "breakpoint", "overflow", "bounds",
		"invalid opcode", "no coprocessor", "double fault",
		"coprocessor overrun", "invalid tss", "segment not present",
		"stack fault", "general protection", "page fault", "reserved",
	};

	if ((frame->tf_cs & 3) != 0) {
		unsigned va = (unsigned)cpu_read_cr2();
		unsigned err = (unsigned)frame->tf_err;
		int sig = SIGSEGV;

		kern_enter();
		if (frame->tf_trapno == VEC_PF &&
		    user_page_fault(va, err)) {
			kern_leave();
			return;
		}
		switch (frame->tf_trapno) {
		case VEC_DE:
		case VEC_OF:
		case VEC_MF:
			sig = SIGFPE;
			break;
		case VEC_DB:
		case VEC_BP:
			sig = SIGTRAP;
			break;
		case VEC_UD:
		case VEC_NM:
			sig = SIGILL;
			break;
		default:
			sig = SIGSEGV;
			break;
		}
		user_fault(sig, (unsigned)frame->tf_rip, va,
		    (unsigned)frame->tf_rsp, err);
	}

	console_emergency();
	printf("\n\n*** kernel TRAP %d (%s) err=%x cpu=%d\n",
	    (int)frame->tf_trapno,
	    frame->tf_trapno < 16 ? trapname[frame->tf_trapno] : "unknown",
	    (unsigned)frame->tf_err, cpu_id());
	printf("rip=%lx cs=%lx rflags=%lx rsp=%lx ss=%lx\n",
	    frame->tf_rip, frame->tf_cs, frame->tf_rflags, frame->tf_rsp,
	    frame->tf_ss);
	printf("rax=%lx rbx=%lx rcx=%lx rdx=%lx\n",
	    frame->tf_rax, frame->tf_rbx, frame->tf_rcx, frame->tf_rdx);
	printf("rsi=%lx rdi=%lx rbp=%lx cr2=%lx\n",
	    frame->tf_rsi, frame->tf_rdi, frame->tf_rbp, cpu_read_cr2());
	printf("system halted.\n");
	for (;;)
		;
}
