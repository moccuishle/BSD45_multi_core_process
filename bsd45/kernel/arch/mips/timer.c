/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * timer.c - MIPS32 CP0 Count/Compare clock at 100 Hz.
 *
 * The old file was the i386 PIT handler (ports 0x40/0x43 + 8259 EOI) copied
 * verbatim; on Malta those port writes go nowhere.  The clock now comes from
 * the CP0 counter:
 *
 *   - Count ($9) is free-running; Compare ($11) is loaded with
 *     COUNT_HZ / 100 and every expiry raises Cause.IP7;
 *   - clock_init() sets Status.IM7 and Status.IE, so IP7 reaches the general
 *     exception vector;
 *   - locore.s dispatches IP7 to clock_irq(0) and hal_clock_eoi() bumps
 *     Compare by one period (that write also clears the pending condition);
 *   - no external interrupt controller is involved, so there is no Malta
 *     GT64120 acknowledge to send.
 *
 * COUNT_HZ is the Count increment rate, not the CPU clock: QEMU's 24Kc halves
 * the CPU clock and Malta runs it at 200 MHz, so Count is 100 MHz.  If a
 * board counts differently, change only this constant - the tick rate is
 * COUNT_HZ / CLOCK_HZ.
 * 中文：旧文件是把 i386 PIT 处理（0x40/0x43 端口 + 8259 EOI）原样搬过来的，
 * 在 Malta 上那些端口写没有任何作用。现在改用 CP0 计数器：Count($9) 自由
 * 运行，Compare($11) 装入 COUNT_HZ/100，每次到期置 Cause.IP7；clock_init()
 * 打开 Status.IM7 与 Status.IE，IP7 才能进通用异常向量；locore.s 把 IP7 分派
 * 给 clock_irq(0)，hal_clock_eoi() 把 Compare 加一个周期（这次写入同时清掉
 * pending 条件）；不经过外部中断控制器，所以没有 Malta GT64120 的应答。
 * COUNT_HZ 是 Count 的递增频率而不是 CPU 主频：QEMU 的 24Kc 对 CPU 时钟二分频，
 * Malta 跑 200MHz，因此 Count 是 100MHz。换板子只需改这个常量，节拍率恒为
 * COUNT_HZ / CLOCK_HZ。
 */
#include <sys/param.h>
#include <sys/systm.h>

#include <machine/cpu.h>	/* struct clockframe + CLKF_* */

#include "arch/mips/io.h"
#include "sys/platform.h"
#include "sys/smp.h"		/* cpu_id(), smp_clock_tick() */
#include "sys/intr.h"		/* per-CPU interrupt context */

extern void	sched_tick(struct sysregs *r);
extern void	smp_need_resched(void);
extern unsigned	sched_switches;
extern int	hal_intr_from_user(const struct sysregs *r);
extern void	sched_heartbeat(void);

/* Implemented in arch/mips/system.asm (CP0 accessors). */
extern void	mips_timer_start(unsigned period);
extern void	mips_timer_next(unsigned period);

#define	CLOCK_HZ	100
#define	COUNT_HZ	100000000u	/* Count increments per second */

static unsigned	clock_ticks;
static unsigned	clock_quantum = 2;	/* ticks per scheduling slice */
static unsigned	clock_period;		/* Compare reload value */

/*
 * EN: End of interrupt: reload Compare.  Writing Compare clears Cause.IP7, so
 * this doubles as the acknowledge on Malta.
 * 中文：中断结束：重装 Compare。写 Compare 会清掉 Cause.IP7，因此在 Malta 上
 * 它同时就是应答。
 */
void
hal_clock_eoi(void)
{

	mips_timer_next(clock_period);
}

/* EN: Return the cumulative 100 Hz tick counter. */
unsigned
clock_get_ticks(void)
{

	return (clock_ticks);
}

/* EN: Return the scheduling quantum in ticks (default 2). */
unsigned
clock_quantum_get(void)
{

	return (clock_quantum);
}

/*
 * EN: IP7 handler, called from the general exception vector with a NULL frame:
 * a kernel context has no user registers to reschedule from, but time advances.
 * 中文：IP7 处理程序，由通用异常向量以空帧调用：内核上下文没有用户寄存器可
 * 调度，但时间照常推进。
 */
void
clock_irq(struct sysregs *r)
{
	int cid = cpu_id();

	intr_enter(INTR_VEC_CLOCK, r);
	smp_clock_tick(cid);

	/*
	 * Compare is not periodic: IP7 stays asserted until Compare is
	 * reprogrammed, so the reload lives in hal_clock_eoi(), which must run
	 * before intr_exit().
	 * 中文：Compare 不是周期模式，重装前 IP7 一直有效；因此重装放在
	 * hal_clock_eoi()，并且必须在 intr_exit() 之前执行。
	 */
	if (cid == 0) {
		clock_ticks++;
		if ((clock_ticks % CLOCK_HZ) == 0)
			sched_heartbeat();
		if (clock_quantum == 0 || (clock_ticks % clock_quantum) == 0)
			smp_need_resched();
	} else {
		if (clock_quantum == 0 ||
		    (cpus[cid].ci_clocks % clock_quantum) == 0)
			smp_need_resched();
	}

	hal_clock_eoi();
	intr_exit(INTR_VEC_CLOCK);

	if (r != 0 && hal_intr_from_user(r))
		sched_tick(r);
}

/*
 * EN: Program Compare for the first tick and unmask IP7 + IE.
 * 中文：为第一个节拍编程 Compare，并打开 IM7 与 IE。
 */
void
clock_init(void)
{
	clock_period = COUNT_HZ / CLOCK_HZ;
	mips_timer_start(clock_period);
	printf("clock: %d Hz, CP0 Count/Compare (period %u), IP7 enabled\n",
	    CLOCK_HZ, clock_period);
}

/*
 * EN: MIPS has no LAPIC; smp_enable() may still ask.  Answer no instead of
 * touching the x86 MMIO window the old copy would have written.
 * 中文：MIPS 没有 LAPIC；smp_enable() 仍可能来问。直接回答“没有”，而不是像
 * 旧拷贝那样去写 x86 的 MMIO 窗口。
 */
int
clock_lapic_start(void)
{

	return (0);
}

/* EN: Clock-source name used by the SMP report. */
const char *
clock_source_name(void)
{

	return ("cp0");
}

/* EN: Print tick counter, rate, quantum and switch count. */
void
clock_print(void)
{

	printf("clock: ticks %d hz %d quantum %d switches %d\n",
	    clock_ticks, CLOCK_HZ, clock_quantum, sched_switches);
}

/* EN: Print TSC jitter statistics; the MIPS TSC is not wired up yet. */
void
clock_lat_print(void)
{

	printf("lat: samples 0 min 0 max 0 avg 0 cycles\n");
}

/*
 * clockframe accessors (see the i386 twin).  MIPS has no IPL nesting, so the
 * clock is always at base priority and nested-interrupt accounting is false.
 * 中文：帧访问器（同 i386 版本）。MIPS 没有 IPL 嵌套，时钟总在基础优先级，
 * 中断嵌套恒为假。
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
