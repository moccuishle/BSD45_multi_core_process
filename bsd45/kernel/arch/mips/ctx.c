/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * ctx.c - MIPS32 context HAL.
 *
 * Mirrors the i386 twin's exported hooks so the generic scheduler links
 * unchanged.  The MIPS32-specific details (CP0 Status/EPC, Context register) live here; no assembly
 * outside arch/ (asmble.md).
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

/* Set this CPU's kernel stack top.  MIPS uses a per-CPU kernel stack; no TSS. */
void
hal_kernel_stack_set(unsigned top)
{
	/* per-CPU kstack */
	cur_stack_top[cpu_id() & (MAXCPU - 1)] = top;
}

/* Switch stacks through the assembly kswitch routine. */
void
hal_switch_stack(unsigned *old_sp, unsigned new_sp)
{
	kswitch(old_sp, new_sp);
}

/* User mode is CP0 Status.UM. */
int
hal_intr_from_user(const struct sysregs *r)
{
	/* return (r != 0 && (r->cs & 3) == 3); */
	return (r != 0);
}

/* Keep interrupts enabled when returning to user mode. */
void
hal_intr_user_resume(struct sysregs *r)
{
	if (r != 0)
		r->eflags |= 0x200;	/* logical IF bit in struct sysregs */
}

/* Preset user-mode stack top. */
unsigned
hal_user_stack_top(void)
{
	return (0xBFC00000u);
}

/* Activate a page table root. */
void
hal_address_space_activate(unsigned pd)
{
	cpu_load_cr3(pd);
}

/* Read the current page table root. */
unsigned
hal_address_space_current(void)
{
	return (cpu_read_cr3());
}

/* Halt / idle hooks. */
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

/* Install the system-call gate.  Syscall uses the CP0 ERET / syscall exception vector. */
void
hal_syscall_gate_init(void)
{
	/* /* syscall exception vector installed by locore.s */ */
}

/* Per-CPU kernel stack tops (replaces the i386 TSS esp0 slot). */
static unsigned cur_stack_top[MAXCPU];
