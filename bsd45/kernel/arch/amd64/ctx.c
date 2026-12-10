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
#include <machine/frame.h>
#include <machine/pte.h>
#include <machine/sigframe.h>
#include <machine/tss.h>

#include <machine/kva.h>

#include "arch/amd64/io.h"
#include "sys/platform.h"
#include "sys/smp.h"
#include "sys/pmap_as.h"
#include "sys/phy_page.h"
#include "thread/kthread.h"

/*
 * S526: CMOS RTC read.  The i386 port implements rtcin() in its locore.s; the
 * amd64 port has no assembly version, but the ISA ports are the same, so the
 * C implementation is exact: select the register on 0x70, read 0x71.
 * 中文：i386 的 rtcin() 在 locore.s，amd64 没有汇编版；ISA 端口完全一样，
 * 所以 C 实现就是真实行为：先写 0x70 选寄存器，再从 0x71 读。
 */
unsigned
rtcin(int reg)
{
	hal_outb(0x70, reg);
	return (hal_inb(0x71));
}

/*
 * S526: VM bootstrap globals.  The generic banner/mon/mem_plan reference
 * these; i386 defines them in arch/i386/isa/pmap.c and MIPS/ARM in their
 * ctx.c.  The amd64 values mirror boot/amd64/kernel.ld: the image loads at
 * physical 0x101000 below the -2 GiB KERNBASE, and the reference machine has
 * 128 MB.  Promote these to a firmware probe when the port grows one.
 * 中文：通用层 banner/mon/mem_plan 引用的 VM 启动全局量；i386 在 pmap.c，
 * MIPS/ARM 在各自 ctx.c。amd64 取值与 boot/amd64/kernel.ld 一致：镜像物理
 * 装载 0x101000，位于 -2GiB 的 KERNBASE 之下，参考机 128MB。将来有固件探测再替换。
 */
vm_offset_t	avail_start = 0x00200000;
vm_offset_t	avail_end = 0x08000000;
vm_offset_t	virtual_avail = 0xFFFFFFFF80200000UL;
vm_offset_t	virtual_end = 0xFFFFFFFFBFBFF000UL;
vm_offset_t	atdevbase = 0;
int		Maxmem = 32768;
int		physmem = 32768;


/*
 * S526: the i386 port gets bzero/bcopy from arch/i386/isa/locore.s; the amd64
 * port has no assembly versions yet, so provide the portable definitions the
 * generic kernel expects.  bcopy keeps memmove semantics (overlap-safe).
 * 中文：i386 的 bzero/bcopy 在 locore.s，amd64 还没有汇编版本，这里给出通用层
 * 期望的可移植实现；bcopy 保持 memmove 语义（可重叠）。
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

/*
 * S533: long-mode GDT and the CPU0 TSS.
 *
 * Slot layout is fixed by the selectors the kernel already uses:
 *   0x08 kernel code, 0x10 kernel data, 0x23 user code (DPL3),
 *   0x2b user data (DPL3), 0x30 TSS (16-byte long-mode descriptor).
 * Slots 4/5 are user segments - unlike i386, which keeps its user segments in
 * an LDT and puts a task gate in slot 4; enter_user() in usermode_asm.s pushes
 * 0x23/0x2b, so that is where they must live.
 * 中文：槽位由内核已在用的选择子固定：0x08 内核代码、0x10 内核数据、
 * 0x23 用户代码（DPL3）、0x2b 用户数据（DPL3）、0x30 TSS（16 字节长模式
 * 描述符）。4/5 槽是用户段——i386 把用户段放在 LDT、在 4 槽放任务门；但
 * usermode_asm.s 的 enter_user 压的是 0x23/0x2b，因此必须放在这里。
 */
static unsigned long	amd64_gdt[8];		/* slots 6+7 hold the TSS */
static unsigned long	amd64_boot_cr3;		/* S533/A4: kernel/idle PML4 */
struct amd64_gdtr	r_gdt;			/* exported as _r_gdt */
struct amd64_gdtr	r_idt;			/* S533/A2: IDT pseudo-descriptor */
struct amd64tss		amd64_cpu0_tss __attribute__((aligned(16)));

extern void amd64_gdt_load(void *gdtr, unsigned long tsssel);
extern void amd64_sse_init(void);

/*
 * EN: Lay out the descriptors, point the TSS descriptor at CPU0's hardware
 * TSS and load the table.  Called from locore.s before main(), so it must not
 * use the console or the allocator.
 * 中文：排布描述符、让 TSS 描述符指向 CPU0 的硬件 TSS 并装载该表。由
 * locore.s 在 main() 之前调用，因此不能使用控制台或分配器。
 */
void
amd64_gdt_init(void)
{
	unsigned long base = (unsigned long)&amd64_cpu0_tss;
	unsigned long limit = sizeof(amd64_cpu0_tss) - 1;

	amd64_gdt[0] = 0;			/* null */
	amd64_gdt[1] = 0x00AF9A000000FFFFUL;	/* 0x08 code DPL0, L=1 */
	amd64_gdt[2] = 0x00CF92000000FFFFUL;	/* 0x10 data DPL0 */
	amd64_gdt[3] = 0;			/* unused */
	amd64_gdt[4] = 0x00AFFA000000FFFFUL;	/* 0x23 code DPL3, L=1 */
	amd64_gdt[5] = 0x00CFF2000000FFFFUL;	/* 0x2b data DPL3 */
	amd64_gdt[6] = (limit & 0xffffUL) |
	    ((base & 0xffffffUL) << 16) |
	    (0x9UL << 40) |			/* 64-bit TSS, available */
	    (1UL << 47) |			/* present */
	    (((limit >> 16) & 0xfUL) << 48) |
	    (((base >> 24) & 0xffUL) << 56);
	amd64_gdt[7] = base >> 32;

	/* 104 > limit(103): no I/O permission bitmap, as every CPU runs ring0. */
	amd64_cpu0_tss.tss_iomap_base =
	    (unsigned short)sizeof(amd64_cpu0_tss);

	r_gdt.limit = sizeof(amd64_gdt) - 1;
	r_gdt.base = (unsigned long)amd64_gdt;

	amd64_gdt_load(&r_gdt, 0x30);
	/*
	 * S533/A4: remember the boot PML4.  hal_address_space_idle() used to
	 * return 0 and hal_address_space_activate(0) loads CR3=0, which faults
	 * at the next instruction; proc_exit() does exactly that before freeing
	 * a dead address space, so the first child exit hung the machine.
	 * 中文：记住启动时的 PML4。hal_address_space_idle() 原先返回 0，而
	 * hal_address_space_activate(0) 会把 CR3 装成 0，下一条指令就故障；
	 * proc_exit() 在释放地址空间前正是这么做的，于是第一次子进程退出就死机。
	 */
	amd64_boot_cr3 = cpu_read_cr3();
	/* S533/A4: user code uses SSE2; make the state legal before ring 3. */
	amd64_sse_init();
}

/*
 * S533/A2: the 64-bit interrupt descriptor table.
 *
 * A long-mode gate is 16 bytes: offset split into 16/16/32 bits, the code
 * selector, an IST index and the type/attribute byte.  The i386 gate_descriptor
 * in <machine/segments.h> is the 8-byte 32-bit form and cannot describe a
 * 64-bit handler, so the port names its own layout here.
 * 中文：长模式门描述符 16 字节：偏移拆成 16/16/32 位，另有代码选择子、IST 索引
 * 与类型/属性字节。segments.h 里的 gate_descriptor 是 8 字节 32 位形式，描述不了
 * 64 位处理程序，因此本端口在这里定义自己的布局。
 *
 * Vectors 0..31 get the exception stubs from system.asm (all as interrupt gates,
 * so IF is cleared on entry); 0x80 is the user-visible int 0x80 system call
 * gate.  Everything else stays not-present: an unexpected vector is a triple
 * fault, which is the honest signal that nothing installed that gate.
 * 中文：0..31 号装 system.asm 的异常桩（一律中断门，进入即清 IF）；0x80 是用户态
 * int 0x80 系统调用门。其余保持不存在：未预期的向量直接三重故障，如实说明没有
 * 任何东西装过那个门。
 */
/* 作用：AMD64 中断描述符表门项 */
struct amd64_idt_gate {
	/* ig_off_lo：ig：偏移量：lo */
	unsigned short	ig_off_lo;	/* offset 15:0 */
	/* ig_sel：上下文切换字段 ig_sel（类型 unsigned） */
	unsigned short	ig_sel;		/* code selector */
	/* ig_ist：上下文切换字段 ig_ist（类型 unsigned） */
	unsigned char	ig_ist;		/* IST index (0 = none) */
	/* ig_attr：上下文切换字段 ig_attr（类型 unsigned） */
	unsigned char	ig_attr;	/* P | DPL | gate type */
	/* ig_off_mid：ig：偏移量：mid */
	unsigned short	ig_off_mid;	/* offset 31:16 */
	/* ig_off_hi：ig：偏移量：hi */
	unsigned int	ig_off_hi;	/* offset 63:32 */
	/* ig_zero：上下文切换字段 ig_zero（类型 unsigned） */
	unsigned int	ig_zero;
} __attribute__((packed));

#define	AMD64_IDT_NENT	256

static struct amd64_idt_gate	amd64_idt[AMD64_IDT_NENT];

extern unsigned long	amd64_trap_table[32];
extern void		amd64_sidt(void *desc);
extern void		lidt(void *desc);

static void
amd64_idt_set(int vec, void *func, int typ, int dpl)
{
	struct amd64_idt_gate *g;
	unsigned long off = (unsigned long)func;

	if (vec < 0 || vec >= AMD64_IDT_NENT)
		return;
	g = &amd64_idt[vec];
	g->ig_off_lo = off & 0xffff;
	g->ig_sel = 0x08;			/* kernel code selector */
	g->ig_ist = 0;
	g->ig_attr = 0x80 | ((dpl & 3) << 5) | (typ & 0xf);
	g->ig_off_mid = (off >> 16) & 0xffff;
	g->ig_off_hi = (unsigned int)(off >> 32);
	g->ig_zero = 0;
}

/* EN: The port's setidt(): timer.c/smp.c install their gates through this. */
/* 中文：本端口的 setidt()：timer.c/smp.c 用它安装各自的门。 */
void
setidt(int idx, void *func, int typ, int dpl)
{

	amd64_idt_set(idx, func, typ, dpl);
}

/*
 * EN: Build and load the IDT.  Called from locore.s before main(), so the
 * first fault after the kernel becomes C code is diagnosable instead of a
 * triple fault.  The BSS is already cleared, so vectors 32..255 stay
 * not-present without any explicit zeroing.
 * 中文：构建并装载 IDT。由 locore.s 在 main() 之前调用，使内核进入 C 代码后的
 * 第一个故障可诊断，而不是三重故障。BSS 已清零，32..255 号门保持"不存在"，
 * 无需再显式清一遍。
 */
void
amd64_idt_init(void)
{
	int i;

	for (i = 0; i < 32; i++)
		amd64_idt_set(i, (void *)amd64_trap_table[i],
		    SDT_SYS386IGT, SEL_KPL);
	/* int 0x80: user-visible trap gate, the same convention as i386. */
	amd64_idt_set(0x80, (void *)&syscall_entry, SDT_SYS386TGT, SEL_UPL);

	r_idt.limit = sizeof(amd64_idt) - 1;
	r_idt.base = (unsigned long)amd64_idt;
	lidt(&r_idt);
}

/*
 * EN: Boot evidence: print the IDTR the CPU is actually running with, so the
 * serial log proves the table was loaded and where it lives.
 * 中文：启动证据：打印 CPU 真正在用的 IDTR，串口日志因此能证明表已装载及其位置。
 */
void
amd64_idt_report(void)
{
	struct amd64_gdtr cur;

	bzero(&cur, sizeof(cur));
	amd64_sidt(&cur);
	printf("idt: %d gates base %lx limit %x\n", AMD64_IDT_NENT,
	    cur.base, cur.limit);
}

/* 中文：设置本 CPU 的 ring0 栈顶。S413 起每个 CPU 有自己的 TSS，写错 TSS 会让
 * 另一个核的开中断/系统调用落到本核正在用的栈上。
 * EN: Set this CPU's ring-0 stack top.  Since S413 every CPU owns a TSS; the
 * old single proc0 TSS meant an AP's syscall would land on the BSP's stack. */
void
hal_kernel_stack_set(unsigned long top)
{
	struct i386tss *t;

	/*
	 * S414 diagnostic: the ring-0 stack must come from the stack pool
	 * (0xFC000000..) or an AP carrier stack in .bss.  A TCB-pool address
	 * (0xFEF00000..) means somebody handed the scheduler a struct
	 * kthread instead of a stack - which is how the BSP ended up
	 * executing with esp=0xFEF001E0 and dying on #SS.
	 */
	if (top >= KTHREAD_TABLE_VA && top < KTHREAD_TABLE_VA + 0x100000ul)
		printf("smp: cpu%d esp0 %lx is inside the TCB pool\n",
		    cpu_id(), top);
	/*
	 * S533: CPU0's TSS is the hardware-shaped amd64tss the 0x30 descriptor
	 * points at; the CPU reads RSP0 from byte 4.  The legacy i386tss in the
	 * pcb is not that layout, so write the hardware field directly.  APs
	 * are not brought up on this port yet and have no GDT slot; the old
	 * path stays for them and simply finds a NULL TSS today.
	 * 中文：CPU0 的 TSS 是 0x30 描述符指向的硬件布局 amd64tss，CPU 从偏移 4
	 * 读 RSP0；pcb 里的旧 i386tss 不是这个布局，所以直接写硬件字段。本端口
	 * 尚未启动 AP、GDT 也没有 AP 槽位，旧路径留给它们，目前只会拿到 NULL。
	 */
	if (cpu_id() == 0) {
		amd64_cpu0_tss.tss_rsp0 = top;
		return;
	}
	t = cpu_tss(cpu_id());
	if (t != 0)
		t->tss_esp0 = top;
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

/*
 * S533/A3: userland pointer width for this port (ELF64, 8-byte stack slots).
 * 中文：本端口用户态指针宽度（ELF64，8 字节栈槽）。
 */
unsigned
hal_exec_ptr_size(void)
{

	return (8);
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
 * EN: The PC debug console.  0xE9 is the Bochs/QEMU one-byte port: nothing to
 * poll, no buffering, and it exists before any console driver has attached -
 * which is exactly when a debug hook is worth having.  Same mechanism as i386
 * because amd64 is the same machine.
 * 中文：PC 调试口。0xE9 是 Bochs/QEMU 的单字节端口：不用探状态、不缓冲，且在
 * 任何控制台驱动挂上之前就可用——正是调试钩子最有价值的时刻。amd64 与 i386 是
 * 同一类机器，故实现相同。
 */
void
hal_debug_putc(int c)
{

	hal_outb(0xE9, c & 0xff);
}

/*
 * EN: Reset by asking the keyboard controller (command 0xFE), which drives the
 * CPU reset line.  Boards without a KBC fall through to the caller's own
 * fallback path, as on i386.
 * 中文：向键盘控制器发命令 0xFE 复位（它拉低 CPU 复位线）。没有 KBC 的板子会
 * 落到调用方已有的兜底路径上，与 i386 一致。
 */
void
hal_machine_reset(void)
{

	hal_outb(0x64, 0xfe);
}

/*========================================================================
 * S513/S514 hooks: the generic layer no longer names x86 registers.
 * 中文：S513/S514 钩子——通用层不再直呼 x86 寄存器。
 *========================================================================*/

unsigned long
hal_kthread_stack_init(unsigned long *top, void (*entry)(void))
{
	unsigned long *sp = (unsigned long *)top;

	*--sp = (unsigned long)entry;	/* kswitch ret target */
	*--sp = 0;			/* rbp */
	*--sp = 0;			/* rbx */
	*--sp = 0;			/* r12 */
	*--sp = 0;			/* r13 */
	*--sp = 0;			/* r14 */
	*--sp = 0;			/* r15 */
	return ((unsigned long)sp);
}

/*
 * S533 wrap-up: walk the live four-level tables starting at CR3.
 *
 * The generic hooks take a 32-bit VA, but on amd64 the kernel direct map is
 * at KERNBASE+pa (>4 GiB) and the kernel windows (KVA_*) live there too.
 * Truncation keeps the low 32 bits; sign-extending bit 31 restores the
 * canonical address because user VAs stop at 0xC0000000 (bit 31 clear) and
 * every kernel window we map has bit 31 set in its low half.  Keeping the
 * sign extension here means the generic layer and the other ports stay
 * unchanged.
 * 中文：从 CR3 走四级表。通用钩子收 32 位 VA，而 amd64 的内核直接映射在
 * KERNBASE+pa（>4GiB），内核窗口（KVA_*）也在那里。截断保留低 32 位，按
 * bit31 符号扩展即可还原规范地址：用户 VA 上限 0xC0000000（bit31 为 0），
 * 而我们会用到的内核窗口低 32 位 bit31 恒为 1。这个扩展只放在本文件，
 * 通用层与其他端口不用动。
 */
static unsigned long
amd64_canon(unsigned va)
{

	if (va & 0x80000000u)
		return (0xffffffff00000000UL | (unsigned long)va);
	return ((unsigned long)va);
}

/*
 * Return the leaf entry covering va and its level: 1 = PTE, 2 = 2 MiB PDE,
 * 3 = 1 GiB PDPTE, 0 = absent.  Large-page entries carry the frame base in
 * bits 51:21 / 51:30, so the caller needs the level to add the offset.
 */
static unsigned long
amd64_walk(unsigned va, int *levelp)
{
	unsigned long a = amd64_canon(va);
	volatile unsigned long *l4, *l3, *l2, *l1;
	unsigned long e;

	*levelp = 0;
	l4 = (volatile unsigned long *)(KERNBASE + (cpu_read_cr3() & PG_FRAME));
	e = l4[(a >> 39) & 0x1ff];
	if ((e & PG_V) == 0)
		return (0);
	l3 = (volatile unsigned long *)(KERNBASE + (e & PG_FRAME));
	e = l3[(a >> 30) & 0x1ff];
	if ((e & PG_V) == 0)
		return (0);
	if ((e & PG_PS) != 0) {
		*levelp = 3;
		return (e);
	}
	l2 = (volatile unsigned long *)(KERNBASE + (e & PG_FRAME));
	e = l2[(a >> 21) & 0x1ff];
	if ((e & PG_V) == 0)
		return (0);
	if ((e & PG_PS) != 0) {
		*levelp = 2;
		return (e);
	}
	l1 = (volatile unsigned long *)(KERNBASE + (e & PG_FRAME));
	e = l1[(a >> 12) & 0x1ff];
	if ((e & PG_V) == 0)
		return (0);
	*levelp = 1;
	return (e);
}

/* Page frame containing va, large-page aware. */
static unsigned long
amd64_leaf_frame(unsigned va, unsigned long e, int level)
{
	unsigned long a = amd64_canon(va);

	if (level == 3)
		return ((e & PG_FRAME) | (a & 0x3fffffffUL));
	if (level == 2)
		return ((e & PG_FRAME) | (a & 0x1fffffUL));
	return (e & PG_FRAME);
}

void
hal_pmap_boot_report(void)
{
	unsigned long cr3 = cpu_read_cr3() & PG_FRAME;
	volatile unsigned long *l4 =
	    (volatile unsigned long *)(KERNBASE + cr3);

	printf("pmap: amd64 4-level cr3 %x pml4[0] %x pml4[511] %x\n",
	    (unsigned)cr3, (unsigned)l4[0], (unsigned)l4[511]);
}

void
hal_pmap_print_pte(unsigned va)
{
	unsigned long e, phys;
	int level;

	e = amd64_walk(va, &level);
	if (level == 0) {
		printf("%x: no page table\n", va);
		return;
	}
	phys = amd64_leaf_frame(va, e, level);
	printf("%x: %s %x pfn %x%s%s%s\n", va,
	    level == 3 ? "pdpt" : (level == 2 ? "pde" : "pte"),
	    (unsigned)e, (unsigned)(phys >> PGSHIFT),
	    (e & PG_V) ? " V" : "",
	    (e & PG_RW) ? " RW" : " RO",
	    (e & PG_U) ? " U" : " K");
}

unsigned
hal_pmap_pte_frame(unsigned va)
{
	unsigned long e;
	int level;

	e = amd64_walk(va, &level);
	if (level == 0)
		return (0);
	return ((unsigned)amd64_leaf_frame(va, e, level));
}

/* The PD entry (2 MiB granularity) that covers va, or 0 when absent. */
unsigned
hal_pmap_pde_value(unsigned va)
{
	unsigned long a = amd64_canon(va);
	volatile unsigned long *l4, *l3, *l2;
	unsigned long e;

	l4 = (volatile unsigned long *)(KERNBASE + (cpu_read_cr3() & PG_FRAME));
	e = l4[(a >> 39) & 0x1ff];
	if ((e & PG_V) == 0)
		return (0);
	l3 = (volatile unsigned long *)(KERNBASE + (e & PG_FRAME));
	e = l3[(a >> 30) & 0x1ff];
	if ((e & PG_V) == 0)
		return (0);
	if ((e & PG_PS) != 0)
		return ((unsigned)e);
	l2 = (volatile unsigned long *)(KERNBASE + (e & PG_FRAME));
	return ((unsigned)l2[(a >> 21) & 0x1ff]);
}

/*
 * S541: the monitor `map` command needs fresh RAM backed by a kernel VA.
 * The amd64 port has no pmap_bootstrap_alloc(); allocate the pages one at a
 * time and map each into a dedicated KVA window with pmap_as_kern_map().
 * A cursor makes repeated calls return distinct addresses; the window is
 * bounded so a runaway caller cannot walk into KVA_PROC_TABLE.
 * 中文：monitor 的 map 命令需要"新物理页 + 内核虚拟地址"。amd64 没有
 * pmap_bootstrap_alloc；这里逐页分配物理页，用 pmap_as_kern_map() 映射到
 * 专用 KVA 窗口，游标递增使多次调用得到不同地址；窗口有上界，越界调用
 * 不会走进 KVA_PROC_TABLE。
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
		bzero((void *)(KERNBASE + (unsigned long)pa), NBPG);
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
	return ((unsigned)amd64_boot_cr3);
}

void
hal_sigframe_save(struct sigframe *fp, const struct sysregs *r)
{
	fp->r8 = 0; fp->r9 = 0; fp->r10 = 0; fp->r11 = 0;
	fp->r12 = r->r12; fp->r13 = r->r13;
	fp->r14 = r->r14; fp->r15 = r->r15;
	fp->rax = r->eax; fp->rbx = r->ebx; fp->rcx = r->ecx; fp->rdx = r->edx;
	fp->rsi = r->esi; fp->rdi = r->edi; fp->rbp = r->ebp;
	fp->rip = r->eip; fp->cs = r->cs; fp->rflags = r->eflags;
	fp->rsp = r->uesp; fp->ss = r->ss;
}

void
hal_sigframe_restore(struct sysregs *r, const struct sigframe *fp)
{
	r->eax = fp->rax; r->ebx = fp->rbx; r->ecx = fp->rcx; r->edx = fp->rdx;
	r->esi = fp->rsi; r->edi = fp->rdi; r->ebp = fp->rbp;
	r->r12 = fp->r12; r->r13 = fp->r13;
	r->r14 = fp->r14; r->r15 = fp->r15;
	r->eip = fp->rip; r->cs = fp->cs; r->eflags = fp->rflags;
	r->uesp = fp->rsp; r->ss = fp->ss;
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
	return ((f->cf_tf.tf_cs & 3) == 3);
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
	return ((unsigned)f->cf_tf.tf_rip);
}

int
hal_clock_intr(const struct clockframe *f)
{
	return ((int)f->cf_tf.tf_trapno);
}
