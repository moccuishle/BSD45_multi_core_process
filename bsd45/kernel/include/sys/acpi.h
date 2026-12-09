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

/* 作用：系统接口定义中使用的 acpi_madt 结构，字段含义见各成员注释 */
struct acpi_madt {
	/* valid：有效标记 */
	int	valid;
	/* table_pa：系统接口定义字段 table_pa（类型 unsigned） */
	unsigned table_pa;
	/* lapic_pa：系统接口定义字段 lapic_pa（类型 unsigned） */
	unsigned lapic_pa;			/* 0 = use the 0xFEE00000 default */
	/* n_cpu：n：CPU 编号 */
	int	n_cpu;
	/* apic_id/MAXCPU：apic：标识符；系统接口定义字段 MAXCPU（类型 unsigned） */
	unsigned apic_id[MAXCPU];		/* real hardware ids */
	/* cpu_enabled/MAXCPU：CPU 编号：enabled；系统接口定义字段 MAXCPU（类型 int） */
	int	cpu_enabled[MAXCPU];
	/* n_ioapic：系统接口定义字段 n_ioapic（类型 int） */
	int	n_ioapic;
	/* ioapic_id/ACPI_MAX_IOAPIC：ioapic：标识符；系统接口定义字段 ACPI_MAX_IOAPIC（类型 unsigned） */
	unsigned ioapic_id[ACPI_MAX_IOAPIC];
	/* ioapic_pa/ACPI_MAX_IOAPIC：系统接口定义字段 ioapic_pa（类型 unsigned）；系统接口定义字段
	 * ACPI_MAX_IOAPIC（类型 unsigned）
	 */
	unsigned ioapic_pa[ACPI_MAX_IOAPIC];
	/* ioapic_gsi/ACPI_MAX_IOAPIC：系统接口定义字段 ioapic_gsi（类型 unsigned）；系统接口定义字段
	 * ACPI_MAX_IOAPIC（类型 unsigned）
	 */
	unsigned ioapic_gsi[ACPI_MAX_IOAPIC];
	/* n_iso：系统接口定义字段 n_iso（类型 int） */
	int	n_iso;
	/* iso_irq/ACPI_MAX_ISO：系统接口定义字段 iso_irq（类型 unsigned）；系统接口定义字段 ACPI_MAX_ISO（类型 unsigned） */
	unsigned iso_irq[ACPI_MAX_ISO];
	/* iso_gsi/ACPI_MAX_ISO：系统接口定义字段 iso_gsi（类型 unsigned）；系统接口定义字段 ACPI_MAX_ISO（类型 unsigned） */
	unsigned iso_gsi[ACPI_MAX_ISO];
	/* iso_flags/ACPI_MAX_ISO：iso：标志位集合；系统接口定义字段 ACPI_MAX_ISO（类型 unsigned） */
	unsigned iso_flags[ACPI_MAX_ISO];
};

extern struct acpi_madt madt;

int	acpi_probe(void);		/* scan RSDP/RSDT/MADT, 1 on success */
int	acpi_irq_to_gsi(int irq);	/* apply source overrides */
unsigned acpi_irq_flags(int irq);	/* MADT flags: 0x3 = level/low */
void	acpi_print(void);
void	acpi_dump(unsigned pa, int n);

#endif /* _SYS_ACPI_H_ */
