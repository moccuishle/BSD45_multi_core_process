/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * intr.c - architecture independent interrupt bookkeeping (S440).
 *
 * Two things live here and nothing else:
 *
 *   1. the unified vector space - one table that says what a vector number
 *      means, so a log line "vector 0x41" is readable without knowing which
 *      controller delivered it;
 *   2. the per-CPU interrupt context - nesting, current vector stack, and a
 *      machine-wide count of "this vector was already in service on another
 *      CPU when this one entered it".  That count is the direct answer to
 *      step 6 of the multi-core interrupt design: the same ISR *can* run on
 *      several cores at once, so shared state needs a lock, not `cli`.
 *
 * The entry points are called from the arch interrupt paths that own a
 * register frame (the clock handler and the IPI stubs).  Device ISRs still
 * arrive through the legacy 8259 stubs and are not instrumented yet; that
 * gap is exactly what the IOAPIC routing layer is meant to close.
 * 中文：这里只有两件事：统一向量空间的解释表（让 "vector 0x41" 这类日志
 * 自解释），以及每核中断上下文——嵌套、当前向量栈、以及"本核进入某向量时
 * 全机已有同一向量在服务"的计数。后者正是第六步的直接证据：同一 ISR 确实
 * 可能同时跑在多个核上，所以共享状态要锁，不能靠 cli。调用点是目前拥有
 * 寄存器现场的架构中断路径（时钟、IPI）；设备 ISR 仍走 8259 老路，尚未
 * 纳入——这正是 IOAPIC 路由层要补的缺口。
 */
#include <sys/param.h>
#include <sys/systm.h>

#include "sys/intr.h"
#include "sys/smp.h"
#include "arch/i386/atomic.h"

/* One context per CPU, padded so two cores never share a cache line. */
struct intr_ctx intr_ctx[MAXCPU] __attribute__((aligned(64)));

/* Machine-wide "how many CPUs are servicing this vector right now". */
static atomic_t intr_vec_active[INTR_VEC_MAX];

/* Every overlap ever seen, and how many of them were a real second CPU. */
static atomic_t intr_conc_total;
static atomic_t intr_conc_cross;

/* S444: TSC helpers for the handler-duration measurement (step 6c). */
extern unsigned hal_rdtsc(void);
extern unsigned ipi_tsc_per_ms(void);
static void intr_time_exit(struct intr_ctx *c, int vec);

static const char *intr_exc_name[] = {
	"divide", "debug", "nmi", "breakpoint", "overflow", "bound",
	"invalid-opcode", "no-coprocessor", "double-fault",
	"coprocessor-seg", "invalid-tss", "segment", "stack", "protection",
	"page", "reserved", "fpu", "alignment", "machine-check", "simd",
	"virtualization", "control-protection", "reserved22", "reserved23",
	"reserved24", "reserved25", "reserved26", "reserved27",
	"reserved28", "reserved29", "security", "reserved31"
};

int
intr_class_of(int vec)
{

	if (vec < 0 || vec >= INTR_VEC_MAX)
		return (INTR_CLASS_OTHER);
	if (vec <= INTR_VEC_EXC_END)
		return (INTR_CLASS_EXC);
	if (vec == INTR_VEC_CLOCK)
		return (INTR_CLASS_CLOCK);
	if (vec <= INTR_VEC_DEV_END)
		return (INTR_CLASS_DEV);
	if (vec >= INTR_VEC_IPI_BASE && vec <= INTR_VEC_IPI_END)
		return (INTR_CLASS_IPI);
	if (vec == INTR_VEC_SYSCALL)
		return (INTR_CLASS_SYSCALL);
	return (INTR_CLASS_OTHER);
}

const char *
intr_class_name(int cls)
{

	switch (cls) {
	case INTR_CLASS_EXC:	return ("exception");
	case INTR_CLASS_CLOCK:	return ("clock");
	case INTR_CLASS_DEV:	return ("device");
	case INTR_CLASS_IPI:	return ("ipi");
	case INTR_CLASS_SYSCALL:return ("syscall");
	default:		return ("other");
	}
}

const char *
intr_vec_name(int vec)
{

	static char buf[24];

	if (vec >= 0 && vec <= INTR_VEC_EXC_END)
		return (intr_exc_name[vec]);
	if (vec == INTR_VEC_CLOCK)
		return ("clock");
	if (vec > INTR_VEC_CLOCK && vec <= INTR_VEC_DEV_END) {
		sprintf(buf, "irq%d", vec - INTR_VEC_DEV_BASE);
		return (buf);
	}
	if (vec == INTR_VEC_SPURIOUS)
		return ("spurious");
	if (vec >= INTR_VEC_IPI_BASE && vec <= INTR_VEC_IPI_END) {
		sprintf(buf, "ipi%02x", vec);
		return (buf);
	}
	if (vec == INTR_VEC_SYSCALL)
		return ("syscall");
	sprintf(buf, "vec%02x", vec);
	return (buf);
}

/*
 * intr_enter - called by an arch entry path before the C handler runs.
 *
 * The vector-active counter is taken *before* the nesting bookkeeping so the
 * overlap test sees other CPUs that entered the same vector a moment ago.
 * `atomic_add' returns the new value, so > 1 means somebody else is inside.
 * 中文：进入记账。先抢向量活跃计数再记嵌套，这样重叠判定能看到刚进同一向量的
 * 其它核。atomic_add 返回加之后的值，>1 即"别人也在里面"。
 */
void
intr_enter(int vec, void *frame)
{
	struct intr_ctx *c;
	unsigned sp;
	int n;

	if (vec < 0 || vec >= INTR_VEC_MAX)
		return;
	n = atomic_add(&intr_vec_active[vec], 1);
	if (n > 1) {
		atomic_inc(&intr_conc_total);
		c = &intr_ctx[cpu_id()];
		c->ic_conc++;
		/*
		 * Distinguish "nested on this CPU" from "another CPU has it":
		 * a nested entry bumps the same counter, so only the machine-
		 * wide count is ambiguous.  The per-CPU nesting depth at entry
		 * tells the two apart.
		 */
		if (intr_ctx[cpu_id()].ic_nest == 0)
			atomic_inc(&intr_conc_cross);
	}
	c = &intr_ctx[cpu_id()];
	/*
	 * S444: only the outermost entry starts the clock.  A nested handler
	 * shares the interval: the core is deaf for the whole outer span, so
	 * timing the inner one would just split the same number.
	 * 中文：只有最外层进入才启动计时。嵌套的处理程序共享这段时间：本核在
	 * 整个外层区间里都是聋的，给内层单独计时只是把同一个数拆开。
	 */
	if (c->ic_nest == 0)
		c->ic_t0 = hal_rdtsc();
	if (c->ic_nest < INTR_NEST_MAX)
		c->ic_vec[c->ic_nest] = (unsigned)vec;
	else
		c->ic_deep++;
	c->ic_nest++;
	if (c->ic_nest > c->ic_maxnest)
		c->ic_maxnest = c->ic_nest;
	c->ic_entered++;
	c->ic_in = 1;
	c->ic_frame = (unsigned)frame;
	sp = intr_local_sp();
	c->ic_sp = sp;
	if (c->ic_spmin == 0 || sp < c->ic_spmin)
		c->ic_spmin = sp;
}

void
intr_exit(int vec)
{
	struct intr_ctx *c = &intr_ctx[cpu_id()];

	if (c->ic_nest == 0) {
		c->ic_bad++;
		return;
	}
	c->ic_nest--;
	if (c->ic_nest == 0) {
		c->ic_in = 0;
		intr_time_exit(c, vec);
	}
	if (vec >= 0 && vec < INTR_VEC_MAX)
		atomic_add(&intr_vec_active[vec], -1);
}

unsigned
intr_nesting(void)
{

	return (intr_ctx[cpu_id()].ic_nest);
}

int
intr_in_interrupt(void)
{

	return (intr_ctx[cpu_id()].ic_in != 0);
}

/*
 * S444 (step 6c): close the "how long was this CPU deaf" measurement.
 *
 * A trap gate clears IF, so the interval from the outermost intr_enter() to
 * the matching intr_exit() is time this core could not take an interrupt -
 * the only thing `cli' ever guaranteed.  Keep the worst one per CPU; the
 * design doc's step 6(c) asks for a short top half, and this is the number
 * that says whether it is short.
 *
 * hal_rdtsc() is the low 32 bits of the counter, so a delta that wrapped
 * reads huge; those samples are dropped (same rule as the console timing).
 * 中文：把"本核聋了多久"量出来并收口。陷阱门会清 IF，所以从最外层
 * intr_enter() 到配对的 intr_exit() 就是本核收不到中断的时间——也就是 cli
 * 曾经保证过的唯一一件事。按核保留最坏值；设计文档 6(c) 要求上半部短，这个
 * 数就是"短不短"的答案。hal_rdtsc() 只有低 32 位，回绕过的差值读出来很大，
 * 这些样本丢弃（与控制台计时的规则相同）。
 */
static void
intr_time_exit(struct intr_ctx *c, int vec)
{
	unsigned d, per_ms;

	if (c->ic_t0 == 0)
		return;
	d = hal_rdtsc() - c->ic_t0;
	c->ic_t0 = 0;
	per_ms = ipi_tsc_per_ms();
	/*
	 * S445: two ways d can be garbage, both cut at 100 ms.  A wrapped TSC
	 * low-32 reads as ~1.9 s here (2.3 GHz wraps the counter in about
	 * 1.9 s); and under single-threaded TCG eight vCPUs share one host
	 * thread, so a vCPU can be frozen mid-handler for an arbitrary host
	 * scheduling delay - a 1.4 s "handler" in one soak was exactly that,
	 * not the guest being slow.  No real handler comes near 100 ms (soak
	 * max seen: 2 ms), so anything longer is an artefact, not evidence.
	 * 中文：d 有两种来源的垃圾，都按 100ms 收口。TSC 低 32 位回绕在本机读
	 * 出来约 1.9 秒；单线程 TCG 下八个 vCPU 共用一个宿主线程，vCPU 可能在
	 * 处理程序中途被宿主调度冻结任意久——某轮 soak 里的 1.4 秒"处理程序"
	 * 就是这么来的，不是 guest 慢。真实处理程序离 100ms 很远（soak 见过的
	 * 最大值 2ms），更长的都是假象，不是证据。
	 */
	if (per_ms == 0 || d >= per_ms * 100)
		return;
	if (d > c->ic_irq_max) {
		c->ic_irq_max = d;
		c->ic_irq_max_vec = (unsigned)vec;
	}
}

unsigned
intr_concurrent_events(void)
{

	return ((unsigned)atomic_read(&intr_conc_cross));
}

/*
 * S444: every overlap, including the ones nested on one CPU.  The compact
 * line in smp_print() reports both numbers because they answer different
 * questions: `total' says an ISR re-entered (could be one CPU), `cross-cpu'
 * says the same vector really ran on two cores at once - which is the only
 * kind of overlap that proves the kernel is executing in parallel.
 * 中文：全部重叠，包括同一个核上的嵌套。smp_print() 的紧凑行同时给出两个数，
 * 因为它们回答不同的问题：total 说明 ISR 重入了（可能只是同一个核），
 * cross-cpu 才说明同一向量真的在两个核上同时跑——那是"内核在并行"的唯一证据。
 */
/*
 * S444: the worst handler time on any CPU, in milliseconds, and which CPU it
 * was - one line of evidence for the "top half stays short" requirement.
 * 中文：全机最坏的一次处理程序耗时（毫秒）以及发生在哪个核——"上半部要短"
 * 这条要求的一行证据。
 */
unsigned
intr_isr_max_ms(int *cpu)
{
	unsigned per_ms = ipi_tsc_per_ms();
	unsigned best = 0;
	int i, bestcpu = -1;

	for (i = 0; i < MAXCPU; i++) {
		if (intr_ctx[i].ic_irq_max > best) {
			best = intr_ctx[i].ic_irq_max;
			bestcpu = i;
		}
	}
	if (cpu != 0)
		*cpu = bestcpu;
	if (per_ms == 0)
		return (0);
	return (best / per_ms);
}

unsigned
intr_isr_max_vec(void)
{
	unsigned best = 0;
	int i, bestcpu = -1;

	for (i = 0; i < MAXCPU; i++)
		if (intr_ctx[i].ic_irq_max > best) {
			best = intr_ctx[i].ic_irq_max;
			bestcpu = i;
		}
	return (bestcpu < 0 ? 0 : intr_ctx[bestcpu].ic_irq_max_vec);
}

unsigned
intr_overlaps_total(void)
{

	return ((unsigned)atomic_read(&intr_conc_total));
}

void
intr_ctx_print(void)
{
	int i;

	printf("intr: vector space - 00-1f exc, 20 clock, 21-2f devices, "
	    "40-4f ipi, 80 syscall\n");
	printf("intr: overlaps total %d cross-cpu %d\n",
	    atomic_read(&intr_conc_total), atomic_read(&intr_conc_cross));
	for (i = 0; i < MAXCPU; i++) {
		struct intr_ctx *c = &intr_ctx[i];

		if (!cpus[i].ci_active && c->ic_entered == 0)
			continue;
		printf("intr: cpu%d nest %u max %u entered %u deep %u bad %u "
		    "conc %u sp %x min %x\n", i, c->ic_nest, c->ic_maxnest,
		    c->ic_entered, c->ic_deep, c->ic_bad, c->ic_conc,
		    c->ic_sp, c->ic_spmin);
	}
}
