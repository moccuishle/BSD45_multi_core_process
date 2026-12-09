/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * pte.h - amd64 long-mode page-table entries.
 *
 * Four levels (PML4, PDPT, PD, PT), 512 entries of 64 bits each.  A 2 MiB or
 * 1 GiB entry sets PS and carries the physical frame in bits 51:21 / 51:30.
 * 中文：四级页表（PML4/PDPT/PD/PT），每级 512 个 64 位项。2MB/1GB 项置 PS，
 * 物理帧分别在 51:21 / 51:30。
 */
#ifndef _MACHINE_PTE_H_
#define _MACHINE_PTE_H_

/* 作用：页表项中使用的 pte 结构，字段含义见各成员注释 */
struct pte {
	unsigned long
		/* pg_p/pg_rw/pg_us/pg_pwt/pg_pcd/pg_a/pg_d/pg_ps/pg_g/pg_avail/pg_pfn/pg_avail2/pg_nx：pg：指针；页表项字段 pg_rw（类型 unsigned）；页表项字段 pg_us（类型 unsigned）；页表项字段 pg_pwt（类型 unsigned）；页表项字段 pg_pcd（类型 unsigned）；pg：a.out 头；页表项字段 pg_d（类型 unsigned）；pg：处理器状态字；页表项字段 pg_g（类型 unsigned）；pg：可用标记；页表项字段 pg_pfn（类型 unsigned）；页表项字段 pg_avail2（类型 unsigned）；页表项字段 pg_nx（类型 unsigned） */
		pg_p:1,		/* present */
		pg_rw:1,	/* writable */
		pg_us:1,	/* user accessible */
		pg_pwt:1,	/* write-through */
		pg_pcd:1,	/* cache disable */
		pg_a:1,		/* accessed */
		pg_d:1,		/* dirty */
		pg_ps:1,	/* large page */
		pg_g:1,		/* global */
		pg_avail:3,	/* software */
		pg_pfn:40,	/* physical frame number (bits 51:12) */
		pg_avail2:11,
		pg_nx:1;	/* no-execute */
};

typedef struct pte	pt_entry_t;
typedef struct pte	pd_entry_t;
typedef struct pte	pdpt_entry_t;
typedef struct pte	pml4_entry_t;

#define	PG_V		0x0000000000000001UL
#define	PG_RW		0x0000000000000002UL
#define	PG_U		0x0000000000000004UL
#define	PG_PWT		0x0000000000000008UL
#define	PG_PCD		0x0000000000000010UL
#define	PG_A		0x0000000000000020UL
#define	PG_D		0x0000000000000040UL
#define	PG_PS		0x0000000000000080UL
#define	PG_G		0x0000000000000100UL
#define	PG_NX		0x8000000000000000UL

#define	PG_FRAME	0x000FFFFFFFFFF000UL
#define	PG_FRAME_MASK	PG_FRAME
#define	PG_PFNUM(x)	((((unsigned long)(x)) & PG_FRAME) >> PGSHIFT)

#define	PG_PROT_KERNEL	(PG_V | PG_RW)
#define	PG_PROT_USER	(PG_V | PG_RW | PG_U)

#define	pdetopa(pd, va)	((pd)[(va) >> PDRSHIFT])
#define	ptetopa(pt, va)	((pt)[((va) >> PGSHIFT) & (NPTEPG-1)])

#endif /* _MACHINE_PTE_H_ */
