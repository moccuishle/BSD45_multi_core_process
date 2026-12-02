/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * acpi.h - the facts the interrupt router needs from the platform (S440).
 *
 * Only the MADT ("APIC") table is parsed: the processor list (real APIC ids,
 * not "index == id"), the IOAPIC MMIO address and GSI base, and the ISA IRQ
 * -> GSI overrides.  ACPI tables are a boot-time description; nothing here is
 * touched after smp_init().
 * 中文：只解析 MADT（"APIC"表）：处理器列表（真实 APIC id，而不是"下标即 id"）、
 * IOAPIC 的 MMIO 地址与 GSI 基、以及 ISA IRQ→GSI 覆盖。ACPI 表是启动期描述，
 * smp_init() 之后不再碰。
 */
#ifndef _SYS_ACPI_H_
#define _SYS_ACPI_H_

#include "sys/smp.h"		/* MAXCPU */

#define	ACPI_MAX_IOAPIC	4
#define	ACPI_MAX_ISO	24

struct acpi_madt {
	int	valid;
	unsigned table_pa;
	unsigned lapic_pa;			/* 0 = use the 0xFEE00000 default */
	int	n_cpu;
	unsigned apic_id[MAXCPU];		/* real hardware ids */
	int	cpu_enabled[MAXCPU];
	int	n_ioapic;
	unsigned ioapic_id[ACPI_MAX_IOAPIC];
	unsigned ioapic_pa[ACPI_MAX_IOAPIC];
	unsigned ioapic_gsi[ACPI_MAX_IOAPIC];
	int	n_iso;
	unsigned iso_irq[ACPI_MAX_ISO];
	unsigned iso_gsi[ACPI_MAX_ISO];
	unsigned iso_flags[ACPI_MAX_ISO];
};

extern struct acpi_madt madt;

int	acpi_probe(void);		/* scan RSDP/RSDT/MADT, 1 on success */
int	acpi_irq_to_gsi(int irq);	/* apply source overrides */
unsigned acpi_irq_flags(int irq);	/* MADT flags: 0x3 = level/low */
void	acpi_print(void);
void	acpi_dump(unsigned pa, int n);

#endif /* _SYS_ACPI_H_ */
