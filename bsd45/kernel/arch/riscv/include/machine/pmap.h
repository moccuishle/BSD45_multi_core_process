/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * pmap.h - RISC-V (Sv32) pmap interface.
 *
 * satp holds the root page-table PPN plus an ASID.  The kernel half is shared;
 * the user half is per-process.
 * 中文：satp 保存根页表 PPN 与 ASID；内核半区共享，用户半区每进程独立。
 */
#ifndef _PMAP_MACHINE_
#define _PMAP_MACHINE_ 1

#include <machine/pte.h>

#define	PMAP_ROOT_SIZE		1024
#define	PMAP_LEAF_SIZE		1024
#define	SATP_MODE_SV32		0x80000000u
#define	SATP_ASID_MASK		0x1FF
#define	SATP_PPN_SHIFT		12

/* 作用：物理地址映射结构，管理页表与虚拟地址到物理地址的转换 */
struct pmap {
	/* pd_entry_t/pm_root：pd：链表条目：t；物理地址映射：root */
	pd_entry_t	*pm_root;	/* KVA of the root table */
	/* pm_satp：物理地址映射：satp */
	unsigned	pm_satp;	/* satp value for this address space */
	/* pm_count：物理地址映射：计数 */
	short		pm_count;
	/* pm_dref：物理地址映射：页目录引用计数 */
	short		pm_dref;
	/* pmap_statistics/pm_stats：物理地址映射指针：statistics；物理地址映射：统计信息 */
	struct pmap_statistics	pm_stats;
};

typedef struct pmap	*pmap_t;

#ifdef KERNEL
extern struct pmap	kernel_pmap_store;
#define	kernel_pmap	(&kernel_pmap_store)
#endif

#define	pmap_resident_count(pmap)	((pmap)->pm_stats.resident_count)
#define	pmap_wired_count(pmap)		((pmap)->pm_stats.wired_count)

#define	sv32_index1(va)	(((unsigned)(va) >> 22) & 0x3ff)
#define	sv32_index0(va)	(((unsigned)(va) >> 12) & 0x3ff)

#endif /* _PMAP_MACHINE_ */
