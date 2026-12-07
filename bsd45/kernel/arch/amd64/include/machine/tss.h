/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * tss.h - amd64 Task State Segment.
 *
 * Long mode keeps the TSS mainly for RSP0/RSP1/RSP2 and the interrupt stack
 * table; the legacy 32-bit register slots are retained because genassym.c and
 * the entry stubs still name them.
 * 中文：长模式的 TSS 主要用于 RSP0/RSP1/RSP2 与中断栈表；保留旧的 32 位寄存器
 * 槽位，因为 genassym.c 与入口桩仍使用这些名字。
 */
#ifndef _MACHINE_TSS_H_
#define _MACHINE_TSS_H_

#include <machine/segments.h>

#define	CPU_TSS_SEL_BASE	6

struct i386tss *cpu_tss(int id);
unsigned cpu_tss_sel(int id);
int	cpu_tss_install(int id, unsigned stack_top);

struct i386tss {
	unsigned long	tss_link;	/* not used in long mode */
	unsigned long	tss_esp0;	/* RSP0 */
	unsigned long	tss_ss0;
	unsigned long	tss_esp1;	/* RSP1 */
	unsigned long	tss_ss1;
	unsigned long	tss_esp2;	/* RSP2 */
	unsigned long	tss_ss2;
	unsigned long	tss_cr3;
	unsigned long	tss_eip;
	unsigned long	tss_eflags;
	unsigned long	tss_eax, tss_ecx, tss_edx, tss_ebx;
	unsigned long	tss_esp, tss_ebp, tss_esi, tss_edi;
	unsigned long	tss_es, tss_cs, tss_ss, tss_ds, tss_fs, tss_gs;
	unsigned long	tss_ldt;
	unsigned short	tss_ioopt;
	unsigned short	tss_iomap_base;
	unsigned long	tss_ist[7];
	unsigned long	tss_reserved[2];
};

typedef struct i386tss	amd64tss_t;
typedef struct i386tss	amd64tss;

#endif /* !_MACHINE_TSS_H_ */
