/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * timer.c - ARMv7-A generic timer at 100 Hz (GIC PPI 30).
 *
 * The old file was the i386 PIT handler (ports 0x40/0x43 + 8259 EOI) copied
 * verbatim; on QEMU virt that never produced an interrupt.  The clock now
 * comes from the ARM generic physical timer (CNTP), routed through the GIC:
 *
 *   - GIC distributor 0x08000000, CPU interface 0x08001000, both identity
 *     mapped as device memory by locore.s;
 *   - PPI 30 is the non-secure physical timer interrupt (QEMU virt with
 *     security extensions off: the only group);
 *   - CNTP_TVAL is reloaded from CNTFRQ/100 and CNTP_CTL enables the timer;
 *   - the IRQ vector in vectors.s calls clock_irq(0) in SVC mode, and the
 *     EOI is a write of 30 to GICC_EOIR.
 *
 * What the tick does is unchanged: bump the global counter, run the console
 * heartbeat once a second, and ask the scheduler for a reschedule when the
 * quantum expires.  There is no user context yet, so sched_tick() is only
 * reached when a frame is passed in.
 * 中文：旧文件是把 i386 PIT 处理（0x40/0x43 端口 + 8259 EOI）原样搬过来的，
 * 在 QEMU virt 上根本不会产生中断。现在改用 ARM 通用物理定时器（CNTP）经 GIC
 * 送中断：GIC 分发器 0x08000000、CPU 接口 0x08001000 由 locore.s 恒等映射为
 * 设备内存；PPI 30 是物理定时器中断；CNTP_TVAL 按 CNTFRQ/100 重装，CNTP_CTL
 * 使能；vectors.s 的 IRQ 入口在 SVC 模式调用 clock_irq(0)，EOI 是向 GICC_EOIR
 * 写 30。节拍职责不变：累加计数器、每秒一次控制台心跳、量子到期时请求调度。
 * 目前还没有用户上下文，只有传入帧时才会走 sched_tick()。
 */
#include <sys/param.h>
#include <sys/systm.h>

#include <machine/cpu.h>	/* struct clockframe + CLKF_* */

#include "arch/arm/io.h"
#include "sys/platform.h"
#include "sys/smp.h"		/* cpu_id(), smp_clock_tick() */
#include "sys/intr.h"		/* per-CPU interrupt context */

extern void	sched_tick(struct sysregs *r);
extern void	smp_need_resched(void);
extern unsigned	sched_switches;
extern int	hal_intr_from_user(const struct sysregs *r);
extern void	sched_heartbeat(void);

/* Implemented in arch/arm/system.asm (CP15 + GICC accessors). */
extern unsigned	arm_cntfrq(void);
extern void	arm_timer_start(unsigned tval);
extern void	arm_timer_next(unsigned tval);
extern void	arm_gic_eoi(unsigned intid);

#define	CLOCK_HZ	100
#define	ARM_TIMER_IRQ	30		/* CNTPNSIRQ PPI */
#define	GICD_BASE	0x08000000u
#define	GICC_BASE	0x08010000u
#define	GICD_CTLR	0x000
#define	GICD_ISENABLER0	0x100
#define	GICD_IPRIORITYR	0x400		/* one byte per INTID */
#define	GICD_ITARGETSR	0x800		/* one byte per INTID */
#define	GICC_CTLR	0x000
#define	GICC_PMR	0x004
#define	GICC_BPR	0x008

static unsigned	clock_ticks;
static unsigned	clock_quantum = 2;	/* ticks per scheduling slice */
static unsigned	clock_period;		/* CNTP_TVAL reload value */

/* EN: Send end-of-interrupt for the timer PPI to the GIC CPU interface. */
void
hal_clock_eoi(void)
{

	arm_gic_eoi(ARM_TIMER_IRQ);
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
 * GICv2 setup for one PPI on CPU0.  Group 0 is the only group when the
 * machine has no security extensions (QEMU virt default).
 * 中文：为 CPU0 上的一个 PPI 配置 GICv2。机器没有安全扩展时（QEMU virt 默认）
 * 只有 group 0。
 */
static void
gic_init(void)
{
	volatile unsigned *d = (volatile unsigned *)GICD_BASE;
	volatile unsigned *c = (volatile unsigned *)GICC_BASE;
	volatile unsigned char *db = (volatile unsigned char *)GICD_BASE;

	d[GICD_CTLR / 4] = 0;			/* distributor off while editing */
	db[GICD_IPRIORITYR + ARM_TIMER_IRQ] = 0x80;
	db[GICD_ITARGETSR + ARM_TIMER_IRQ] = 0x01;	/* CPU0 */
	d[GICD_ISENABLER0 / 4] = 1u << ARM_TIMER_IRQ;

	c[GICC_PMR / 4] = 0xff;			/* no priority masking */
	c[GICC_BPR / 4] = 0;			/* 32 priority levels */
	c[GICC_CTLR / 4] = 1;			/* enable group 0 */
	d[GICD_CTLR / 4] = 1;			/* enable distributor */
}

/*
 * IRQ handler, called from _arm_irq in vectors.s with a NULL frame: a kernel
 * context has no user registers to reschedule from, but time still advances.
 * 中文：IRQ 处理程序，由 vectors.s 的 _arm_irq 以空帧调用：内核上下文没有
 * 用户寄存器可调度，但时间照常推进。
 */
void
clock_irq(struct sysregs *r)
{
	int cid = cpu_id();

	intr_enter(INTR_VEC_CLOCK, r);
	smp_clock_tick(cid);

	/*
	 * CNTP is not periodic: the condition stays asserted until the compare
	 * value is reprogrammed, so reload before the EOI or the line would
	 * storm forever.
	 * 中文：CNTP 不是周期模式，比较值重装前中断条件一直成立；必须在 EOI
	 * 之前重装，否则会形成中断风暴。
	 */
	arm_timer_next(clock_period);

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

	/*
	 * Close the interrupt context before sched_tick(): it may return
	 * straight to another context and never come back here.
	 * 中文：必须在 sched_tick() 之前关闭中断上下文：它可能直接切到别的
	 * 上下文而不再返回这里。
	 */
	hal_clock_eoi();
	intr_exit(INTR_VEC_CLOCK);

	if (r != 0 && hal_intr_from_user(r))
		sched_tick(r);
}

/*
 * Program CNTP for a 100 Hz tick and unmask IRQs.  CNTFRQ is provided by the
 * firmware/QEMU; a zero value means the generic timer is unavailable.
 * 中文：按 100 Hz 编程 CNTP 并开中断。CNTFRQ 由固件/QEMU 提供，读到 0 表示
 * 通用定时器不可用。
 */
void
clock_init(void)
{
	unsigned freq, period;

	gic_init();

	freq = arm_cntfrq();
	if (freq == 0) {
		printf("clock: CNTFRQ reads 0, generic timer unavailable\n");
		return;
	}
	period = freq / CLOCK_HZ;
	clock_period = period;
	arm_timer_start(period);
	printf("clock: %d Hz, generic timer (CNTFRQ %u, period %u), GIC PPI %d\n",
	    CLOCK_HZ, freq, period, ARM_TIMER_IRQ);
	cpu_sti();
}

/*
 * ARM has no LAPIC; smp_enable() may still ask.  Answer no instead of touching
 * the x86 MMIO window the old copy would have written.
 * 中文：ARM 没有 LAPIC；smp_enable() 仍可能来问。直接回答“没有”，而不是像
 * 旧拷贝那样去写 x86 的 MMIO 窗口。
 */
int
clock_lapic_start(void)
{

	return (0);
}

/* EN: S440 clock-source name used by the SMP report. */
const char *
clock_source_name(void)
{

	return ("generic");
}

/* EN: Print tick counter, rate, quantum and switch count. */
void
clock_print(void)
{

	printf("clock: ticks %d hz %d quantum %d switches %d\n",
	    clock_ticks, CLOCK_HZ, clock_quantum, sched_switches);
}

/* EN: Print TSC jitter statistics; the ARM TSC is PMCCNTR (may read 0). */
void
clock_lat_print(void)
{

	printf("lat: samples 0 min 0 max 0 avg 0 cycles\n");
}

/*
 * clockframe accessors (see the i386 twin).  ARM has no IPL nesting, so the
 * clock is always at base priority and nested-interrupt accounting is false.
 * 中文：帧访问器（同 i386 版本）。ARM 没有 IPL 嵌套，时钟总在基础优先级，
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
