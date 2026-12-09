/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * intr.h - architecture independent interrupt model (S440).
 *
 * Why this file exists
 * --------------------
 * Until now the interrupt code was whatever the 8259 and the ISA stubs
 * happened to do: one controller wired to one CPU, a global `cpl`/`imen`
 * mask pair, and per-driver init code that installed its own IDT gate.
 * On a multi-core machine that model is wrong in three separate ways, and
 * this header is the place where the three are separated:
 *
 *   1. delivery: a device interrupt is no longer "the controller calls the
 *      CPU".  A routing layer decides *which* CPU, and a per-CPU local
 *      interface (LAPIC here, GIC CPU interface elsewhere) does the
 *      enable / priority-mask / acknowledge / end-of-interrupt work.
 *   2. context: every CPU needs its own interrupt context - nesting depth,
 *      the vector it is currently servicing, the frame it was entered with -
 *      so that core A servicing a fault cannot be confused with core B
 *      servicing a timer.
 *   3. concurrency: the same vector can now be in service on several CPUs
 *      at once.  `cli` masks *this* CPU only; it is never mutual exclusion
 *      between cores.  This layer counts those overlaps so a real one is
 *      visible instead of being guessed at.
 *
 * The numbering space below is the "unified vector space" that everything
 * else keys off: exception numbers, device vectors, IPI vectors and the
 * syscall gate all live in one table, and a vector number alone says which
 * class of entry it is.
 * 中文：本文件是多核中断模型的架构无关层。三件事分开：投递（路由层选核 +
 * 每核本地接口做使能/优先级/应答/结束）、上下文（每核各自的嵌套深度、当前
 * 向量、进入时的寄存器现场）、并发（同一向量可同时在多核in service，cli 只
 * 屏蔽本核，不能当跨核互斥；本层把这种重叠计数出来，而不是靠猜）。
 */
#ifndef _SYS_INTR_H_
#define _SYS_INTR_H_

#include <sys/types.h>

/*
 * Unified vector space.
 *
 *   0x00..0x1f  processor exceptions and traps (IDT 0..31)
 *   0x20        clock: ISA IRQ0 on the 8259, or the per-CPU LAPIC timer,
 *               which is deliberately programmed onto the same vector
 *   0x21..0x2f  ISA IRQ1..15 (whatever the 8259 or the IOAPIC delivers)
 *   0x30..0x3e  free for MSI/PCI (nothing uses them yet)
 *   0x3f        LAPIC spurious vector
 *   0x40..0x4f  core-to-core interrupts (IPI / SGI)
 *   0x80        syscall gate
 * 中文：统一向量空间。异常 0..31、设备 32..47（0x20 既是 IRQ0 也是每核
 * LAPIC 定时器）、0x30..0x3e 留给 MSI、0x3f 伪中断、0x40..0x4f 核间中断、
 * 0x80 系统调用门。用一个向量号就能判断它属于哪一类。
 */
#define	INTR_VEC_EXC_BASE	0x00
#define	INTR_VEC_EXC_END	0x1f
#define	INTR_VEC_CLOCK		0x20
#define	INTR_VEC_DEV_BASE	0x20
#define	INTR_VEC_DEV_END	0x2f
#define	INTR_VEC_MSI_BASE	0x30
#define	INTR_VEC_MSI_END	0x3e
#define	INTR_VEC_SPURIOUS	0x3f
#define	INTR_VEC_IPI_BASE	0x40
#define	INTR_VEC_IPI_END	0x4f
#define	INTR_VEC_SYSCALL	0x80
#define	INTR_VEC_MAX		256

/* Interrupt classes, in the order the numbering space defines them. */
enum intr_class {
	INTR_CLASS_EXC = 0,	/* fault/trap, cannot be masked */
	INTR_CLASS_CLOCK,	/* this CPU's scheduling tick */
	INTR_CLASS_DEV,		/* device interrupt, routed to one CPU */
	INTR_CLASS_IPI,		/* core-to-core */
	INTR_CLASS_SYSCALL,	/* the one software gate */
	INTR_CLASS_OTHER
};

int		intr_class_of(int vec);
const char *	intr_class_name(int cls);
const char *	intr_vec_name(int vec);

/*
 * Per-CPU interrupt context (step 2 of the multi-core interrupt design).
 *
 * x86 pushes a ring-0 interrupt frame onto whatever stack the CPU was
 * already using, so there is no hardware stack switch to hang this on.  What
 * each core really needs - and what is kept here - is the *bookkeeping* that
 * used to be global and therefore wrong: how deep this CPU is nested, which
 * vector it is in, how many entries it took, and whether a vector it entered
 * was already in service somewhere in the machine.
 * 中文：每核中断上下文。x86 在 ring0 内部中断时不换栈，所以这里保存的是
 * 过去"全局一份、因此在多核下必然出错"的记账：本核嵌套多深、正在处理哪个
 * 向量、进过多少次、进入时全机是否已有同一向量在服务。
 */
#define	INTR_NEST_MAX	8	/* vector stack depth kept per CPU   */

/*
 * Note on "a separate interrupt stack per CPU": x86 does not switch stacks
 * for a ring-0 interrupt, so the handler runs on the interrupted thread's
 * kernel stack.  This port already gives every CPU its own TSS (esp0) and
 * every thread a 16 KB kernel stack, so the useful per-CPU state is the
 * bookkeeping below plus the stack pointer actually in use - recording the
 * latter is what turns "STACK OVERFLOW" from a mystery into a number.
 * 中文：关于"每核独立中断栈"：x86 在 ring0 内部中断时不换栈，处理程序跑在
 * 被中断线程的内核栈上。本端口已经做到每核独立 TSS(esp0)、每线程 16KB 内核栈，
 * 所以每核真正需要的是下面的记账，以及"进入时的栈指针"——后者能把
 * STACK OVERFLOW 从谜团变成一个数字。
 */
/* 作用：中断上下文跟踪信息（嵌套深度、当前中断等） */
struct intr_ctx {
	/* ic_nest：系统接口定义字段 ic_nest（类型 volatile） */
	volatile unsigned ic_nest;	/* current nesting depth          */
	/* ic_maxnest：系统接口定义字段 ic_maxnest（类型 volatile） */
	volatile unsigned ic_maxnest;	/* high-water mark                */
	/* ic_in：系统接口定义字段 ic_in（类型 volatile） */
	volatile unsigned ic_in;	/* 1 while servicing anything     */
	/* ic_vec/INTR_NEST_MAX：系统接口定义字段 ic_vec（类型 unsigned）；系统接口定义字段 INTR_NEST_MAX（类型 unsigned） */
	unsigned	ic_vec[INTR_NEST_MAX];	/* vector stack, [0] outermost */
	/* ic_entered：系统接口定义字段 ic_entered（类型 unsigned） */
	unsigned	ic_entered;	/* handlers entered on this CPU   */
	/* ic_deep：系统接口定义字段 ic_deep（类型 unsigned） */
	unsigned	ic_deep;	/* entries past INTR_NEST_MAX     */
	/* ic_bad：系统接口定义字段 ic_bad（类型 unsigned） */
	unsigned	ic_bad;		/* exits without a matching entry */
	/* ic_conc：系统接口定义字段 ic_conc（类型 unsigned） */
	unsigned	ic_conc;	/* same vector already in service */
	/* ic_frame：系统接口定义字段 ic_frame（类型 unsigned） */
	unsigned	ic_frame;	/* most recent interrupted frame  */
	/* ic_sp：ic：栈指针 */
	unsigned	ic_sp;		/* ESP at the most recent entry   */
	/* ic_spmin：系统接口定义字段 ic_spmin（类型 unsigned） */
	unsigned	ic_spmin;	/* lowest ESP seen (stack use)    */
	/* ic_cli：系统接口定义字段 ic_cli（类型 unsigned） */
	unsigned	ic_cli;		/* times this CPU masked locally  */
	/*
	 * S444 (step 6c): how long this CPU stays deaf in a handler.
	 *
	 * The trap gate clears IF on entry, so from intr_enter() to intr_exit()
	 * the machine cannot interrupt this core.  That interval is exactly
	 * "interrupts off" in the only sense cli has, and its maximum is the
	 * number that decides whether the top half is too fat: the design doc
	 * asks for the smallest possible work there.  Measured per CPU, in
	 * TSC ticks converted at print time.
	 * 中文：本核在一次处理程序里"聋"多久。陷阱门进入时已清 IF，所以从
	 * intr_enter() 到 intr_exit() 这段时间本核收不到中断——这正是 cli 唯一
	 * 表达的那个意义，它的最大值就是判断上半部是否太胖的那个数：设计文档要求
	 * 上半部只做最小工作。按核记录，打印时用 TSC 换算。
	 */
	/* ic_t0：系统接口定义字段 ic_t0（类型 unsigned） */
	unsigned	ic_t0;		/* TSC at the outermost entry     */
	/* ic_irq_max：ic：irq：最大值 */
	unsigned	ic_irq_max;	/* longest handler, TSC ticks     */
	/* ic_irq_max_vec：ic：irq：最大值：vec */
	unsigned	ic_irq_max_vec;	/* which vector that was          */
};

extern struct intr_ctx intr_ctx[];

/* Entry/exit bookkeeping.  `frame' may be 0 (IPI, software injected). */
void	intr_enter(int vec, void *frame);
void	intr_exit(int vec);

unsigned intr_nesting(void);
int	intr_in_interrupt(void);
unsigned intr_concurrent_events(void);	/* machine-wide overlaps */
unsigned intr_overlaps_total(void);	/* S444: ... including same-CPU nesting */
unsigned intr_isr_max_ms(int *cpu);	/* S444: longest deaf interval */
unsigned intr_isr_max_vec(void);	/* S444: which vector caused it */
void	intr_ctx_print(void);

/*
 * Local interrupt masking.  Named `intr_local_*` on purpose: this masks the
 * calling CPU only and says nothing about the other cores.  Every place that
 * used to reason "interrupts are off, so this structure is safe" has to be
 * re-read as "this CPU took no interrupt"; cross-core safety comes from the
 * spinlocks, not from here (step 6).
 * 中文：本核关中断。名字里带 local 是有意的：它只屏蔽调用核，与其它核无关。
 * 所有"关了中断所以结构安全"的旧推理都要读成"本核不会被打断"，跨核互斥只能
 * 来自自旋锁（第六步）。
 */
unsigned intr_local_disable(void);		/* returns flags for restore */
void	intr_local_restore(unsigned flags);
unsigned intr_local_sp(void);			/* ESP at the call site */

#endif /* _SYS_INTR_H_ */
