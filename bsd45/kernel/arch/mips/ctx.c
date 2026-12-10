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
#include "sys/pmap_as.h"
#include "sys/phy_page.h"
#include "thread/kthread.h"

#include <machine/kva.h>
#include <machine/psl.h>
#include <machine/sigframe.h>

struct sysregs;
void	hal_kernel_stack_set(unsigned long top);
void	hal_switch_stack(unsigned long *old_sp, unsigned long new_sp);

/*
 * VM bootstrap globals.  The generic sys/glue.c banner, mon.c and mem_plan.c
 * reference these names; the i386 port defines them in arch/i386/isa/pmap.c,
 * but the MIPS port has no pmap.c yet.  QEMU Malta with -m 128 starts RAM at
 * physical 0 and has 128 MB (32768 4K pages); the kernel image ends below
 * 0x200000.  atdevbase is 0 because MIPS has no ISA window at the top of the
 * address space.  Promote these to firmware probes when the port grows one.
 * 中文：通用层的 glue/mon/mem_plan 引用这些 VM 启动全局量；i386 在
 * arch/i386/isa/pmap.c 定义，MIPS 还没有 pmap.c，先由端口自己给出与
 * QEMU Malta（-m 128）一致的值。将来有固件探测再替换。
 */
vm_offset_t	avail_start = 0x00200000;
vm_offset_t	avail_end = 0x08000000;
vm_offset_t	virtual_avail = 0x80200000;
vm_offset_t	virtual_end = 0xFFBFF000;
vm_offset_t	atdevbase = 0;
int		Maxmem = 32768;
int		physmem = 32768;

/*
 * The i386 port gets bzero/bcopy from arch/i386/isa/locore.s; the MIPS port
 * has no assembly versions yet, so provide the portable definitions the
 * generic kernel expects.  bcopy keeps memmove semantics (overlap-safe).
 */
void
bzero(void *p, unsigned n)
{
	unsigned char *d = p;

	while (n-- != 0)
		*d++ = 0;
}

void
bcopy(const void *src, void *dst, unsigned n)
{
	const unsigned char *s = src;
	unsigned char *d = dst;

	if (d < s) {
		while (n-- != 0)
			*d++ = *s++;
	} else {
		s += n;
		d += n;
		while (n-- != 0)
			*--d = *--s;
	}
}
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
extern void cpu_load_cr3(unsigned pd);
extern unsigned cpu_read_cr3(void);
extern void cpu_halt(void);
extern void cpu_idle(void);
extern void kswitch(unsigned long *old_sp, unsigned long new_sp);

/* Per-CPU kernel stack tops (replaces the i386 TSS esp0 slot). */
static unsigned cur_stack_top[MAXCPU];

/* Set this CPU's kernel stack top.  MIPS uses a per-CPU kernel stack; no TSS. */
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

/*
 * S514: build the first kswitch frame for a fresh kernel thread.  The MIPS
 * kswitch frame is 12 words: s0-s7, gp, fp and ra, plus one unused word at
 * the base.  ra sits at the highest address; the rest start as zero.
 * 中文：为新内核线程构造首个 kswitch 帧。MIPS 帧为 12 个字：s0-s7、gp、fp、
 * ra，外加基址处一个未用字；ra 在最高地址，其余置零。
 */
unsigned long
hal_kthread_stack_init(unsigned long *sp, void (*entry)(void))
{
	int i;

	*--sp = (unsigned long)entry;	/* ra: kswitch returns here */
	for (i = 0; i < 11; i++)	/* fp,gp,s7..s0,unused */
		*--sp = 0;
	return ((unsigned long)sp);
}

/* User mode is CP0 Status.UM. */
int
hal_intr_from_user(const struct sysregs *r)
{
	return (r != 0 && (r->status & SR_KSU_MASK) == SR_KSU_U);
}

/* Keep interrupts enabled when returning to user mode. */
void
hal_intr_user_resume(struct sysregs *r)
{
	if (r != 0)
		r->status |= SR_IE;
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
	/* syscall exception vector installed by locore.s */
}

/*
 * S539: pmap introspection through the TLB (this port maps via TLB entries, not
 * a walked page table).  `pte` probes the address and prints the even-page
 * frame; the boot report counts valid entries.  ASID 0 is assumed because no
 * user address space is active in the monitor.
 * 中文：通过 TLB 做 pmap 自省（本端口用 TLB 表项映射，不遍历页表）。`pte`
 * 探测地址并打印偶页帧号；启动报告统计有效表项。monitor 里没有激活的用户
 * 地址空间，因此假定 ASID 0。
 */
extern void	mips_tlb_read(unsigned idx, unsigned *hi, unsigned *lo0,
		    unsigned *lo1);
extern unsigned	mips_pte_frame(unsigned va);	/* S542: software page table */

#define	MIPS_TLB_ENTRIES	32

void
hal_pmap_boot_report(void)
{
	unsigned i, n = 0, hi, lo0, lo1;

	for (i = 0; i < MIPS_TLB_ENTRIES; i++) {
		mips_tlb_read(i, &hi, &lo0, &lo1);
		if ((lo0 | lo1) & 0x2)		/* V bit */
			n++;
	}
	printf("pmap: MIPS TLB %d entries, %d valid, kseg0 %x-%x\n",
	    MIPS_TLB_ENTRIES, n, 0x80000000, 0xA0000000);
}

void
hal_pmap_print_pte(unsigned va)
{
	unsigned f = mips_pte_frame(va);

	if (f == 0)
		printf("%x: no page table entry\n", va);
	else
		printf("%x: pte pfn %x pa %x\n", va, f, f << 12);
}

unsigned
hal_pmap_pte_frame(unsigned va)
{

	return (mips_pte_frame(va));
}

/* Per-CPU kernel stack tops (replaces the i386 TSS esp0 slot). */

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
 * EN: The debug byte goes straight into the 16550 transmit register the boot
 * chain already writes to.  0xBF000900 is in kseg1, which the MIPS TLB does
 * not translate, so this works before pmap_init() and needs no mapping.
 * 中文：调试字节直接写进引导链已在用的 16550 发送寄存器。0xBF000900 位于
 * kseg1，MIPS 的 TLB 不翻译该段，因此 pmap_init() 之前就能用，不需要映射。
 */
void
hal_debug_putc(int c)
{

	*(volatile unsigned char *)0xBF000900 = (unsigned char)(c & 0xff);
}

/*
 * EN: Jumping to 0xBFC00000 restarts the CPU from its architectural reset
 * vector.  Without knowing this board's watchdog registers that is the only
 * reset path available, and it is an architectural one rather than a guess.
 * 中文：跳到 0xBFC00000 让 CPU 从体系结构复位向量重新开始。在不知道板级看门狗
 * 寄存器的情况下这是唯一可用的复位路径，而且它属于体系结构约定，不是猜的。
 */
void
hal_machine_reset(void)
{

	((void (*)(void))0xBFC00000)();
	for (;;)
		;
}

/*
 * S509: kernel pmap helpers.  This port has no user or kernel page tables
 * yet, so the entries are honestly empty instead of faking an i386 layout.
 * 中文：S509 内核 pmap 辅助钩子。本端口还没有用户/内核页表，所以如实返回空，
 * 不假装 i386 布局。
 */
unsigned
hal_pmap_pde_value(unsigned va)
{

	(void)va;
	return (0);
}

/*
 * S542: the monitor `map` command needs fresh RAM backed by a kernel VA.
 * Allocate the pages one at a time, zero each through the kseg0 direct map,
 * and map it into a dedicated kseg2 window with pmap_as_kern_map() (which
 * also loads a TLB entry).  A cursor makes repeated calls return distinct
 * addresses; the window is bounded so a runaway caller cannot walk into
 * KVA_PROC_TABLE.
 * 中文：monitor 的 map 命令需要"新物理页 + 内核虚拟地址"。逐页分配、经 kseg0
 * 直接映射清零后用 pmap_as_kern_map()（同时装 TLB）映射到专用 kseg2 窗口；
 * 游标递增使多次调用得到不同地址，窗口有上界，越界调用不会走进 KVA_PROC_TABLE。
 */
void *
hal_pmap_bootstrap_alloc(unsigned size)
{
	static unsigned long cursor = KVA_MON_MAP;
	unsigned long va;
	unsigned pa, off;

	size = (size + NBPG - 1) & ~(NBPG - 1);
	if (size == 0)
		size = NBPG;
	if (cursor + size > KVA_MON_MAP_END)
		return (0);
	va = cursor;
	for (off = 0; off < size; off += NBPG) {
		pa = phy_page_alloc();
		if (pa == 0)
			return (0);
		bzero(pmap_as_kmap(pa), NBPG);
		pmap_as_kern_map(va + off, NBPG, pa);
	}
	cursor += size;
	return ((void *)va);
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

/*
 * S512: MIPS half of the signal frame.  Generic code already moved v0, the
 * four argument registers, PC and SP; the remaining register file words are
 * copied here.
 * 信号帧的 MIPS 部分：通用代码已经搬了 v0、四个参数寄存器、PC 与 SP，其余
 * 寄存器在此复制。
 */
void
hal_sigframe_save(struct sigframe *fp, const struct sysregs *r)
{

	fp->at = r->at; fp->v1 = r->v1;
	fp->t0 = r->t0; fp->t1 = r->t1; fp->t2 = r->t2; fp->t3 = r->t3;
	fp->t4 = r->t4; fp->t5 = r->t5; fp->t6 = r->t6; fp->t7 = r->t7;
	fp->s0 = r->s0; fp->s1 = r->s1; fp->s2 = r->s2; fp->s3 = r->s3;
	fp->s4 = r->s4; fp->s5 = r->s5; fp->s6 = r->s6; fp->s7 = r->s7;
	fp->t8 = r->t8; fp->t9 = r->t9; fp->k0 = r->k0; fp->k1 = r->k1;
	fp->gp = r->gp; fp->fp = r->fp; fp->ra = r->ra;
	fp->hi = r->hi; fp->lo = r->lo; fp->status = r->status;
}

void
hal_sigframe_restore(struct sysregs *r, const struct sigframe *fp)
{

	r->at = fp->at; r->v1 = fp->v1;
	r->t0 = fp->t0; r->t1 = fp->t1; r->t2 = fp->t2; r->t3 = fp->t3;
	r->t4 = fp->t4; r->t5 = fp->t5; r->t6 = fp->t6; r->t7 = fp->t7;
	r->s0 = fp->s0; r->s1 = fp->s1; r->s2 = fp->s2; r->s3 = fp->s3;
	r->s4 = fp->s4; r->s5 = fp->s5; r->s6 = fp->s6; r->s7 = fp->s7;
	r->t8 = fp->t8; r->t9 = fp->t9; r->k0 = fp->k0; r->k1 = fp->k1;
	r->gp = fp->gp; r->fp = fp->fp; r->ra = fp->ra;
	r->hi = fp->hi; r->lo = fp->lo; r->status = fp->status;
}

/*
 * S513: generic code used cpu_set_init_frame()/BACKTRACE() from
 * <machine/cpu.h>.  The first parks the process's saved register frame where
 * locore left it; the second has no unwinder on this port.
 * 中文：通用代码原先从 <machine/cpu.h> 取 cpu_set_init_frame()/BACKTRACE()。
 * 前者把进程的保存寄存器帧指向 locore 留下的位置；后者本端口没有栈回溯实现。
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
