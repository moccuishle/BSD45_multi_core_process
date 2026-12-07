/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * pmap.h - Tahoe pmap interface (base/limit page tables).
 */
#ifndef _PMAP_MACHINE_
#define _PMAP_MACHINE_ 1

#include <machine/pte.h>

#define	PMAP_PT_SIZE	1024

struct pmap {
	pt_entry_t	*pm_pt;		/* KVA of the page table */
	unsigned	pm_ptbr;	/* physical base for the MMU */
	unsigned	pm_ptlr;	/* length in pages */
	short		pm_count;
	short		pm_dref;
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
