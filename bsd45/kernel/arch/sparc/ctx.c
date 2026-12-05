/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * ctx.c - SPARC (V8) context HAL.
 *
 * Mirrors the i386 twin's exported hooks so the generic scheduler links
 * unchanged.  The machine-dependent details live here; no assembly outside
 * arch/ (asmble.md).
 *
 * On SPARC there is no TSS, no segment selector and no CR3:
 *   - the kernel stack is just a register plus the %wim/window discipline
 *   - the address space root is the MMU context register
 *   - the system call gate is the `ta` trap table entry installed by locore
 *
 * 中文：本文件对齐 i386 版的导出钩子，通用调度器无需改动即可链接。SPARC 上没有
 * TSS、没有段选择子、也没有 CR3：内核栈只是寄存器加窗口规则；地址空间根是 MMU
 * 的 context 寄存器；系统调用门是 locore 安装的 `ta` 陷阱表项。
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

/*
 * Set this CPU's kernel stack top.  SPARC keeps it in a per-CPU slot; the
 * window overflow/underflow handlers read the same array.
 */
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
 * Was the trap taken from user mode?  On SPARC that is PSR.PS == 0; the
 * sysregs copy keeps the saved PSR in `cs` for portability with the i386
 * layout (bits 3:0 = CWP, not a privilege ring).
 */
int
hal_intr_from_user(const struct sysregs *r)
{
	if (r == 0)
		return (0);
	return ((r->cs & 0x0800) == 0);		/* PSR.PS == 0 -> user */
}

/* Returning to user mode must leave traps enabled in the restored PSR. */
void
hal_intr_user_resume(struct sysregs *r)
{
	if (r != 0)
		r->eflags |= 0x20;		/* PSR.ET lives in the same slot */
}

/* Preset user-mode stack top.  Sits near the top of the 3 GiB user space. */
unsigned
hal_user_stack_top(void)
{
	return (0xEFFFC000u);
}

/*
 * Activate a page table root.  SPARC V8 has no page-table walker in the MMU
 * base register sense: the context number selects a segment map, so the port
 * stores the root and lets locore program the context register.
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

/*
 * Install the system-call gate.  The `ta` trap table is built by locore.s;
 * there is nothing to program at run time.
 */
void
hal_syscall_gate_init(void)
{
	/* ta 0 trap entry installed by locore.s */
}
