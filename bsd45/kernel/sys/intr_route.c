/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * intr_route.c - the route table and the affinity policy (S440, steps 1/5).
 *
 * One entry per ISA IRQ line.  The entry says where the line's interrupts
 * *should* go; activating it is a separate step because the two backends have
 * wildly different costs and semantics (the 8259 has no destination concept
 * at all).  Keeping "policy" and "programming" apart is what lets the same
 * table describe a machine before the IOAPIC is mapped.
 * 中文：每条 ISA IRQ 一条表项。表项说这条线的中断*应该*去哪儿；真正激活是
 * 另一步，因为两个后端的能力与语义差别极大（8259 根本没有"目标"概念）。把
 * "策略"与"编程"分开，同一张表才能在 IOAPIC 映射之前就描述机器。
 *
 * Step 5 (affinity and load balancing) is intr_route_balance(): device lines
 * are spread over the online CPUs round-robin, a line can be pinned with
 * `irqaff <irq> <cpu>`, and a pinned line is never moved by the balancer.
 * DMA/NUMA locality is not modelled - this port has neither a NUMA map nor a
 * DMA engine that cares, and inventing a locality hint the hardware does not
 * report would be worse than saying so.
 * 中文：第五步（亲和性与均衡）就是 intr_route_balance()：设备线在在线核上轮转
 * 摊开，可用 `irqaff <irq> <cpu>` 钉死某条线，钉死的线不再被均衡器搬动。
 * DMA/NUMA 局部性没有建模——本端口既没有 NUMA 拓扑，也没有在乎它的 DMA 引擎，
 * 编造一个硬件并不报告的局部性提示比直说更糟。
 */
#include <sys/param.h>
#include <sys/systm.h>

#include "sys/intr_route.h"
#include "sys/intr.h"
#include "sys/acpi.h"
#include "sys/smp.h"
#include "arch/i386/io.h"

/* EN: End of interrupt for the local APIC - the routed line is delivered by
 * the IOAPIC to this CPU's LAPIC, so the ack goes there, not to the 8259.
 * 中文：本地 APIC 的结束应答——被路由的线由 IOAPIC 投到本核 LAPIC，
 * 所以应答发给 LAPIC，而不是 8259。 */
extern void lapic_eoi(void);

static struct intr_route routes[INTR_NIRQ];
static int route_inited;
static int probe_count[MAXCPU];		/* deliveries of the probe vector */

/* 8259 mask bits, kept here because activation has to hide the line. */
#define	PIC1_MASK	0x21
#define	PIC2_MASK	0xa1

static void
pic_mask_line(int irq, int mask)
{
	unsigned char cur;
	unsigned port;

	if (irq < 8) {
		port = PIC1_MASK;
	} else if (irq < 16) {
		port = PIC2_MASK;
		irq -= 8;
	} else {
		return;
	}
	cur = hal_inb(port);
	if (mask)
		cur |= (unsigned char)(1u << irq);
	else
		cur &= (unsigned char)~(1u << irq);
	hal_outb(port, cur);
}

void
intr_route_init(void)
{
	int i;

	for (i = 0; i < INTR_NIRQ; i++) {
		routes[i].irq = i;
		routes[i].gsi = acpi_irq_to_gsi(i);
		routes[i].vec = INTR_VEC_DEV_BASE + i;
		routes[i].cpu = 0;
		routes[i].backend = INTR_BACKEND_PIC;
		routes[i].masked = 0;
		routes[i].fixed = 0;
		routes[i].count = 0;
		routes[i].errors = 0;
	}
	/*
	 * IRQ2 is the cascade into the second 8259; routing it through an
	 * IOAPIC entry would deliver a summary of slave lines as one
	 * interrupt.  Never activate it.
	 * IRQ2 是到第二片 8259 的级联，把它写进 IOAPIC 表项会把从片的线变成
	 * 一条"汇总"中断。永不激活。
	 */
	routes[2].fixed = 1;
	routes[2].masked = 1;
	route_inited = 1;
}

int
intr_route_available(void)
{

	return (intr_backend_init());
}

struct intr_route *
intr_route_lookup(int irq)
{

	if (!route_inited || irq < 0 || irq >= INTR_NIRQ)
		return (0);
	return (&routes[irq]);
}

int
intr_route_set_cpu(int irq, int cpu)
{
	struct intr_route *r = intr_route_lookup(irq);

	if (r == 0 || cpu < 0 || cpu >= MAXCPU)
		return (-1);
	if (!cpus[cpu].ci_active)
		return (-1);
	if (irq == 2)
		return (-1);
	r->cpu = cpu;
	r->fixed = 1;
	return (0);
}

void
intr_route_balance(void)
{
	int irq, cpu = 0, n = 0;

	if (!route_inited)
		return;
	for (irq = 1; irq < INTR_NIRQ; irq++)
		if (cpus[irq % MAXCPU].ci_active)
			n++;
	if (n == 0)
		return;
	/*
	 * Round-robin, starting at CPU0, skipping the cascade line and any
	 * line the operator pinned.  The clock line (IRQ0) is deliberately
	 * included: with per-CPU LAPIC timers (step 4) the PIT is no longer
	 * anyone's scheduling clock, so moving it is safe and is the cheapest
	 * live proof that a real GSI reaches the CPU the table names.
	 * 中文：从 CPU0 起轮转，跳过级联线与被钉死的线。时钟线（IRQ0）是特意
	 * 包含的：第四步之后每核有自己的 LAPIC 定时器，PIT 不再是谁的调度时钟，
	 * 搬它是安全的，而且是"真实 GSI 到达表里指定核"的最廉价活证据。
	 */
	for (irq = 0; irq < INTR_NIRQ; irq++) {
		struct intr_route *r = &routes[irq];

		if (irq == 2 || r->fixed)
			continue;
		for (;;) {
			if (cpus[cpu].ci_active)
				break;
			cpu = (cpu + 1) % MAXCPU;
		}
		r->cpu = cpu;
		cpu = (cpu + 1) % MAXCPU;
	}
}

int
intr_route_activate(int irq, int cpu)
{
	struct intr_route *r = intr_route_lookup(irq);
	unsigned flags;
	int apicid;

	if (r == 0 || irq == 2)
		return (-1);
	if (cpu < 0)
		cpu = r->cpu;
	if (cpu < 0 || cpu >= MAXCPU || !cpus[cpu].ci_active)
		return (-1);
	if (!intr_route_available())
		return (-1);
	apicid = (int)cpus[cpu].ci_apicid;
	flags = acpi_irq_flags(irq);
	/*
	 * Mask first, then move, then unmask: a redirection entry that is
	 * rewritten while unmasked can deliver a half-written entry.
	 * 中文：先屏蔽、再改、最后放开：未屏蔽时改写表项可能投递出"写了一半"的
	 * 表项。
	 */
	(void)intr_backend_mask(r->gsi, 1);
	/*
	 * unmask = 1: the entry is written masked by the call above, so this
	 * is the step that actually lets the line through.  Passing 0 here
	 * (as the first version did) programs a *masked* entry and the probe
	 * counts nothing - "routed" would be a lie.
	 * 中文：unmask = 1：上面已把表项屏蔽，这一步才是真正放行。若这里传 0
	 * （最初的写法），写进去的是一条屏蔽表项，探测计数永远是 0——"已路由"
	 * 就成了一句假话。
	 */
	if (intr_backend_program(r->gsi, INTR_PROBE_VECTOR, apicid, flags, 1)
	    < 0) {
		r->errors++;
		return (-1);
	}
	/*
	 * Hide the 8259 line so the same event is not delivered twice.  This
	 * is best effort: the spl code rewrites the IMR from its own global
	 * masks on every splx(), so a level-triggered line could be
	 * re-enabled behind our back.  Edge-triggered lines (ISA default)
	 * simply keep working through the 8259, which is why the probe vector
	 * is the safe thing to move first.
	 * 中文：把 8259 那条线藏起来，避免同一事件被投递两次。这是尽力而为：
	 * spl 代码每次 splx() 都用自己的全局掩码重写 IMR，电平触发的线可能被
	 * 背后重新打开。边沿触发的线（ISA 默认）仍会经 8259 工作，所以先把
	 * 探测向量搬过去才是安全的。
	 */
	pic_mask_line(irq, 1);
	r->backend = INTR_BACKEND_IOAPIC;
	r->cpu = cpu;
	r->masked = 0;
	return (0);
}

int
intr_route_deactivate(int irq)
{
	struct intr_route *r = intr_route_lookup(irq);

	if (r == 0)
		return (-1);
	if (r->backend == INTR_BACKEND_IOAPIC) {
		(void)intr_backend_mask(r->gsi, 1);
		pic_mask_line(irq, 0);
	}
	r->backend = INTR_BACKEND_PIC;
	r->masked = 0;
	return (0);
}

void
intr_route_delivered(int irq, int cpu)
{

	if (irq < 0 || irq >= INTR_NIRQ)
		return;
	routes[irq].count++;
	if (cpu >= 0 && cpu < MAXCPU)
		probe_count[cpu]++;
}

void
intr_route_probe(int vec)
{
	int cid = cpu_id();

	intr_route_delivered(0, cid);	/* the only line moved in practice */
	/*
	 * Without this the LAPIC keeps the vector in service after the first
	 * interrupt and never delivers a second one: the probe counter then
	 * reads exactly 1 for ever, which looks like "routing works" but is
	 * really "routing worked once".  Observed, then fixed.
	 * 中文：不写这一句，LAPIC 会把该向量一直挂在 in-service，第一次之后再也
	 * 不投递；探测计数于是永远是 1——看起来"路由成功"，实际只是"成功了一次"。
	 * 这是实测发现并修掉的。
	 */
	lapic_eoi();
	(void)vec;
}

void
intr_route_probe_print(void)
{
	int i;

	printf("irqprobe: probe vector %x deliveries:", INTR_PROBE_VECTOR);
	for (i = 0; i < MAXCPU; i++)
		if (cpus[i].ci_active || probe_count[i] != 0)
			printf(" cpu%d=%d", i, probe_count[i]);
	printf("\n");
}

static const char *
backend_name(int b)
{

	switch (b) {
	case INTR_BACKEND_PIC:	return ("pic");
	case INTR_BACKEND_IOAPIC:return ("ioapic");
	default:		return ("none");
	}
}

void
intr_route_print(void)
{
	int i;
	struct intr_route *r;

	if (!route_inited) {
		printf("irq: route table not initialised\n");
		return;
	}
	printf("irq: 16 lines, backend %s\n",
	    intr_route_available() ? "ioapic available" : "8259 only");
	printf("irq: irq gsi vec backend target count\n");
	for (i = 0; i < INTR_NIRQ; i++) {
		r = &routes[i];
		printf("irq: %3d %3d %3x %-6s cpu%d%s count %u\n", r->irq,
		    r->gsi, r->vec, backend_name(r->backend), r->cpu,
		    r->fixed ? " (pinned)" : "", r->count);
	}
	intr_backend_print();
}
