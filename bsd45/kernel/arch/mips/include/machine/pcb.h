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

/* 作用：进程控制块的机器相关部分，保存上下文切换所需的寄存器与状态 */
struct pcb {
	/* pcb_ksp：进程控制块：ksp */
	unsigned	pcb_ksp;	/* kernel stack pointer */
	/* pcb_usp：进程控制块：usp */
	unsigned	pcb_usp;	/* user stack pointer */
	/* pcb_pc：进程控制块：程序计数器 */
	unsigned	pcb_pc;		/* resume EPC */
	/* pcb_status：进程控制块：状态 */
	unsigned	pcb_status;	/* resume CP0 Status */
	/* pcb_flags：进程控制块：标志位集合 */
	int		pcb_flags;
	/* caddr_t/pcb_onfault：进程/信号上下文字段 caddr_t（类型 caddr_t）；进程控制块：onfault */
	caddr_t		pcb_onfault;	/* copyin/out fault recovery */
};

#define	PCB_FPUSED	0x0001		/* FPU state belongs to this process */

/* 作用：机器相关核心转储信息 */
struct md_coredump {
	/* pad：体系结构相关代码字段 pad（类型 int） */
	int	pad;
};

#ifdef KERNEL
struct pcb *curpcb;
#endif

#endif /* !_MACHINE_PCB_H_ */
