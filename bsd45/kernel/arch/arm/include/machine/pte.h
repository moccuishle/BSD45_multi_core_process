/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * pte.h - ARMv7-A short-descriptor translation entries.
 *
 * S512: replaces the i386 pte.  The short-descriptor format has two levels:
 * an L1 entry (invalid / page table / 1 MB section / 16 MB supersection) and
 * an L2 entry (small 4 KB page and its permissions).  The bitfield below is
 * the 32-bit descriptor common view; the macros name the type and permission
 * fields for both levels.
 * 中文：取代 i386 的 pte。短描述符格式有两级：L1 项（无效/页表/1MB 段/16MB
 * 超段）与 L2 项（4KB 小页及其权限）。下面的位域是 32 位描述符的共同视图，
 * 宏给出两级共有的类型与权限字段。
 */
#ifndef _MACHINE_PTE_H_
#define _MACHINE_PTE_H_

/* 作用：页表项中使用的 pte 结构，字段含义见各成员注释 */
struct pte {
	unsigned int
		/* pg_type/pg_b/pg_c/pg_xn/pg_domain/pg_ap2/pg_ap/pg_tex/pg_s/pg_ng/pg_ss/pg_ns/pg_pfn：pg：类型；页表项字段 pg_b（类型 unsigned）；页表项字段 pg_c（类型 unsigned）；页表项字段 pg_xn（类型 unsigned）；pg：协议域；页表项字段 pg_ap2（类型 unsigned）；pg：参数指针；页表项字段 pg_tex（类型 unsigned）；pg：套接字/文件描述符参数；页表项字段 pg_ng（类型 unsigned）；pg：栈段寄存器；pg：名称服务；页表项字段 pg_pfn（类型 unsigned） */
		pg_type:2,	/* 0 invalid, 1 page table, 2 section, 3 SS */
		pg_b:1,		/* bufferable */
		pg_c:1,		/* cacheable */
		pg_xn:1,	/* execute-never */
		pg_domain:4,	/* domain number */
		pg_ap2:1,	/* access permission bit 2 */
		pg_ap:2,	/* access permission bits 0..1 */
		pg_tex:3,	/* memory type extension */
		pg_s:1,		/* shareable */
		pg_ng:1,	/* not global */
		pg_ss:1,	/* supersection */
		pg_ns:1,	/* non-secure */
		pg_pfn:12;	/* base address: section[31:20] / L2[31:12] */
};

typedef struct pte	pt_entry_t;
typedef struct pte	pd_entry_t;

/* L1 descriptor type field */
#define	L1_TYPE_INVALID	0
#define	L1_TYPE_PT	1	/* points to an L2 table */
#define	L1_TYPE_SECT	2	/* 1 MB section */
#define	L1_TYPE_SSECT	3	/* 16 MB supersection */
#define	L1_TYPE_MASK	3

/* L1 page-table descriptor: base[31:10], 1 KB aligned */
#define	L1_PT_ADDR	0xfffffc00u
#define	L1_PT_SHIFT	10
/* L1 section descriptor: base[31:20], 1 MB aligned */
#define	L1_SECT_ADDR	0xfff00000u
#define	L1_SECT_SHIFT	20

/* L2 entry type: 0b10 = small page (4 KB) */
#define	L2_TYPE_SMALL	2
#define	L2_TYPE_MASK	3
#define	L2_PAGE_ADDR	0xfffff000u

/* Permission combinations (AP field, with AP2 for the extended encodings) */
#define	AP_KERN_RW	0x1
#define	AP_USER_RW	0x3
#define	AP_USER_RO	0x2

/* Generic compatibility names used by the shared pmap callers */
#define	PG_V		L1_TYPE_PT
#define	PG_FRAME	0xfffff000u

#endif /* !_MACHINE_PTE_H_ */
