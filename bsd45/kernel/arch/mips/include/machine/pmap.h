/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * pmap.h - MIPS32 pmap interface.
 *
 * S512: replaces the i386 pmap.  MIPS32 has no page directory and no CR3: a
 * pmap owns a software page table whose entries are loaded into TLB slots on
 * demand.  There is no recursive PT window and no x86 pv_table layout here.
 *
 * The generic layer only needs struct pmap, pmap_t, kernel_pmap and the two
 * statistics macros; the MIPS pmap implementation itself is still to come.
 * 中文：取代 i386 pmap。MIPS32 没有页目录也没有 CR3：pmap 持有一张软件页表，
 * 需要时把表项装入 TLB 槽位。这里没有递归页表窗口，也没有 x86 的 pv_table。
 * 通用层只需要 struct pmap、pmap_t、kernel_pmap 与两个统计宏；MIPS pmap 实现
 * 仍待补齐。
 */
#ifndef _PMAP_MACHINE_
#define _PMAP_MACHINE_ 1

#include <machine/pte.h>

struct pmap {
	pt_entry_t	*pm_pt;		/* KVA of the software page table */
	unsigned	pm_asid;	/* TLB address space id */
	short		pm_count;	/* pmap reference count */
	struct pmap_statistics	pm_stats;	/* pmap statistics */
};

typedef struct pmap	*pmap_t;

#ifdef KERNEL
extern struct pmap	kernel_pmap_store;
#define	kernel_pmap	(&kernel_pmap_store)
#endif

#define	pmap_resident_count(pmap)	((pmap)->pm_stats.resident_count)
#define	pmap_wired_count(pmap)		((pmap)->pm_stats.wired_count)

#endif /* _PMAP_MACHINE_ */
