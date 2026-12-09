/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * pcb.h - amd64 process control block.
 *
 * The field names mirror the i386 pcb because genassym.c and the assembly
 * entry stubs consume them; the TSS fields are 64-bit in tss.h.
 * 中文：字段名沿用 i386 pcb，因为 genassym.c 与汇编入口消费这些名字；TSS 字段
 * 在 tss.h 中是 64 位。
 */
#ifndef _MACHINE_PCB_H_
#define _MACHINE_PCB_H_

#include <machine/tss.h>

/* 作用：进程控制块的机器相关部分，保存上下文切换所需的寄存器与状态 */
struct pcb {
	/* i386tss/pcb_tss：进程/信号上下文字段 i386tss（类型 struct）；进程控制块：任务状态段 */
	struct i386tss	pcb_tss;	/* hardware TSS + saved registers */
	/* pcb_flags：进程控制块：标志位集合 */
	int		pcb_flags;
	/* pcb_iml：进程控制块：iml */
	int		pcb_iml;
	/* caddr_t/pcb_onfault：进程/信号上下文字段 caddr_t（类型 caddr_t）；进程控制块：onfault */
	caddr_t		pcb_onfault;
	/* pcb_sigc：进程控制块：sigc */
	int		pcb_sigc;
	/* pcb_savefpu：进程控制块：savefpu */
	unsigned long	pcb_savefpu[64];	/* FXSAVE area */
	/* pcb_saveemc：进程控制块：saveemc */
	unsigned long	pcb_saveemc[27];
	/* pcb_cmap2：进程控制块：cmap2 */
	unsigned long	pcb_cmap2;
	/* pcb_ksp：进程控制块：ksp */
	unsigned long	pcb_ksp;	/* kernel stack pointer */
	/* pcb_cr3：进程控制块：CR3 页目录基址寄存器 */
	unsigned long	pcb_cr3;	/* user PML4 physical address */
};

/* pcb_flags */
#define	PCB_FPUSED	0x0001
#define	PCB_NEEDSSAVE	0x0002
#define	PCB_NEEDSRESTORE 0x0004
#define	PCB_USESEMC	0x0008

/*
 * Machine-dependent part of a core dump.  <sys/user.h> embeds this by value,
 * so every port must define it (the i386 port uses the same empty shape).
 */
/* 作用：机器相关核心转储信息 */
struct md_coredump {
	/* pad：体系结构相关代码字段 pad（类型 int） */
	int	pad;
};

#ifdef KERNEL
extern struct pcb *curpcb;
#endif

#endif /* !_MACHINE_PCB_H_ */
