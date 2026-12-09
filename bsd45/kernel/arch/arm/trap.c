/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * trap.c - ARMv7-A trap/exception entry.
 *
 * User faults are delivered as signals (or fixed up by the generic COW
 * handler); only a kernel-mode fault halts the machine.  The frame belongs to
 * this port (machine/frame.h), so no i386 register name appears here.
 * 中文：用户态异常交付为信号（或由通用 COW 处理修复），只有内核态异常才停机。
 * 帧由本端口定义（machine/frame.h），这里不出现 i386 寄存器名。
 */
#include <sys/param.h>
#include <sys/systm.h>
#include <sys/signal.h>

#include <machine/frame.h>
#include <machine/trap.h>

#include "sys/smp.h"		/* kern_enter/kern_leave, cpu_id() */

extern void	console_emergency(void);
int	user_page_fault(unsigned va, unsigned err);
void	user_fault(int sig, unsigned pc, unsigned va, unsigned sp,
	    unsigned err);

#define	PSR_MODE_MASK	0x1f
#define	PSR_MODE_SVC	0x13

static int
user_mode(struct trapframe *f)
{

	return ((f->tf_spsr & PSR_MODE_MASK) != PSR_MODE_SVC);
}

/*
 * Translate the abort into the i386-style fault code the generic handler
 * expects: bit 0 present, bit 1 write, bit 2 user.  DFSR status 0b0011LL is
 * a permission fault and 0b0110LL an access-flag fault, both on a present
 * page; anything else (translation, external) is not-present.
 * 把异常翻译成通用处理使用的 i386 风格错误码：bit0 present、bit1 write、
 * bit2 user。DFSR 状态 0b0011LL 是权限故障、0b0110LL 是访问标志故障，都发生在
 * present 页上；其余（翻译、外部）都按 not-present 处理。
 */
static unsigned
arm_err(struct trapframe *f)
{
	unsigned fs = f->tf_dfsr & 0x3f;
	unsigned err = 0x4;

	if (f->tf_trapno == T_DATAABT && (f->tf_dfsr & (1u << 11)) != 0)
		err |= 0x2;
	if ((fs >= 0x0c && fs <= 0x0f) || (fs >= 0x18 && fs <= 0x1b))
		err |= 0x1;
	return (err);
}

void
trap(struct trapframe *frame)
{
	unsigned va = (unsigned)frame->tf_far;
	unsigned err = (unsigned)frame->tf_dfsr;
	int sig = SIGSEGV;

	if (user_mode(frame)) {
		/*
		 * A user fault is a kernel entry on behalf of a user thread.
		 * 用户态异常是替用户线程进内核的入口。
		 */
		kern_enter();
		if ((frame->tf_trapno == T_DATAABT ||
		    frame->tf_trapno == T_PREFETCHABT) &&
		    user_page_fault(va, arm_err(frame))) {
			kern_leave();
			return;
		}
		switch (frame->tf_trapno) {
		case T_UNDEF:
			sig = SIGILL;
			break;
		case T_BREAK:
			sig = SIGTRAP;
			break;
		case T_SWI:
			sig = SIGTRAP;	/* syscall path should not land here */
			break;
		case T_PREFETCHABT:
		case T_DATAABT:
			sig = SIGSEGV;
			break;
		default:
			sig = SIGSEGV;
			break;
		}
		user_fault(sig, (unsigned)frame->tf_pc, va, (unsigned)frame->tf_sp,
		    err);
	}

	console_emergency();
	printf("\n\n*** kernel TRAP %d (arm) dfsr=%x far=%x cpu=%d\n",
	    frame->tf_trapno, frame->tf_dfsr, frame->tf_far, cpu_id());
	printf("pc=%x lr=%x sp=%x spsr=%x\n", frame->tf_pc, frame->tf_lr,
	    frame->tf_sp, frame->tf_spsr);
	printf("r0=%x r1=%x r2=%x r3=%x\n", frame->tf_r0, frame->tf_r1,
	    frame->tf_r2, frame->tf_r3);
	printf("system halted.\n");
	for (;;)
		;
}

/*
 * Kernel-mode exception report, called from the vector table in vectors.s.
 * The vectors save r0-r12/lr and pass the fault status registers; there is no
 * user frame to deliver a signal to, so this path only reports and halts.
 * 中文：内核态异常上报，由 vectors.s 的向量表调用。向量入口已保存 r0-r12/lr
 * 并传入故障状态寄存器；这里没有用户帧可交付信号，只上报并停机。
 */
void
arm_fault(unsigned type, unsigned fsr, unsigned far, unsigned pc)
{
	static const char *names[] = {
		"reset/unknown", "undefined", "svc", "prefetch abort",
		"data abort", "reserved", "fiq"
	};
	const char *name = type < 7 ? names[type] : "unknown";

	console_emergency();
	printf("\n\n*** kernel %s (arm) pc=%x far=%x fsr=%x\n",
	    name, pc, far, fsr);
	printf("system halted.\n");
}
