/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * pte.h - MIPS32 page table entry.
 *
 * S512: replaces the i386 pte.  MIPS32 translates through the TLB, so this is
 * a *software* PTE: it keeps the information the TLB entry is built from
 * (valid, global, dirty, cache mode, physical frame).  There is no x86
 * present/writable/user bit layout.
 * 中文：取代 i386 的 pte。MIPS32 通过 TLB 转换，所以这是软件 PTE：保存构造
 * TLB 项所需的信息（有效、全局、脏、cache 模式、物理页帧）。没有 x86 的
 * present/writable/user 位布局。
 */
#ifndef _MACHINE_PTE_H_
#define _MACHINE_PTE_H_

/* 作用：页表项中使用的 pte 结构，字段含义见各成员注释 */
struct pte {
	unsigned int
		/* pg_v/pg_g/pg_d/pg_n/pg_c/pg_pfn：pg：vnode；页表项字段 pg_g（类型 unsigned）；页表项字段 pg_d（类型 unsigned）；页表项字段 pg_n（类型 unsigned）；页表项字段 pg_c（类型 unsigned）；页表项字段 pg_pfn（类型 unsigned） */
		pg_v:1,		/* valid translation */
		pg_g:1,		/* global (ignore ASID) */
		pg_d:1,		/* dirty */
		pg_n:1,		/* non-cacheable */
		pg_c:3,		/* cache mode (TLB C field) */
		pg_pfn:20,	/* physical page frame number */
		:5;		/* reserved for software */
};

typedef struct pte	pt_entry_t;
typedef struct pte	pd_entry_t;

#define	PG_V		0x00000001u
#define	PG_G		0x00000002u
#define	PG_D		0x00000004u
#define	PG_N		0x00000008u
#define	PG_FRAME	0xfffff000u

/* Cache modes used in the TLB C field */
#define	PG_C_UNCACHED	2
#define	PG_C_CACHED	3

#endif /* !_MACHINE_PTE_H_ */
