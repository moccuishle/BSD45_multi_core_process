/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * pmap.h - ARMv7-A pmap interface (short-descriptor page tables).
 *
 * S512: replaces the i386 pmap.  An address space is rooted at a 16 KB L1
 * translation table (4 GB / 1 MB sections); L1 entries either map a 1 MB
 * section or point at a 4 KB L2 table.  There is no CR3, no recursive PT
 * window and no x86 pv_table layout here.
 *
 * The generic layer only needs struct pmap, pmap_t, kernel_pmap and the two
 * statistics macros; the ARM pmap implementation itself is still to come.
 * 中文：取代 i386 pmap。地址空间以 16KB 的 L1 转换表为根（4GB / 1MB 段）；
 * L1 项要么直接映射 1MB 段，要么指向 4KB 的 L2 表。这里没有 CR3、没有递归页表
 * 窗口、也没有 x86 的 pv_table 布局。通用层只需要 struct pmap、pmap_t、
 * kernel_pmap 与两个统计宏；ARM pmap 实现本身仍待补齐。
 */
#ifndef _PMAP_MACHINE_
#define _PMAP_MACHINE_ 1

#include <machine/pte.h>

/* 作用：物理地址映射结构，管理页表与虚拟地址到物理地址的转换 */
struct pmap {
	/* pd_entry_t/pm_l1：pd：链表条目：t；物理地址映射：l1 */
	pd_entry_t	*pm_l1;		/* KVA of the 16 KB L1 table */
	/* pm_count：物理地址映射：计数 */
	short		pm_count;	/* pmap reference count */
	/* pm_dref：物理地址映射：页目录引用计数 */
	short		pm_dref;	/* L1 table reference count */
	/* pmap_statistics/pm_stats：物理地址映射指针：statistics；物理地址映射：统计信息 */
	struct pmap_statistics	pm_stats;	/* pmap statistics */
};

typedef struct pmap	*pmap_t;

#ifdef KERNEL
extern struct pmap	kernel_pmap_store;
#define	kernel_pmap	(&kernel_pmap_store)
#endif

#define	pmap_resident_count(pmap)	((pmap)->pm_stats.resident_count)
#define	pmap_wired_count(pmap)		((pmap)->pm_stats.wired_count)

/* L1 index for a VA: one entry per 1 MB section. */
#define	l1_index(va)	(((unsigned)(va)) >> 20)
/* L2 index for a VA: one entry per 4 KB small page. */
#define	l2_index(va)	((((unsigned)(va)) >> 12) & 0xff)

#endif /* _PMAP_MACHINE_ */
