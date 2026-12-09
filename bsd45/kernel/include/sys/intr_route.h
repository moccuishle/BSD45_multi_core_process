/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * intr_route.h - the global interrupt routing layer (S440, step 1).
 *
 * This is the architecture-independent half of "two-level delivery": a device
 * interrupt is described by a route (which GSI, which vector, which CPU,
 * which controller), and the layer decides where it goes.  The per-CPU local
 * interface (enable / priority / acknowledge / EOI) lives in arch code; this
 * header only names the contract.
 * 中文：这是"两级投递"的架构无关半边。一条设备中断由一条路由描述（哪个 GSI、
 * 哪个向量、投到哪个核、走哪个控制器），由本层决定去向；每核本地接口
 * （使能/优先级/应答/EOI）在架构代码里，本头文件只规定契约。
 *
 * Backends
 * --------
 *   PIC     the legacy 8259 pair: one controller, one CPU, global masks.
 *           Kept because it is the boot path and the only thing that works
 *           before the IOAPIC is mapped.
 *   IOAPIC  the routing layer proper: one redirection entry per GSI, each
 *           naming a destination APIC id and a vector.  This is what makes
 *           "send this device's interrupts to CPU k" possible at all.
 * 中文：PIC 是老的 8259 对：单控制器、单 CPU、全局掩码，保留它是引导路径；
 * IOAPIC 才是真正的路由层：每个 GSI 一个重定向表项，各自指定目标 APIC id 与
 * 向量——"把这个设备的中断送到第 k 个核"只有它做得到。
 */
#ifndef _SYS_INTR_ROUTE_H_
#define _SYS_INTR_ROUTE_H_

#define	INTR_NIRQ		16	/* ISA IRQ lines 0..15            */
#define	INTR_BACKEND_NONE	0
#define	INTR_BACKEND_LEGACY	1	/* legacy ISA routing (no controller) */
#define	INTR_BACKEND_CONTROLLER	2	/* programmable interrupt controller */

/* Probe vector used to prove a routed GSI really arrives where it should. */
#define	INTR_PROBE_VECTOR	0x30

/* 作用：中断路由信息（IRQ、GSI、向量与目标CPU） */
struct intr_route {
	/* irq：系统接口定义字段 irq（类型 int） */
	int	irq;		/* ISA IRQ number                        */
	/* gsi：系统接口定义字段 gsi（类型 int） */
	int	gsi;		/* global system interrupt (ACPI)         */
	/* vec：系统接口定义字段 vec（类型 int） */
	int	vec;		/* interrupt vector the controller delivers */
	/* cpu：CPU 编号 */
	int	cpu;		/* target CPU index (policy)              */
	/* backend：系统接口定义字段 backend（类型 int） */
	int	backend;	/* INTR_BACKEND_*                         */
	/* masked：系统接口定义字段 masked（类型 int） */
	int	masked;		/* 1 = backend entry masked               */
	/* fixed：系统接口定义字段 fixed（类型 int） */
	int	fixed;		/* 1 = affinity pinned by the operator    */
	/* count：计数 */
	unsigned count;		/* deliveries observed (probe routes)     */
	/* errors：系统接口定义字段 errors（类型 unsigned） */
	unsigned errors;
};

void	intr_route_init(void);
int	intr_route_available(void);		/* a routable backend exists */
int	intr_route_set_cpu(int irq, int cpu);	/* policy only               */
void	intr_route_balance(void);		/* spread device IRQs        */
int	intr_route_activate(int irq, int cpu);	/* program + unmask          */
int	intr_route_deactivate(int irq);
struct intr_route *intr_route_lookup(int irq);
void	intr_route_delivered(int irq, int cpu);
void	intr_route_print(void);
void	intr_route_probe(int vec);		/* probe-vector handler      */
void	intr_route_probe_print(void);

/* ---- backend contract (arch/<port>/ioapic.c) ---- */
int	intr_backend_init(void);
int	intr_backend_program(int gsi, int vec, int apicid, unsigned flags,
	    int unmask);
int	intr_backend_mask(int gsi, int mask);
void	intr_backend_print(void);
/*
 * S514: the two controller actions the routing policy used to perform with
 * PC port I/O and a local-APIC call.  A port without a legacy PIC masks
 * nothing; a port without a local APIC acknowledges through its own
 * controller (or does nothing).
 * 中文：路由策略原先用 PC 端口 I/O 和本地 APIC 调用做的两个控制器动作。
 * 没有传统 PIC 的端口无需屏蔽；没有本地 APIC 的端口用自己的控制器应答（或不做）。
 */
void	intr_backend_isa_mask(int irq, int mask);
void	intr_backend_eoi(void);

#endif /* _SYS_INTR_ROUTE_H_ */
