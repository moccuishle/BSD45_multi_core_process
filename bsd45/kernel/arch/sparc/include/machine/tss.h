/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * Intel 386 Context Data Type
 */

#ifndef _MACHINE_TSS_H_
#define _MACHINE_TSS_H_

/*
 * S514: the per-CPU TSS helpers belong to the port, not to the generic
 * <sys/smp.h>; the generic header stopped naming them.
 * 中文：每 CPU TSS 辅助函数属于端口，不再由通用 <sys/smp.h> 声明。
 */
#define	CPU_TSS_SEL_BASE	6	/* must match GPROC0_SEL in machdep.c */
struct i386tss *cpu_tss(int id);	/* 0 when id is out of range */
unsigned cpu_tss_sel(int id);		/* ready-to-ltr selector */
int	cpu_tss_install(int id, unsigned stack_top);

/* 作用：i386 任务状态段，保存各特权级栈指针与寄存器 */
struct i386tss {
	/* tss_link：任务状态段：任务链接字段 */
	int	tss_link;	/* actually 16 bits: top 16 bits must be zero */
	/* tss_esp0：任务状态段：esp0 */
	int	tss_esp0; 	/* kernel stack pointer priviledge level 0 */
#define	tss_ksp	tss_esp0
	int	tss_ss0;	/* actually 16 bits: top 16 bits must be zero */
	/* tss_esp1：任务状态段：esp1 */
	int	tss_esp1; 	/* kernel stack pointer priviledge level 1 */
	/* tss_ss1：任务状态段：ss1 */
	int	tss_ss1;	/* actually 16 bits: top 16 bits must be zero */
	/* tss_esp2：任务状态段：esp2 */
	int	tss_esp2; 	/* kernel stack pointer priviledge level 2 */
	/* tss_ss2：任务状态段：ss2 */
	int	tss_ss2;	/* actually 16 bits: top 16 bits must be zero */
	/* struct  ptd *tss_cr3; 	/* page table directory */
	/* tss_cr3：任务状态段：CR3 页目录基址寄存器 */
	int	tss_cr3; 	/* page table directory */
#define	tss_ptd	tss_cr3
	int	tss_eip; 	/* program counter */
#define	tss_pc	tss_eip
	int	tss_eflags; 	/* program status longword */
#define	tss_psl	tss_eflags
	int	tss_eax; 
	/* tss_ecx：任务状态段：x86 计数寄存器 ECX */
	int	tss_ecx; 
	/* tss_edx：任务状态段：x86 数据寄存器 EDX */
	int	tss_edx; 
	/* tss_ebx：任务状态段：x86 基址寄存器 EBX */
	int	tss_ebx; 
	/* tss_esp：任务状态段：x86 栈指针寄存器 ESP */
	int	tss_esp; 	/* user stack pointer */
#define	tss_usp	tss_esp
	int	tss_ebp; 	/* user frame pointer */
#define	tss_fp	tss_ebp
	int	tss_esi; 
	/* tss_edi：任务状态段：x86 目的变址寄存器 EDI */
	int	tss_edi; 
	/* tss_es：任务状态段：附加段寄存器 */
	int	tss_es;		/* actually 16 bits: top 16 bits must be zero */
	/* tss_cs：任务状态段：代码段寄存器 */
	int	tss_cs;		/* actually 16 bits: top 16 bits must be zero */
	/* tss_ss：任务状态段：栈段寄存器 */
	int	tss_ss;		/* actually 16 bits: top 16 bits must be zero */
	/* tss_ds：任务状态段：数据段寄存器 */
	int	tss_ds;		/* actually 16 bits: top 16 bits must be zero */
	/* tss_fs：任务状态段：FS 段寄存器（常用于线程本地存储） */
	int	tss_fs;		/* actually 16 bits: top 16 bits must be zero */
	/* tss_gs：任务状态段：GS 段寄存器（常用于线程本地存储） */
	int	tss_gs;		/* actually 16 bits: top 16 bits must be zero */
	/* tss_ldt：任务状态段：局部描述符表 */
	int	tss_ldt;	/* actually 16 bits: top 16 bits must be zero */
	/* tss_ioopt：任务状态段：I/O 许可位图偏移 */
	int	tss_ioopt;	/* options & io offset bitmap: currently zero */
				/* XXX unimplemented .. i/o permission bitmap */
};

#endif /* !_MACHINE_TSS_H_ */
