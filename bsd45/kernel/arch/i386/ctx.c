/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * context_arch.c - i386 implementation of the context HAL.
 *
 * This is the only place that knows about the TSS ring-0 stack pointer,
 * the kswitch assembly entry, the ring-3 CS bits and the IF flag.  The
 * scheduler calls the hooks declared at the top of this file.
 * 本文件是 i386 的上下文切换层：只有它知道 TSS ring0 栈指针、kswitch 汇编
 * 入口、ring3 的 CS 位和 IF 标志；调度器只调用本文件顶部声明的钩子。
 */
#include <sys/param.h>
#include <sys/systm.h>
#include <sys/user.h>

#include <machine/segments.h>
#include <machine/tss.h>		/* S514: cpu_tss() moved out of sys/smp.h */

#include <vm/vm.h>
#include <machine/pmap.h>
#include <machine/sigframe.h>

#include "arch/i386/io.h"
#include "sys/platform.h"
#include "sys/smp.h"
#include "thread/kthread.h"

/*
 * Context-switch hooks (formerly declared in hal/context.h).  These are the
 * generic kernel-side entry points the scheduler calls; the i386 specifics
 * (TSS esp0, kswitch, CR3, IF flag, IDT gate) live here.
 */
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

/* 中文：设置本 CPU 的 ring0 栈顶。S413 起每个 CPU 有自己的 TSS，写错 TSS 会让
 * 另一个核的开中断/系统调用落到本核正在用的栈上。
 * EN: Set this CPU's ring-0 stack top.  Since S413 every CPU owns a TSS; the
 * old single proc0 TSS meant an AP's syscall would land on the BSP's stack. */
void
hal_kernel_stack_set(unsigned long top)
{
	struct i386tss *t = cpu_tss(cpu_id());

	/*
	 * S414 diagnostic: the ring-0 stack must come from the stack pool
	 * (0xFC000000..) or an AP carrier stack in .bss.  A TCB-pool address
	 * (0xFEF00000..) means somebody handed the scheduler a struct
	 * kthread instead of a stack - which is how the BSP ended up
	 * executing with esp=0xFEF001E0 and dying on #SS.
	 */
	if (top >= KTHREAD_TABLE_VA && top < KTHREAD_TABLE_VA + 0x100000u)
		printf("smp: cpu%d esp0 %x is inside the TCB pool\n",
		    cpu_id(), top);
	if (t != 0)
		t->tss_esp0 = (int)top;
}

/* 中文：通过 kswitch 汇编例程把当前栈指针切换到给定的新栈，old_sp 用于保存原栈指针 */
/* EN: Switch the current stack pointer to a new stack via the kswitch assembly routine, with
 * old_sp saving the previous pointer
 */
void
hal_switch_stack(unsigned long *old_sp, unsigned long new_sp)
{

	kswitch(old_sp, new_sp);
}

/*
 * S514: build the first kswitch frame for a fresh kernel thread.  kswitch
 * pops edi/esi/ebx/ebp and then returns to the address on top, so the frame
 * is [edi,esi,ebx,ebp,ret].  The four callee-saved slots start as zero.
 * 中文：为新内核线程构造首个 kswitch 帧。kswitch 依次弹出 edi/esi/ebx/ebp
 * 后返回到栈顶地址，因此帧为 [edi,esi,ebx,ebp,ret]，四个被调用者保存槽置零。
 */
unsigned long
hal_kthread_stack_init(unsigned long *sp, void (*entry)(void))
{

	*--sp = (unsigned long)entry;	/* kswitch ret target */
	*--sp = 0;			/* ebp */
	*--sp = 0;			/* ebx */
	*--sp = 0;			/* esi */
	*--sp = 0;			/* edi */
	return ((unsigned long)sp);
}

/* 中文：判断一次中断是否来自用户态：检查保存的 CS 寄存器低两位是否为 3（ring 3） */
/* EN: Determine whether an interrupt came from user mode by checking if the saved CS
 * register's low two bits are 3 (ring 3)
 */
int
hal_intr_from_user(const struct sysregs *r)
{

	return (r != 0 && (r->cs & 3) == 3);
}

/* 中文：为用户态中断返回做准备，在保存的 EFLAGS 中置位 IF，使用户态恢复后中断处于开启状态 */
/* EN: Prepare for returning to user mode after an interrupt by setting IF in the saved EFLAGS
 * so interrupts are enabled on resume
 */
void
hal_intr_user_resume(struct sysregs *r)
{

	if (r != 0)
		r->eflags |= 0x200;	/* IF=1: user mode runs with interrupts on */
}

/* 中文：返回 i386 平台上用户态栈的预设栈顶地址 */
/* EN: Return the preset top address of the user-mode stack on the i386 platform */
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

/* 中文：通过加载 CR3 控制寄存器来激活给定的页目录，切换当前地址空间 */
/* EN: Activate a given page directory by loading it into control register CR3, switching the
 * current address space
 */
void
hal_address_space_activate(unsigned pd)
{

	cpu_load_cr3(pd);
}

/* 中文：读取 CR3 控制寄存器，返回当前激活的页目录物理地址 */
/* EN: Read control register CR3 and return the physical address of the currently active page
 * directory
 */
unsigned
hal_address_space_current(void)
{

	return (cpu_read_cr3());
}

/* 中文：暂停 CPU 执行，调用底层 cpu_halt 让处理器进入停机状态 */
/* EN: Halt CPU execution by calling the low-level cpu_halt to put the processor into a stopped
 * state
 */
void
hal_cpu_halt(void)
{

	cpu_halt();
}

/*
 * EN: Wait for the next interrupt: `sti; hlt` as one indivisible pair.
 * S432: the idle loop in sys/usermode.c used to inline exactly this, which
 * asmble.md forbids outside arch/.  Kept separate from hal_cpu_halt()
 * because that one disables interrupts first and never returns to the loop
 * (it is the "no runnable process" stop), while this one must be woken by
 * the next timer tick.
 * 中文：等下一个中断——`sti; hlt` 必须成对且不可分割。S432 之前这是
 * sys/usermode.c 空闲循环里的内联汇编。与 hal_cpu_halt() 的区别：后者先
 * 关中断且不再回到循环（"无进程可运行"的停机），本函数必须被下一次
 * 时钟唤醒。
 */
void
hal_cpu_idle(void)
{

	cpu_idle();
}

/* 中文：在 IDT 中安装 0x80 号系统调用门，指向 syscall_entry 并设为用户态可见的 386 陷阱门 */
/* EN: Install the 0x80 system-call gate in the IDT pointing at syscall_entry as a user-visible
 * 386 trap gate
 */
void
hal_syscall_gate_init(void)
{

	setidt(0x80, (char *)&syscall_entry, SDT_SYS386TGT, SEL_UPL);
}

/*
 * S508: pmap introspection.  The monitor, the boot banner and the pagecache
 * window check used to name kernel_pmap/pm_pdir/IdlePTD/PG_* directly in
 * portable C; those names are i386 page-table details, so they live here.
 * 中文：页表自省。monitor 的 pte 命令、启动横幅、页缓存窗口校验原来直接在
 * 通用 C 里写 kernel_pmap/pm_pdir/IdlePTD/PG_*，这些都是 i386 页表细节，
 * 现在集中在 arch 层。
 */
extern int IdlePTD;		/* physical address of the kernel page dir */

void
hal_pmap_boot_report(void)
{

	printf("pmap: kernel_pmap %p pdir %p IdlePTD %x\n",
	    kernel_pmap, kernel_pmap->pm_pdir, IdlePTD);
}

void
hal_pmap_print_pte(unsigned va)
{
	struct pte *pte;

	pte = pmap_pte(kernel_pmap, (vm_offset_t)va);
	if (pte == NULL) {
		printf("%x: no page table\n", va);
		return;
	}
	printf("%x: pte %x pfn %x%s%s%s\n", va, *(int *)pte,
	    *(int *)pte >> 12,
	    (*(int *)pte & PG_V) ? " V" : "",
	    (*(int *)pte & PG_RW) ? " RW" : " RO",
	    (*(int *)pte & PG_U) ? " U" : " K");
}

unsigned
hal_pmap_pte_frame(unsigned va)
{
	struct pte *pte;

	pte = pmap_pte(kernel_pmap, (vm_offset_t)va);
	return ((pte != NULL) ? (*(unsigned *)pte & PG_FRAME) : 0);
}

/* One page-directory entry of the kernel map (the console probe prints it). */
unsigned
hal_pmap_pde_value(unsigned va)
{
	unsigned *pd = (unsigned *)kernel_pmap->pm_pdir;

	return (pd[(va >> 22) & 1023]);
}

/* Reserve kernel mapping space from the boot-time pmap allocator. */
void *
hal_pmap_bootstrap_alloc(unsigned size)
{

	return (pmap_bootstrap_alloc(size));
}

/* Physical address of the kernel/idle page directory. */
unsigned
hal_address_space_idle(void)
{

	return ((unsigned)IdlePTD);
}

/*
 * Name the frame when a physical page is freed and some *kernel* page
 * directory entry still claims it as a page table: those tables are shared
 * by every address space and are supposed to live until reboot, so this
 * turns "somebody recycled a page table" from inference into a log line.
 * 在释放物理页时点出"它仍是某个内核页目录项指向的页表"的帧：这些页表由所有
 * 地址空间共享，本该活到重启；打出来，"谁的页表被回收了"就不再靠推断。
 */
static int page_pt_warn;

void
hal_pmap_kernel_pt_report(const char *what, unsigned pa, void *ret, int pid,
    int tid, int cpu)
{
	unsigned *pd = (unsigned *)kernel_pmap->pm_pdir;
	int i, n = 0;

	for (i = 0x300; i < 1024; i++) {
		if ((pd[i] & PG_V) == 0 || (pd[i] & PG_FRAME) != pa)
			continue;
		if (page_pt_warn++ < 16)
			printf("page: %s KERNEL PT %x (pde[%x] %08x) pid %d "
			    "tid %d cpu %d ret %p\n", what, pa, i, pd[i],
			    pid, tid, cpu, ret);
		n++;
	}
}

/*
 * S512: the machine half of the signal frame.  The generic path already moved
 * the five argument words, PC and SP through the tf_ and sf_ macros; what is
 * left is the i386 segment/flag/frame-pointer plumbing.  A port without
 * segments leaves this empty instead of inventing x86 names.
 * 信号帧的机器部分：通用路径已经用 tf_ 与 sf_ 宏搬了五个参数、PC 与 SP，剩下的是
 * i386 的段/标志/帧指针；没有段的端口让这两个函数留空，而不是编造 x86 字段。
 */
void
hal_sigframe_save(struct sigframe *fp, const struct sysregs *r)
{

	fp->ebp = r->ebp;
	fp->ds = r->ds;
	fp->es = r->es;
	fp->cs = r->cs;
	fp->eflags = r->eflags;
	fp->ss = r->ss;
}

void
hal_sigframe_restore(struct sysregs *r, const struct sigframe *fp)
{

	r->ebp = fp->ebp;
	r->ds = fp->ds;
	r->es = fp->es;
	r->cs = fp->cs;
	r->eflags = fp->eflags;
	r->ss = fp->ss;
}

/*
 * S513: generic code used cpu_set_init_frame()/BACKTRACE() from
 * <machine/cpu.h>.  The first only parks the process's saved register frame at
 * the address locore passed to main; the second has no unwinder on this port.
 * 中文：通用代码原先从 <machine/cpu.h> 取 cpu_set_init_frame()/BACKTRACE()。
 * 前者只是把进程的保存寄存器帧指向 locore 传给 main 的地址；后者本端口没有
 * 栈回溯实现。
 */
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
