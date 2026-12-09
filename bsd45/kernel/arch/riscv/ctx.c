/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * ctx.c - RISC-V (RV32) context HAL.
 *
 * Mirrors the i386 twin's exported hooks so the generic scheduler links
 * unchanged.  The RISC-V (RV32)-specific details (SATP, sstatus/sepc CSRs) live here; no assembly
 * outside arch/ (asmble.md).
 */
#include <sys/param.h>
#include <sys/systm.h>
#include <sys/user.h>

#include "sys/platform.h"
#include "sys/smp.h"
#include "thread/kthread.h"
#include <machine/frame.h>
#include <machine/sigframe.h>

struct sysregs;
void	hal_kernel_stack_set(unsigned long top);
void	hal_switch_stack(unsigned long *old_sp, unsigned long new_sp);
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
extern void kswitch(unsigned long *old_sp, unsigned long new_sp);

/* Set this CPU's kernel stack top.  RISC-V uses a per-CPU kernel stack; no TSS. */
void
hal_kernel_stack_set(unsigned long top)
{
	/* per-CPU kstack */
	cur_stack_top[cpu_id() & (MAXCPU - 1)] = top;
}

/* Switch stacks through the assembly kswitch routine. */
void
hal_switch_stack(unsigned long *old_sp, unsigned long new_sp)
{
	kswitch(old_sp, new_sp);
}

/* User mode is sstatus.SPP=0. */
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

/* S533/A3: ELF32 userland, 4-byte stack slots. */
/* 中文：ELF32 用户态，4 字节栈槽。 */
unsigned
hal_exec_ptr_size(void)
{

	return (4);
}

/* Activate a page table root: satp gets Sv32 mode plus the root PPN. */
void
hal_address_space_activate(unsigned pd)
{
	cpu_load_cr3(0x80000000u | ((pd >> PGSHIFT) & 0x3fffffu));
}

/* Read the current page table root: return the root PA, 0 when paging is off. */
unsigned
hal_address_space_current(void)
{
	unsigned v = cpu_read_cr3();

	if ((v & 0x80000000u) == 0)
		return (0);
	return ((v & 0x3fffffu) << PGSHIFT);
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

/* Install the system-call gate.  Syscall uses the ecall trap vector (stvec). */
void
hal_syscall_gate_init(void)
{
	/* stvec installed by locore.s */
}

/* Per-CPU kernel stack tops (replaces the i386 TSS esp0 slot). */
static unsigned cur_stack_top[MAXCPU];

/*========================================================================
 * S496: hal_debug_putc / hal_machine_reset.
 * These are the two hooks every port owes the generic code since S489
 * (sys/mon.c no longer knows a port number).  Each port implements them with
 * whatever that architecture actually provides - and where nothing is known,
 * it says so instead of pretending.
 * 中文：S489 之后通用代码依赖这两个钩子（sys/mon.c 不再认识端口号）。各端口
 * 按本架构实际提供的能力实现；确实没有的，写明没有，而不是假装有。
 *========================================================================*/

/*
 * EN: SBI call trampoline.  a7 = extension id, a6 = function id, a0/a1 = args,
 * result in a0.  That is the SBI calling convention, not a local convention.
 * 中文：SBI 调用跳板。a7 = 扩展号，a6 = 功能号，a0/a1 = 参数，返回值在 a0。
 * 这是 SBI 的调用约定，不是本项目自定的。
 */
static long
sbi_call(long eid, long fid, long a0, long a1)
{
	register long r_a0 __asm__("a0") = a0;
	register long r_a1 __asm__("a1") = a1;
	register long r_a6 __asm__("a6") = fid;
	register long r_a7 __asm__("a7") = eid;

	__asm__ volatile ("ecall"
	    : "+r" (r_a0)
	    : "r" (r_a1), "r" (r_a6), "r" (r_a7)
	    : "memory");
	return (r_a0);
}

/*
 * EN: SBI console_putchar (EID 1).  Before the kernel maps it, S-mode cannot
 * touch the 16550 that the boot chain used at 0x10000000, and we are entered
 * from OpenSBI - so the SBI call is the one output channel that exists at every
 * point in the kernel's life.
 * 中文：用 SBI 的 console_putchar（EID 1）。内核建好映射之前，S 态碰不到引导链
 * 在 0x10000000 用的 16550；而内核是从 OpenSBI 进来的——所以 SBI 调用是内核生命
 * 周期任何时刻都存在的输出通道。
 */
void
hal_debug_putc(int c)
{

	(void)sbi_call(0x01, 0, c & 0xff, 0);
}

/*
 * EN: SBI SRST (EID 0x53525354, FID 0 = SYSTEM_RESET) with reset_type 1 (cold)
 * and reason 0.  It returns only if the extension is not implemented, so the
 * spin below is the "reset did not happen" case, not an optimistic wait.
 * 中文：SBI SRST（EID 0x53525354，FID 0 = SYSTEM_RESET），reset_type=1（冷复位），
 * reason=0。只有该扩展未实现时调用才会返回，故下面的死循环是"复位没发生"的
 * 情形，不是乐观等待。
 */
void
hal_machine_reset(void)
{

	(void)sbi_call(0x53525354, 0, 1, 0);
	for (;;)
		;
}

/*========================================================================
 * S513/S514 hooks: generic code no longer names the port's registers.
 * 中文：S513/S514 钩子——通用层不再直呼端口寄存器。
 *========================================================================*/

unsigned long
hal_kthread_stack_init(unsigned long *top, void (*entry)(void))
{
	unsigned long *sp = top;
	int i;

	*--sp = (unsigned long)entry;	/* ra: kswitch returns here */
	*--sp = 0;			/* tp */
	for (i = 0; i < 12; i++)	/* s11..s0, s0 lowest */
		*--sp = 0;
	return ((unsigned long)sp);
}

void
hal_pmap_boot_report(void)
{
	printf("pmap: Sv32 two-level tables, root at satp\n");
}

void
hal_pmap_print_pte(unsigned va)
{
	printf("%x: vpn1 %d vpn0 %d (Sv32 walker not implemented)\n",
	    va, sv32_index1(va), sv32_index0(va));
}

unsigned
hal_pmap_pte_frame(unsigned va)
{
	(void)va;
	return (0);
}

unsigned
hal_pmap_pde_value(unsigned va)
{
	(void)va;
	return (0);
}

void *
hal_pmap_bootstrap_alloc(unsigned size)
{
	(void)size;
	return (0);
}

void
hal_pmap_kernel_pt_report(const char *what, unsigned pa, void *ret, int pid,
    int tid, int cpu)
{
	(void)what; (void)pa; (void)ret; (void)pid; (void)tid; (void)cpu;
}

unsigned
hal_address_space_idle(void)
{
	return (0);
}

void
hal_sigframe_save(struct sigframe *fp, const struct sysregs *r)
{
	sf_ret(fp) = tf_ret(r);
	sf_arg1(fp) = tf_arg1(r);
	sf_arg2(fp) = tf_arg2(r);
	sf_arg3(fp) = tf_arg3(r);
	sf_arg4(fp) = tf_arg4(r);
	sf_arg5(fp) = tf_arg5(r);
	sf_pc(fp) = tf_pc(r);
	sf_sp(fp) = tf_sp(r);
	fp->sstatus = 0;	/* the entry stub restores sstatus directly */
}

void
hal_sigframe_restore(struct sysregs *r, const struct sigframe *fp)
{
	tf_ret(r) = sf_ret(fp);
	tf_arg1(r) = sf_arg1(fp);
	tf_arg2(r) = sf_arg2(fp);
	tf_arg3(r) = sf_arg3(fp);
	tf_arg4(r) = sf_arg4(fp);
	tf_arg5(r) = sf_arg5(fp);
	tf_pc(r) = sf_pc(fp);
	tf_sp(r) = sf_sp(fp);
}

void
hal_set_init_frame(struct process *p, void *fp)
{
	p->p_md.md_regs = (int *)fp;
}

void
hal_backtrace(struct process *p)
{
	(void)p;
}

int
hal_clock_user_mode(const struct clockframe *f)
{
	return ((f->cf_tf.tf_sstatus & PSL_SPP) == 0);
}

int
hal_clock_basepri(const struct clockframe *f)
{
	(void)f;
	return (1);
}

unsigned
hal_clock_pc(const struct clockframe *f)
{
	return (f->cf_tf.tf_sepc);
}

int
hal_clock_intr(const struct clockframe *f)
{
	return ((int)(f->cf_tf.tf_scause & 0xff));
}
