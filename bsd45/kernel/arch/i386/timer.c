/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * timer.c - i386 PIT channel 0 at 100 Hz (formerly kernel/hal/clock.c +
 * arch/i386/hal/clock_arch.c).
 *
 * No IPL layer: IRQ0 enters with IF cleared by the interrupt gate, bumps the
 * tick counter, sets need_resched on quantum expiry, sends EOI, and calls
 * sched_tick() for user-mode contexts.  The old IPL wrapping and the
 * registered IPL_CLOCK action are gone; this is a plain tick handler.
 */
#include <net_hooks.h>
#include <sys/param.h>
#include <sys/systm.h>

#include <machine/segments.h>
#include <machine/cpu.h>	/* S513: struct clockframe + CLKF_* */

#include "arch/i386/io.h"
#include "sys/platform.h"
#include "sys/smp.h"		/* S434: cpu_id() - APs tick on their own */
#include "sys/intr.h"		/* S440: per-CPU interrupt context */

extern void sched_tick(struct sysregs *r);
/* S413: need_resched is per-CPU now; set it through the scheduler. */
extern void smp_need_resched(void);
extern unsigned sched_switches;
extern void irq0_entry(void);
extern void setidt(int idx, char *func, int typ, int dpl);
extern void lapic_eoi(void);

#define	CLOCK_HZ	100
#define	PIT_CH0		0x40
#define	PIT_CMD		0x43
#define	PIT_FREQ	1193182
#define	PIC_EOI		0x20
#define	IRQ_VEC_BASE	0x20

static unsigned	clock_ticks;
static unsigned	clock_quantum = 2;	/* ticks per scheduling slice */

/*
 * S440 step 4: which clock this machine runs on.
 *
 * Before this, only the APs had a LAPIC timer; the BSP kept the 8259 PIT and
 * therefore the *global* tick was also the BSP's private interrupt.  Two
 * consequences: the BSP's clock could not be moved or load-balanced (§7.8.4
 * called that "the global clock as a bottleneck and a single point"), and the
 * two kinds of CPU took different paths through this handler.
 *
 * Now every CPU - BSP included - is clocked by its own LAPIC timer, and the
 * PIT is only the calibration reference (and the fallback when the LAPIC
 * timer cannot be calibrated).  `clock_src_lapic' says which one is live so
 * the EOI goes to the right controller and a stray PIT interrupt (the spl
 * code may unmask it again) is ignored instead of double-counting time.
 * 中文：第四步。此前只有 AP 有 LAPIC 定时器，BSP 仍用 8259 PIT，于是"全局时钟"
 * 同时是 BSP 的私有中断：时钟既搬不走、也做不了负载均衡（§7.8.4 说的"全局时钟
 * 既是瓶颈又是单点"），两类核在本函数里还走不同路径。
 * 现在每个核（含 BSP）都由自己的 LAPIC 定时器驱动，PIT 退为校准基准（以及
 * 校准失败时的退路）。clock_src_lapic 指明当前来源，EOI 因此发对控制器；被 spl
 * 重新放开的 PIT 中断会被忽略，而不是把时间计两遍。
 */
static int	clock_src_lapic;
extern int	lapic_in_service(int vec);	/* arch/i386/smp.c */
extern void	lapic_timer_init(void);
static unsigned	lat_last, lat_min = ~0u, lat_max, lat_sum, lat_n;

/* EN: Send end-of-interrupt to the 8259 PIC (IRQ0). */
void
hal_clock_eoi(void)
{

	hal_outb(PIC_EOI, 0x20);
}

/* EN: Print TSC jitter statistics between consecutive clock ticks (min/max/avg cycles). */
void
clock_lat_print(void)
{

	printf("lat: samples %d min %d max %d avg %d cycles\n",
	    lat_n, lat_n ? lat_min : 0, lat_max,
	    lat_n ? lat_sum / lat_n : 0);
}

/* EN: Return the cumulative 100 Hz PIT tick counter. */
unsigned
clock_get_ticks(void)
{

	return (clock_ticks);
}

/* S7.9.2: console watchdog, defined in sys/usermode.c. */
extern void	sched_heartbeat(void);

/* EN: Return the scheduling quantum in ticks (default 2). */
unsigned
clock_quantum_get(void)
{

	return (clock_quantum);
}

/*
 * IRQ0 handler, called from irq0_entry() with a struct sysregs on the stack.
 * No IPL raise/restore: the trap gate already cleared IF, so this handler is
 * non-preemptable by construction.
 */
void
clock_irq(struct sysregs *r)
{
	int cid = cpu_id();

	intr_enter(INTR_VEC_CLOCK, r);

	/*
	 * S434: the BSP is clocked by the 8259 PIT (IRQ0), the APs by their own
	 * LAPIC timer programmed onto the *same* vector, so this one handler
	 * serves both - but the bookkeeping differs:
	 *
	 *  - only the BSP owns the global tick count.  clock_get_ticks() is what
	 *    timeouts and the idle probes read, and an AP incrementing it would
	 *    both race the counter and make guest time advance 8x too fast;
	 *  - the EOI has to go to whichever controller delivered the interrupt.
	 *    A PIC EOI from an AP would acknowledge the BSP's pending timer on
	 *    its behalf, and a LAPIC EOI on the BSP would leave the 8259 in
	 *    service.
	 *
	 * An AP tick exists for two reasons: sched_tick() (quantum, aging,
	 * preemption) and, more urgently, to get the CPU out of `sti; hlt`.
	 * Without it an AP that parked had no way back except a targeted IPI,
	 * so a single missed wakeup was permanent - which is exactly the wedge
	 * "cpu7 parked with a claimed TCB on its own queue".
	 */
	/*
	 * S440: a retired PIT interrupt.  If the LAPIC timer is the live
	 * source and this vector is *not* in the LAPIC's in-service register,
	 * the 8259 delivered it (some splx() re-enabled the line).  Acknowledge
	 * and return: counting it would advance guest time at 2x.
	 * 中文：已退役的 PIT 中断。若当前来源是 LAPIC 定时器，而该向量不在 LAPIC
	 * 的 in-service 寄存器里，说明是 8259 投来的（某次 splx() 又把线放开了）。
	 * 应答后直接返回：计进去会让 guest 时间走快一倍。
	 */
	if (clock_src_lapic && !lapic_in_service(INTR_VEC_CLOCK)) {
		/*
		 * S445: this return used to skip intr_exit(), so the CPU's
		 * nesting count stayed at 1 forever and intr_in_interrupt()
		 * reported true for the rest of the machine's life - which
		 * would have made the step-6 lock audit count every later
		 * lock acquisition as an interrupt-context take.  Retired or
		 * not, the context opened above must be closed.
		 * 中文：这个 return 原来跳过了 intr_exit()，本核嵌套计数会永远
		 * 停在 1，intr_in_interrupt() 从此一直报真——第 6 步的锁审计会把
		 * 之后每一次取锁都当成"中断里取锁"。不管是不是已退役的中断，
		 * 上面打开的上下文都必须关闭。
		 */
		intr_exit(INTR_VEC_CLOCK);
		hal_clock_eoi();
		return;
	}

	smp_clock_tick(cid);

	if (cid == 0) {
		clock_ticks++;
		net_clock_tick();
		/* S7.9.2: once a second, report a console that stopped moving */
		if ((clock_ticks % 100) == 0)
			sched_heartbeat();
		{
			unsigned now = hal_rdtsc();

			if (lat_last != 0) {
				unsigned d = now - lat_last;

				if (d < lat_min)
					lat_min = d;
				if (d > lat_max)
					lat_max = d;
				lat_sum += d;
				lat_n++;
			}
			lat_last = now;
		}

		if (clock_quantum == 0 || (clock_ticks % clock_quantum) == 0)
			smp_need_resched();

		/* end of interrupt before we possibly switch address spaces */
		if (clock_src_lapic)
			lapic_eoi();
		else
			hal_clock_eoi();
	} else {
		/*
		 * Per-CPU quantum: every core now has its own tick base, so
		 * "reschedule every tick" (the old AP path) is no longer
		 * needed - the quantum is counted per core, exactly as on the
		 * BSP.  This is the "independent scheduling cadence and
		 * preemption reference" the design asks for.
		 * 中文：每核量子。现在每个核都有自己的节拍基准，不必"每个 tick 都
		 * 重新调度"（旧的 AP 路径），量子按核计数，与 BSP 一致——这就是设计
		 * 要的"每核独立的调度节拍与抢占基准"。
		 */
		if (clock_quantum == 0 ||
		    (cpus[cid].ci_clocks % clock_quantum) == 0)
			smp_need_resched();
		lapic_eoi();
	}

	/*
	 * S440: close the interrupt context *before* sched_tick(), because
	 * sched_tick() may iret straight into another thread's user context
	 * and never return here - leaving this CPU's nesting count stuck at 1
	 * for the rest of the machine's life.  The scheduler work that follows
	 * is accounted for by the switch counters, not by nesting.
	 * 中文：必须在 sched_tick() 之前关闭中断上下文：它可能直接 iret 到另一个
	 * 线程的用户态而永不返回，嵌套计数会永久停在 1。切换本身由 switch 计数
	 * 记账，不靠嵌套。
	 */
	intr_exit(INTR_VEC_CLOCK);

	if (r != 0 && (r->cs & 3) == 3)
		sched_tick(r);
}

/*
 * S440: bring the BSP onto its own LAPIC timer and retire the PIT interrupt.
 *
 * Called from smp_enable() right after calibration.  Returns 1 when the BSP
 * is now clocked by its local timer.  Masking IRQ0 on the 8259 is best
 * effort (the spl code rewrites that register from its own masks); the
 * retired-interrupt path in clock_irq() covers the case where it comes back.
 * 中文：让 BSP 改用本核 LAPIC 定时器并让 PIT 中断退役。校准完由 smp_enable()
 * 调用，成功返回 1。8259 上屏蔽 IRQ0 是尽力而为（spl 代码会用自己的掩码重写
 * 那个寄存器）；clock_irq() 里的"退役中断"分支负责它又被放开的情形。
 */
int
clock_lapic_start(void)
{
	unsigned period = lapic_timer_period_get();

	if (period == 0) {
		printf("clock: no LAPIC timer, BSP stays on the PIT\n");
		return (0);
	}
	lapic_timer_init();		/* this CPU's own periodic tick */
	clock_src_lapic = 1;
	cpus[0].ci_intr_base = 1;		/* for the smpinfo "timer" column */
	hal_outb(0x21, hal_inb(0x21) | 0x01);	/* hide IRQ0 on the 8259 */
	printf("clock: BSP now on the LAPIC timer (period %u), PIT retired\n",
	    period);
	return (1);
}

/* EN: Initialize the 8259 PICs: cascade setup, vectors 0x20-0x2f, all masked. */
static void
pic_init(void)
{

	hal_outb(0x20, 0x11); hal_outb(0x80, 0);
	hal_outb(0xA0, 0x11); hal_outb(0x80, 0);
	hal_outb(0x21, 0x20); hal_outb(0x80, 0);	/* master vectors 0x20 */
	hal_outb(0xA1, 0x28); hal_outb(0x80, 0);	/* slave vectors 0x28 */
	hal_outb(0x21, 0x04); hal_outb(0x80, 0);	/* cascade on IRQ2 */
	hal_outb(0xA1, 0x02); hal_outb(0x80, 0);
	hal_outb(0x21, 0x01); hal_outb(0x80, 0);
	hal_outb(0xA1, 0x01); hal_outb(0x80, 0);
	hal_outb(0x21, 0xff);			/* mask all lines */
	hal_outb(0xA1, 0xff);
}

/* EN: Program PIT channel 0, install the IRQ0 IDT gate and unmask IRQ0. */
void
clock_init(void)
{
	unsigned div;

	pic_init();
	setidt(IRQ_VEC_BASE + 0, (char *)&irq0_entry, SDT_SYS386TGT, SEL_KPL);
	/* enable IRQ0 on the master PIC (currently all lines masked with 0xff) */
	hal_outb(0x21, 0xfe);
	div = PIT_FREQ / CLOCK_HZ;
	hal_outb(PIT_CMD, 0x34);		/* ch0, lo/hi, mode 2 */
	hal_outb(PIT_CH0, div & 0xff);
	hal_outb(PIT_CH0, (div >> 8) & 0xff);
	printf("clock: %d Hz, IRQ0 enabled, quantum %d ticks\n",
	    CLOCK_HZ, clock_quantum);
}

/* EN: S440: which clock the machine is running on ("lapic" or "pit"). */
const char *
clock_source_name(void)
{

	return (clock_src_lapic ? "lapic" : "pit");
}

/* EN: Print tick counter, PIT rate, quantum and switch count. */
void
clock_print(void)
{

	printf("clock: ticks %d hz %d quantum %d switches %d\n",
	    clock_ticks, CLOCK_HZ, clock_quantum, sched_switches);
}

/*
 * S513: clockframe accessors.  kern_clock.c used to reach into the frame with
 * CLKF_* itself; the frame layout is this port's business, so the questions it
 * asks are answered here.  i386 has no CLKF_INTR in this tree, and the clock
 * runs at base priority, so nested-interrupt accounting is always false.
 * 中文：kern_clock.c 原先自己用 CLKF_* 读帧；帧布局是端口的事，四个问题改为
 * 在这里回答。本树的 i386 没有 CLKF_INTR，时钟总在基础优先级，故中断嵌套为假。
 */
int
hal_clock_user_mode(const struct clockframe *f)
{

	return (CLKF_USERMODE(f));
}

int
hal_clock_basepri(const struct clockframe *f)
{

	return (CLKF_BASEPRI(f));
}

unsigned
hal_clock_pc(const struct clockframe *f)
{

	return ((unsigned)CLKF_PC(f));
}

int
hal_clock_intr(const struct clockframe *f)
{

	(void)f;
	return (0);
}
