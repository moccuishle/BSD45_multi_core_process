/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * pte.h - Tahoe page-table entry (VAX-family format).
 *
 * Bit 31 valid, bit 30 write permission, bits 22:0 physical frame; the MMU
 * registers hold the table base and length.
 * 中文：bit31 有效、bit30 写权限、22:0 物理帧；MMU 寄存器保存表基址与长度。
 */
#ifndef _MACHINE_PTE_H_
#define _MACHINE_PTE_H_

/* 作用：页表项中使用的 pte 结构，字段含义见各成员注释 */
struct pte {
	unsigned int
		/* pg_pfn/pg_rsvd/pg_w/pg_v：页表项字段 pg_pfn（类型 unsigned）；页表项字段 pg_rsvd（类型
		 * unsigned）；页表项字段 pg_w（类型 unsigned）；pg：vnode
		 */
		pg_pfn:23,	/* physical frame */
		pg_rsvd:7,
		pg_w:1,		/* writable */
		pg_v:1;		/* valid */
};

typedef struct pte	pt_entry_t;
typedef struct pte	pd_entry_t;

#define	PG_V		0x80000000u
#define	PG_W		0x40000000u
#define	PG_R		0
#define	PG_FRAME	0x007FFFFFu
#define	PG_PFNUM(x)	((((unsigned)(x)) & PG_FRAME))

#define	PG_PROT_KERNEL	(PG_V | PG_W)
#define	PG_PROT_USER	(PG_V | PG_W)

#define	tahoe_pt_index(va)	(((unsigned)(va) >> PGSHIFT))

#endif /* _MACHINE_PTE_H_ */
