/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * pmap.h - amd64 pmap interface (four-level long-mode tables).
 *
 * An address space is rooted at a PML4 page; CR3 holds its physical address.
 * The kernel half is shared by every pmap, the user half is per-process.
 * 中文：地址空间以 PML4 页为根，CR3 保存其物理地址；内核半区共享，用户半区
 * 每进程独立。
 */
#ifndef _PMAP_MACHINE_
#define _PMAP_MACHINE_ 1

#include <machine/pte.h>

#define	PMAP_PML4_SIZE		512
#define	PMAP_PDPT_SIZE		512
#define	PMAP_PD_SIZE		512
#define	PMAP_PT_SIZE		512

/* 作用：物理地址映射结构，管理页表与虚拟地址到物理地址的转换 */
struct pmap {
	/* pml4_entry_t/pm_pml4：pml4：链表条目：t；物理地址映射：pml4 */
	pml4_entry_t	*pm_pml4;	/* KVA of the PML4 page */
	/* pm_cr3：物理地址映射：CR3 页目录基址寄存器 */
	unsigned long	pm_cr3;		/* physical PML4 for CR3 */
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

#define	pml4_index(va)	(((unsigned long)(va) >> 39) & 0x1ff)
#define	pdpt_index(va)	(((unsigned long)(va) >> 30) & 0x1ff)
#define	pd_index(va)	(((unsigned long)(va) >> 21) & 0x1ff)
#define	pt_index(va)	(((unsigned long)(va) >> 12) & 0x1ff)

#endif /* _PMAP_MACHINE_ */
