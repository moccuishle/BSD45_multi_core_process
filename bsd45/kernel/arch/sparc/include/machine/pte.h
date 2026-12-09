/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * pte.h - SPARC reference-MMU page-table entry.
 *
 * sun4c/sun4m walk context -> segment -> page.  The PTE carries the physical
 * frame in bits 31:8 and the protection bits below it.
 * 中文：sun4c/sun4m 按 context → segment → page 遍历；PTE 的 31:8 位是物理帧，
 * 低位是保护位。
 */
#ifndef _MACHINE_PTE_H_
#define _MACHINE_PTE_H_

/* 作用：页表项中使用的 pte 结构，字段含义见各成员注释 */
struct pte {
	unsigned int
		/* pg_pfnum/pg_c/pg_acc/pg_v/pg_w/pg_r：页表项字段 pg_pfnum（类型 unsigned）；页表项字段 pg_c（类型 unsigned）；页表项字段 pg_acc（类型 unsigned）；pg：vnode；页表项字段 pg_w（类型 unsigned）；页表项字段 pg_r（类型 unsigned） */
		pg_pfnum:24,	/* physical frame */
		pg_c:2,		/* cache control */
		pg_acc:3,	/* access permissions */
		pg_v:1,		/* valid */
		pg_w:1,		/* writable */
		pg_r:1;		/* readable */
};

typedef struct pte	pt_entry_t;
typedef struct pte	pd_entry_t;

#define	PG_V		0x80000000u
#define	PG_W		0x40000000u
#define	PG_R		0x20000000u
#define	PG_NC		0x10000000u
#define	PG_FRAME	0xFFFFFF00u
#define	PG_PFNUM(x)	((((unsigned)(x)) & PG_FRAME) >> 8)

#define	PG_PROT_KERNEL	(PG_V | PG_W | PG_R)
#define	PG_PROT_USER	(PG_V | PG_W | PG_R)

#define	sparc_st_vpn(va)	(((unsigned)(va)) >> 12)
#define	sparc_seg_index(va)	(((unsigned)(va)) >> 24)

#endif /* _MACHINE_PTE_H_ */
