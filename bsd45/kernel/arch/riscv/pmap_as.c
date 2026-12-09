/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * pmap_as.c - RISC-V (RV32, Sv32) user address-space manager.
 *
 * Sv32 has two levels of 1024 32-bit entries.  The port runs the kernel
 * identity-mapped at 0x81000000 with paging off, so every new root starts as
 * an identity map: the low device windows (CLINT/PLIC/UART) and the RAM range
 * 0x80000000..0xBFFFFFFF are installed as 4 MiB megapage leaves.  A user
 * mapping inside one of those slots splits it into a 4 KiB page table; slots
 * that stay leaves are kernel-only and are never reported as user mappings.
 * 中文：RV32/Sv32 用户地址空间管理器。Sv32 两级、每级 1024 个 32 位项。本端口
 * 内核在 0x81000000 恒等映射、启动时分页关闭，所以每个新根先建恒等映射：低端
 * 设备窗口（CLINT/PLIC/UART）与 0x80000000..0xBFFFFFFF 的 RAM 用 4MB 大页叶子
 * 装好。用户映射落进这些槽时先把大页拆成 4KB 页表；仍是大页的槽只属于内核，
 * 永远不会被当作 user 映射报告。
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

extern unsigned	cpu_read_cr3(void);

#define	NENT		1024
#define	USER_ROOT_LIMIT	0x300		/* VA < 0xC0000000 */

/* Sv32 PTE bits (machine/pte.h). */
#define	PTE_V		0x001u
#define	PTE_R		0x002u
#define	PTE_W		0x004u
#define	PTE_X		0x008u
#define	PTE_U		0x010u
#define	PTE_G		0x020u
#define	PTE_A		0x040u
#define	PTE_D		0x080u
#define	PTE_RWX		(PTE_R | PTE_W | PTE_X)
#define	PTE_FRAME	0xFFFFF000u

/* Software state in the two RSW bits (bits 9:8). */
#define	PTE_COW		0x100u
#define	PTE_ZCOMP	0x200u

/* Identity-mapped slots every root must carry (see the header comment). */
#define	IDX_CLINT	0x08		/* 0x02000000 */
#define	IDX_PLIC	0x30		/* 0x0C000000 */
#define	IDX_UART	0x40		/* 0x10000000 */
#define	IDX_RAM_FIRST	0x200		/* 0x80000000 */
#define	IDX_RAM_LAST	0x2FF		/* 0xBFFFFFFF */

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

/* The kernel is identity mapped, so a physical address is its own KVA. */
static volatile unsigned *
kva(unsigned pa)
{

	return ((volatile unsigned *)pa);
}

static void
sfence(void)
{

	__asm __volatile("sfence.vma zero, zero" ::: "memory");
}

static unsigned
page_alloc_zero(void)
{
	unsigned pa;
	volatile unsigned *p;
	int i;

	pa = phy_page_alloc();
	if (pa == 0)
		return (0);
	p = kva(pa);
	for (i = 0; i < NENT; i++)
		p[i] = 0;
	return (pa);
}

static int
pte_is_table(unsigned e)
{

	return ((e & PTE_V) != 0 && (e & PTE_RWX) == 0);
}

static int
pte_is_leaf(unsigned e)
{

	return ((e & PTE_V) != 0 && (e & PTE_RWX) != 0);
}

/*
 * Turn the identity megapage in root[idx] into a 4 KiB page table.  Returns
 * the table's physical address, or 0 when the page cannot be allocated.
 * 把 root[idx] 的恒等大页拆成 4KB 页表，返回页表物理地址。
 */
static unsigned
split_megapage(volatile unsigned *root, unsigned idx)
{
	unsigned e = root[idx];
	unsigned base = e & PTE_FRAME;
	unsigned flags = e & 0xff;
	unsigned pa;
	volatile unsigned *pt;
	int i;

	pa = page_alloc_zero();
	if (pa == 0)
		return (0);
	pt = kva(pa);
	for (i = 0; i < NENT; i++)
		pt[i] = (base + ((unsigned)i << PGSHIFT)) | flags;
	root[idx] = (pa & PTE_FRAME) | PTE_V;
	return (pa);
}

/* Return the leaf page table covering va, optionally splitting/allocating. */
static volatile unsigned *
leaf_for(pmap_as_t as, unsigned va, int create)
{
	volatile unsigned *root = kva(as);
	unsigned idx = sv32_index1(va);
	unsigned e = root[idx];

	if (pte_is_table(e))
		return (kva(e & PTE_FRAME));
	if (!create)
		return (0);
	if (pte_is_leaf(e)) {
		unsigned pa = split_megapage(root, idx);

		return (pa != 0 ? kva(pa) : 0);
	}
	{
		unsigned pa = page_alloc_zero();

		if (pa == 0)
			return (0);
		root[idx] = (pa & PTE_FRAME) | PTE_V;
		return (kva(pa));
	}
}

static void
pte_view(unsigned e, struct pmap_pte *out)
{

	out->raw = e;
	out->pa = e & PTE_FRAME;
	out->present = (e & PTE_V) != 0;
	out->writable = (e & PTE_W) != 0;
	out->user = (e & PTE_U) != 0;
	out->cow = (e & PTE_COW) != 0;
	out->zcomp = (e & PTE_ZCOMP) != 0;
}

int
pmap_as_supported(void)
{

	return (1);
}

/*
 * Create an address space: a zeroed root carrying the kernel identity map, so
 * switching satp to it keeps the kernel, its page tables and the devices
 * reachable.
 * 建地址空间：清零根页表并装好内核恒等映射，切 satp 后内核、页表与设备仍然可达。
 */
pmap_as_t
pmap_as_create(void)
{
	pmap_as_t as;
	volatile unsigned *root;
	unsigned i;

	pmap_as_lock();
	as = page_alloc_zero();
	if (as == 0) {
		pmap_as_unlock();
		return (0);
	}
	root = kva(as);
	for (i = 0; i < NENT; i++) {
		if (i == IDX_CLINT || i == IDX_PLIC || i == IDX_UART ||
		    (i >= IDX_RAM_FIRST && i <= IDX_RAM_LAST))
			root[i] = (i << 22) | PTE_V | PTE_RWX | PTE_A | PTE_D;
	}
	pmap_as_unlock();
	return (as);
}

void
pmap_as_destroy(pmap_as_t as)
{
	volatile unsigned *root;
	int i;

	if (as == 0)
		return;
	pmap_as_lock();
	root = kva(as);
	for (i = 0; i < NENT; i++) {
		unsigned e = root[i];

		/* Only split (user) slots own a page table. */
		if (pte_is_table(e))
			phy_page_free(e & PTE_FRAME);
		root[i] = 0;
	}
	phy_page_free(as);
	pmap_as_unlock();
}

int
pmap_as_map(pmap_as_t as, unsigned va, unsigned pa, int prot)
{
	volatile unsigned *pt;
	unsigned flags;

	pmap_as_lock();
	pt = leaf_for(as, va, 1);
	if (pt == 0) {
		pmap_as_unlock();
		return (-1);
	}
	flags = PTE_V | PTE_R | PTE_X | PTE_U | PTE_A | PTE_D;
	if (prot & PROT_WRITE)
		flags |= PTE_W;
	pt[sv32_index0(va)] = (pa & PTE_FRAME) | flags;
	sfence();
	pmap_as_unlock();
	return (0);
}

int
pmap_as_map_if_absent(pmap_as_t as, unsigned va, unsigned pa, int prot)
{
	volatile unsigned *pt;
	unsigned flags;
	int installed = 0;

	pmap_as_lock();
	pt = leaf_for(as, va, 1);
	if (pt == 0) {
		pmap_as_unlock();
		return (0);
	}
	if ((pt[sv32_index0(va)] & PTE_V) == 0) {
		flags = PTE_V | PTE_R | PTE_X | PTE_U | PTE_A | PTE_D;
		if (prot & PROT_WRITE)
			flags |= PTE_W;
		pt[sv32_index0(va)] = (pa & PTE_FRAME) | flags;
		sfence();
		installed = 1;
	}
	pmap_as_unlock();
	return (installed);
}

int
pmap_as_replace(pmap_as_t as, unsigned va, unsigned pa, int prot)
{
	volatile unsigned *pt;
	unsigned flags;

	pmap_as_lock();
	pt = leaf_for(as, va, 0);
	if (pt == 0) {
		pmap_as_unlock();
		return (-1);
	}
	flags = PTE_V | PTE_R | PTE_X | PTE_U | PTE_A | PTE_D;
	if (prot & PROT_WRITE)
		flags |= PTE_W;
	pt[sv32_index0(va)] = (pa & PTE_FRAME) | flags;
	sfence();
	pmap_as_unlock();
	return (0);
}

void
pmap_as_unmap(pmap_as_t as, unsigned va)
{
	volatile unsigned *pt;

	pmap_as_lock();
	pt = leaf_for(as, va, 0);
	if (pt != 0) {
		pt[sv32_index0(va)] = 0;
		sfence();
	}
	pmap_as_unlock();
}

int
pmap_as_lookup(pmap_as_t as, unsigned va, struct pmap_pte *out)
{
	volatile unsigned *pt;
	unsigned e;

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
	e = pt[sv32_index0(va)];
	preempt_enable();
	pte_view(e, out);
	return (1);
}

int
pmap_as_next(pmap_as_t as, unsigned from, unsigned limit, unsigned *va,
    struct pmap_pte *out)
{
	unsigned a = from & ~(PAGE_SIZE - 1);
	volatile unsigned *root, *pt;
	unsigned e;

	while (a < limit && a < PMAP_AS_USER_LIMIT) {
		if (sv32_index0(a) == 0) {
			preempt_disable();
			root = kva(as);
			e = root[sv32_index1(a)];
			preempt_enable();
			if (!pte_is_table(e)) {
				/* kernel megapage or absent slot: skip 4 MiB */
				a = (sv32_index1(a) + 1) << 22;
				continue;
			}
		}
		preempt_disable();
		pt = leaf_for(as, a, 0);
		if (pt == 0) {
			preempt_enable();
			a = (sv32_index1(a) + 1) << 22;
			continue;
		}
		e = pt[sv32_index0(a)];
		preempt_enable();
		if ((e & (PTE_V | PTE_ZCOMP)) != 0) {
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
	volatile unsigned *pt;
	unsigned e;

	pmap_as_lock();
	pt = leaf_for(as, va, 0);
	if (pt != 0) {
		e = pt[sv32_index0(va)];
		if ((e & PTE_V) != 0 && (e & PTE_W) != 0)
			pt[sv32_index0(va)] = (e & ~PTE_W) | PTE_COW;
		sfence();
	}
	pmap_as_unlock();
}

void
pmap_as_make_writable(pmap_as_t as, unsigned va)
{
	volatile unsigned *pt;
	unsigned e;

	pmap_as_lock();
	pt = leaf_for(as, va, 0);
	if (pt != 0) {
		e = pt[sv32_index0(va)];
		if ((e & PTE_V) != 0)
			pt[sv32_index0(va)] = (e & ~PTE_COW) | PTE_W;
		sfence();
	}
	pmap_as_unlock();
}

void
pmap_as_set_compressed(pmap_as_t as, unsigned va, unsigned slot)
{
	volatile unsigned *pt;

	pmap_as_lock();
	pt = leaf_for(as, va, 0);
	if (pt != 0) {
		pt[sv32_index0(va)] = (slot << PGSHIFT) | PTE_ZCOMP | PTE_U;
		sfence();
	}
	pmap_as_unlock();
}

void *
pmap_as_kmap(unsigned pa)
{

	return ((void *)pa);
}

void *
pmap_as_kmap_alt(unsigned pa)
{

	return ((void *)pa);
}

pmap_as_t
pmap_as_copy(pmap_as_t src)
{
	pmap_as_t dst;
	volatile unsigned *sroot, *droot, *spt, *dpt;
	unsigned pa;
	int i, j;

	pmap_as_lock();
	dst = pmap_as_create();
	if (dst == 0) {
		pmap_as_unlock();
		return (0);
	}
	sroot = kva(src);
	droot = kva(dst);
	for (i = 0; i < NENT; i++) {
		if (!pte_is_table(sroot[i]))
			continue;
		pa = page_alloc_zero();
		if (pa == 0)
			break;
		dpt = kva(pa);
		droot[i] = (pa & PTE_FRAME) | PTE_V;
		spt = kva(sroot[i] & PTE_FRAME);
		for (j = 0; j < NENT; j++) {
			unsigned np;

			if ((spt[j] & PTE_V) == 0)
				continue;
			np = page_alloc_zero();
			if (np == 0)
				continue;
			bcopy((void *)kva(spt[j] & PTE_FRAME), (void *)kva(np),
			    PAGE_SIZE);
			dpt[j] = (np & PTE_FRAME) | (spt[j] & 0xfff);
		}
	}
	sfence();
	pmap_as_unlock();
	return (dst);
}

pmap_as_t
pmap_as_copy_cow(pmap_as_t src, unsigned *sharedp)
{
	pmap_as_t dst;
	volatile unsigned *sroot, *droot, *spt, *dpt;
	unsigned pa, shared = 0;
	int i, j;

	pmap_as_lock();
	dst = pmap_as_create();
	if (dst == 0) {
		pmap_as_unlock();
		if (sharedp != 0)
			*sharedp = 0;
		return (0);
	}
	sroot = kva(src);
	droot = kva(dst);
	for (i = 0; i < NENT; i++) {
		if (!pte_is_table(sroot[i]))
			continue;
		pa = page_alloc_zero();
		if (pa == 0)
			break;
		dpt = kva(pa);
		droot[i] = (pa & PTE_FRAME) | PTE_V;
		spt = kva(sroot[i] & PTE_FRAME);
		for (j = 0; j < NENT; j++) {
			unsigned e = spt[j];

			if ((e & PTE_V) == 0) {
				dpt[j] = e;
				continue;
			}
			if ((e & PTE_W) != 0) {
				e = (e & ~PTE_W) | PTE_COW;
				spt[j] = e;
			}
			dpt[j] = e;
			phy_page_ref_inc(e & PTE_FRAME);
			shared++;
		}
	}
	sfence();
	pmap_as_unlock();
	if (sharedp != 0)
		*sharedp = shared;
	return (dst);
}

/*
 * Map `size` bytes of contiguous physical memory at a fixed kernel VA in the
 * current root, splitting identity megapages when needed.
 * 在当前根的固定内核 VA 映射一段连续物理内存，必要时拆恒等大页。
 */
void
pmap_as_kern_map(unsigned long va, unsigned size, unsigned pa0)
{
	unsigned root = cpu_read_cr3() & 0x3fffff;
	unsigned off;

	if (root == 0)
		return;
	for (off = 0; off < size; off += PAGE_SIZE) {
		volatile unsigned *pt;

		pt = leaf_for(root << PGSHIFT, va + off, 1);
		if (pt == 0)
			return;
		pt[sv32_index0(va + off)] = ((pa0 + off) & PTE_FRAME) |
		    PTE_V | PTE_R | PTE_W | PTE_X | PTE_A | PTE_D;
	}
	sfence();
}

void
pmap_as_kern_clear(unsigned long va)
{
	unsigned root = cpu_read_cr3() & 0x3fffff;
	volatile unsigned *pt;

	if (root == 0)
		return;
	pt = leaf_for(root << PGSHIFT, va, 0);
	if (pt == 0)
		return;
	pt[sv32_index0(va)] = 0;
	sfence();
}

unsigned
pmap_as_debug_pde(pmap_as_t as, unsigned idx, unsigned *presentp)
{
	volatile unsigned *root;
	unsigned val;
	int i, present = 0;

	preempt_disable();
	root = kva(as);
	for (i = 0; i < NENT; i++)
		if (pte_is_table(root[i]))
			present++;
	val = root[idx & (NENT - 1)];
	preempt_enable();
	if (presentp != 0)
		*presentp = present;
	return (val);
}

void
pmap_as_debug_dump(pmap_as_t as, unsigned pc, unsigned va, unsigned usp)
{
	volatile unsigned *root, *pt;
	unsigned idx;
	int i, present = 0;

	(void)va;
	(void)usp;
	idx = sv32_index1(pc);
	preempt_disable();
	root = kva(as);
	for (i = 0; i < NENT; i++)
		if (pte_is_table(root[i]))
			present++;
	printf("  fault dump root %08x satp %08x present-table %d root[%x] %08x\n",
	    as, cpu_read_cr3(), present, idx, root[idx]);
	if (pte_is_table(root[idx])) {
		pt = kva(root[idx] & PTE_FRAME);
		printf("  pte[%x] %08x\n", sv32_index0(pc),
		    pt[sv32_index0(pc)]);
	}
	preempt_enable();
}
