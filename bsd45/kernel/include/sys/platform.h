/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * platform.h - platform-facing kernel hooks (formerly hal/ipl.h, hal/clock.h,
 * hal/context.h).  The hal/ tree was removed; the still-needed declarations
 * live here.  IPL/preemption is gone -- softirq is now a simple deferred queue.
 */
#ifndef _SYS_PLATFORM_H_
#define _SYS_PLATFORM_H_

/*
 * Saved user context, filled by syscall_entry/resume_user and built by the
 * irq0 trap frame.  Formerly in subsys/subsys.h, moved here when subsys/ was
 * removed.
 *
 * S487: the definition itself is machine-dependent (field order = that port's
 * push order), so it moved to <machine/sysregs.h>.  Each port ships its own;
 * until a port forks the file it inherits the i386 one, which is the honest
 * state of the tree today.  Generic code keeps writing `struct sysregs` and
 * never sees the layout.
 */
#include <machine/sysregs.h>

/* ---- clock / timer (the port's timer.c) ---- */
void	clock_init(void);
void	clock_irq(struct sysregs *r);
void	clock_print(void);
void	clock_lat_print(void);
unsigned clock_get_ticks(void);
unsigned clock_quantum_get(void);

/* ---- context switch hooks (the port's ctx.c) ---- */
/*
 * Stack pointers use unsigned long: on amd64 they are 64-bit kernel VAs
 * above KERNBASE, and truncating them to unsigned made the first kswitch
 * land on an unmapped low address.
 * 中文：栈指针用 unsigned long：amd64 的栈在 KERNBASE 以上的 64 位内核地址，
 * 截断成 unsigned 会让首次 kswitch 跳到未映射的低地址。
 */
void	hal_kernel_stack_set(unsigned long top);
void	hal_switch_stack(unsigned long *old_sp, unsigned long new_sp);
int	hal_intr_from_user(const struct sysregs *r);
void	hal_intr_user_resume(struct sysregs *r);
unsigned hal_user_stack_top(void);
void	hal_address_space_activate(unsigned pd);
unsigned hal_address_space_current(void);
void	hal_cpu_halt(void);
void	hal_cpu_idle(void);		/* S432: sti+hlt for the idle loop */
void	hal_syscall_gate_init(void);

/*
 * ---- user image word size (S533/A3) ----
 * The loader understands both ELF classes, but only the port's own class can
 * run in its user mode: this answers with that pointer size in bytes (4 or
 * 8).  It also fixes the initial-stack slot width (argc/argv/envp are one
 * pointer each), so generic code never names an instruction set.
 * 中文：加载器同时理解两种 ELF 类别，但只有端口自己的类别能在其用户态运行：
 * 本钩子回答该指针宽度（4 或 8），同时决定初始栈的槽宽（argc/argv/envp 各占
 * 一个指针）。通用层因此不需要出现任何指令集名字。
 */
unsigned hal_exec_ptr_size(void);

/*
 * ---- pmap introspection (the port's ctx.c) ----
 * The monitor's `pte` command, the boot banner and the pagecache window
 * check used to reach into kernel_pmap/pm_pdir/IdlePTD/PG_* themselves.
 * Each port now answers these three questions in its own terms; a port
 * without a hardware page table says so instead of faking a layout.
 */
void	hal_pmap_boot_report(void);
void	hal_pmap_print_pte(unsigned va);
unsigned hal_pmap_pte_frame(unsigned va);
unsigned hal_pmap_pde_value(unsigned va);
void   *hal_pmap_bootstrap_alloc(unsigned size);
void	hal_pmap_kernel_pt_report(const char *what, unsigned pa, void *ret,
	    int pid, int tid, int cpu);

/*
 * Physical address of the idle/kernel page directory, for the code paths
 * that park a CPU or drop a dead address space.  A port without a page
 * directory returns 0 and those paths treat it as "no switch needed".
 * 空闲内核页目录的物理地址。没有页目录的端口返回 0，调用方据此视为无需切换。
 */
unsigned hal_address_space_idle(void);

/*
 * ---- signal frame (S512) ----
 * The generic signal path used to copy the remaining saved-context words
 * (segment selectors, flags, frame pointer) straight out of struct sysregs
 * into struct sigframe.  Those words are machine vocabulary; a port without
 * segments has nothing to copy.  Generic code now calls these two hooks, and
 * each port fills in whatever its frame actually carries.
 * 通用信号路径原先直接把段选择子、标志、帧指针等保存上下文从 struct sysregs
 * 抄进 struct sigframe；这些是机器词汇，没有段寄存器的端口无此概念。现在改由
 * 这两个钩子处理，各端口只搬自己帧里真正存在的字段。
 */
struct sigframe;
void	hal_sigframe_save(struct sigframe *fp, const struct sysregs *r);
void	hal_sigframe_restore(struct sysregs *r, const struct sigframe *fp);

/*
 * ---- init frame / backtrace (S513) ----
 * init_main.c called cpu_set_init_frame() and kern_lock.c called BACKTRACE(),
 * both from <machine/cpu.h>.  The first only says "this process's saved
 * register frame starts at fp"; the second is a no-op on every port in this
 * tree.  Neither question needs the machine header in generic code.
 * 中文：init_main.c 的 cpu_set_init_frame() 与 kern_lock.c 的 BACKTRACE() 原先都
 * 来自 <machine/cpu.h>。前者只是"该进程的保存寄存器帧从这里开始"，后者在本树
 * 所有端口都是空操作；通用代码不必为此包含机器头。
 */
struct process;
void	hal_set_init_frame(struct process *p, void *fp);
void	hal_backtrace(struct process *p);

/*
 * ---- first frame of a kernel thread (S514) ----
 * kthread_spawn() used to hand-write the i386 kswitch frame: a return
 * address followed by the four callee-saved registers.  That layout is the
 * port's business, so the port builds it and hands back the initial ksp.
 * 中文：kthread_spawn() 原先手写 i386 的 kswitch 帧（返回地址 + 四个被调用者
 * 保存寄存器）。帧布局属于端口，因此由端口构造并返回初始 ksp。
 */
unsigned long hal_kthread_stack_init(unsigned long *top, void (*entry)(void));

/*
 * ---- clockframe accessors (S513) ----
 * kern_clock.c used CLKF_USERMODE/BASEPRI/PC/INTR on `struct clockframe *`.
 * The layout of that frame is the port's business, so the four questions it
 * asks are answered here instead; the struct stays opaque to generic code.
 * 中文：kern_clock.c 原先对 `struct clockframe *` 直接用 CLKF_* 宏。帧布局是
 * 端口的事，因此改成这四个问题由端口回答，通用层只把 struct 当不透明类型。
 */
struct clockframe;
int	hal_clock_user_mode(const struct clockframe *f);
int	hal_clock_basepri(const struct clockframe *f);
unsigned hal_clock_pc(const struct clockframe *f);
int	hal_clock_intr(const struct clockframe *f);


/*
 * ---- machine actions (S489) ----
 * The monitor used to poke PC ports itself: 0xE9 for the Bochs/QEMU debug
 * console, 0x64/0xFE to reset the machine through the keyboard controller.
 * Those two are the last hardware constants in the generic layer, so they
 * became hooks.  A port implements them however its firmware expects; on a
 * port without a debug console hal_debug_putc() is a no-op.
 */
void	hal_debug_putc(int c);
void	hal_machine_reset(void);

/*
 * Preemption threshold used by kthread's t_base_ipl field (formerly an
 * IPL level).  Kept so a thread can still mark itself non-preemptable.
 */
#define	KTHREAD_NO_PREEMPT	5

/* ---- deferred work (thread/softirq.c), replaced the old IPL softirq ---- */
#define	NSOFT		4
#define	SOFT_RECLAIM	0
#define	SOFT_INPUT	1
#define	SOFT_NET	2
#define	SOFT_TEST	3
void	softirq_init(void);
void	softirq_defer(void (*fn)(void *), void *arg);
void	softirq_dispatch(void);
void	softint_register(int id, void (*fn)(void));
void	softint_schedule(int id);
void	softirq_print(void);
unsigned softirq_count(void);
int	softirq_selftest(void);

#endif /* !_SYS_PLATFORM_H_ */
