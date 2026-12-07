/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * ioapic.c - IOAPIC backend for the routing layer (S440, step 1).
 *
 * The IOAPIC is the "global routing layer" on x86: every GSI has a 64-bit
 * redirection entry holding the vector, the destination APIC id, polarity,
 * trigger mode and a mask bit.  Programming it is the only way a device
 * interrupt can be aimed at a CPU other than the BSP, which is precisely what
 * the 8259 cannot express.
 * 中文：IOAPIC 就是 x86 上的"全局路由层"：每个 GSI 一条 64 位重定向表项，写
 * 向量、目标 APIC id、极性、触发方式与屏蔽位。只有它能把设备中断指向 BSP 以外
 * 的核，而这正是 8259 表达不了的。
 *
 * Mapping: the register window is a 4 KB page whose physical address comes
 * from the MADT (0xFEC00000 by default).  It is mapped the same way the LAPIC
 * page is - the PTE of a reserved VA inside the kernel's identity window is
 * rewritten with the PCD bit - so no allocator state is touched and every
 * page directory (which shares those kernel PDEs) sees the same mapping.
 * 中文：寄存器窗口是一页 4KB，物理地址来自 MADT（默认 0xFEC00000）。映射方式
 * 与 LAPIC 页相同——重写内核恒等窗口里某个保留 VA 的 PTE 并带 PCD 位——因此
 * 不动分配器状态，且共享这些内核 PDE 的每个页目录看到的映射一致。
 */
#include <sys/param.h>
#include <sys/systm.h>

#include "sys/intr_route.h"
#include "sys/acpi.h"
#include "sys/smp.h"
#include "arch/i386/ioapic.h"
#include "arch/i386/io.h"

#define	IOAPIC_VA	0xFEA01000u	/* next page after the LAPIC window */
#define	IOAPIC_PA_DEF	0xFEC00000u

/* i386 PTE bits used by the hand-built mapping. */
#define	PTE_P		0x001
#define	PTE_RW		0x002
#define	PTE_PCD		0x020

extern unsigned int PTmap[];

static unsigned ioapic_va;		/* 0 until mapped                     */
static unsigned ioapic_pa;
static unsigned ioapic_id;
static unsigned ioapic_gsi_base;
static unsigned ioapic_maxred;		/* highest redirection entry          */
static unsigned ioapic_ver;

static unsigned
ioapic_read(unsigned reg)
{

	*(volatile unsigned *)(ioapic_va + IOREGSEL) = reg;
	return (*(volatile unsigned *)(ioapic_va + IOWIN));
}

static void
ioapic_write(unsigned reg, unsigned val)
{

	*(volatile unsigned *)(ioapic_va + IOREGSEL) = reg;
	*(volatile unsigned *)(ioapic_va + IOWIN) = val;
}

/*
 * EN: Install the one PTE that makes the IOAPIC registers reachable.
 *
 * The VA deliberately sits in the same 4 MB page directory entry as the
 * LAPIC window (which locore identity-maps and every user page directory
 * copies), and the PTE is rewritten with PCD set, so the mapping is
 * uncached and shared by all address spaces without a pmap_enter().
 */
static void
ioapic_map(void)
{
	volatile unsigned int *pte;

	if (ioapic_pa == 0)
		ioapic_pa = IOAPIC_PA_DEF;
	pte = &PTmap[IOAPIC_VA >> PGSHIFT];
	*pte = ((ioapic_pa >> PGSHIFT) << 12) | PTE_P | PTE_RW | PTE_PCD;
	__asm __volatile("invlpg (%0)" : : "r" (IOAPIC_VA) : "memory");
	ioapic_va = IOAPIC_VA;
}

int
intr_backend_init(void)
{
	unsigned ver, maxred;

	if (ioapic_va != 0)
		return (1);
	/*
	 * Prefer the address the platform reported.  A MADT with no IOAPIC
	 * entry means there is nothing to route with; do not invent one -
	 * probing 0xFEC00000 blindly on a machine without it reads all-ones
	 * and then "successfully" programs garbage.
	 * 中文：优先用平台报告的地址。MADT 里没有 IOAPIC 条目就说明没有可用的
	 * 路由硬件；不要凭空猜——在没有它的机器上盲探 0xFEC00000 只会读到全 1，
	 * 然后"成功地"写进垃圾。
	 */
	if (madt.valid && madt.n_ioapic > 0) {
		ioapic_pa = madt.ioapic_pa[0];
		ioapic_id = madt.ioapic_id[0];
		ioapic_gsi_base = madt.ioapic_gsi[0];
	} else {
		printf("ioapic: no IOAPIC in the MADT, routing stays on the 8259\n");
		return (0);
	}
	ioapic_map();
	ver = ioapic_read(IOAPICVER);
	ioapic_ver = ver;
	maxred = (ver >> 16) & 0xff;
	if (ver == 0 || ver == 0xffffffffu || maxred == 0 || maxred > 239) {
		printf("ioapic: %x does not answer (ver %x)\n", ioapic_pa, ver);
		ioapic_va = 0;
		return (0);
	}
	ioapic_maxred = maxred;
	printf("ioapic: id %d at %x ver %x, %d redirection entries, "
	    "gsi base %d\n", (int)ioapic_id, ioapic_pa, ver, maxred + 1,
	    (int)ioapic_gsi_base);
	return (1);
}

/*
 * intr_backend_program - write one redirection entry.
 *
 * `flags' carries the MADT interrupt-source-override bits (0x3 = active low,
 * 0xc = level triggered); anything else means "conform to the bus", which for
 * ISA is active high / edge.  Delivery is fixed, destination mode physical -
 * the simplest thing that works and the only thing the 8259 replacement
 * needs.
 * 中文：写一条重定向表项。flags 是 MADT 中断源覆盖位（0x3=低有效，0xc=电平
 * 触发），其它值表示"按总线约定"，ISA 即高有效/边沿。投递方式固定、目标模式
 * 物理——能用且够用的最简形式。
 */
int
intr_backend_program(int gsi, int vec, int apicid, unsigned flags, int unmask)
{
	unsigned lo, hi, entry;

	if (ioapic_va == 0)
		return (-1);
	entry = (unsigned)gsi;
	if (entry < ioapic_gsi_base)
		return (-1);
	entry -= ioapic_gsi_base;
	if (entry > ioapic_maxred)
		return (-1);

	lo = (unsigned)(vec & 0xff);
	lo |= 0u << 8;				/* fixed delivery           */
	lo |= 0u << 11;				/* physical destination     */
	if ((flags & 0x3) == 0x3)
		lo |= 1u << 13;			/* active low               */
	if ((flags & 0xc) == 0xc)
		lo |= 1u << 15;			/* level triggered          */
	if (unmask == 0)
		lo |= 1u << 16;			/* masked                   */
	hi = ((unsigned)apicid & 0xff) << 24;

	ioapic_write(IOREDTBL + entry * 2, lo);
	ioapic_write(IOREDTBL + entry * 2 + 1, hi);
	return (0);
}

int
intr_backend_mask(int gsi, int mask)
{
	unsigned entry, lo;

	if (ioapic_va == 0)
		return (-1);
	entry = (unsigned)gsi;
	if (entry < ioapic_gsi_base)
		return (-1);
	entry -= ioapic_gsi_base;
	if (entry > ioapic_maxred)
		return (-1);
	lo = ioapic_read(IOREDTBL + entry * 2);
	if (mask)
		lo |= 1u << 16;
	else
		lo &= ~(1u << 16);
	ioapic_write(IOREDTBL + entry * 2, lo);
	return (0);
}

void
intr_backend_print(void)
{
	unsigned i, lo, hi;

	if (ioapic_va == 0) {
		printf("ioapic: not mapped\n");
		return;
	}
	printf("ioapic: id %d pa %x ver %x entries %d gsi base %d\n",
	    (int)ioapic_id, ioapic_pa, ioapic_ver, ioapic_maxred + 1,
	    (int)ioapic_gsi_base);
	for (i = 0; i <= ioapic_maxred; i++) {
		lo = ioapic_read(IOREDTBL + i * 2);
		hi = ioapic_read(IOREDTBL + i * 2 + 1);
		if ((lo & (1u << 16)) == 0)
			printf("ioapic: gsi %d vec %x dest apic %d %s%s\n",
			    i + ioapic_gsi_base, lo & 0xff, hi >> 24,
			    (lo & (1u << 15)) ? "level " : "edge ",
			    (lo & (1u << 13)) ? "low" : "high");
	}
}

/*
 * S514: hide a legacy PIC line while the same event is routed through the
 * IOAPIC.  This is a property of this port's interrupt hardware, not of the
 * routing policy, so it moved here from sys/intr_route.c.
 * 中文：当同一事件改由 IOAPIC 投递时，藏起传统 PIC 的那条线。这属于本端口的
 * 中断硬件，而不是路由策略，因此从 sys/intr_route.c 移到本文件。
 */
#define	PIC1_MASK	0x21
#define	PIC2_MASK	0xa1

void
intr_backend_isa_mask(int irq, int mask)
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

/* End of interrupt for the controller that delivered the vector. */
void
intr_backend_eoi(void)
{

	lapic_eoi();
}
