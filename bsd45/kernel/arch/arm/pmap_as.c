/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * pmap_as.c - ARMv7-A user address-space manager.
 *
 * Short-descriptor translation: every address space is rooted at a 16 KB L1
 * table; user addresses (below PMAP_AS_USER_LIMIT) use 4 KB small pages in
 * on-demand L2 tables, the kernel half of the L1 is copied from the live
 * TTBR0 so every process keeps the kernel windows.
 * 中文：ARMv7-A 短描述符地址空间管理。每个地址空间以 16KB L1 表为根；用户
 * 地址（低于 PMAP_AS_USER_LIMIT）走按需分配的 L2 表与 4KB 小页，L1 的内核
 * 半区从当前 TTBR0 复制，保证每个进程都有内核窗口。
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

#define	USER_L1_LIMIT	0xC00		/* 3 GiB: above this is kernel */
#define	L1_ENTRIES	4096
#define	L1_BYTES	(16 * 1024)
#define	L1_PAGES	4

/* Real short-descriptor bits (the struct pte is only a common view). */
#define	L1_TYPE		2u
#define	L1_PT_TYPE	1u
#define	L2_SMALL_TYPE	2u
#define	L1_SECT_MASK	0xfff00000u
#define	L1_PT_MASK	0xfffffc00u
#define	L2_PAGE_MASK	0xfffff000u

#define	AP_KERNEL	1u		/* privileged RW */
#define	AP_USER_RO	2u		/* privileged RW, user RO */
#define	AP_USER_RW	3u		/* privileged RW, user RW */

#define	L1_SECT(pa, ap) \
	(((pa) & L1_SECT_MASK) | ((ap) << 10) | (3u << 2) | L1_TYPE)
#define	L1_TABLE(pa) \
	(((pa) & L1_PT_MASK) | L1_PT_TYPE)
#define	L2_PAGE(pa, ap) \
	(((pa) & L2_PAGE_MASK) | ((ap) << 4) | (3u << 2) | L2_SMALL_TYPE)

/* Software state kept in otherwise reserved small-page bits. */
#define	PG_COW		0x00000080u	/* bit 7 */
#define	PG_ZCOMP	0x00000100u	/* bit 8 */

#define	L1_IDX(va)	(((unsigned)(va)) >> 20)
#define	L2_IDX(va)	(((unsigned)(va)) >> 12 & 0xff)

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

static unsigned
ttbr0_read(void)
{
	unsigned v;

	__asm volatile("mrc p15, 0, %0, c2, c0, 0" : "=r" (v));
	return (v);
}

static void
arm_tlb_flush(void)
{
	unsigned zero = 0;

	__asm volatile("mcr p15, 0, %0, c8, c7, 0" :: "r" (zero) : "memory");
	__asm volatile("dsb" ::: "memory");
	__asm volatile("isb" ::: "memory");
}

static unsigned *
kva(unsigned pa)
{

	return ((unsigned *)MACHINE_PA_TO_KVA(pa));
}

/*
 * Allocate a 16 KB L1 table.  TTBR0 requires 16 KB alignment, i.e. four
 * physically contiguous pages; the boot allocator hands pages out in order,
 * but verify instead of trusting it.
 * 分配 16KB L1 表。TTBR0 要求 16KB 对齐，即四个物理连续页；引导分配器按序
 * 发页，但这里仍做校验而不是盲信。
 */
static unsigned
l1_alloc(void)
{
	unsigned p[L1_PAGES];
	int i;

	for (i = 0; i < L1_PAGES; i++) {
		p[i] = phy_page_alloc();
		if (p[i] == 0)
			goto fail;
		if (i != 0 && p[i] != p[0] + i * PAGE_SIZE)
			goto fail;
	}
	for (i = 0; i < L1_BYTES / 4; i++)
		kva(p[0])[i] = 0;
	return (p[0]);

fail:
	while (--i >= 0)
		phy_page_free(p[i]);
	return (0);
}

static void
l1_free(unsigned pa)
{
	int i;

	for (i = 0; i < L1_PAGES; i++)
		phy_page_free(pa + i * PAGE_SIZE);
}

/* Return the L2 table for va, optionally allocating one. */
static unsigned *
l2_for(pmap_as_t as, unsigned va, int create)
{
	unsigned *l1 = kva(as);
	unsigned idx = L1_IDX(va);
	unsigned e = l1[idx];
	unsigned pa;

	if ((e & 3u) == L1_PT_TYPE)
		return (kva(e & L1_PT_MASK));
	if (!create)
		return (0);
	pa = phy_page_alloc();
	if (pa == 0)
		return (0);
	{
		int i;

		for (i = 0; i < (int)(PAGE_SIZE / 4); i++)
			kva(pa)[i] = 0;
	}
	l1[idx] = L1_TABLE(pa);
	return (kva(pa));
}

int
pmap_as_supported(void)
{

	return (1);
}

pmap_as_t
pmap_as_create(void)
{
	unsigned as, cur;
	unsigned *l1, *kl1;
	int i;

	pmap_as_lock();
	as = l1_alloc();
	if (as == 0) {
		pmap_as_unlock();
		return (0);
	}
	cur = ttbr0_read() & L1_PT_MASK;
	if (cur != 0) {
		l1 = kva(as);
		kl1 = kva(cur);
		for (i = USER_L1_LIMIT; i < L1_ENTRIES; i++)
			l1[i] = kl1[i];
	}
	pmap_as_unlock();
	return (as);
}

void
pmap_as_destroy(pmap_as_t as)
{
	unsigned *l1;
	int i;

	if (as == 0)
		return;
	pmap_as_lock();
	l1 = kva(as);
	for (i = 0; i < USER_L1_LIMIT; i++) {
		if ((l1[i] & 3u) == L1_PT_TYPE)
			phy_page_free(l1[i] & L1_PT_MASK);
		l1[i] = 0;
	}
	l1_free(as);
	pmap_as_unlock();
}

int
pmap_as_map(pmap_as_t as, unsigned va, unsigned pa, int prot)
{
	unsigned *l2;
	unsigned ap;

	pmap_as_lock();
	l2 = l2_for(as, va, 1);
	if (l2 == 0) {
		pmap_as_unlock();
		return (-1);
	}
	ap = (prot & PROT_WRITE) ? AP_USER_RW : AP_USER_RO;
	l2[L2_IDX(va)] = L2_PAGE(pa, ap);
	arm_tlb_flush();
	pmap_as_unlock();
	return (0);
}

int
pmap_as_map_if_absent(pmap_as_t as, unsigned va, unsigned pa, int prot)
{
	unsigned *l2;
	unsigned ap;
	int installed = 0;

	pmap_as_lock();
	l2 = l2_for(as, va, 1);
	if (l2 == 0) {
		pmap_as_unlock();
		return (0);
	}
	if ((l2[L2_IDX(va)] & 3u) == 0) {
		ap = (prot & PROT_WRITE) ? AP_USER_RW : AP_USER_RO;
		l2[L2_IDX(va)] = L2_PAGE(pa, ap);
		arm_tlb_flush();
		installed = 1;
	}
	pmap_as_unlock();
	return (installed);
}

int
pmap_as_replace(pmap_as_t as, unsigned va, unsigned pa, int prot)
{
	unsigned *l2;
	unsigned ap;

	pmap_as_lock();
	l2 = l2_for(as, va, 0);
	if (l2 == 0) {
		pmap_as_unlock();
		return (-1);
	}
	ap = (prot & PROT_WRITE) ? AP_USER_RW : AP_USER_RO;
	l2[L2_IDX(va)] = L2_PAGE(pa, ap);
	arm_tlb_flush();
	pmap_as_unlock();
	return (0);
}

void
pmap_as_unmap(pmap_as_t as, unsigned va)
{
	unsigned *l2;

	pmap_as_lock();
	l2 = l2_for(as, va, 0);
	if (l2 != 0) {
		l2[L2_IDX(va)] = 0;
		arm_tlb_flush();
	}
	pmap_as_unlock();
}

static void
pte_view(unsigned e, struct pmap_pte *out)
{

	out->raw = e;
	out->pa = e & L2_PAGE_MASK;
	out->present = (e & 3u) == L2_SMALL_TYPE;
	out->writable = out->present &&
	    (((e >> 4) & 3u) == AP_USER_RW);
	out->user = out->present;
	out->cow = (e & PG_COW) != 0;
	out->zcomp = (e & PG_ZCOMP) != 0;
}

int
pmap_as_lookup(pmap_as_t as, unsigned va, struct pmap_pte *out)
{
	unsigned *l2;
	unsigned e;

	if (out == 0)
		return (0);
	out->pa = 0;
	out->raw = 0;
	out->present = out->writable = out->user = 0;
	out->cow = out->zcomp = 0;
	preempt_disable();
	l2 = l2_for(as, va, 0);
	if (l2 == 0) {
		preempt_enable();
		return (0);
	}
	e = l2[L2_IDX(va)];
	preempt_enable();
	pte_view(e, out);
	return (1);
}

int
pmap_as_next(pmap_as_t as, unsigned from, unsigned limit, unsigned *va,
    struct pmap_pte *out)
{
	unsigned a = from & ~(PAGE_SIZE - 1);
	unsigned *l1, *l2, e;

	while (a < limit && a < PMAP_AS_USER_LIMIT) {
		if (L2_IDX(a) == 0) {
			preempt_disable();
			l1 = kva(as);
			e = l1[L1_IDX(a)];
			preempt_enable();
			if ((e & 3u) != L1_PT_TYPE) {
				a = (L1_IDX(a) + 1) << 20;
				continue;
			}
		}
		preempt_disable();
		l2 = l2_for(as, a, 0);
		if (l2 == 0) {
			preempt_enable();
			a = (L1_IDX(a) + 1) << 20;
			continue;
		}
		e = l2[L2_IDX(a)];
		preempt_enable();
		if ((e & 3u) == L2_SMALL_TYPE || (e & PG_ZCOMP) != 0) {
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
	unsigned *l2;
	unsigned e;

	pmap_as_lock();
	l2 = l2_for(as, va, 0);
	if (l2 != 0) {
		e = l2[L2_IDX(va)];
		if ((e & 3u) == L2_SMALL_TYPE && ((e >> 4) & 3u) == AP_USER_RW)
			l2[L2_IDX(va)] = (e & ~(3u << 4)) |
			    (AP_USER_RO << 4) | PG_COW;
		arm_tlb_flush();
	}
	pmap_as_unlock();
}

void
pmap_as_make_writable(pmap_as_t as, unsigned va)
{
	unsigned *l2;
	unsigned e;

	pmap_as_lock();
	l2 = l2_for(as, va, 0);
	if (l2 != 0) {
		e = l2[L2_IDX(va)];
		if ((e & 3u) == L2_SMALL_TYPE)
			l2[L2_IDX(va)] = (e & ~(3u << 4) & ~PG_COW) |
			    (AP_USER_RW << 4);
		arm_tlb_flush();
	}
	pmap_as_unlock();
}

void
pmap_as_set_compressed(pmap_as_t as, unsigned va, unsigned slot)
{
	unsigned *l2;

	pmap_as_lock();
	l2 = l2_for(as, va, 0);
	if (l2 != 0)
		l2[L2_IDX(va)] = (slot << 12) | PG_ZCOMP | L2_SMALL_TYPE;
	pmap_as_unlock();
}

void *
pmap_as_kmap(unsigned pa)
{

	return ((void *)kva(pa));
}

void *
pmap_as_kmap_alt(unsigned pa)
{

	return ((void *)kva(pa));
}

pmap_as_t
pmap_as_copy(pmap_as_t src)
{
	pmap_as_t dst;
	unsigned *sl1;
	int i, j;

	pmap_as_lock();
	dst = pmap_as_create();
	if (dst == 0) {
		pmap_as_unlock();
		return (0);
	}
	sl1 = kva(src);
	for (i = 0; i < USER_L1_LIMIT; i++) {
		unsigned *sl2, *dl2;
		unsigned dpa;

		if ((sl1[i] & 3u) != L1_PT_TYPE)
			continue;
		sl2 = kva(sl1[i] & L1_PT_MASK);
		dpa = phy_page_alloc();
		if (dpa == 0) {
			pmap_as_unlock();
			return (dst);
		}
		dl2 = kva(dpa);
		for (j = 0; j < (int)(PAGE_SIZE / 4); j++)
			dl2[j] = 0;
		for (j = 0; j < (int)(PAGE_SIZE / 4); j++) {
			unsigned e = sl2[j];

			if ((e & 3u) != L2_SMALL_TYPE || (e & PG_ZCOMP) != 0)
				continue;
			{
				unsigned np = phy_page_alloc();

				if (np == 0)
					continue;
				bcopy(kva(e & L2_PAGE_MASK), kva(np),
				    PAGE_SIZE);
				dl2[j] = (e & ~L2_PAGE_MASK) | np;
			}
		}
		kva(dst)[i] = L1_TABLE(dpa);
	}
	pmap_as_unlock();
	return (dst);
}

pmap_as_t
pmap_as_copy_cow(pmap_as_t src, unsigned *sharedp)
{
	pmap_as_t dst;
	unsigned *sl1, *dl1;
	unsigned shared = 0;
	int i, j;

	pmap_as_lock();
	dst = pmap_as_create();
	if (dst == 0) {
		pmap_as_unlock();
		return (0);
	}
	sl1 = kva(src);
	dl1 = kva(dst);
	for (i = 0; i < USER_L1_LIMIT; i++) {
		unsigned *sl2, *dl2;
		unsigned dpa;

		if ((sl1[i] & 3u) != L1_PT_TYPE)
			continue;
		sl2 = kva(sl1[i] & L1_PT_MASK);
		dpa = phy_page_alloc();
		if (dpa == 0)
			break;
		dl2 = kva(dpa);
		for (j = 0; j < (int)(PAGE_SIZE / 4); j++) {
			unsigned e = sl2[j];

			if ((e & 3u) != L2_SMALL_TYPE || (e & PG_ZCOMP) != 0) {
				dl2[j] = e;
				continue;
			}
			if (((e >> 4) & 3u) == AP_USER_RW) {
				e = (e & ~(3u << 4)) | (AP_USER_RO << 4) |
				    PG_COW;
				sl2[j] = e;
			}
			dl2[j] = e;
			phy_page_ref_inc(e & L2_PAGE_MASK);
			shared++;
		}
		dl1[i] = L1_TABLE(dpa);
	}
	arm_tlb_flush();
	pmap_as_unlock();
	if (sharedp != 0)
		*sharedp = shared;
	return (dst);
}

void
pmap_as_kern_map(unsigned long va, unsigned size, unsigned pa0)
{
	unsigned off;

	for (off = 0; off < size; off += PAGE_SIZE) {
		unsigned root = ttbr0_read() & L1_PT_MASK;
		unsigned idx = L1_IDX(va + off);
		unsigned *l1;

		if (root == 0)
			return;
		l1 = kva(root);
		if ((l1[idx] & 3u) != L1_PT_TYPE) {
			unsigned pa = phy_page_alloc();
			int i;

			if (pa == 0)
				return;
			for (i = 0; i < (int)(PAGE_SIZE / 4); i++)
				kva(pa)[i] = 0;
			l1[idx] = L1_TABLE(pa);
		}
		kva(l1[idx] & L1_PT_MASK)[L2_IDX(va + off)] =
		    L2_PAGE(pa0 + off, AP_KERNEL);
	}
	arm_tlb_flush();
}

void
pmap_as_kern_clear(unsigned long va)
{
	unsigned root = ttbr0_read() & L1_PT_MASK;
	unsigned *l1, *l2;
	unsigned e;

	if (root == 0)
		return;
	l1 = kva(root);
	e = l1[L1_IDX(va)];
	if ((e & 3u) != L1_PT_TYPE)
		return;
	l2 = kva(e & L1_PT_MASK);
	l2[L2_IDX(va)] = 0;
	arm_tlb_flush();
}

unsigned
pmap_as_debug_pde(pmap_as_t as, unsigned idx, unsigned *presentp)
{
	unsigned *l1;
	unsigned val;
	int i, present = 0;

	preempt_disable();
	l1 = kva(as);
	for (i = 0; i < USER_L1_LIMIT; i++)
		if ((l1[i] & 3u) != 0)
			present++;
	val = l1[idx & (USER_L1_LIMIT - 1)];
	preempt_enable();
	if (presentp != 0)
		*presentp = present;
	return (val);
}

void
pmap_as_debug_dump(pmap_as_t as, unsigned pc, unsigned va, unsigned usp)
{
	unsigned *l1, *l2;
	unsigned idx;
	int i, present = 0;

	(void)va; (void)usp;
	idx = L1_IDX(pc);
	preempt_disable();
	l1 = kva(as);
	for (i = 0; i < USER_L1_LIMIT; i++)
		if ((l1[i] & 3u) != 0)
			present++;
	printf("  fault dump l1 %08x ttbr0 %08x present-l1 %d l1[%x] %08x\n",
	    as, ttbr0_read(), present, idx, l1[idx]);
	if ((l1[idx] & 3u) == L1_PT_TYPE) {
		l2 = kva(l1[idx] & L1_PT_MASK);
		printf("  l2[%x] %08x l2[%x] %08x\n", L2_IDX(pc),
		    l2[L2_IDX(pc)], L2_IDX(pc - 0x1000),
		    l2[L2_IDX(pc - 0x1000)]);
	}
	preempt_enable();
}
