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

struct pcb {
	struct i386tss	pcb_tss;	/* hardware TSS + saved registers */
	int		pcb_flags;
	int		pcb_iml;
	caddr_t		pcb_onfault;
	int		pcb_sigc;
	unsigned long	pcb_savefpu[64];	/* FXSAVE area */
	unsigned long	pcb_saveemc[27];
	unsigned long	pcb_cmap2;
	unsigned long	pcb_ksp;	/* kernel stack pointer */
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
struct md_coredump {
	int	pad;
};

#ifdef KERNEL
extern struct pcb *curpcb;
#endif

#endif /* !_MACHINE_PCB_H_ */
