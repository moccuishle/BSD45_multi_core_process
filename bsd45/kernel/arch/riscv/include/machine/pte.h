/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * pte.h - RISC-V Sv32 page-table entries.
 *
 * Sv32: two levels, 1024 entries of 32 bits.  VPN[1] selects the root entry,
 * VPN[0] the leaf; PTE bits follow the RISC-V privileged spec.
 * 中文：Sv32 两级、每级 1024 个 32 位项；VPN[1] 选根项，VPN[0] 选叶项，PTE 位
 * 遵循 RISC-V 特权规范。
 */
#ifndef _MACHINE_PTE_H_
#define _MACHINE_PTE_H_

/* 作用：页表项中使用的 pte 结构，字段含义见各成员注释 */
struct pte {
	unsigned int
		/* pg_v/pg_r/pg_w/pg_x/pg_u/pg_g/pg_a/pg_d/pg_rsvd/pg_ppn：pg：vnode；页表项字段 pg_r（类型 unsigned）；页表项字段 pg_w（类型 unsigned）；pg：X 坐标；页表项字段 pg_u（类型 unsigned）；页表项字段 pg_g（类型 unsigned）；pg：a.out 头；页表项字段 pg_d（类型 unsigned）；页表项字段 pg_rsvd（类型 unsigned）；页表项字段 pg_ppn（类型 unsigned） */
		pg_v:1,		/* valid */
		pg_r:1,		/* readable */
		pg_w:1,		/* writable */
		pg_x:1,		/* executable */
		pg_u:1,		/* user */
		pg_g:1,		/* global */
		pg_a:1,		/* accessed */
		pg_d:1,		/* dirty */
		pg_rsvd:2,	/* reserved for future use */
		pg_ppn:22;	/* physical page number */
};

typedef struct pte	pt_entry_t;
typedef struct pte	pd_entry_t;

#define	PG_V		0x00000001u
#define	PG_R		0x00000002u
#define	PG_W		0x00000004u
#define	PG_X		0x00000008u
#define	PG_U		0x00000010u
#define	PG_G		0x00000020u
#define	PG_A		0x00000040u
#define	PG_D		0x00000080u

#define	PG_FRAME	0xFFFFF000u
#define	PG_PFNUM(x)	((((unsigned)(x)) & PG_FRAME) >> PGSHIFT)

#define	PG_PROT_KERNEL	(PG_V | PG_R | PG_W | PG_X)
#define	PG_PROT_USER	(PG_V | PG_R | PG_W | PG_X | PG_U)

#define	sv32_vpn1(va)	((((unsigned)(va)) >> 22) & 0x3ff)
#define	sv32_vpn0(va)	((((unsigned)(va)) >> 12) & 0x3ff)

#define	pdetopa(pd, va)	((pd)[sv32_vpn1(va)])
#define	ptetopa(pt, va)	((pt)[sv32_vpn0(va)])

#endif /* _MACHINE_PTE_H_ */
