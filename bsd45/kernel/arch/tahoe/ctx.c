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

/* Per-CPU kernel stack tops. */
static unsigned cur_stack_top[MAXCPU];

void
hal_kernel_stack_set(unsigned long top)
{
	cur_stack_top[cpu_id() & (MAXCPU - 1)] = top;
}

/* Switch stacks through the assembly kswitch routine. */
void
hal_switch_stack(unsigned long *old_sp, unsigned long new_sp)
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

/* S533/A3: ELF32 userland, 4-byte stack slots. */
/* 中文：ELF32 用户态，4 字节栈槽。 */
unsigned
hal_exec_ptr_size(void)
{

	return (4);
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
 * EN: Deliberately silent.  This port has no known console register - the boot
 * chain writes progress marks to a staging page instead of a UART (see
 * boot/tahoe/README.md) - so there is nothing truthful to write to.
 * 中文：有意静默。本端口没有已知的控制台寄存器——引导链是把进度标记写进暂存页
 * 而不是串口（见 boot/tahoe/README.md）——所以没有可以诚实写入的目标。
 */
void
hal_debug_putc(int c)
{

	(void)c;
}

/*
 * EN: No reset path is known yet: neither the firmware entry point nor the
 * board's reset register is documented in this tree.  Halt, and let the note
 * above say why.
 * 中文：暂无已知复位路径：固件入口与本板复位寄存器在本树里都没有记载。停住 CPU，
 * 理由见上面的注释。
 */
void
hal_machine_reset(void)
{

	hal_cpu_halt();
}

/*========================================================================
 * S513/S514 hooks for the VAX-family Tahoe port.
 * 中文：VAX 家族 Tahoe 端口的 S513/S514 钩子。
 *========================================================================*/

unsigned long
hal_kthread_stack_init(unsigned long *top, void (*entry)(void))
{
	unsigned long *sp = top;

	*--sp = (unsigned long)entry;	/* rsb pops the entry PC */
	return ((unsigned long)sp);
}

void
hal_pmap_boot_report(void)
{
	printf("pmap: Tahoe base/limit page tables\n");
}

void
hal_pmap_print_pte(unsigned va)
{
	printf("%x: pte index %d (MMU walker not implemented)\n",
	    va, tahoe_pt_index(va));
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
	fp->psl = 0;	/* restored by the trampoline */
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
	return ((f->cf_tf.tf_psl & PSL_CM) != 0);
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
	return (f->cf_tf.tf_pc);
}

int
hal_clock_intr(const struct clockframe *f)
{
	(void)f;
	return (0);
}
