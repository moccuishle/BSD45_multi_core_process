/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * ctx.c - ARM (AArch32) context HAL.
 *
 * Mirrors the i386 twin's exported hooks so the generic scheduler links
 * unchanged.  The ARM (AArch32)-specific details (SVC-mode stack, TTBR0, CPSR flags) live here; no assembly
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

/*
 * S526: VM bootstrap globals.  The generic sys/glue.c banner, mon.c and
 * mem_plan.c reference these names; the i386 port defines them in
 * arch/i386/isa/pmap.c and MIPS in its ctx.c, the ARM port had none, which is
 * where `_physmem` in the link error came from.  The values mirror the ARM
 * linker script: the image loads at physical 0x00100000 (VA 0xC0100000) and
 * the reference board (QEMU virt) has 128 MB.  Promote these to a firmware
 * probe when the port grows one.
 * 中文：通用层 glue/mon/mem_plan 引用的 VM 启动全局量；i386 在 pmap.c、MIPS 在
 * 自己的 ctx.c，ARM 原来没有，链接错误里的 `_physmem` 就是它。取值与 ARM 链接
 * 脚本一致：镜像物理装载 0x00100000（VA 0xC0100000），参考板（QEMU virt）
 * 128MB。将来有固件探测再替换。
 */
vm_offset_t	avail_start = 0x00200000;
vm_offset_t	avail_end = 0x08000000;
vm_offset_t	virtual_avail = 0xC0200000;
vm_offset_t	virtual_end = 0xFFBFF000;
vm_offset_t	atdevbase = 0;
int		Maxmem = 32768;
int		physmem = 32768;

/*
 * The i386 port gets bzero/bcopy from arch/i386/isa/locore.s and MIPS from its
 * ctx.c; the ARM port had neither, which is the only thing that kept the ARM
 * link from completing (S526).  Provide the portable definitions the generic
 * kernel expects.  bcopy keeps memmove semantics (overlap-safe).
 * 中文：i386 的 bzero/bcopy 在 locore.s，MIPS 在自己的 ctx.c；ARM 两者都没有，
 * 这正是 ARM 链接差的两个符号（S526）。这里给出通用层的可移植实现，
 * bcopy 保持 memmove 语义（可重叠）。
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
extern void cpu_load_cr3(unsigned pd);
extern unsigned cpu_read_cr3(void);
extern void cpu_halt(void);
extern void cpu_idle(void);
extern void kswitch(unsigned long *old_sp, unsigned long new_sp);

/* Per-CPU kernel stack tops (replaces the i386 TSS esp0 slot). */
static unsigned cur_stack_top[MAXCPU];

/* Set this CPU's kernel stack top.  ARM uses a per-CPU banked SVC stack; no TSS. */
void
hal_kernel_stack_set(unsigned long top)
{
	/* banked SVC mode sp */
	cur_stack_top[cpu_id() & (MAXCPU - 1)] = top;
}

/* Switch stacks through the assembly kswitch routine. */
void
hal_switch_stack(unsigned long *old_sp, unsigned long new_sp)
{
	kswitch(old_sp, new_sp);
}

/*
 * S514: build the first kswitch frame for a fresh kernel thread.  The ARM
 * kswitch restores r4-r11 and lr with ldmia, so the frame is eight zero words
 * followed by the entry address in the lr slot.  The entry is the highest
 * word because stmdb pushed lr last.
 * 中文：为新内核线程构造首个 kswitch 帧。ARM 的 kswitch 用 ldmia 恢复
 * r4-r11 与 lr，因此帧是八个零字，最后（最高地址）是入口地址所在的 lr 槽。
 */
unsigned long
hal_kthread_stack_init(unsigned long *sp, void (*entry)(void))
{
	int i;

	*--sp = (unsigned long)entry;	/* lr: kswitch returns here */
	for (i = 0; i < 8; i++)		/* r11..r4, r4 lowest */
		*--sp = 0;
	return ((unsigned long)sp);
}

/* User mode is CPSR mode 0x10. */
int
hal_intr_from_user(const struct sysregs *r)
{
	return (r != 0 && (r->cpsr & PSR_MODE_MASK) == PSR_MODE_USR);
}

/* Keep interrupts enabled when returning to user mode. */
void
hal_intr_user_resume(struct sysregs *r)
{
	if (r != 0)
		r->cpsr &= ~(PSR_I | PSR_F);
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

/* Install the system-call gate.  SVC vector is set in the vector table. */
void
hal_syscall_gate_init(void)
{
	/* SVC vector installed by locore.s */
}

/*
 * S539: pmap introspection over the short-descriptor L1 table that locore.s
 * builds (1 MB sections).  There is no two-level walker yet, so `pte` shows
 * the section descriptor and `pte_frame` returns its physical frame number.
 * 中文：基于 locore.s 建立的短描述符 L1 表（1MB 段）做 pmap 自省。还没有
 * 二级页表遍历，因此 `pte` 显示段描述符，`pte_frame` 返回其物理帧号。
 */
extern unsigned	l1table[];		/* locore.s .bss, 16 KiB aligned */

#define	L1_IDX(va)	(((va) >> 20) & 0xfff)
#define	L1_IS_SECTION(d)	(((d) & 3) == 2)
#define	L1_IS_TABLE(d)		(((d) & 3) == 1)	/* S542: L2 page table */
#define	L1_TABLE_PA(d)		((d) & 0xfffffc00u)
#define	L2_IDX(va)		(((va) >> 12) & 0xff)

void
hal_pmap_boot_report(void)
{
	unsigned base = 0xC0000000u;
	unsigned i, n = 0;

	for (i = L1_IDX(base); i < L1_IDX(base) + 32; i++)
		if (L1_IS_SECTION(l1table[i]))
			n++;
	printf("pmap: ARM L1 @ %x (TTBR0 %x), 1MB sections\n",
	    (unsigned)l1table, cpu_read_cr3());
	printf("pmap: kernel %x-%x sections %d/32; PL011 pa %x; GIC pa %x\n",
	    base, base + 32 * 1024 * 1024, n,
	    l1table[0x090] & 0xfff00000u, l1table[0x080] & 0xfff00000u);
}

void
hal_pmap_print_pte(unsigned va)
{
	unsigned idx = L1_IDX(va);
	unsigned d = l1table[idx];
	unsigned *l2, e;

	if (L1_IS_SECTION(d)) {
		printf("%x: l1[%x] section pa=%x ap=%x c=%x b=%x\n",
		    va, idx, d & 0xfff00000u, (d >> 10) & 3,
		    (d >> 3) & 1, (d >> 2) & 1);
		return;
	}
	/* S542: KVA windows (monitor map, tmpfs, ...) are 4 KB small pages. */
	if (L1_IS_TABLE(d)) {
		l2 = (unsigned *)pmap_as_kmap(L1_TABLE_PA(d));
		e = l2[L2_IDX(va)];
		if ((e & 3u) == 2)
			printf("%x: l2[%x] page pa=%x ap=%x\n", va,
			    L2_IDX(va), e & 0xfffff000u, (e >> 4) & 3);
		else
			printf("%x: l2[%x] not a page (%x)\n",
			    va, L2_IDX(va), e);
		return;
	}
	printf("%x: l1[%x] not a section (%x)\n", va, idx, d);
}

unsigned
hal_pmap_pte_frame(unsigned va)
{
	unsigned d = l1table[L1_IDX(va)];
	unsigned *l2, e;

	if (L1_IS_SECTION(d))
		return ((d & 0xfff00000u) >> 12);
	if (L1_IS_TABLE(d)) {
		l2 = (unsigned *)pmap_as_kmap(L1_TABLE_PA(d));
		e = l2[L2_IDX(va)];
		if ((e & 3u) == 2)
			return ((e & 0xfffff000u) >> 12);
	}
	return (0);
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
 * EN: Deliberately silent.  The only UART is the PL011 at 0x09000000, which
 * S-mode cannot reach until pmap_init() maps it; a debug channel that works
 * only sometimes is worse than one that never lies, so the bytes are dropped
 * and the real console does the talking.
 * 中文：有意静默。唯一的串口是 0x09000000 的 PL011，pmap_init() 建立映射之前
 * S 态访问不到；只能偶尔工作的调试通道比一条从不撒谎的沉默通道更糟——所以这里
 * 丢弃字节，真正的输出交给控制台。
 */
void
hal_debug_putc(int c)
{

	(void)c;
}

/*
 * EN: PSCI SYSTEM_RESET (function id 0x84000009) through SMC.  Which conduit a
 * board uses (SMC vs HVC) is not knowable at compile time; this assumes SMC,
 * which is what U-Boot and QEMU's virt machine accept.
 * 中文：经 SMC 调 PSCI 的 SYSTEM_RESET（功能号 0x84000009）。板子走哪条通道
 * （SMC 还是 HVC）编译期无从得知；这里假定 SMC——U-Boot 与 QEMU virt 都接受。
 */
void
hal_machine_reset(void)
{
	register unsigned r0 __asm__("r0") = 0x84000009u;
	register unsigned r1 __asm__("r1") = 0;
	register unsigned r2 __asm__("r2") = 0;

	__asm__ volatile (".arch_extension sec\n\tsmc #0"
	    : : "r" (r0), "r" (r1), "r" (r2) : "memory");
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
 * Allocate the pages one at a time, zero each through the direct map, and
 * map it into a dedicated KVA window with pmap_as_kern_map().  A cursor
 * makes repeated calls return distinct addresses; the window is bounded so a
 * runaway caller cannot walk into KVA_PROC_TABLE.
 * 中文：monitor 的 map 命令需要"新物理页 + 内核虚拟地址"。逐页分配、经直接
 * 映射清零后用 pmap_as_kern_map() 映射到专用 KVA 窗口；游标递增使多次调用
 * 得到不同地址，窗口有上界，越界调用不会走进 KVA_PROC_TABLE。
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
 * S512: ARM half of the signal frame.  Generic code already moved r0-r4, PC
 * and SP; the remaining register file words are copied here.
 * 信号帧的 ARM 部分：通用代码已经搬了 r0-r4、PC 与 SP，其余寄存器在此复制。
 */
void
hal_sigframe_save(struct sigframe *fp, const struct sysregs *r)
{

	fp->r5 = r->r5; fp->r6 = r->r6; fp->r7 = r->r7;
	fp->r8 = r->r8; fp->r9 = r->r9; fp->r10 = r->r10;
	fp->r11 = r->r11; fp->r12 = r->r12;
	fp->lr = r->lr; fp->cpsr = r->cpsr;
}

void
hal_sigframe_restore(struct sysregs *r, const struct sigframe *fp)
{

	r->r5 = fp->r5; r->r6 = fp->r6; r->r7 = fp->r7;
	r->r8 = fp->r8; r->r9 = fp->r9; r->r10 = fp->r10;
	r->r11 = fp->r11; r->r12 = fp->r12;
	r->lr = fp->lr; r->cpsr = fp->cpsr;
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
