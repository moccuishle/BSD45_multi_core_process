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

/* 作用：i386 任务状态段，保存各特权级栈指针与寄存器 */
struct i386tss {
	/* tss_link：任务状态段：任务链接字段 */
	unsigned long	tss_link;	/* not used in long mode */
	/* tss_esp0：任务状态段：esp0 */
	unsigned long	tss_esp0;	/* RSP0 */
	/* tss_ss0：任务状态段：ss0 */
	unsigned long	tss_ss0;
	/* tss_esp1：任务状态段：esp1 */
	unsigned long	tss_esp1;	/* RSP1 */
	/* tss_ss1：任务状态段：ss1 */
	unsigned long	tss_ss1;
	/* tss_esp2：任务状态段：esp2 */
	unsigned long	tss_esp2;	/* RSP2 */
	/* tss_ss2：任务状态段：ss2 */
	unsigned long	tss_ss2;
	/* tss_cr3：任务状态段：CR3 页目录基址寄存器 */
	unsigned long	tss_cr3;
	/* tss_eip：任务状态段：x86 指令指针 EIP */
	unsigned long	tss_eip;
	/* tss_eflags：任务状态段：eflags */
	unsigned long	tss_eflags;
	/* tss_eax/tss_ecx/tss_edx/tss_ebx：任务状态段：x86 累加器寄存器 EAX；任务状态段：x86
	 * 计数寄存器 ECX；任务状态段：x86 数据寄存器 EDX；任务状态段：x86 基址寄存器 EBX
	 */
	unsigned long	tss_eax, tss_ecx, tss_edx, tss_ebx;
	/* tss_esp/tss_ebp/tss_esi/tss_edi：任务状态段：x86 栈指针寄存器 ESP；任务状态段：x86
	 * 基址指针寄存器 EBP；任务状态段：x86 源变址寄存器 ESI；任务状态段：x86 目的变址寄存器 EDI
	 */
	unsigned long	tss_esp, tss_ebp, tss_esi, tss_edi;
	/* tss_es/tss_cs/tss_ss/tss_ds/tss_fs/tss_gs：任务状态段：附加段寄存器；任务状态段：代码段寄存
	 * 器；任务状态段：栈段寄存器；任务状态段：数据段寄存器；任务状态段：FS
	 * 段寄存器（常用于线程本地存储）；任务状态段：GS 段寄存器（常用于线程本地存储）
	 */
	unsigned long	tss_es, tss_cs, tss_ss, tss_ds, tss_fs, tss_gs;
	/* tss_ldt：任务状态段：局部描述符表 */
	unsigned long	tss_ldt;
	/* tss_ioopt：任务状态段：I/O 许可位图偏移 */
	unsigned short	tss_ioopt;
	/* tss_iomap_base：任务状态段：iomap：基址 */
	unsigned short	tss_iomap_base;
	/* tss_ist：任务状态段：ist */
	unsigned long	tss_ist[7];
	/* tss_reserved：任务状态段：reserved */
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
/* 作用：AMD64 任务状态段，保存栈指针与 I/O 许可位图 */
struct amd64tss {
	/* tss_reserved0：任务状态段：reserved0 */
	unsigned int	tss_reserved0;		/* 0 */
	/* tss_rsp0：任务状态段：rsp0 */
	unsigned long	tss_rsp0;		/* 4: ring-0 stack */
	/* tss_rsp1：任务状态段：rsp1 */
	unsigned long	tss_rsp1;		/* 12 */
	/* tss_rsp2：任务状态段：rsp2 */
	unsigned long	tss_rsp2;		/* 20 */
	/* tss_reserved1：任务状态段：reserved1 */
	unsigned int	tss_reserved1;		/* 28 */
	/* tss_reserved2：任务状态段：reserved2 */
	unsigned int	tss_reserved2;		/* 32 */
	/* tss_ist：任务状态段：ist */
	unsigned long	tss_ist[7];		/* 36: IST1..IST7 */
	/* tss_reserved3：任务状态段：reserved3 */
	unsigned int	tss_reserved3;		/* 92 */
	/* tss_reserved4：任务状态段：reserved4 */
	unsigned int	tss_reserved4;		/* 96 */
	/* tss_reserved5：任务状态段：reserved5 */
	unsigned short	tss_reserved5;		/* 100 */
	/* tss_iomap_base：任务状态段：iomap：基址 */
	unsigned short	tss_iomap_base;		/* 102 */
} __attribute__((packed));

/*
 * S533: 10-byte GDTR/IDTR pseudo-descriptor (limit:16, base:64).
 *
 * <machine/segments.h>'s region_descriptor is 6 bytes because it was written
 * for 32-bit lgdt/lidt.  In 64-bit mode both instructions read ten bytes, so
 * a 32-bit base silently drops the high half.  This struct names the real
 * operand where it is loaded (system.asm lgdt/lidt).
 * 中文：segments.h 的 region_descriptor 是 6 字节（32 位 base），因为它是为
 * 32 位 lgdt/lidt 写的。64 位模式下两者都读 10 字节，32 位 base 会丢掉高半
 * 部分。这里用真实结构命名它们的操作数（system.asm 的 lgdt/lidt）。
 */
/* 作用：AMD64 全局描述符表寄存器值（基址与界限） */
struct amd64_gdtr {
	/* limit：界限/上限 */
	unsigned short	limit;
	/* base：基址 */
	unsigned long	base;
} __attribute__((packed));

extern struct amd64_gdtr r_gdt, r_idt;

#endif /* !_MACHINE_TSS_H_ */
