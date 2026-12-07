/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * trap.c - RISC-V trap/exception entry.
 *
 * stvec enters here with the register frame saved by the entry stub.  A trap
 * taken in user mode goes through the generic page-fault handler first and is
 * otherwise delivered as a signal; a kernel-mode trap halts with the port's
 * own registers.
 * 中文：RISC-V 陷阱/异常入口。用户态陷入先走通用缺页处理，否则交付为信号；
 * 内核态陷阱打印本端口寄存器并停机。
 */
#include <sys/param.h>
#include <sys/systm.h>
#include <sys/signal.h>

#include <machine/frame.h>
#include <machine/trap.h>

#include "sys/platform.h"
#include "sys/smp.h"
#include "sys/pmap_as.h"

extern void	console_emergency(void);
int	user_page_fault(unsigned va, unsigned err);
void	user_fault(int sig, unsigned pc, unsigned va, unsigned sp,
	    unsigned err);

#define	SSTATUS_SPP	0x00000100u	/* previous privilege: 1 = S-mode */

/*
 * Build an i386-style fault code for the generic handler: bit 0 present,
 * bit 1 write, bit 2 user.  Sv32 does not tell present from not-present in
 * scause, so ask the pmap.
 * 构造通用缺页处理使用的 i386 风格错误码：bit0 present、bit1 write、bit2 user。
 * Sv32 的 scause 不区分 present，因此向 pmap 查询。
 */
static unsigned
riscv_err(unsigned cause, unsigned va)
{
	struct pmap_pte pte;
	unsigned err = 0x4;		/* user access */

	if (cause == T_STORE_PAGE)
		err |= 0x2;
	if (pmap_as_lookup(hal_address_space_current(), va & ~(PAGE_SIZE - 1),
	    &pte) && pte.present)
		err |= 0x1;
	return (err);
}

void
trap(struct trapframe *frame)
{
	unsigned cause;
	unsigned va, pc, sp;
	int sig = SIGSEGV;

	if ((frame->tf_scause & T_IRQ_BASE) != 0) {
		printf("riscv: unexpected interrupt in trap, scause=%x\n",
		    frame->tf_scause);
		return;
	}
	cause = frame->tf_scause;
	va = frame->tf_stval;
	pc = frame->tf_sepc;
	sp = frame->tf_sp;

	if ((frame->tf_sstatus & SSTATUS_SPP) == 0) {
		kern_enter();
		if ((cause == T_INSTR_PAGE || cause == T_LOAD_PAGE ||
		    cause == T_STORE_PAGE) &&
		    user_page_fault(va, riscv_err(cause, va))) {
			kern_leave();
			return;
		}
		switch (cause) {
		case T_ILLEGAL_INSTR:
			sig = SIGILL;
			break;
		case T_BREAKPOINT:
		case T_ECALL_U:
			sig = SIGTRAP;
			break;
		case T_INSTR_MISALIGN:
		case T_LOAD_MISALIGN:
		case T_STORE_MISALIGN:
		case T_INSTR_ACCESS:
		case T_LOAD_ACCESS:
		case T_STORE_ACCESS:
			sig = SIGBUS;
			break;
		default:
			sig = SIGSEGV;
			break;
		}
		user_fault(sig, pc, va, sp, frame->tf_scause);
	}

	console_emergency();
	printf("\n\n*** kernel TRAP (riscv) cpu=%d scause=%x stval=%x sepc=%x sp=%x\n",
	    cpu_id(), frame->tf_scause, frame->tf_stval, frame->tf_sepc,
	    frame->tf_sp);
	printf("sstatus=%x ra=%x\n", frame->tf_sstatus, frame->tf_ra);
	printf("system halted.\n");
	for (;;)
		;
}
