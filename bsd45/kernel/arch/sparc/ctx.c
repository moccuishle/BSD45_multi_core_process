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

/*
 * Set this CPU's kernel stack top.  SPARC keeps it in a per-CPU slot; the
 * window overflow/underflow handlers read the same array.
 */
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

/* S533/A3: ELF32 userland, 4-byte stack slots. */
/* 中文：ELF32 用户态，4 字节栈槽。 */
unsigned
hal_exec_ptr_size(void)
{

	return (4);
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
 * EN: Deliberately silent.  The console is a ZS8530 whose data register sits at
 * 0xF1000006, and this kernel can only reach it through the OBP mapping that
 * pmap has to set up; a debug byte written from here would interleave with
 * console output and corrupt both.
 * 中文：有意静默。控制台是 ZS8530，数据寄存器在 0xF1000006，而本内核只能通过
 * pmap 建立起来的 OBP 映射访问它；从这里写调试字节会与控制台输出交错，两边都被打乱。
 */
void
hal_debug_putc(int c)
{

	(void)c;
}

/*
 * EN: No reset path is known yet.  sparc V8 has no architectural reset, and the
 * OpenBoot `reset` entry is board firmware - stopping the CPU is the honest
 * behaviour, because a reset that silently continues would be worse.
 * 中文：暂无已知复位路径。sparc V8 没有体系结构级复位，OpenBoot 的 `reset`
 * 入口属于板级固件。停住 CPU 是诚实的做法——假装复位然后继续跑更糟。
 */
void
hal_machine_reset(void)
{

	hal_cpu_halt();
}

/*========================================================================
 * S513/S514 hooks.  SPARC has register windows, so a fresh thread needs a
 * window-fill trampoline; the initial frame records the entry address for it.
 * 中文：S513/S514 钩子。SPARC 有寄存器窗口，新线程需要窗口填充 trampoline；
 * 初始帧为它记录入口地址。
 *========================================================================*/

unsigned long
hal_kthread_stack_init(unsigned long *top, void (*entry)(void))
{
	unsigned long *sp = top;

	*--sp = (unsigned long)entry;	/* trap/retl target for the trampoline */
	return ((unsigned long)sp);
}

void
hal_pmap_boot_report(void)
{
	printf("pmap: SPARC reference MMU, context+segmap+pte\n");
}

void
hal_pmap_print_pte(unsigned va)
{
	printf("%x: context %d segment %d (MMU walker not implemented)\n",
	    va, sparc_ctx_index(va), sparc_seg_index(va));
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
	fp->psr = 0;	/* restored by the window trampoline */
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
	return ((f->cf_tf.tf_psr & PSL_S) == 0);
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
