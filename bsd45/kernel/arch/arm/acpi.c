/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * acpi.c - ACPI table scan, MADT only (S440).
 *
 * Why not the MP table: mp_scan_floating() looks for the "_MP_" signature in
 * the EBDA and the 0xF0000 BIOS segment, and on the machines this port runs
 * on (QEMU/SeaBIOS, VMware) it reports "absent" - so the kernel has been
 * assuming that logical CPU i has APIC id i.  That assumption is exactly what
 * the interrupt routing layer cannot afford: an IOAPIC redirection entry
 * names a *destination APIC id*, and a guess there delivers a device
 * interrupt to the wrong core (or to nobody).
 *
 * The MADT ("APIC" table) is where the platform states the facts:
 *   - type 0: processor local APIC (ACPI id, APIC id, enabled)
 *   - type 1: IOAPIC (id, MMIO address, GSI base)
 *   - type 2: interrupt source override (ISA IRQ -> GSI, polarity, trigger)
 *
 * Everything here reads physical memory through the identity window
 * (pa + KERNBASE), the same way mp_scan_floating() does, because the tables
 * live below 1 MB and are reachable before any pmap work.
 * 中文：为什么不用 MP 表：本端口运行的机器（QEMU/SeaBIOS、VMware）上
 * mp_scan_floating() 报 absent，于是内核一直假设"逻辑 CPU i 的 APIC id 就是
 * i"。这个假设正是中断路由层不能有的：IOAPIC 重定向表项写的是*目标 APIC id*，
 * 猜错就把设备中断投到错误的核（或没人）。MADT 才是平台给出事实的地方：
 * 处理器本地 APIC、IOAPIC（地址与 GSI 基）、中断源覆盖（ISA IRQ→GSI、极性、
 * 触发方式）。这里全部通过恒等窗口（pa + KERNBASE）读物理内存，和
 * mp_scan_floating() 一样，因为表在 1MB 以下、pmap 之前就要能读。
 */
#include <sys/param.h>
#include <sys/systm.h>

#include "sys/acpi.h"
#include "sys/smp.h"

struct acpi_madt madt;

/*
 * Reading ACPI tables: NOT through pa + KERNBASE.
 *
 * The first version did exactly that, and it is wrong on this port: locore
 * identity-maps only 12 MB above KERNBASE, while SeaBIOS puts the ACPI tables
 * near the *top* of RAM (a 3 GB guest has its RSDT around 0xBFFE2xxx).  Adding
 * KERNBASE to that wraps into user space, the kernel dereferences an
 * unmapped user address and the machine dies inside the first RSDT read -
 * observed as "TRAP 12, esp=1" with the fault address in the 0xBD... range.
 * 中文：读 ACPI 表*不能*用 pa + KERNBASE。最初就是这么写的，在本端口上是错的：
 * locore 只在 KERNBASE 以上恒等映射 12MB，而 SeaBIOS 把 ACPI 表放在 RAM 的
 * *顶端*（3GB guest 的 RSDT 在 0xBFFE2xxx 附近）。加上 KERNBASE 会回绕到用户
 * 空间，内核去解引用一个未映射的用户地址，于是死在第一次读 RSDT 上——现场就是
 * "TRAP 12, esp=1" 加一个 0xBD... 的故障地址。
 *
 * Fix: borrow one page-table slot in the identity window (the same PDE the
 * LAPIC window uses) as a sliding 4 KB map, one physical page at a time, with
 * PCD set.  Every access goes through acpi_rb(), so a read that crosses a page
 * boundary re-maps instead of running off the end of the window.
 * 中文：改用恒等窗口里的一页（与 LAPIC 窗口同一个 PDE）做滑动映射：一次映射
 * 一个物理页，带 PCD 位。所有访问都走 acpi_rb()，跨页读会重新映射，而不是冲出
 * 窗口末尾。
 */
#define	ACPI_RSDP_LO	0xE0000u
#define	ACPI_RSDP_HI	0x100000u
#define	ACPI_WIN	0xFEA02000u	/* third page of the LAPIC window  */
#define	ACPI_PTE_P	0x001
#define	ACPI_PTE_RW	0x002
#define	ACPI_PTE_PCD	0x020

extern unsigned int PTmap[];
static unsigned acpi_win_pa = ~0u;

static unsigned char *
acpi_page(unsigned pa)
{
	unsigned page = pa & ~0xfffu;
	volatile unsigned *pte;

	if (page != acpi_win_pa) {
		pte = &PTmap[ACPI_WIN >> PGSHIFT];
		*pte = ((page >> PGSHIFT) << 12) | ACPI_PTE_P | ACPI_PTE_RW |
		    ACPI_PTE_PCD;
		/* ARMv7-A: invalidate the TLB entry for this VA (TLBIMVA). */
		__asm __volatile("mcr p15, 0, %0, c8, c7, 1"
		    : : "r" (ACPI_WIN) : "memory");
		acpi_win_pa = page;
	}
	return ((unsigned char *)(ACPI_WIN + (pa & 0xfffu)));
}

static unsigned
acpi_rb(unsigned pa)
{

	return ((unsigned)(*acpi_page(pa)));
}

static unsigned
rd32(unsigned pa)
{

	return (acpi_rb(pa) | (acpi_rb(pa + 1) << 8) |
	    (acpi_rb(pa + 2) << 16) | (acpi_rb(pa + 3) << 24));
}

static unsigned
rd16(unsigned pa)
{

	return (acpi_rb(pa) | (acpi_rb(pa + 1) << 8));
}

static int
sig_eq(unsigned pa, const char *sig)
{
	int i;

	for (i = 0; i < 4; i++)
		if (acpi_rb(pa + i) != (unsigned char)sig[i])
			return (0);
	return (1);
}

/* EN: ACPI checksum: the bytes of the table (or RSDP) sum to zero mod 256. */
static int
checksum_ok(unsigned pa, int len)
{
	unsigned char sum = 0;
	int i;

	for (i = 0; i < len; i++)
		sum = (unsigned char)(sum + acpi_rb(pa + i));
	return (sum == 0);
}

/* EN: Find the RSDP: 16-byte aligned, "RSD PTR ", 20-byte checksum valid. */
static unsigned
rsdp_find(void)
{
	unsigned pa;

	for (pa = ACPI_RSDP_LO; pa < ACPI_RSDP_HI; pa += 16) {
		if (acpi_rb(pa) != 'R' || acpi_rb(pa + 1) != 'S' ||
		    acpi_rb(pa + 2) != 'D' || acpi_rb(pa + 3) != ' ' ||
		    acpi_rb(pa + 4) != 'P' || acpi_rb(pa + 5) != 'T' ||
		    acpi_rb(pa + 6) != 'R' || acpi_rb(pa + 7) != ' ')
			continue;
		if (checksum_ok(pa, 20))
			return (pa);
	}
	return (0);
}

/*
 * Walk one MADT.  `len' is the table length from its header; entries are
 * 1-byte type, 1-byte length, then the payload, so a zero length would loop
 * forever - guard it.
 * 中文：遍历一张 MADT。条目是 1 字节类型 + 1 字节长度 + 负载；长度为 0 会死
 * 循环，必须挡掉。
 */
static void
madt_parse(unsigned pa, unsigned len)
{
	unsigned off = 44;		/* sizeof(acpi_table_header) */

	while (off + 2 <= len) {
		int type = (int)acpi_rb(pa + off);
		int elen = (int)acpi_rb(pa + off + 1);

		if (elen < 2)
			break;
		switch (type) {
		case 0:		/* processor local APIC */
			if (madt.n_cpu < MAXCPU) {
				madt.apic_id[madt.n_cpu] = acpi_rb(pa + off + 3);
				madt.cpu_enabled[madt.n_cpu] =
				    (rd32(pa + off + 4) & 1) ? 1 : 0;
				madt.n_cpu++;
			}
			break;
		case 1:		/* IOAPIC */
			if (madt.n_ioapic < ACPI_MAX_IOAPIC) {
				madt.ioapic_id[madt.n_ioapic] =
				    acpi_rb(pa + off + 2);
				madt.ioapic_pa[madt.n_ioapic] =
				    rd32(pa + off + 4);
				madt.ioapic_gsi[madt.n_ioapic] =
				    rd32(pa + off + 8);
				madt.n_ioapic++;
			}
			break;
		case 2:		/* interrupt source override */
			if (madt.n_iso < ACPI_MAX_ISO) {
				madt.iso_irq[madt.n_iso] =
				    acpi_rb(pa + off + 3);
				madt.iso_gsi[madt.n_iso] =
				    rd32(pa + off + 4);
				madt.iso_flags[madt.n_iso] =
				    rd16(pa + off + 8);
				madt.n_iso++;
			}
			break;
		default:
			break;
		}
		off += (unsigned)elen;
	}
}

/*
 * EN: Hex dump of physical memory through the ACPI sliding window.  ACPICA
 * would call this "you must be able to see what the firmware actually
 * wrote"; without it every ACPI question turns into a guess.
 */
void
acpi_dump(unsigned pa, int n)
{
	int i;

	printf("acpidump: pa %x (%d bytes)\n", pa, n);
	for (i = 0; i < n; i += 16) {
		int j;

		printf("acpidump: %08x:", pa + i);
		for (j = 0; j < 16 && i + j < n; j++)
			printf(" %02x", acpi_rb(pa + i + j));
		printf("  |");
		for (j = 0; j < 16 && i + j < n; j++) {
			unsigned c = acpi_rb(pa + i + j);

			printf("%c", (c >= 32 && c < 127) ? (int)c : '.');
		}
		printf("|\n");
	}
}

int
acpi_probe(void)
{
	unsigned rsdp, rsdt, len, n, i;

	madt.valid = 0;
	madt.n_cpu = 0;
	madt.n_ioapic = 0;
	madt.n_iso = 0;
	madt.lapic_pa = 0;
	rsdp = rsdp_find();
	if (rsdp == 0) {
		printf("acpi: no RSDP\n");
		return (0);
	}
	rsdt = rd32(rsdp + 16);
	if (rsdt == 0) {
		printf("acpi: RSDP at %x with no RSDT\n", rsdp);
		return (0);
	}
	/*
	 * The ACPI checksum covers the *whole table*, not just its 36-byte
	 * header.  Verifying 36 bytes rejected this machine's real RSDT
	 * (length 0x34) with "unusable", which is how a perfectly good MADT
	 * stayed invisible.  Read the length first, cap it, then check.
	 * 中文：ACPI 校验和覆盖*整张表*，不只是 36 字节表头。只校验 36 字节会把
	 * 本机真实的 RSDT（长度 0x34）判成 unusable——一张完全正常的 MADT 就这样
	 * 一直看不见。
	 */
	if (!sig_eq(rsdt, "RSDT") && !sig_eq(rsdt, "XSDT")) {
		printf("acpi: RSDP at %x, RSDT %x has no signature\n", rsdp,
		    rsdt);
		return (0);
	}
	len = rd32(rsdt + 4);
	if (len < 36 || len > 8192) {
		printf("acpi: RSDT %x bad length %x\n", rsdt, len);
		return (0);
	}
	if (!checksum_ok(rsdt, (int)len)) {
		printf("acpi: RSDT %x bad checksum (len %x)\n", rsdt, len);
		return (0);
	}
	n = (len - 36) / 4;
	for (i = 0; i < n; i++) {
		unsigned tp = rd32(rsdt + 36 + i * 4);

		if (tp == 0)
			continue;
		if (sig_eq(tp, "APIC")) {
			unsigned tl = rd32(tp + 4);

			if (tl < 44 || tl > 8192)
				continue;
			madt_parse(tp, tl);
			madt.valid = 1;
			madt.table_pa = tp;
			break;
		}
	}
	if (!madt.valid) {
		printf("acpi: RSDP %x, no MADT\n", rsdp);
		return (0);
	}
	/*
	 * A MADT with no local APIC entry cannot describe a machine we can
	 * route interrupts on, and an IOAPIC base of zero is the "not
	 * implemented" value.  Report what was found; the caller decides.
	 * 没有本地 APIC 条目的 MADT 不足以描述一台可路由中断的机器；IOAPIC
	 * 基址为 0 表示"没有实现"。这里只报告，判别交给调用方。
	 */
	printf("acpi: MADT %x cpus %d ioapic %d iso %d\n", madt.table_pa,
	    madt.n_cpu, madt.n_ioapic, madt.n_iso);
	{
		int c;

		for (c = 0; c < madt.n_iso; c++)
			printf("acpi: iso irq %d -> gsi %d flags %x\n",
			    madt.iso_irq[c], madt.iso_gsi[c],
			    madt.iso_flags[c]);
	}
	return (1);
}

/*
 * EN: ISA IRQ -> GSI, applying the MADT overrides.  Without an override the
 * identity mapping applies (IRQ n -> GSI n), which is what the 8259 wiring
 * implied before SMP.
 */
int
acpi_irq_to_gsi(int irq)
{
	int i;

	for (i = 0; i < madt.n_iso; i++)
		if (madt.iso_irq[i] == (unsigned)irq)
			return ((int)madt.iso_gsi[i]);
	return (irq);
}

/* EN: Polarity/trigger bits for an ISA IRQ (1 = active low / level). */
unsigned
acpi_irq_flags(int irq)
{
	int i;

	for (i = 0; i < madt.n_iso; i++)
		if (madt.iso_irq[i] == (unsigned)irq)
			return (madt.iso_flags[i]);
	return (0);
}

void
acpi_print(void)
{
	int i;

	if (!madt.valid) {
		printf("acpi: no MADT (8259 only)\n");
		return;
	}
	printf("acpi: MADT %x lapic %x cpus %d ioapics %d overrides %d\n",
	    madt.table_pa, madt.lapic_pa, madt.n_cpu, madt.n_ioapic,
	    madt.n_iso);
	for (i = 0; i < madt.n_cpu; i++)
		printf("acpi: cpu%d apic %d %s\n", i, madt.apic_id[i],
		    madt.cpu_enabled[i] ? "enabled" : "disabled");
	for (i = 0; i < madt.n_ioapic; i++)
		printf("acpi: ioapic%d id %d at %x gsi base %d\n", i,
		    madt.ioapic_id[i], madt.ioapic_pa[i],
		    madt.ioapic_gsi[i]);
	for (i = 0; i < madt.n_iso; i++)
		printf("acpi: override irq %d -> gsi %d flags %x\n",
		    madt.iso_irq[i], madt.iso_gsi[i], madt.iso_flags[i]);
}
