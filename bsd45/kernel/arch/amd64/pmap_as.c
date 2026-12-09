/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * pmap_as.c - amd64 (long mode) user address-space manager.
 *
 * Every address space is rooted at a PML4 page; the 32-bit user VA space
 * lives entirely in PML4[0] (PDPT 0..2, below the 0xC0000000 user limit),
 * while PML4[511] is the shared kernel half and is copied from the live CR3.
 * Page tables are reached through the kernel direct map (KERNBASE + pa), so
 * no scratch windows are needed: the boot stage identity-maps the low 1 GiB
 * at 0xFFFFFFFF80000000 (boot/amd64/README.md).
 * 中文：amd64 用户地址空间管理器。每个地址空间以 PML4 页为根；32 位用户 VA
 * 全部落在 PML4[0]（PDPT 0..2，低于 0xC0000000 用户上限），PML4[511] 是与内核
 * 共享的高半区，从当前 CR3 复制。页表经内核直接映射（KERNBASE + pa）访问，
 * 不需要暂存窗口：引导阶段已把低 1GB 恒等映射到 0xFFFFFFFF80000000。
 */
#include <sys/param.h>
#include <sys/systm.h>
#include <sys/types.h>
#include <sys/mman.h>

#include <vm/vm.h>

#include <machine/pmap.h>
#include <machine/kva.h>

#include "sys/platform.h"
#include "sys/smp.h"
#include "sys/pmap_as.h"
#include "sys/phy_page.h"

extern void		cpu_load_cr3(unsigned long);
extern unsigned long	cpu_read_cr3(void);

#define	NENT		512
#define	USER_PML4_LIMIT	1	/* 32-bit VA lives in PML4[0] only */
#define	USER_PDPT_LIMIT	3	/* VA < 0xC0000000 */

/* Software state in the three PG_AVAIL bits (bits 11:9). */
#define	PG_COW		0x0000000000000200UL
#define	PG_ZCOMP	0x0000000000000400UL

static struct qspinlock	pmap_lock;
static volatile int	pmap_owner = -1;
static int		pmap_depth;

void
pmap_as_lock(void)
{
	int me = cpu_id();

	if (pmap_owner == me) {
		pmap_depth++;
		return;
	}
	qspin_lock(&pmap_lock);
	pmap_owner = me;
	pmap_depth = 1;
}

void
pmap_as_unlock(void)
{

	if (--pmap_depth > 0)
		return;
	pmap_owner = -1;
	qspin_unlock(&pmap_lock);
}

/* Direct map of the low physical range installed by boot/amd64/stage1.s. */
static volatile unsigned long *
kva(unsigned pa)
{

	return ((volatile unsigned long *)(KERNBASE + (unsigned long)pa));
}

static void
invlpg(unsigned long va)
{

	__asm __volatile("invlpg (%0)" :: "r" (va) : "memory");
}

static void
tlb_flush_all(void)
{

	cpu_load_cr3(cpu_read_cr3());
}

/* Allocate and zero one page, returning its physical address. */
static unsigned
page_alloc_zero(void)
{
	unsigned pa;
	int i;

	pa = phy_page_alloc();
	if (pa == 0)
		return (0);
	for (i = 0; i < NENT; i++)
		kva(pa)[i] = 0;
	return (pa);
}

/*
 * Return the next-level table for slot `idx`, optionally creating it.  A
 * large-page (PS) entry is never produced by this file at an upper level, so
 * seeing one means the slot belongs to the boot image and cannot be used.
 * 返回下一级页表，可选按需创建。本文件不在上级产生大页项，遇到 PS 说明该槽
 * 属于引导镜像，不能使用。
 */
static volatile unsigned long *
next_table(volatile unsigned long *tab, unsigned idx, int create)
{
	unsigned long e = tab[idx];
	unsigned pa;

	if ((e & PG_V) != 0) {
		if ((e & PG_PS) != 0)
			return (0);
		return (kva((unsigned)(e & PG_FRAME)));
	}
	if (!create)
		return (0);
	pa = page_alloc_zero();
	if (pa == 0)
		return (0);
	tab[idx] = ((unsigned long)pa & PG_FRAME) | PG_V | PG_RW | PG_U;
	return (kva(pa));
}

/* Return the page table (PT) covering va, walking PML4[0] -> PDPT -> PD. */
static volatile unsigned long *
leaf_for(pmap_as_t as, unsigned va, int create)
{
	volatile unsigned long *pdpt, *pd, *pt;

	pdpt = next_table(kva(as), 0, create);
	if (pdpt == 0)
		return (0);
	pd = next_table(pdpt, pdpt_index(va), create);
	if (pd == 0)
		return (0);
	pt = next_table(pd, pd_index(va), create);
	return (pt);
}

static void
pte_view(unsigned long e, struct pmap_pte *out)
{

	out->raw = (unsigned)e;
	out->pa = (unsigned)(e & PG_FRAME);
	out->present = (e & PG_V) != 0;
	out->writable = (e & PG_RW) != 0;
	out->user = (e & PG_U) != 0;
	out->cow = (e & PG_COW) != 0;
	out->zcomp = (e & PG_ZCOMP) != 0;
}

int
pmap_as_supported(void)
{

	return (1);
}

/*
 * Create a user address space: one zeroed PML4 page whose kernel half is the
 * live one, so every process keeps the kernel direct map and device windows.
 * 建用户地址空间：一个清零的 PML4 页，高半区取当前活动的内核半区，保证每个
 * 进程都保留内核直接映射与设备窗口。
 */
pmap_as_t
pmap_as_create(void)
{
	pmap_as_t as;
	unsigned long kcr3;
	volatile unsigned long *l4, *kl4;

	pmap_as_lock();
	as = page_alloc_zero();
	if (as == 0) {
		pmap_as_unlock();
		return (0);
	}
	kcr3 = cpu_read_cr3() & PG_FRAME;
	if (kcr3 != 0) {
		l4 = kva(as);
		kl4 = kva((unsigned)kcr3);
		l4[511] = kl4[511];
	}
	pmap_as_unlock();
	return (as);
}

void
pmap_as_destroy(pmap_as_t as)
{
	volatile unsigned long *pml4, *pdpt, *pd;
	int i, j, k;

	if (as == 0)
		return;
	pmap_as_lock();
	pml4 = kva(as);
	for (i = 0; i < USER_PML4_LIMIT; i++) {
		if ((pml4[i] & PG_V) == 0)
			continue;
		pdpt = kva((unsigned)(pml4[i] & PG_FRAME));
		for (j = 0; j < USER_PDPT_LIMIT; j++) {
			if ((pdpt[j] & PG_V) == 0)
				continue;
			pd = kva((unsigned)(pdpt[j] & PG_FRAME));
			for (k = 0; k < NENT; k++) {
				if ((pd[k] & PG_V) == 0 || (pd[k] & PG_PS) != 0)
					continue;
				phy_page_free((unsigned)(pd[k] & PG_FRAME));
			}
			phy_page_free((unsigned)(pdpt[j] & PG_FRAME));
		}
		phy_page_free((unsigned)(pml4[i] & PG_FRAME));
	}
	phy_page_free(as);
	pmap_as_unlock();
}

int
pmap_as_map(pmap_as_t as, unsigned va, unsigned pa, int prot)
{
	volatile unsigned long *pt;

	pmap_as_lock();
	pt = leaf_for(as, va, 1);
	if (pt == 0) {
		pmap_as_unlock();
		return (-1);
	}
	pt[pt_index(va)] = ((unsigned long)pa & PG_FRAME) | PG_V | PG_U |
	    ((prot & PROT_WRITE) ? PG_RW : 0);
	invlpg(va);
	pmap_as_unlock();
	return (0);
}

int
pmap_as_map_if_absent(pmap_as_t as, unsigned va, unsigned pa, int prot)
{
	volatile unsigned long *pt;
	int installed = 0;

	pmap_as_lock();
	pt = leaf_for(as, va, 1);
	if (pt == 0) {
		pmap_as_unlock();
		return (0);
	}
	if ((pt[pt_index(va)] & PG_V) == 0) {
		pt[pt_index(va)] = ((unsigned long)pa & PG_FRAME) | PG_V | PG_U |
		    ((prot & PROT_WRITE) ? PG_RW : 0);
		invlpg(va);
		installed = 1;
	}
	pmap_as_unlock();
	return (installed);
}

int
pmap_as_replace(pmap_as_t as, unsigned va, unsigned pa, int prot)
{
	volatile unsigned long *pt;

	pmap_as_lock();
	pt = leaf_for(as, va, 0);
	if (pt == 0) {
		pmap_as_unlock();
		return (-1);
	}
	pt[pt_index(va)] = ((unsigned long)pa & PG_FRAME) | PG_V | PG_U |
	    ((prot & PROT_WRITE) ? PG_RW : 0);
	invlpg(va);
	pmap_as_unlock();
	return (0);
}

void
pmap_as_unmap(pmap_as_t as, unsigned va)
{
	volatile unsigned long *pt;

	pmap_as_lock();
	pt = leaf_for(as, va, 0);
	if (pt != 0) {
		pt[pt_index(va)] = 0;
		invlpg(va);
	}
	pmap_as_unlock();
}

int
pmap_as_lookup(pmap_as_t as, unsigned va, struct pmap_pte *out)
{
	volatile unsigned long *pt;
	unsigned long e;

	if (out == 0)
		return (0);
	out->pa = out->raw = 0;
	out->present = out->writable = out->user = 0;
	out->cow = out->zcomp = 0;
	preempt_disable();
	pt = leaf_for(as, va, 0);
	if (pt == 0) {
		preempt_enable();
		return (0);
	}
	e = pt[pt_index(va)];
	preempt_enable();
	pte_view(e, out);
	return (1);
}

int
pmap_as_next(pmap_as_t as, unsigned from, unsigned limit, unsigned *va,
    struct pmap_pte *out)
{
	unsigned a = from & ~(PAGE_SIZE - 1);
	volatile unsigned long *pt;
	unsigned long e;

	while (a < limit) {
		pt = leaf_for(as, a, 0);
		if (pt == 0) {
			/* No table here: skip the whole 2 MiB PD slot. */
			unsigned next = (a | (NBPDR - 1)) + 1;

			if (next <= a)
				break;
			a = next;
			continue;
		}
		e = pt[pt_index(a)];
		if ((e & (PG_V | PG_ZCOMP)) != 0) {
			*va = a;
			pte_view(e, out);
			return (1);
		}
		a += PAGE_SIZE;
	}
	return (0);
}

void
pmap_as_make_cow(pmap_as_t as, unsigned va)
{
	volatile unsigned long *pt;
	unsigned long e;

	pmap_as_lock();
	pt = leaf_for(as, va, 0);
	if (pt != 0) {
		e = pt[pt_index(va)];
		if ((e & PG_V) != 0 && (e & PG_RW) != 0)
			pt[pt_index(va)] = (e & ~PG_RW) | PG_COW;
		invlpg(va);
	}
	pmap_as_unlock();
}

void
pmap_as_make_writable(pmap_as_t as, unsigned va)
{
	volatile unsigned long *pt;
	unsigned long e;

	pmap_as_lock();
	pt = leaf_for(as, va, 0);
	if (pt != 0) {
		e = pt[pt_index(va)];
		if ((e & PG_V) != 0)
			pt[pt_index(va)] = (e & ~PG_COW) | PG_RW;
		invlpg(va);
	}
	pmap_as_unlock();
}

void
pmap_as_set_compressed(pmap_as_t as, unsigned va, unsigned slot)
{
	volatile unsigned long *pt;

	pmap_as_lock();
	pt = leaf_for(as, va, 0);
	if (pt != 0) {
		pt[pt_index(va)] = ((unsigned long)slot << PGSHIFT) |
		    PG_ZCOMP | PG_U;
		invlpg(va);
	}
	pmap_as_unlock();
}

void *
pmap_as_kmap(unsigned pa)
{

	return ((void *)(KERNBASE + (unsigned long)pa));
}

void *
pmap_as_kmap_alt(unsigned pa)
{

	return ((void *)(KERNBASE + (unsigned long)pa));
}

/* Deep copy of the user half: new tables, new data pages, same contents. */
pmap_as_t
pmap_as_copy(pmap_as_t src)
{
	pmap_as_t dst;
	volatile unsigned long *sl4, *dl4, *spdpt, *dpdpt;
	volatile unsigned long *spd, *dpd, *spt, *dpt;
	unsigned pa;
	int i, j, k, l;

	pmap_as_lock();
	dst = pmap_as_create();
	if (dst == 0) {
		pmap_as_unlock();
		return (0);
	}
	sl4 = kva(src);
	dl4 = kva(dst);
	for (i = 0; i < USER_PML4_LIMIT; i++) {
		if ((sl4[i] & PG_V) == 0)
			continue;
		pa = page_alloc_zero();
		if (pa == 0)
			break;
		dpdpt = kva(pa);
		dl4[i] = ((unsigned long)pa & PG_FRAME) | PG_V | PG_RW | PG_U;
		spdpt = kva((unsigned)(sl4[i] & PG_FRAME));
		for (j = 0; j < USER_PDPT_LIMIT; j++) {
			if ((spdpt[j] & PG_V) == 0)
				continue;
			pa = page_alloc_zero();
			if (pa == 0)
				break;
			dpd = kva(pa);
			dpdpt[j] = ((unsigned long)pa & PG_FRAME) |
			    (spdpt[j] & 0xfff);
			spd = kva((unsigned)(spdpt[j] & PG_FRAME));
			for (k = 0; k < NENT; k++) {
				if ((spd[k] & PG_V) == 0)
					continue;
				pa = page_alloc_zero();
				if (pa == 0)
					continue;
				dpt = kva(pa);
				dpd[k] = ((unsigned long)pa & PG_FRAME) |
				    (spd[k] & 0xfff);
				spt = kva((unsigned)(spd[k] & PG_FRAME));
				for (l = 0; l < NENT; l++) {
					unsigned np;

					if ((spt[l] & PG_V) == 0)
						continue;
					np = page_alloc_zero();
					if (np == 0)
						continue;
					bcopy((void *)kva((unsigned)
					    (spt[l] & PG_FRAME)),
					    (void *)kva(np), PAGE_SIZE);
					dpt[l] = ((unsigned long)np & PG_FRAME) |
					    (spt[l] & 0xfff);
				}
			}
		}
	}
	pmap_as_unlock();
	return (dst);
}

/*
 * Copy-on-write clone: parent and child point at the same frames, PG_COW set
 * and PG_RW cleared on both sides so the first write faults.  The parent's
 * PTEs are edited while it may run on another CPU, hence the pmap lock.
 * 写时复制克隆：父子共享帧，双方都置 PG_COW 清 PG_RW。父进程可能在别的核上
 * 跑，所以改它的 PTE 必须在 pmap 锁内。
 */
pmap_as_t
pmap_as_copy_cow(pmap_as_t src, unsigned *sharedp)
{
	pmap_as_t dst;
	volatile unsigned long *sl4, *dl4, *spdpt, *dpdpt;
	volatile unsigned long *spd, *dpd, *spt, *dpt;
	unsigned pa, shared = 0;
	int i, j, k, l;

	pmap_as_lock();
	dst = pmap_as_create();
	if (dst == 0) {
		pmap_as_unlock();
		if (sharedp != 0)
			*sharedp = 0;
		return (0);
	}
	sl4 = kva(src);
	dl4 = kva(dst);
	for (i = 0; i < USER_PML4_LIMIT; i++) {
		if ((sl4[i] & PG_V) == 0)
			continue;
		pa = page_alloc_zero();
		if (pa == 0)
			break;
		dpdpt = kva(pa);
		dl4[i] = ((unsigned long)pa & PG_FRAME) | PG_V | PG_RW | PG_U;
		spdpt = kva((unsigned)(sl4[i] & PG_FRAME));
		for (j = 0; j < USER_PDPT_LIMIT; j++) {
			if ((spdpt[j] & PG_V) == 0)
				continue;
			pa = page_alloc_zero();
			if (pa == 0)
				break;
			dpd = kva(pa);
			dpdpt[j] = ((unsigned long)pa & PG_FRAME) |
			    (spdpt[j] & 0xfff);
			spd = kva((unsigned)(spdpt[j] & PG_FRAME));
			for (k = 0; k < NENT; k++) {
				if ((spd[k] & PG_V) == 0)
					continue;
				pa = page_alloc_zero();
				if (pa == 0)
					continue;
				dpt = kva(pa);
				dpd[k] = ((unsigned long)pa & PG_FRAME) |
				    (spd[k] & 0xfff);
				spt = kva((unsigned)(spd[k] & PG_FRAME));
				for (l = 0; l < NENT; l++) {
					unsigned long e = spt[l];

					if ((e & PG_V) == 0) {
						dpt[l] = e;
						continue;
					}
					if ((e & PG_RW) != 0) {
						e = (e & ~PG_RW) | PG_COW;
						spt[l] = e;
					}
					dpt[l] = e;
					phy_page_ref_inc((unsigned)
					    (e & PG_FRAME));
					shared++;
				}
			}
		}
	}
	tlb_flush_all();
	pmap_as_unlock();
	if (sharedp != 0)
		*sharedp = shared;
	return (dst);
}

/*
 * Map `size` bytes of the current kernel map at a fixed VA.  The boot image
 * covers the low 1 GiB with 2 MiB PS entries, so a 4 KiB mapping inside such
 * a slot first splits the large page into a table of small pages.
 * 在当前内核映射中把一段物理内存映射到固定 VA。引导镜像用 2MB 大页覆盖低
 * 1GB，因此落在其中的 4KB 映射要先把大页拆成小页表。
 */
void
pmap_as_kern_map(unsigned long va, unsigned size, unsigned pa0)
{
	unsigned long cr3 = cpu_read_cr3() & PG_FRAME;
	volatile unsigned long *l4;
	unsigned off;

	if (cr3 == 0)
		return;
	l4 = kva((unsigned)cr3);
	for (off = 0; off < size; off += PAGE_SIZE) {
		unsigned long a = va + off;
		unsigned pa = pa0 + off;
		unsigned pdi = pd_index(a);
		volatile unsigned long *pdpt, *pd, *pt;
		unsigned ptpa;
		int k;

		pdpt = next_table(l4, pml4_index(a), 1);
		if (pdpt == 0)
			return;
		pd = next_table(pdpt, pdpt_index(a), 1);
		if (pd == 0)
			return;
		if ((pd[pdi] & PG_V) != 0 && (pd[pdi] & PG_PS) != 0) {
			unsigned long base = pd[pdi] & PG_FRAME;

			ptpa = page_alloc_zero();
			if (ptpa == 0)
				return;
			pt = kva(ptpa);
			for (k = 0; k < NENT; k++)
				pt[k] = (base + ((unsigned long)k << PGSHIFT)) |
				    ((pd[pdi] & 0xfff) & ~PG_PS);
			pd[pdi] = ((unsigned long)ptpa & PG_FRAME) |
			    PG_V | PG_RW;
		}
		if ((pd[pdi] & PG_V) == 0) {
			ptpa = page_alloc_zero();
			if (ptpa == 0)
				return;
			pd[pdi] = ((unsigned long)ptpa & PG_FRAME) |
			    PG_V | PG_RW;
		}
		pt = kva((unsigned)(pd[pdi] & PG_FRAME));
		pt[pt_index(a)] = ((unsigned long)pa & PG_FRAME) |
		    PG_V | PG_RW;
		invlpg(a);
	}
}

void
pmap_as_kern_clear(unsigned long va)
{
	unsigned long cr3 = cpu_read_cr3() & PG_FRAME;
	volatile unsigned long *l4, *pdpt, *pd, *pt;

	if (cr3 == 0)
		return;
	l4 = kva((unsigned)cr3);
	pdpt = next_table(l4, pml4_index(va), 0);
	if (pdpt == 0)
		return;
	pd = next_table(pdpt, pdpt_index(va), 0);
	if (pd == 0)
		return;
	if ((pd[pd_index(va)] & PG_PS) != 0)
		return;
	pt = next_table(pd, pd_index(va), 0);
	if (pt == 0)
		return;
	pt[pt_index(va)] = 0;
	invlpg(va);
}

unsigned
pmap_as_debug_pde(pmap_as_t as, unsigned idx, unsigned *presentp)
{
	volatile unsigned long *pml4;
	unsigned long val;
	int i, present = 0;

	preempt_disable();
	pml4 = kva(as);
	for (i = 0; i < USER_PML4_LIMIT; i++)
		if ((pml4[i] & PG_V) != 0)
			present++;
	val = pml4[idx & (USER_PML4_LIMIT - 1)];
	preempt_enable();
	if (presentp != 0)
		*presentp = present;
	return ((unsigned)val);
}

void
pmap_as_debug_dump(pmap_as_t as, unsigned pc, unsigned va, unsigned usp)
{
	volatile unsigned long *pml4, *pdpt, *pd;
	unsigned idx;
	int present = 0;

	(void)va;
	(void)usp;
	idx = pdpt_index(pc);
	preempt_disable();
	pml4 = kva(as);
	if ((pml4[0] & PG_V) != 0)
		present = 1;
	printf("  fault dump pml4 %08x cr3 %x present-pml4 %d\n",
	    as, (unsigned)cpu_read_cr3(), present);
	if ((pml4[0] & PG_V) != 0) {
		pdpt = kva((unsigned)(pml4[0] & PG_FRAME));
		printf("  pdpt[%x] %08x\n", idx, (unsigned)pdpt[idx]);
		if (idx < USER_PDPT_LIMIT && (pdpt[idx] & PG_V) != 0) {
			pd = kva((unsigned)(pdpt[idx] & PG_FRAME));
			printf("  pd[%x] %08x\n", pd_index(pc),
			    (unsigned)pd[pd_index(pc)]);
		}
	}
	preempt_enable();
}
