/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * pmap_as.c - MIPS32 user address-space manager.
 *
 * MIPS32 translates through the TLB, so this file keeps a two-level software
 * page table (root 1024 x leaf 1024, 4 KB pages) and loads the entry into a
 * TLB slot whenever a mapping changes.  The root physical address doubles as
 * the address-space id written to CP0 Context by hal_address_space_activate().
 * 中文：MIPS32 通过 TLB 转换，因此本文件维护两级软件页表（根 1024 × 叶 1024，
 * 4KB 页），映射变化时把表项装入 TLB 槽位。根物理地址同时作为地址空间标识，
 * 由 hal_address_space_activate() 写入 CP0 Context。
 */
#include <sys/param.h>
#include <sys/systm.h>
#include <sys/types.h>
#include <sys/mman.h>

#include <vm/vm.h>

#include <machine/pmap.h>
#include <machine/kva.h>

#include "arch/mips/tlb.h"
#include "sys/platform.h"
#include "sys/smp.h"
#include "sys/pmap_as.h"
#include "sys/phy_page.h"

#define	USER_ROOT_LIMIT	0x300		/* 0xC0000000 >> 22 */
#define	ROOT_ENTRIES	1024
#define	LEAF_ENTRIES	1024

/* Software PTE layout (matches machine/pte.h bit positions). */
#define	PTE_V		0x00000001u
#define	PTE_G		0x00000002u
#define	PTE_D		0x00000004u
#define	PTE_C		0x00000070u
#define	PTE_C_CACHED	0x00000030u
#define	PTE_PFN_SHIFT	7
#define	PTE_PFN_MASK	0x0fffff80u
#define	PTE_PA(e)	((((e) & PTE_PFN_MASK) >> PTE_PFN_SHIFT) << PGSHIFT)
#define	PTE_MAKE(pa, w) \
	(PTE_V | PTE_C_CACHED | (((pa) >> PGSHIFT) << PTE_PFN_SHIFT) | \
	 ((w) ? PTE_D : 0))

/* Software state in the five reserved bits. */
#define	PTE_COW		0x08000000u	/* bit 27 */
#define	PTE_ZCOMP	0x10000000u	/* bit 28 */

#define	ROOT_IDX(va)	(((unsigned)(va)) >> 22)
#define	LEAF_IDX(va)	((((unsigned)(va)) >> 12) & 0x3ff)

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

static unsigned *
kva(unsigned pa)
{

	return ((unsigned *)MACHINE_PA_TO_KVA(pa));
}

/*
 * Root page table for kernel-only mappings.  cpu_read_cr3() is 0 until the
 * first user address space exists, but generic code (page_ref_init, zcomp,
 * kstacks, buffers) needs kseg2 windows much earlier than that.  Allocate
 * the root lazily from the physical bump allocator.
 * 中文：内核专用根页表。第一个用户地址空间出现前 cpu_read_cr3() 为 0，而通用层
 * 在更早的 page_ref_init/zcomp/kstack/buffer 就要用 kseg2 窗口，因此按需从
 * 物理页分配器取根页表。
 */
static unsigned kern_root_pa;

static unsigned
kern_root(void)
{
	int i;

	if (kern_root_pa == 0) {
		kern_root_pa = phy_page_alloc();
		if (kern_root_pa == 0)
			return (0);
		for (i = 0; i < ROOT_ENTRIES; i++)
			kva(kern_root_pa)[i] = 0;
	}
	return (kern_root_pa);
}

static unsigned
asid_of(pmap_as_t as)
{

	return ((as >> PGSHIFT) & 0xff);
}

/*
 * Software mirror of the TLB, one entry per (VPN2, ASID).  MIPS maps a
 * 4 KB page pair per entry: VPN2 covers both the even and the odd page,
 * selected by EntryLo0/EntryLo1.  The previous code always wrote EntryLo0,
 * so every odd 4 KB page (for example the second page of the COW refcount
 * table at 0xC9001000) was unmapped even though the first one worked.
 * 中文：TLB 软件镜像，每个 (VPN2, ASID) 一条。MIPS 一条表项管一对 4KB 页：
 * EntryLo0 管偶页，EntryLo1 管奇页。旧代码只写 EntryLo0，导致每个奇页
 * （例如 0xC9001000）没有映射。
 */
#define	MIPS_TLB_ENTRIES	16	/* 24Kc: Config1.MMUSize */

static unsigned	tlb_vpn2[MIPS_TLB_ENTRIES];
static unsigned	tlb_lo0[MIPS_TLB_ENTRIES];
static unsigned	tlb_lo1[MIPS_TLB_ENTRIES];
static unsigned	tlb_asid[MIPS_TLB_ENTRIES];
static int	tlb_used[MIPS_TLB_ENTRIES];
static int	tlb_pinned[MIPS_TLB_ENTRIES];
static unsigned	tlb_nextslot;

/*
 * The COW refcount table is touched by every page allocation, so its TLB
 * entries must survive the later window mappings.  Without a TLB refill
 * handler the kernel has only 16 entries and round-robin replacement would
 * evict the refcount pages (observed as a store fault at 0xC9000448 while
 * page_alloc() was running).  Pin the table's window; the remaining slots
 * still rotate for the other KVA windows.
 * 中文：COW 引用计数表被每次页分配访问，其 TLB 表项必须活过后面的窗口映射。
 * 没有 refill 处理程序时只有 16 条表项，轮转替换会把它换出去（实测在
 * page_alloc() 里 store 到 0xC9000448 触发异常）。这里固定该窗口，其余槽位
 * 继续轮转。
 */
#define	TLB_PIN_START	KVA_PAGE_REF
#define	TLB_PIN_END	(KVA_PAGE_REF + 0x00200000u)

static int
tlb_is_pinned(unsigned vpn2)
{

	return (vpn2 >= TLB_PIN_START && vpn2 < TLB_PIN_END);
}

/* EntryLo: G(0) V(1) D(2) C(3..5) PFN(6..). */
static unsigned
entrylo(unsigned pa, int writable)
{

	return (((pa >> PGSHIFT) << 6) | PTE_C_CACHED |
	    (writable ? 0x4u : 0u) | 0x2u /* V */ | 0x1u /* G */);
}

static void
tlb_load(unsigned va, unsigned pa, int writable, unsigned asid)
{
	unsigned vpn2 = va & 0xffffe000u;
	unsigned lo = entrylo(pa, writable);
	unsigned hi;
	int i, slot = -1;

	asid &= 0xff;
	for (i = 0; i < MIPS_TLB_ENTRIES; i++)
		if (tlb_used[i] && tlb_vpn2[i] == vpn2 && tlb_asid[i] == asid) {
			slot = i;
			break;
		}
	if (slot < 0) {
		for (i = 0; i < MIPS_TLB_ENTRIES; i++)
			if (!tlb_used[i]) {
				slot = i;
				break;
			}
		if (slot < 0) {
			/* Evict only unpinned slots; fall back if every one is
			 * pinned (cannot happen with the current layout: 8 of the
			 * 16 entries belong to the 64 KB refcount table). */
			int tries;

			for (tries = 0; tries < MIPS_TLB_ENTRIES; tries++) {
				slot = (int)(tlb_nextslot++ % MIPS_TLB_ENTRIES);
				if (!tlb_pinned[slot])
					break;
			}
		}
		tlb_used[slot] = 1;
		tlb_vpn2[slot] = vpn2;
		tlb_asid[slot] = asid;
		tlb_pinned[slot] = tlb_is_pinned(vpn2);
		tlb_lo0[slot] = 0;
		tlb_lo1[slot] = 0;
	}
	if ((va >> 12) & 1)
		tlb_lo1[slot] = lo;
	else
		tlb_lo0[slot] = lo;
	hi = vpn2 | asid;
	__asm __volatile(
	    "mtc0 %0, $10\n\t"		/* EntryHi */
	    "mtc0 %1, $2\n\t"		/* EntryLo0 (even page) */
	    "mtc0 %2, $3\n\t"		/* EntryLo1 (odd page) */
	    "mtc0 %3, $0\n\t"		/* Index */
	    "nop\n\t"
	    "tlbwi\n\t"
	    "nop\n\t"
	    "ehb\n\t"
	    :: "r" (hi), "r" (tlb_lo0[slot]), "r" (tlb_lo1[slot]),
	       "r" ((unsigned)slot) : "memory");
}

int
pmap_as_supported(void)
{

	return (1);
}

pmap_as_t
pmap_as_create(void)
{
	unsigned as;
	int i;

	pmap_as_lock();
	as = phy_page_alloc();
	if (as == 0) {
		pmap_as_unlock();
		return (0);
	}
	for (i = 0; i < ROOT_ENTRIES; i++)
		kva(as)[i] = 0;
	pmap_as_unlock();
	return (as);
}

void
pmap_as_destroy(pmap_as_t as)
{
	unsigned *root;
	int i;

	if (as == 0)
		return;
	pmap_as_lock();
	root = kva(as);
	for (i = 0; i < USER_ROOT_LIMIT; i++) {
		if (root[i] != 0)
			phy_page_free(root[i] & PG_FRAME);
		root[i] = 0;
	}
	phy_page_free(as);
	pmap_as_unlock();
}

/* Return the leaf table for va, optionally allocating one. */
static unsigned *
leaf_for(pmap_as_t as, unsigned va, int create)
{
	unsigned *root = kva(as);
	unsigned idx = ROOT_IDX(va);
	unsigned pa;

	if (root[idx] != 0)
		return (kva(root[idx] & PG_FRAME));
	if (!create)
		return (0);
	pa = phy_page_alloc();
	if (pa == 0)
		return (0);
	{
		int i;

		for (i = 0; i < LEAF_ENTRIES; i++)
			kva(pa)[i] = 0;
	}
	root[idx] = pa;
	return (kva(pa));
}

int
pmap_as_map(pmap_as_t as, unsigned va, unsigned pa, int prot)
{
	unsigned *leaf;
	int w = (prot & PROT_WRITE) != 0;

	pmap_as_lock();
	leaf = leaf_for(as, va, 1);
	if (leaf == 0) {
		pmap_as_unlock();
		return (-1);
	}
	leaf[LEAF_IDX(va)] = PTE_MAKE(pa, w);
	tlb_load(va, pa, w, asid_of(as));
	pmap_as_unlock();
	return (0);
}

int
pmap_as_map_if_absent(pmap_as_t as, unsigned va, unsigned pa, int prot)
{
	unsigned *leaf;
	int w = (prot & PROT_WRITE) != 0;
	int installed = 0;

	pmap_as_lock();
	leaf = leaf_for(as, va, 1);
	if (leaf == 0) {
		pmap_as_unlock();
		return (0);
	}
	if ((leaf[LEAF_IDX(va)] & PTE_V) == 0) {
		leaf[LEAF_IDX(va)] = PTE_MAKE(pa, w);
		tlb_load(va, pa, w, asid_of(as));
		installed = 1;
	}
	pmap_as_unlock();
	return (installed);
}

int
pmap_as_replace(pmap_as_t as, unsigned va, unsigned pa, int prot)
{
	unsigned *leaf;
	int w = (prot & PROT_WRITE) != 0;

	pmap_as_lock();
	leaf = leaf_for(as, va, 0);
	if (leaf == 0) {
		pmap_as_unlock();
		return (-1);
	}
	leaf[LEAF_IDX(va)] = PTE_MAKE(pa, w);
	tlb_load(va, pa, w, asid_of(as));
	pmap_as_unlock();
	return (0);
}

void
pmap_as_unmap(pmap_as_t as, unsigned va)
{
	unsigned *leaf;

	pmap_as_lock();
	leaf = leaf_for(as, va, 0);
	if (leaf != 0) {
		leaf[LEAF_IDX(va)] = 0;
		mips_tlb_invalidate(va);
	}
	pmap_as_unlock();
}

static void
pte_view(unsigned e, struct pmap_pte *out)
{

	out->raw = e;
	out->pa = PTE_PA(e);
	out->present = (e & PTE_V) != 0;
	out->writable = out->present && (e & PTE_D) != 0;
	out->user = out->present;
	out->cow = (e & PTE_COW) != 0;
	out->zcomp = (e & PTE_ZCOMP) != 0;
}

int
pmap_as_lookup(pmap_as_t as, unsigned va, struct pmap_pte *out)
{
	unsigned *leaf;
	unsigned e;

	if (out == 0)
		return (0);
	out->pa = 0;
	out->raw = 0;
	out->present = out->writable = out->user = 0;
	out->cow = out->zcomp = 0;
	preempt_disable();
	leaf = leaf_for(as, va, 0);
	if (leaf == 0) {
		preempt_enable();
		return (0);
	}
	e = leaf[LEAF_IDX(va)];
	preempt_enable();
	pte_view(e, out);
	return (1);
}

int
pmap_as_next(pmap_as_t as, unsigned from, unsigned limit, unsigned *va,
    struct pmap_pte *out)
{
	unsigned a = from & ~(PAGE_SIZE - 1);
	unsigned *root, *leaf, e;

	while (a < limit && a < PMAP_AS_USER_LIMIT) {
		if (LEAF_IDX(a) == 0) {
			preempt_disable();
			root = kva(as);
			e = root[ROOT_IDX(a)];
			preempt_enable();
			if (e == 0) {
				a = (ROOT_IDX(a) + 1) << 22;
				continue;
			}
		}
		preempt_disable();
		leaf = leaf_for(as, a, 0);
		if (leaf == 0) {
			preempt_enable();
			a = (ROOT_IDX(a) + 1) << 22;
			continue;
		}
		e = leaf[LEAF_IDX(a)];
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
	unsigned *leaf;
	unsigned e;

	pmap_as_lock();
	leaf = leaf_for(as, va, 0);
	if (leaf != 0) {
		e = leaf[LEAF_IDX(va)];
		if ((e & PTE_V) != 0 && (e & PTE_D) != 0) {
			e &= ~PTE_D;
			e |= PTE_COW;
			leaf[LEAF_IDX(va)] = e;
			tlb_load(va, PTE_PA(e), 0, asid_of(as));
		}
	}
	pmap_as_unlock();
}

void
pmap_as_make_writable(pmap_as_t as, unsigned va)
{
	unsigned *leaf;
	unsigned e;

	pmap_as_lock();
	leaf = leaf_for(as, va, 0);
	if (leaf != 0) {
		e = leaf[LEAF_IDX(va)];
		if ((e & PTE_V) != 0) {
			e = (e & ~PTE_COW) | PTE_D;
			leaf[LEAF_IDX(va)] = e;
			tlb_load(va, PTE_PA(e), 1, asid_of(as));
		}
	}
	pmap_as_unlock();
}

void
pmap_as_set_compressed(pmap_as_t as, unsigned va, unsigned slot)
{
	unsigned *leaf;

	pmap_as_lock();
	leaf = leaf_for(as, va, 0);
	if (leaf != 0)
		leaf[LEAF_IDX(va)] = (slot << PGSHIFT) | PTE_ZCOMP;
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
	unsigned *sroot;
	int i, j;

	pmap_as_lock();
	dst = pmap_as_create();
	if (dst == 0) {
		pmap_as_unlock();
		return (0);
	}
	sroot = kva(src);
	for (i = 0; i < USER_ROOT_LIMIT; i++) {
		unsigned *sleaf, *dleaf;
		unsigned dpa;

		if (sroot[i] == 0)
			continue;
		sleaf = kva(sroot[i] & PG_FRAME);
		dpa = phy_page_alloc();
		if (dpa == 0)
			break;
		dleaf = kva(dpa);
		for (j = 0; j < LEAF_ENTRIES; j++) {
			unsigned e = sleaf[j];

			if ((e & PTE_V) == 0 || (e & PTE_ZCOMP) != 0) {
				dleaf[j] = e;
				continue;
			}
			{
				unsigned np = phy_page_alloc();

				if (np == 0)
					continue;
				bcopy(kva(PTE_PA(e)), kva(np), PAGE_SIZE);
				dleaf[j] = PTE_MAKE(np, (e & PTE_D) != 0);
			}
		}
		kva(dst)[i] = dpa;
	}
	pmap_as_unlock();
	return (dst);
}

pmap_as_t
pmap_as_copy_cow(pmap_as_t src, unsigned *sharedp)
{
	pmap_as_t dst;
	unsigned *sroot, *droot;
	unsigned shared = 0;
	int i, j;

	pmap_as_lock();
	dst = pmap_as_create();
	if (dst == 0) {
		pmap_as_unlock();
		return (0);
	}
	sroot = kva(src);
	droot = kva(dst);
	for (i = 0; i < USER_ROOT_LIMIT; i++) {
		unsigned *sleaf, *dleaf;
		unsigned dpa;

		if (sroot[i] == 0)
			continue;
		sleaf = kva(sroot[i] & PG_FRAME);
		dpa = phy_page_alloc();
		if (dpa == 0)
			break;
		dleaf = kva(dpa);
		for (j = 0; j < LEAF_ENTRIES; j++) {
			unsigned e = sleaf[j];

			if ((e & PTE_V) == 0 || (e & PTE_ZCOMP) != 0) {
				dleaf[j] = e;
				continue;
			}
			if ((e & PTE_D) != 0) {
				e = (e & ~PTE_D) | PTE_COW;
				sleaf[j] = e;
			}
			dleaf[j] = e;
			phy_page_ref_inc(PTE_PA(e));
			shared++;
		}
		droot[i] = dpa;
	}
	pmap_as_unlock();
	if (sharedp != 0)
		*sharedp = shared;
	return (dst);
}

void
pmap_as_kern_map(unsigned long va, unsigned size, unsigned pa0)
{
	unsigned root = kern_root();
	unsigned off;

	if (root == 0)
		return;
	for (off = 0; off < size; off += PAGE_SIZE) {
		unsigned *leaf = leaf_for(root, va + off, 1);

		if (leaf == 0)
			return;
		leaf[LEAF_IDX(va + off)] = PTE_MAKE(pa0 + off, 1);
		tlb_load(va + off, pa0 + off, 1, asid_of(root));
	}
}

/*
 * TLB refill, C half.  locore.s calls this from the 0x80000000 vector after
 * saving every caller-saved register; the software page tables live in kseg0
 * and stay reachable with EXL=1.  The port only has 16 TLB entries, while
 * the buffer cache alone maps 64 pages, so relying on preloaded entries was
 * hopeless; a miss now walks the same page table and reloads one entry.
 * 中文：TLB refill 的 C 半部。locore.s 从 0x80000000 向量保存全部调用者保存
 * 寄存器后调用它；软件页表在 kseg0，EXL=1 时仍可访问。24Kc 只有 16 条 TLB，
 * 仅缓冲缓存就要 64 页，靠预装不可行，缺页时按页表重装一条即可。
 */
void
mips_tlb_refill(unsigned va)
{
	unsigned root, *leaf, e;

	root = (va >= 0xc0000000u) ? kern_root() : cpu_read_cr3();
	if (root == 0)
		return;
	leaf = leaf_for(root, va, 0);
	if (leaf == 0)
		return;
	e = leaf[LEAF_IDX(va)];
	if ((e & PTE_V) == 0)
		return;
	tlb_load(va, PTE_PA(e), (e & PTE_D) != 0, asid_of(root));
	/* Map the sibling page too: one TLB entry covers an even/odd pair, and
	 * leaving the other half V=0 turns the next page into a TLB-invalid
	 * exception instead of a refill. */
	{
		unsigned sib = va ^ PAGE_SIZE;
		unsigned se = leaf[LEAF_IDX(sib)];

		if ((se & PTE_V) != 0)
			tlb_load(sib, PTE_PA(se), (se & PTE_D) != 0,
			    asid_of(root));
	}
}

/*
 * S542: software-page-table walk for the monitor's `map`/`pte` reporting.
 * The hardware TLB is only a cache and need not hold `va` when the report
 * runs, so answer from the page table that refill would consult.
 * 中文：给 monitor 的 map/pte 报告用的软件页表查询。硬件 TLB 只是缓存，报告时
 * 不一定还留着该 VA，所以从 refill 会查的软件页表里回答。
 */
unsigned
mips_pte_frame(unsigned va)
{
	unsigned root, *leaf, e;

	root = (va >= 0xc0000000u) ? kern_root() : cpu_read_cr3();
	if (root == 0)
		return (0);
	leaf = leaf_for(root, va, 0);
	if (leaf == 0)
		return (0);
	e = leaf[LEAF_IDX(va)];
	if ((e & PTE_V) == 0)
		return (0);
	return (PTE_PA(e) >> PGSHIFT);
}

/*
 * General exception entry: report EPC/Cause/BadVAddr on the raw Malta COM1
 * and halt.  Deliberately not printf(): this must work from any context.
 * 中文：通用异常入口：在裸 COM1 上打印 EPC/Cause/BadVAddr 后停机，故意不用
 * printf()，保证任意上下文都能出字。
 */
static void
mips_putc(char c)
{
	volatile unsigned char *uart = (volatile unsigned char *)0xb00003f8;
	int i;

	*uart = (unsigned char)c;
	for (i = 0; i < 2000; i++)
		;
}

static void
mips_puthex(unsigned v)
{
	int i;

	for (i = 28; i >= 0; i -= 4)
		mips_putc("0123456789abcdef"[(v >> i) & 0xf]);
}

void
mips_trap(unsigned epc, unsigned cause)
{
	unsigned bad;

	__asm __volatile("mfc0 %0, $8" : "=r" (bad));
	mips_putc('\n');
	mips_putc('E');
	mips_putc('X');
	mips_putc('C');
	mips_putc(' ');
	mips_putc('e');
	mips_putc('p');
	mips_putc('c');
	mips_putc('=');
	mips_puthex(epc);
	mips_putc(' ');
	mips_putc('c');
	mips_putc('a');
	mips_putc('u');
	mips_putc('s');
	mips_putc('e');
	mips_putc('=');
	mips_puthex(cause);
	mips_putc(' ');
	mips_putc('b');
	mips_putc('a');
	mips_putc('d');
	mips_putc('=');
	mips_puthex(bad);
	mips_putc('\n');
	for (;;)
		;
}

void
pmap_as_kern_clear(unsigned long va)
{
	unsigned root = kern_root();
	unsigned *rootp;
	unsigned *leaf;

	if (root == 0)
		return;
	rootp = kva(root);
	if (rootp[ROOT_IDX(va)] == 0)
		return;
	leaf = kva(rootp[ROOT_IDX(va)] & PG_FRAME);
	leaf[LEAF_IDX(va)] = 0;
	mips_tlb_invalidate(va);
}

unsigned
pmap_as_debug_pde(pmap_as_t as, unsigned idx, unsigned *presentp)
{
	unsigned *root;
	unsigned val;
	int i, present = 0;

	preempt_disable();
	root = kva(as);
	for (i = 0; i < USER_ROOT_LIMIT; i++)
		if (root[i] != 0)
			present++;
	val = root[idx & (USER_ROOT_LIMIT - 1)];
	preempt_enable();
	if (presentp != 0)
		*presentp = present;
	return (val);
}

void
pmap_as_debug_dump(pmap_as_t as, unsigned pc, unsigned va, unsigned usp)
{
	unsigned *root, *leaf;
	unsigned idx;
	int i, present = 0;

	(void)va;
	idx = ROOT_IDX(pc);
	preempt_disable();
	root = kva(as);
	for (i = 0; i < USER_ROOT_LIMIT; i++)
		if (root[i] != 0)
			present++;
	printf("  fault dump root %08x context %08x present-root %d root[%x] %08x\n",
	    as, cpu_read_cr3(), present, idx, root[idx]);
	if (root[idx] != 0) {
		leaf = kva(root[idx] & PG_FRAME);
		printf("  leaf[%x] %08x leaf[%x] %08x usp %x\n",
		    LEAF_IDX(pc), leaf[LEAF_IDX(pc)],
		    LEAF_IDX(pc - 0x1000), leaf[LEAF_IDX(pc - 0x1000)], usp);
	}
	preempt_enable();
}
