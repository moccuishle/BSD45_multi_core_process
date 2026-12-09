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

/* 作用：进程控制块的机器相关部分，保存上下文切换所需的寄存器与状态 */
struct pcb {
	/* pcb_ksp：进程控制块：ksp */
	unsigned	pcb_ksp;	/* kernel stack pointer (SVC mode) */
	/* pcb_ttbr0：进程控制块：ttbr0 */
	unsigned	pcb_ttbr0;	/* physical address of the L1 table */
	/* pcb_pc：进程控制块：程序计数器 */
	unsigned	pcb_pc;		/* resume PC */
	/* pcb_cpsr：进程控制块：当前程序状态寄存器 */
	unsigned	pcb_cpsr;	/* resume CPSR */
	/* pcb_flags：进程控制块：标志位集合 */
	int		pcb_flags;
	/* caddr_t/pcb_onfault：进程/信号上下文字段 caddr_t（类型 caddr_t）；进程控制块：onfault */
	caddr_t		pcb_onfault;	/* copyin/out fault recovery */
};

/* pcb_flags */
#define	PCB_FPUSED	0x0001		/* VFP state belongs to this process */

/* 作用：机器相关核心转储信息 */
struct md_coredump {
	/* pad：体系结构相关代码字段 pad（类型 int） */
	int	pad;
};

#ifdef KERNEL
struct pcb *curpcb;
#endif

#endif /* !_MACHINE_PCB_H_ */
