/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * pmap.h - SPARC pmap interface.
 *
 * An address space is identified by an MMU context; the segment map points
 * at page tables.  The kernel context is shared by all processes.
 * 中文：地址空间用 MMU context 标识；段表指向页表。内核 context 全进程共享。
 */
#ifndef _PMAP_MACHINE_
#define _PMAP_MACHINE_ 1

#include <machine/pte.h>

#define	PMAP_CONTEXT_MAX	4096
#define	PMAP_SEGMAP_SIZE	256
#define	PMAP_PT_SIZE		1024

/* 作用：物理地址映射结构，管理页表与虚拟地址到物理地址的转换 */
struct pmap {
	/* pm_ctx：物理地址映射：ctx */
	unsigned	pm_ctx;		/* MMU context number */
	/* pm_segmap：物理地址映射：segmap */
	unsigned	*pm_segmap;	/* KVA of the segment map */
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

#define	sparc_ctx_index(va)	(((unsigned)(va) >> 24) & 0xff)

#endif /* _PMAP_MACHINE_ */
