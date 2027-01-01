/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * pmap_as.c - i386 user address-space manager (the port side of
 * <sys/pmap_as.h>).
 *
 * This is the code that used to live in sys/usermode.c.  It is the i386
 * two-level page directory / page table manager for *user* address spaces:
 * each process owns one page directory, page tables are allocated on demand,
 * and page tables are edited through the per-CPU scratch windows because the
 * kernel can touch another address space without switching CR3.
 *
 * It is deliberately separate from the legacy isa/pmap.c: the userland path
 * never goes through pmap_enter()/pv_table (see S7.8.2 in RESUME-TASK.md:
 * pmap_enter's splimp()/splx() bracket and its malloc() are not safe here).
 * 中文：pmap_as.c——i386 用户地址空间管理器（<sys/pmap_as.h> 的端口侧实现）。
 * 代码原在 sys/usermode.c。它是用户地址空间的 i386 两级页目录/页表管理器：
 * 每个进程一个页目录，页表按需分配；页表经每 CPU 暂存窗口编辑，因此内核
 * 不必切 CR3 就能改别人的地址空间。它刻意不走 isa/pmap.c 的
 * pmap_enter()/pv_table（见 RESUME-TASK.md §7.8.2：pmap_enter 的
 * splimp()/splx() 与 malloc() 在用户态路径上不安全）。
 */
#include <sys/param.h>
#include <sys/systm.h>
#include <sys/types.h>
#include <sys/mman.h>

#include <vm/vm.h>

#include <machine/pmap.h>
#include <machine/kva.h>

#include "arch/i386/io.h"
#include "sys/platform.h"
#include "sys/smp.h"
#include "sys/pmap_as.h"
#include "sys/phy_page.h"

/* S557 诊断计数（定义在 vm/vm_page.c，解释见 sys/um_private.h）。本文件不
 * include <sys/um_private.h>，所以在这里单独声明。 */
extern unsigned page_diag_fault, page_diag_pt, page_diag_pt_free;

/*
 * User address space ends at 0xC0000000 (PDE 0x300).  Everything at or
 * above 0x300 is a kernel window shared into every user PD, so fork/exit
 * must neither copy nor free those PDEs.
 * 用户地址空间到 0xC0000000（PDE 0x300）为止；0x300 以上全是内核共享窗口，
 * fork/exit 都不能复制或释放。
 */
#define	USER_PDE_LIMIT		0x300

/* Software PTE bits (i386: the PG_FOD / unused-software positions). */
#define	PG_COW		0x00000200	/* software COW marker */
#define	PG_ZCOMP	0x00000400	/* not-present compressed-page entry */

/*
 * Per-CPU scratch windows.  Each CPU gets a group of 6 pages; only three are
 * used by this file (PD / PT / data page), the second triple is the alternate
 * pair needed to copy one page into another.
 * The base must stay clear of the device window and of every other fixed
 * kernel object in the same 4 MB SYSTEM page table - see the long S7.9.3 /
 * S420 note that used to sit in sys/usermode.c: an overlap here is silent
 * corruption, not a fault.
 * 每 CPU 暂存窗口：每组 6 页，本文件用前 3 页（页目录/页表/数据页），后 3 页
 * 是"同时映射两个页"时用的另一组。基址必须避开设备窗口以及同一 4MB 系统页表
 * 里的其它固定对象（原 S7.9.3/S420 的长注释在 usermode.c）：重叠只会静默踩坏。
 */
#define	SCRATCH_GRP	(6 * cpu_id())
#define	SCRATCH_PD	(KVA_SCRATCH_BASE + SCRATCH_GRP * 0x1000u)
#define	SCRATCH_PT	(KVA_SCRATCH_BASE + 0x1000u + SCRATCH_GRP * 0x1000u)
#define	SCRATCH_PAGE	(KVA_SCRATCH_BASE + 0x2000u + SCRATCH_GRP * 0x1000u)
#define	SCRATCH2_PD	(KVA_SCRATCH2_BASE + SCRATCH_GRP * 0x1000u)
#define	SCRATCH2_PT	(KVA_SCRATCH2_BASE + 0x1000u + SCRATCH_GRP * 0x1000u)
#define	SCRATCH2_PAGE	(KVA_SCRATCH2_BASE + 0x2000u + SCRATCH_GRP * 0x1000u)

/*
 * One global lock for every user page-table write.  It is recursive on the
 * owning CPU because pmap_as_create()/pmap_as_copy() allocate pages inside
 * the critical section and page_alloc() may re-enter reclaim, which walks
 * the very tables being edited.  Ordering: pmap -> page, pmap -> zcomp.
 * 用户页表写操作一把全局锁，对持有 CPU 可递归：建/拷地址空间在临界区内分配页，
 * page_alloc 可能重入回收并遍历正在改的页表。锁序：pmap -> page、pmap -> zcomp。
 */
static struct qspinlock	pmap_lock;
static volatile int	pmap_owner = -1;	/* cpu_id() of the holder */
static int		pmap_depth;		/* recursion depth (owner only) */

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

/*
 * The page-table windows are per CPU, not per thread: a thread switch between
 * "map the table" and "read the entry" would let the next thread repoint the
 * window.  Every read path keeps preemption off across both steps (the same
 * guarantee S7.8.5 added in usermode.c).
 * 窗口是每 CPU 而非每线程：切线程会重指窗口。所有读路径都在映射+读期间关抢占。
 */

/* Map pa read-write at a kernel scratch VA and return that VA. */
static void *
kmap_win(unsigned va, unsigned pa)
{

	if (pmap_kmap_fast((vm_offset_t)va, (vm_offset_t)pa) == 0)
		return ((void *)va);
	/*
	 * The covering page table was never installed (only possible before
	 * the boot-time window setup).  Fall back to the no-pv entry path,
	 * which reports the missing page table instead of faulting at 0.
	 */
	pmap_map_nopv((vm_offset_t)va, (vm_offset_t)pa,
	    (vm_offset_t)pa + PAGE_SIZE, VM_PROT_READ | VM_PROT_WRITE);
	return ((void *)va);
}

void *
pmap_as_kmap(unsigned pa)
{

	return (kmap_win(SCRATCH_PAGE, pa));
}

void *
pmap_as_kmap_alt(unsigned pa)
{

	return (kmap_win(SCRATCH2_PAGE, pa));
}

/*
 * Fill the translated view of one native entry.  `raw` is kept so the fault
 * dump can print exactly what the hardware sees.
 * 填写一条原生表项的翻译视图；raw 保留原生值，故障转储按原样打印。
 */
static void
pte_view(unsigned e, struct pmap_pte *out)
{

	out->raw = e;
	out->pa = e & PG_FRAME;
	out->present = (e & PG_V) != 0;
	out->writable = (e & PG_RW) != 0;
	out->user = (e & PG_u) != 0;
	out->cow = (e & PG_COW) != 0;
	out->zcomp = (e & PG_ZCOMP) != 0;
}

/* Return the page-table window for va's table, or NULL when the PDE is absent. */
static unsigned *
pt_for(unsigned pdpa, unsigned va, unsigned *ptpa_out)
{
	unsigned pdi = va >> 22;
	unsigned *pd = (unsigned *)kmap_win(SCRATCH_PD, pdpa);

	if ((pd[pdi] & PG_V) == 0)
		return (0);
	if (ptpa_out != 0)
		*ptpa_out = pd[pdi] & PG_FRAME;
	return ((unsigned *)kmap_win(SCRATCH_PT, pd[pdi] & PG_FRAME));
}

int
pmap_as_supported(void)
{

	return (1);
}

/*
 * Create a user page directory: allocate and zero a page, then share the
 * kernel high-half PDEs.  0x3f6 is the recursive PTD window, 0x3fb the S410
 * tables, 0x3ec the process table and 0x3f0..0x3f3 the stack pool; a user
 * directory without them faults on its first thread.
 * 建用户页目录：分配清零一页并共享内核高端 PDE。漏拷任何一个内核窗口，
 * 第一次创建用户线程就会缺页。
 */
pmap_as_t
pmap_as_create(void)
{
	unsigned pdpa;
	unsigned *pd;
	int i;

	pmap_as_lock();
	pdpa = phy_page_alloc();
	if (pdpa == 0) {
		pmap_as_unlock();
		return (0);
	}
	page_diag_pt++;			/* S557: 页目录 */
	pd = (unsigned *)kmap_win(SCRATCH_PD, pdpa);
	for (i = 0; i < (int)(PAGE_SIZE / 4); i++)
		pd[i] = 0;
	for (i = 0x3ea; i <= 0x3fd; i++)
		pd[i] = ((unsigned *)kernel_pmap->pm_pdir)[i];
	pmap_as_unlock();
	return (pdpa);
}

/*
 * Release the page tables and the page directory itself.  Data pages and
 * compression slots are the caller's business (it walks them first with
 * pmap_as_next); kernel PDEs are never touched.
 * 释放页表页与页目录本身。数据页与压缩槽由调用方处理（先用 pmap_as_next
 * 遍历）；内核 PDE 不碰。
 */
void
pmap_as_destroy(pmap_as_t as)
{
	unsigned *pd;
	int i;

	pmap_as_lock();
	pd = (unsigned *)kmap_win(SCRATCH_PD, as);
	for (i = 0; i < USER_PDE_LIMIT; i++) {
		if ((pd[i] & PG_V) == 0)
			continue;
		phy_page_free(pd[i] & PG_FRAME);
		page_diag_pt_free++;	/* S557 */
		pd[i] = 0;
	}
	phy_page_free(as);
	page_diag_pt_free++;		/* S557: 页目录本身 */
	pmap_as_unlock();
}

/*
 * Map one user page.  The caller passes the directory because after a
 * fork/exec SCRATCH_PD no longer points at the process being edited (that
 * bug silently unmapped the parent's heap).
 * 在指定页目录中映射一页。调用方传页目录：fork/exec 后 SCRATCH_PD 已不指向
 * 正在编辑的进程（那个 bug 曾静默解除父进程堆的映射）。
 */
int
pmap_as_map(pmap_as_t as, unsigned va, unsigned pa, int prot)
{
	unsigned pdi = va >> 22, pti = (va >> 12) & 0x3ff;
	unsigned *pd, *pt;
	unsigned ptframe;
	int i;

	pmap_as_lock();
	pd = (unsigned *)kmap_win(SCRATCH_PD, as);
	if ((pd[pdi] & PG_V) == 0) {
		ptframe = phy_page_alloc();
		if (ptframe == 0) {
			pmap_as_unlock();
			return (-1);
		}
		page_diag_pt++;		/* S557: 页表 */
		pt = (unsigned *)kmap_win(SCRATCH_PT, ptframe);
		for (i = 0; i < (int)(PAGE_SIZE / 4); i++)
			pt[i] = 0;
		pd[pdi] = ptframe | PG_V | PG_RW | PG_u;
	} else {
		ptframe = pd[pdi] & PG_FRAME;
		pt = (unsigned *)kmap_win(SCRATCH_PT, ptframe);
	}
	pt[pti] = pa | PG_V | PG_u |
	    ((prot & PROT_WRITE) ? PG_RW : 0);
	pmap_as_unlock();
	return (0);
}

/*
 * Install pa at va only when the PTE is still absent.  Two threads of one
 * process can fault on the same not-present page at the same time; with a
 * plain map the second writer would overwrite the first and leak a page.
 * Returns 1 when installed.
 * 仅在 PTE 仍 absent 时安装；并发缺页的败者返回 0 并释放自己的页。
 */
int
pmap_as_map_if_absent(pmap_as_t as, unsigned va, unsigned pa, int prot)
{
	unsigned pdi = va >> 22, pti = (va >> 12) & 0x3ff;
	unsigned *pd, *pt;
	unsigned ptframe;
	int i, installed = 0;

	pmap_as_lock();
	pd = (unsigned *)kmap_win(SCRATCH_PD, as);
	if ((pd[pdi] & PG_V) == 0) {
		ptframe = phy_page_alloc();
		if (ptframe == 0) {
			pmap_as_unlock();
			return (-1);
		}
		page_diag_pt++;		/* S557: 页表 */
		pt = (unsigned *)kmap_win(SCRATCH_PT, ptframe);
		for (i = 0; i < (int)(PAGE_SIZE / 4); i++)
			pt[i] = 0;
		pd[pdi] = ptframe | PG_V | PG_RW | PG_u;
	} else {
		pt = (unsigned *)kmap_win(SCRATCH_PT, pd[pdi] & PG_FRAME);
	}
	/* A compressed but not-present PTE still owns a zcomp slot.  It is
	 * not a free entry: the caller must go through zcomp_refault(). */
	if ((pt[pti] & (PG_V | PG_ZCOMP)) == 0) {
		pt[pti] = pa | PG_V | PG_u |
		    ((prot & PROT_WRITE) ? PG_RW : 0);
		installed = 1;
	}
	pmap_as_unlock();
	return (installed);
}

/* Overwrite an existing entry (COW privatisation, compression refill). */
int
pmap_as_replace(pmap_as_t as, unsigned va, unsigned pa, int prot)
{
	unsigned pdi = va >> 22, pti = (va >> 12) & 0x3ff;
	unsigned *pd, *pt;

	pmap_as_lock();
	pd = (unsigned *)kmap_win(SCRATCH_PD, as);
	if ((pd[pdi] & PG_V) == 0) {
		pmap_as_unlock();
		return (-1);
	}
	pt = (unsigned *)kmap_win(SCRATCH_PT, pd[pdi] & PG_FRAME);
	pt[pti] = pa | PG_V | PG_u |
	    ((prot & PROT_WRITE) ? PG_RW : 0);
	pmap_as_unlock();
	return (0);
}

void
pmap_as_unmap(pmap_as_t as, unsigned va)
{
	unsigned *pt;
	unsigned pti;

	pmap_as_lock();
	pt = pt_for(as, va, 0);
	if (pt != 0) {
		pti = (va >> 12) & 0x3ff;
		pt[pti] = 0;
		tlbflush();
	}
	pmap_as_unlock();
}

/*
 * Translate one entry.  Returns 1 when the covering page table exists (the
 * entry may still be absent), 0 when there is no page table.  Preemption is
 * off across the map+read so the window cannot be repointed in between.
 * 翻译一条表项：页表存在返回 1（表项本身可能 absent），无页表返回 0；
 * 映射+读期间关抢占，防止窗口被重指。
 */
int
pmap_as_lookup(pmap_as_t as, unsigned va, struct pmap_pte *out)
{
	unsigned pti = (va >> 12) & 0x3ff;
	unsigned *pt;
	unsigned e;

	if (out == 0)
		return (0);
	out->pa = 0;
	out->raw = 0;
	out->present = out->writable = out->user = 0;
	out->cow = out->zcomp = 0;
	preempt_disable();
	pt = pt_for(as, va, 0);
	if (pt == 0) {
		preempt_enable();
		return (0);
	}
	e = pt[pti];
	preempt_enable();
	pte_view(e, out);
	return (1);
}

/*
 * Walk to the next mapped entry at or after `from`.  "Mapped" includes
 * compressed entries, which are not hardware-present but still own a slot
 * that teardown must release.
 * 从 from 起找下一条已映射表项（含压缩项：硬件不 present，但拆卸时必须释放槽）。
 */
int
pmap_as_next(pmap_as_t as, unsigned from, unsigned limit, unsigned *va,
    struct pmap_pte *out)
{
	unsigned a = from & ~(PAGE_SIZE - 1);
	unsigned *pd, *pt, e;
	unsigned pdi, pti;

	while (a < limit) {
		pdi = a >> 22;
		pti = (a >> 12) & 0x3ff;
		preempt_disable();
		pd = (unsigned *)kmap_win(SCRATCH_PD, as);
		if ((pd[pdi] & PG_V) == 0) {
			preempt_enable();
			a = (((pdi + 1) << 22) - PAGE_SIZE) + PAGE_SIZE;
			continue;
		}
		pt = (unsigned *)kmap_win(SCRATCH_PT, pd[pdi] & PG_FRAME);
		e = pt[pti];
		preempt_enable();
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
	unsigned *pt;
	unsigned pti;

	pmap_as_lock();
	pt = pt_for(as, va, 0);
	if (pt != 0) {
		pti = (va >> 12) & 0x3ff;
		if (pt[pti] & PG_RW) {
			pt[pti] &= ~PG_RW;
			pt[pti] |= PG_COW;
		}
	}
	pmap_as_unlock();
}

void
pmap_as_make_writable(pmap_as_t as, unsigned va)
{
	unsigned *pt;
	unsigned pti;

	pmap_as_lock();
	pt = pt_for(as, va, 0);
	if (pt != 0) {
		pti = (va >> 12) & 0x3ff;
		pt[pti] = (pt[pti] & ~PG_COW) | PG_RW;
	}
	pmap_as_unlock();
}

void
pmap_as_set_compressed(pmap_as_t as, unsigned va, unsigned slot)
{
	unsigned *pt;
	unsigned pti;

	pmap_as_lock();
	pt = pt_for(as, va, 0);
	if (pt != 0) {
		pti = (va >> 12) & 0x3ff;
		pt[pti] = (slot << 12) | PG_ZCOMP | PG_u;
	}
	pmap_as_unlock();
}

/*
 * Deep copy of a user address space: new page directory, new page tables
 * and new pages with the same contents.  The kernel's high mappings are
 * shared, as usual.  The alternate scratch group is needed because source
 * and destination pages must be mapped at the same time.
 * 深拷贝：新页目录、新页表、逐页复制内容，内核高端映射共享；源与目标必须
 * 同时映射，所以用另一组暂存窗口。
 */
pmap_as_t
pmap_as_copy(pmap_as_t src)
{
	pmap_as_t dst;
	unsigned *spd, *dpd;
	int i, j;

	pmap_as_lock();
	dst = pmap_as_create();
	if (dst == 0) {
		pmap_as_unlock();
		return (0);
	}
	spd = (unsigned *)kmap_win(SCRATCH_PD, src);
	dpd = (unsigned *)kmap_win(SCRATCH2_PD, dst);
	for (i = 0; i < USER_PDE_LIMIT; i++) {
		unsigned *spt, *dpt;
		unsigned dptpa, sptpa;

		/*
		 * phy_page_alloc() below can re-enter reclaim, which remaps the
		 * per-CPU SCRATCH windows; re-point them at our two directories
		 * at the top of every 4 MB step instead of trusting the pointer
		 * cached by the previous iteration.
		 * 下面的 phy_page_alloc() 可能重入回收并重指每 CPU 暂存窗口；
		 * 每个 4MB 步进都重新指向这两个页目录，不信任上一轮缓存的指针。
		 */
		spd = (unsigned *)kmap_win(SCRATCH_PD, src);
		dpd = (unsigned *)kmap_win(SCRATCH2_PD, dst);
		if ((spd[i] & PG_V) == 0)
			continue;
		sptpa = spd[i] & PG_FRAME;
		dptpa = phy_page_alloc();
		if (dptpa == 0) {
			pmap_as_unlock();
			return (0);
		}
		page_diag_pt++;		/* S557: 深拷贝页表 */
		spt = (unsigned *)kmap_win(SCRATCH_PT, sptpa);
		dpt = (unsigned *)kmap_win(SCRATCH2_PT, dptpa);
		for (j = 0; j < (int)(PAGE_SIZE / 4); j++)
			dpt[j] = 0;
		for (j = 0; j < (int)(PAGE_SIZE / 4); j++) {
			unsigned spa, dpa;
			char *s, *d;

			if ((spt[j] & PG_V) == 0)
				continue;
			spa = spt[j] & PG_FRAME;
			dpa = phy_page_alloc();
			if (dpa == 0) {
				pmap_as_unlock();
				return (0);
			}
			page_diag_fault++;	/* S557: 深拷贝数据页 */
			/* reclaim may have repointed SCRATCH_PT: re-map the
			 * source table before reading its next entry */
			spt = (unsigned *)kmap_win(SCRATCH_PT, sptpa);
			s = (char *)kmap_win(SCRATCH_PAGE, spa);
			d = (char *)kmap_win(SCRATCH2_PAGE, dpa);
			bcopy(s, d, PAGE_SIZE);
			dpt[j] = dpa | (spt[j] & 0xfff);
		}
		dpd[i] = dptpa | (spd[i] & 0xfff);
	}
	pmap_as_unlock();
	return (dst);
}

/*
 * Copy-on-write clone: parent and child point at the same frames, PG_COW is
 * set and PG_RW cleared so the first write faults.  This *writes the
 * parent's PTEs* while the parent may be running on another CPU, so the
 * whole walk and the refcount bump happen under the pmap lock; a concurrent
 * parent fault then sees either a writable page or a COW one.
 * 写时复制克隆：父子共享帧、置 PG_COW 清 PG_RW。这里会**改父进程的 PTE**，而
 * 父进程可能在别的核上跑，所以整趟遍历与引用计数自增都在 pmap 锁内。
 */
pmap_as_t
pmap_as_copy_cow(pmap_as_t src, unsigned *sharedp)
{
	pmap_as_t dst;
	unsigned *spd, *dpd;
	unsigned shared = 0;
	int i, j;

	pmap_as_lock();
	dst = pmap_as_create();
	spd = (unsigned *)kmap_win(SCRATCH_PD, src);
	dpd = (unsigned *)kmap_win(SCRATCH2_PD, dst);
	for (i = 0; i < USER_PDE_LIMIT; i++) {
		unsigned *spt, *dpt;
		unsigned dptpa;

		/* reclaim during phy_page_alloc() may repoint the scratch
		 * windows: re-point them at our directories each step */
		spd = (unsigned *)kmap_win(SCRATCH_PD, src);
		dpd = (unsigned *)kmap_win(SCRATCH2_PD, dst);
		if ((spd[i] & PG_V) == 0)
			continue;
		dptpa = phy_page_alloc();
		if (dptpa == 0) {
			pmap_as_unlock();
			return (0);	/* partial dst AS and pins are quarantined */
		}
		page_diag_pt++;		/* S557: COW 克隆页表 */
		spt = (unsigned *)kmap_win(SCRATCH_PT, spd[i] & PG_FRAME);
		dpt = (unsigned *)kmap_win(SCRATCH2_PT, dptpa);
		for (j = 0; j < (int)(PAGE_SIZE / 4); j++)
			dpt[j] = 0;
		for (j = 0; j < (int)(PAGE_SIZE / 4); j++) {
			unsigned pa;

			if ((spt[j] & PG_V) == 0)
				continue;
			pa = spt[j] & PG_FRAME;
			if (spt[j] & PG_RW) {
				spt[j] &= ~PG_RW;
				spt[j] |= PG_COW;
			}
			dpt[j] = spt[j];
			phy_page_ref_inc(pa);
			shared++;
		}
		dpd[i] = dptpa | (spd[i] & 0xfff);
	}
	pmap_as_unlock();
	if (sharedp != 0)
		*sharedp = shared;
	return (dst);
}

/*
 * Map `size` bytes of contiguous physical memory at a fixed kernel VA.  The
 * kernel map above KERNBASE is the identity window VA = PA + KERNBASE, but
 * these tables need a *fixed* VA, so each page is mapped explicitly.  A new
 * 4 MB window must be opened before anything is mapped into it: locore only
 * identity-maps 12 MB above KERNBASE and pmap_enter()/pmap_pte() do not
 * build page tables on demand (S410 died on exactly that).
 * 把一段连续物理内存映射到固定内核 VA。locore 只恒等映射 KERNBASE 以上 12MB，
 * 而 pmap_* 不按需建页表，所以进入新的 4MB 窗口前必须先显式开窗（S410 就死在
 * 这里）。
 */
void
pmap_as_kern_map(unsigned long va, unsigned size, unsigned pa0)
{
	unsigned i, pdi;
	unsigned *pd;
	unsigned ptpa, *pt;
	int k;

	for (i = 0; i < size; i += PAGE_SIZE) {
		if (((va + i) & ((4u * 1024 * 1024) - 1)) == 0) {
			pdi = (va + i) >> 22;
			pd = (unsigned *)kernel_pmap->pm_pdir;
			if (pdi < 1024 && (pd[pdi] & PG_V) == 0) {
				ptpa = phy_page_alloc();
				pt = (unsigned *)kmap_win(SCRATCH_PT, ptpa);
				for (k = 0; k < (int)(PAGE_SIZE / 4); k++)
					pt[k] = 0;
				/* supervisor-only: user directories copy this
				 * PDE but the PTEs installed here are
				 * supervisor as well. */
				pd[pdi] = ptpa | PG_V | PG_RW;
			}
		}
		pmap_map((vm_offset_t)(va + i), (vm_offset_t)(pa0 + i),
		    (vm_offset_t)(pa0 + i + PAGE_SIZE),
		    VM_PROT_READ | VM_PROT_WRITE);
	}
}

/*
 * Drop one kernel-window mapping (TMPFS_VA style).  This clears the PTE
 * directly, which leaves the pv_table entry pmap_map() registered for
 * (kernel_pmap, va) in place.  Routing this through pmap_remove() was tried
 * and reverted: aiotest failures went from ~17-30% to ~69% in a 200-round
 * soak (RESUME-TASK.md 7.8.5).  Do not "fix" this without measuring.
 * 直接清内核窗口 PTE，会留下 pmap_map() 登记的 pv 项。改走 pmap_remove()
 * 试过并撤回（aiotest 失败率 17-30% -> 69%），没有测量前不要再"顺手修"。
 */
void
pmap_as_kern_clear(unsigned long va)
{
	struct pte *pte;

	pte = pmap_pte(kernel_pmap, (vm_offset_t)va);
	if (pte != 0)
		*(int *)pte = 0;
	tlbflush();
}

/*
 * Mark an existing kernel window as uncached (PCD|PWT) for MMIO device
 * registers.  The PTE is shared by every user page directory because
 * pmap_as_create() copies the kernel PDEs, so setting the bits on the
 * kernel_pmap entry is enough.
 */
void
pmap_as_kern_set_uncached(unsigned long va, unsigned size)
{
	unsigned i;
	struct pte *pte;

	for (i = 0; i < size; i += PAGE_SIZE) {
		pte = pmap_pte(kernel_pmap, (vm_offset_t)(va + i));
		if (pte != 0)
			*(unsigned *)pte |= 0x18u;	/* PWT|PCD */
	}
	tlbflush();
}

unsigned
pmap_as_debug_pde(pmap_as_t as, unsigned idx, unsigned *presentp)
{
	unsigned *pd;
	unsigned val;
	int i, present = 0;

	preempt_disable();
	pd = (unsigned *)kmap_win(SCRATCH_PD, as);
	for (i = 0; i < USER_PDE_LIMIT; i++)
		if ((pd[i] & PG_V) != 0)
			present++;
	val = pd[idx & (USER_PDE_LIMIT - 1)];
	preempt_enable();
	*presentp = present;
	return (val);
}

void
pmap_as_debug_dump(pmap_as_t as, unsigned eip, unsigned va, unsigned usp)
{
	unsigned *pd;
	unsigned pdi;
	int i, present = 0;

	(void)va;
	/*
	 * Which directory are we looking at?  "no page table" for the stack
	 * top means the directory lost its user entries (or the cached pd
	 * points somewhere else).  0x20 is the exec image, 0x2f8..0x2ff the
	 * stack; 0 is normally absent, so listing 0 read as "empty".
	 * 看的是哪个页目录？连栈顶都没有页表说明目录丢了用户项。0x20 是映像，
	 * 0x2f8..0x2ff 是栈；0 本来就该缺，列 0 会被误读成"空目录"。
	 */
	pdi = (eip >> 22) & (USER_PDE_LIMIT - 1);
	preempt_disable();
	pd = (unsigned *)kmap_win(SCRATCH_PD, as);
	for (i = 0; i < USER_PDE_LIMIT; i++)
		if ((pd[i] & PG_V) != 0)
			present++;
	printf("  fault dump pd %08x cr3 %08x present-pde %d pde[20] %08x "
	    "pde[2ff] %08x pde[eip %x] %08x\n",
	    as, hal_address_space_current(), present, pd[0x20],
	    pd[0x2ff], pdi, pd[pdi]);
	printf("  fault dump pde-present:");
	{
		int n = 0;

		for (i = 0; i < USER_PDE_LIMIT && n < 12; i++)
			if ((pd[i] & PG_V) != 0) {
				printf(" %x=%08x", i, pd[i]);
				n++;
			}
	}
	printf("\n");
	preempt_enable();
	(void)usp;
}
