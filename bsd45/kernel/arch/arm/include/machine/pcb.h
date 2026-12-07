/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * pcb.h - ARMv7-A process control block.
 *
 * S512: replaces the i386 pcb (TSS + 287/387 save area).  ARMv7-A keeps the
 * kernel stack pointer, the L1 translation table base (TTBR0) and the fault
 * recovery handler in the pcb; the callee-saved register context is switched
 * on the kernel stack by kswitch.s, not stored here.
 * 中文：取代 i386 pcb（TSS + 287/387 保存区）。ARMv7-A 的 pcb 保存内核栈指针、
 * L1 转换表基址（TTBR0）与缺页恢复入口；被调用者保存寄存器由 kswitch.s 在
 * 内核栈上切换，不放在这里。
 */
#ifndef _MACHINE_PCB_H_
#define _MACHINE_PCB_H_

struct pcb {
	unsigned	pcb_ksp;	/* kernel stack pointer (SVC mode) */
	unsigned	pcb_ttbr0;	/* physical address of the L1 table */
	unsigned	pcb_pc;		/* resume PC */
	unsigned	pcb_cpsr;	/* resume CPSR */
	int		pcb_flags;
	caddr_t		pcb_onfault;	/* copyin/out fault recovery */
};

/* pcb_flags */
#define	PCB_FPUSED	0x0001		/* VFP state belongs to this process */

struct md_coredump {
	int	pad;
};

#ifdef KERNEL
struct pcb *curpcb;
#endif

#endif /* !_MACHINE_PCB_H_ */
