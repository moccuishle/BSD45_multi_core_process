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

/*
 * S533: the hardware long-mode TSS (Intel SDM vol. 3, 7.2.2).
 *
 * The struct above keeps the 32-bit register slots that genassym.c and the
 * pcb still name, so its layout is not what the CPU reads.  In long mode the
 * CPU takes RSP0 from byte 4 and the I/O bitmap pointer from byte 102, which
 * is exactly this layout; the ring-3 -> ring-0 stack lives only here.
 * 中文：上面那个结构保留了 genassym.c 与 pcb 仍在命名的 32 位寄存器槽位，
 * 布局并非硬件所见。长模式下 CPU 从偏移 4 取 RSP0、从偏移 102 取 I/O 位图
 * 指针，正是下面这个布局；ring3→ring0 的栈只在这里。
 */
struct amd64tss {
	unsigned int	tss_reserved0;		/* 0 */
	unsigned long	tss_rsp0;		/* 4: ring-0 stack */
	unsigned long	tss_rsp1;		/* 12 */
	unsigned long	tss_rsp2;		/* 20 */
	unsigned int	tss_reserved1;		/* 28 */
	unsigned int	tss_reserved2;		/* 32 */
	unsigned long	tss_ist[7];		/* 36: IST1..IST7 */
	unsigned int	tss_reserved3;		/* 92 */
	unsigned int	tss_reserved4;		/* 96 */
	unsigned short	tss_reserved5;		/* 100 */
	unsigned short	tss_iomap_base;		/* 102 */
} __attribute__((packed));

/*
 * S533: 10-byte GDTR/IDTR pseudo-descriptor (limit:16, base:64).
 *
 * <machine/segments.h>'s region_descriptor is 6 bytes because it was written
 * for 32-bit lgdt/lidt.  In 64-bit mode both instructions read ten bytes, so
 * a 32-bit base silently drops the high half.  This struct names the real
 * operand where it is loaded (x86.asm lgdt/lidt).
 * 中文：segments.h 的 region_descriptor 是 6 字节（32 位 base），因为它是为
 * 32 位 lgdt/lidt 写的。64 位模式下两者都读 10 字节，32 位 base 会丢掉高半
 * 部分。这里用真实结构命名它们的操作数（x86.asm 的 lgdt/lidt）。
 */
struct amd64_gdtr {
	unsigned short	limit;
	unsigned long	base;
} __attribute__((packed));

extern struct amd64_gdtr r_gdt, r_idt;

#endif /* !_MACHINE_TSS_H_ */
