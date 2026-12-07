/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * pcb.h - MIPS32 process control block.
 *
 * S512: replaces the i386 pcb (TSS + 287/387 save area).  MIPS32 keeps the
 * kernel/user stack pointers, the resume PC/Status pair and the fault
 * recovery handler here; callee-saved registers are switched by kswitch on
 * the kernel stack.
 * 中文：取代 i386 pcb（TSS + 287/387 保存区）。MIPS32 的 pcb 保存内核/用户栈
 * 指针、恢复用的 PC/Status 与缺页恢复入口；被调用者保存寄存器由 kswitch 在
 * 内核栈上切换。
 */
#ifndef _MACHINE_PCB_H_
#define _MACHINE_PCB_H_

struct pcb {
	unsigned	pcb_ksp;	/* kernel stack pointer */
	unsigned	pcb_usp;	/* user stack pointer */
	unsigned	pcb_pc;		/* resume EPC */
	unsigned	pcb_status;	/* resume CP0 Status */
	int		pcb_flags;
	caddr_t		pcb_onfault;	/* copyin/out fault recovery */
};

#define	PCB_FPUSED	0x0001		/* FPU state belongs to this process */

struct md_coredump {
	int	pad;
};

#ifdef KERNEL
struct pcb *curpcb;
#endif

#endif /* !_MACHINE_PCB_H_ */
