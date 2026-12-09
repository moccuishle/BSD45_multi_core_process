/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * pmap.h - Tahoe pmap interface (base/limit page tables).
 */
#ifndef _PMAP_MACHINE_
#define _PMAP_MACHINE_ 1

#include <machine/pte.h>

#define	PMAP_PT_SIZE	1024

/* 作用：物理地址映射结构，管理页表与虚拟地址到物理地址的转换 */
struct pmap {
	/* pt_entry_t/pm_pt：pt：链表条目：t；物理地址映射：pt */
	pt_entry_t	*pm_pt;		/* KVA of the page table */
	/* pm_ptbr：物理地址映射：ptbr */
	unsigned	pm_ptbr;	/* physical base for the MMU */
	/* pm_ptlr：物理地址映射：ptlr */
	unsigned	pm_ptlr;	/* length in pages */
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

#endif /* _PMAP_MACHINE_ */
