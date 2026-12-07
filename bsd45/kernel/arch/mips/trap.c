/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * trap.c - MIPS32 exception entry.
 *
 * Decode Cause.ExcCode, EPC and BadVAddr.  User TLB misses/modified faults
 * go through the generic COW handler first; if it cannot fix them they are
 * delivered as signals.  Kernel faults halt with the port's own registers.
 * 中文：解码 Cause.ExcCode、EPC 与 BadVAddr。用户态 TLB 缺失/修改异常先走通用
 * COW 处理；修不好则交付为信号。内核态异常打印本端口寄存器并停机。
 */
#include <sys/param.h>
#include <sys/systm.h>
#include <sys/signal.h>

#include <machine/frame.h>
#include <machine/trap.h>

#include "sys/smp.h"

extern void	console_emergency(void);
int	user_page_fault(unsigned va, unsigned err);
void	user_fault(int sig, unsigned pc, unsigned va, unsigned sp,
	    unsigned err);

static unsigned
mips_cause(void)
{
	unsigned v;

	__asm __volatile("mfc0 %0, $13" : "=r" (v));
	return (v);
}

static unsigned
mips_epc(void)
{
	unsigned v;

	__asm __volatile("mfc0 %0, $14" : "=r" (v));
	return (v);
}

static unsigned
mips_badvaddr(void)
{
	unsigned v;

	__asm __volatile("mfc0 %0, $8" : "=r" (v));
	return (v);
}

static unsigned
mips_status(void)
{
	unsigned v;

	__asm __volatile("mfc0 %0, $12" : "=r" (v));
	return (v);
}

void
trap(struct trapframe *frame)
{
	unsigned cause = mips_cause();
	unsigned code = (cause >> 2) & 0x1f;
	unsigned pc = mips_epc();
	unsigned va = mips_badvaddr();
	unsigned status = mips_status();
	unsigned sp = (unsigned)frame->tf_sp;
	unsigned err;
	int sig = SIGSEGV;

	if ((status & 0x2) != 0) {	/* KUc: came from user mode */
		kern_enter();
		err = 0x4;				/* user access */
		if (code == T_TLBS || code == T_MOD)
			err |= 0x2;			/* write */
		if (code == T_MOD)
			err |= 0x1;			/* present, not writable */
		if ((code == T_TLBL || code == T_TLBS || code == T_MOD) &&
		    user_page_fault(va, err)) {
			kern_leave();
			return;
		}
		switch (code) {
		case T_TLBL:
		case T_TLBS:
		case T_MOD:
			sig = SIGSEGV;
			break;
		case T_ADEL:
		case T_ADES:
			sig = SIGBUS;
			break;
		case T_RI:
		case T_CPU:
			sig = SIGILL;
			break;
		case T_BP:
		case T_SYS:
			sig = SIGTRAP;
			break;
		case T_FPE:
			sig = SIGFPE;
			break;
		default:
			sig = SIGSEGV;
			break;
		}
		user_fault(sig, pc, va, sp, cause);
	}

	if (code == T_INT) {
		/* Interrupts are acknowledged by the timer/controller code. */
		printf("mips: unexpected interrupt in trap, cause=%x\n", cause);
		return;
	}

	console_emergency();
	printf("\n\n*** kernel TRAP (mips) code=%d cause=%x epc=%x badvaddr=%x\n",
	    code, cause, pc, va);
	printf("status=%x sp=%x ra=%x cpu=%d\n", status, sp,
	    frame->tf_ra, cpu_id());
	printf("system halted.\n");
	for (;;)
		;
}
