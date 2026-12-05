/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * ctx.c - tahoe context HAL.
 *
 * Mirrors the i386 twin's exported hooks so the generic scheduler links
 * unchanged.  Tahoe is VAX-family, so like the VAX port there is no TSS, no
 * segment selector and no CR3:
 *   - the kernel stack is a register plus the frame pointer chain
 *   - the address space root is the page table base kept in S0 space
 *   - the system call gate is a CHMK dispatch entry installed by locore
 *
 * 中文：本文件对齐 i386 版的导出钩子，通用调度器无需改动即可链接。Tahoe 属
 * VAX 家族，与 VAX 端口一样没有 TSS、没有段选择子、也没有 CR3：内核栈是寄存器
 * 加帧指针链；地址空间根是 S0 空间里的页表基址；系统调用门是 locore 安装的
 * CHMK 分派入口。
 */
#include <sys/param.h>
#include <sys/systm.h>
#include <sys/user.h>

#include "sys/platform.h"
#include "sys/smp.h"
#include "thread/kthread.h"

struct sysregs;
void	hal_kernel_stack_set(unsigned top);
void	hal_switch_stack(unsigned *old_sp, unsigned new_sp);
int	hal_intr_from_user(const struct sysregs *r);
void	hal_intr_user_resume(struct sysregs *r);
unsigned hal_user_stack_top(void);
void	hal_address_space_activate(unsigned pd);
unsigned hal_address_space_current(void);
void	hal_cpu_halt(void);
void	hal_cpu_idle(void);
void	hal_syscall_gate_init(void);

extern struct user *proc0paddr;
extern void syscall_entry(void);
extern unsigned cpu_id(void);
extern void cpu_load_cr3(unsigned pd);
extern unsigned cpu_read_cr3(void);
extern void cpu_halt(void);
extern void cpu_idle(void);
extern void kswitch(unsigned *old_sp, unsigned new_sp);

/* Per-CPU kernel stack tops. */
static unsigned cur_stack_top[MAXCPU];

void
hal_kernel_stack_set(unsigned top)
{
	cur_stack_top[cpu_id() & (MAXCPU - 1)] = top;
}

/* Switch stacks through the assembly kswitch routine. */
void
hal_switch_stack(unsigned *old_sp, unsigned new_sp)
{
	kswitch(old_sp, new_sp);
}

/*
 * Was the trap taken from user mode?  On the VAX family the processor status
 * longword's current-mode field is 0 for user; sysregs keeps the saved PSL in
 * `cs` so the i386-shaped generic code reads the same slot.
 */
int
hal_intr_from_user(const struct sysregs *r)
{
	if (r == 0)
		return (0);
	return ((r->cs & 0x00030000) != 0x00030000);	/* PSL<CM> != kernel */
}

/* Returning to user mode leaves interrupts enabled in the restored PSL. */
void
hal_intr_user_resume(struct sysregs *r)
{
	if (r != 0)
		r->eflags |= 0x01;		/* PSL<IPL> low bits */
}

/* Preset user-mode stack top. */
unsigned
hal_user_stack_top(void)
{
	return (0x7FFFC000u);
}

/*
 * Activate a page table root.  The VAX MMU is a segment/page table pair, so
 * the port stores the root and lets locore program the P0 length and base
 * registers.
 */
void
hal_address_space_activate(unsigned pd)
{
	cpu_load_cr3(pd);
}

unsigned
hal_address_space_current(void)
{
	return (cpu_read_cr3());
}

void
hal_cpu_halt(void)
{
	cpu_halt();
}

void
hal_cpu_idle(void)
{
	cpu_idle();
}

/* The CHMK vector table is built by locore.s; nothing to program here. */
void
hal_syscall_gate_init(void)
{
	/* chmk entry installed by locore.s */
}
