/*
 * vm_mmap.c - split out of kernel/sys/usermode.c (S534).
 * 由 usermode.c 按 4.5BSD 模块拆分，逻辑与拆分前逐行等价。
 */
#include <sys/um_private.h>
#include "sys/ipi.h"

/* Set to 1 to re-enable the per-mmap/per-fault diagnostic flood on serial. */
int	bsd45_dbg_verbose = 0;

/*
 * mmap(addr, len, prot, flags, fd): returns the user address or -errno.
 */
/* 中文：mmap 核心实现：校验参数与文件描述符，确定映射起始地址并登记一个 VMA；页面在首次访问时才分配 */
/* EN: mmap core: validate arguments and fd, choose the mapping start address and register a
 * VMA; pages are allocated lazily on first touch
 */
int
do_mmap(unsigned addr, unsigned len, int prot, int flags, int fd)
{
	struct kvma *v;
	struct vnode *vp = 0;
	unsigned vid = 0, start;
	int share = flags & (MAP_SHARED | MAP_PRIVATE);
	int file = (flags & MAP_ANON) == 0;

	if ((addr >= 0x49040000u && addr < 0x49070000u) ||
	    (addr == 0 && len >= 0x10000u && len <= 0x40000u)) {
		static int ent_log;
		if (bsd45_dbg_verbose && ent_log++ < 64)
			printf("mmap: entry addr=%x len=%x prot=%x flags=%x\n",
			    addr, len, prot, flags);
	}
	if (len == 0 || len > MMAP_MAXLEN)
		return (-EINVAL);
	len = (len + PAGE_SIZE - 1) & ~(PAGE_SIZE - 1);
	if (share == 0 || share == (MAP_SHARED | MAP_PRIVATE))
		return (-EINVAL);
	if ((flags & MAP_FIXED) && (addr & (PAGE_SIZE - 1)))
		return (-EINVAL);
	if (file) {
		if (fd < 0 || fd >= NFD || !cur->uk_fds[fd].used ||
		    cur->uk_fds[fd].vp == 0 ||
		    cur->uk_fds[fd].vp->type != VREG)
			return (-EBADF);
		vp = cur->uk_fds[fd].vp;
		if (share == MAP_SHARED && vp->ops->write == 0 && prot &
		    PROT_WRITE)
			return (-EROFS);
		vn_ref(vp);
		vid = pagecache_key(vp);
	}
	if (flags & MAP_FIXED) {
		start = addr;
		if (start < mmap_base || start + len > mmap_limit) {
			if (vp)
				vn_put(vp);
			return (-EINVAL);
		}
		/*
		 * S576-20: PAL's VirtualAlloc() reserves an anonymous arena
		 * with mmap(..., PROT_NONE) and then COMMITs a subrange with
		 * mmap(MAP_FIXED, PROT_READ|PROT_WRITE) over it (this kernel's
		 * mprotect() is a no-op).  Treat a MAP_FIXED anonymous map
		 * that is fully covered by an existing anonymous VMA as a
		 * protection update of that VMA instead of rejecting it with
		 * EINVAL; otherwise every VirtualAlloc fails (STATUS_NO_MEMORY,
		 * the guest saw exit status 23 = 0x17 low byte of 0xC0000017).
		 */
		if (!file && !(flags & MAP_SHARED)) {
			struct kvma *ov = vma_find(cur, start);
			static int fx_log;
			if (bsd45_dbg_verbose && fx_log++ < 32)
				printf("mmap: fixed anon start=%x len=%x prot=%x ov=%x\n",
				    start, len, prot,
				    ov != 0 ? ov->start : 0u);

			if (ov != 0 && ov->vp == 0 &&
			    start + len <= ov->start + ov->len) {
				unsigned a;
				static int fupd_log;

				if (bsd45_dbg_verbose && fupd_log++ < 24)
					printf("mmap: fixed update %x len=%x prot=%x (vma %x+%x)\n",
					    start, len, prot, ov->start,
					    ov->len);
				ov->prot = prot;
				/*
				 * S577: pages already touched while the VMA
				 * was PROT_NONE were installed read-only;
				 * the commit only updated ov->prot, so the
				 * next write faulted on a present ro PTE
				 * (SIGSEGV at 0x49050f53).  Apply the new
				 * write permission to existing private PTEs
				 * as well and reload CR3.
				 */
				for (a = start; a < start + len;
				    a += PAGE_SIZE) {
					struct pmap_pte op;

					if (!pmap_as_lookup(cur->uk_pd, a,
					    &op))
						continue;
					if (op.present && !op.cow &&
					    !op.writable &&
					    (prot & PROT_WRITE))
						pmap_as_make_writable(
						    cur->uk_pd, a);
				}
				if (hal_address_space_current() ==
				    cur->uk_pd)
					hal_address_space_activate(
					    cur->uk_pd);
				return ((int)start);
			}
		}
		if (vma_overlaps(cur, start, len)) {
			if (vp)
				vn_put(vp);
			return (-EINVAL);
		}
	} else if (addr != 0) {
		/*
		 * S577: honour the non-MAP_FIXED hint when it is supplied.
		 * PAL's ReserveAlignedMemory() (64 KB handle-table segments)
		 * passes an explicit address and treats any other returned
		 * address as failure, munmapping it and scanning on.  The old
		 * code ignored the hint and always bumped uk_p_mmap_base; each
		 * rejected attempt still advanced that cursor (munmap does not
		 * roll it back), so the scan burned the whole mmap window with
		 * phantom mappings and filled every VMA slot.  If the hint is
		 * outside the window or already occupied, fail instead of
		 * relocating - the caller asked for that exact address.
		 */
		start = addr & ~(PAGE_SIZE - 1);
		if (start < mmap_base || start + len > mmap_limit ||
		    vma_overlaps(cur, start, len)) {
			if (vp)
				vn_put(vp);
			return (-ENOMEM);
		}
	} else {
		/*
		 * S577: skip over any hinted mapping that sits ahead of the
		 * bump cursor so anonymous allocations cannot collide with
		 * them.
		 */
		start = (cur->uk_p_mmap_base + PAGE_SIZE - 1) &
		    ~(PAGE_SIZE - 1);
		for (;;) {
			unsigned jump = 0;
			int i;

			for (i = 0; i < NMAP; i++) {
				struct kvma *ov = &cur->uk_p_vma[i];

				if (!ov->used)
					continue;
				if (start < ov->start + ov->len &&
				    ov->start < start + len &&
				    ov->start + ov->len > jump)
					jump = ov->start + ov->len;
			}
			if (jump == 0)
				break;
			start = (jump + PAGE_SIZE - 1) & ~(PAGE_SIZE - 1);
		}
		if (start + len > mmap_limit) {
			static int enomem_log;
			if (bsd45_dbg_verbose && enomem_log++ < 8)
				printf("mmap: ENOMEM limit start=%x len=%x base=%x limit=%x\n",
				    start, len, mmap_base, mmap_limit);
			if (vp)
				vn_put(vp);
			return (-ENOMEM);
		}
	}
	v = vma_alloc(cur);
	if (v == 0) {
		static int vma_log;
		if (bsd45_dbg_verbose && vma_log++ < 8)
			printf("mmap: ENOMEM vma slots len=%x\n", len);
		if (vp)
			vn_put(vp);
		return (-ENOMEM);
	}
	/*
	 * Pages are populated on the first fault by mmap_fault(), not here:
	 * mmap only records the VMA so a large mapping costs no memory until
	 * it is touched (os.md mechanism 3, demand paging).
	 * 页面在首次访问时由 mmap_fault() 填充；mmap 只记录 VMA，大映射在
	 * 未触碰前不占物理页（os.md 机制 3，按需分页）。
	 */
	bzero(v, sizeof(*v));
	v->used = 1;
	v->start = start;
	v->len = len;
	v->off = 0;
	v->vid = vid;
	v->vp = vp;
	v->prot = prot;
	v->flags = flags;
	if (start + len > cur->uk_p_mmap_base)
		cur->uk_p_mmap_base = start + len;
	return ((int)start);
}


/*
 * S574: record ownership while clearing PTEs, then drop the physical/cache
 * pins only after every other active CPU completed its TLB flush.  A failed
 * barrier intentionally leaks the recorded pins: the PTE is already gone,
 * so retrying the walk could not reconstruct them, and putting them anyway
 * risks reusing a page that still has a stale remote translation.
 */
#define VMA_UNMAP_BATCH	32

struct unmap_release {
	unsigned pa;
	unsigned vid;
	unsigned pindex;
	unsigned shared;
};

struct unmap_batch {
	unsigned n;
	struct unmap_release r[VMA_UNMAP_BATCH];
};

static void
unmap_batch_flush(struct unmap_batch *b)
{
	unsigned i;
	int unsafe;

	if (b->n == 0)
		return;
	unsafe = ipi_tlb_sync_all(50);
	for (i = 0; i < b->n; i++) {
		if (unsafe) {
			page_diag_tlb_pin++;
			continue;
		}
		if (b->r[i].shared)
			pagecache_unref_key(b->r[i].vid, b->r[i].pindex);
		else
			page_put(b->r[i].pa);
	}
	b->n = 0;
}

static void
vma_unmap_page(unsigned pd, struct kvma *v, unsigned va,
    struct unmap_batch *b)
{
	struct pmap_pte pte;
	unsigned pindex;
	struct unmap_release *r;

	if (!pmap_as_lookup(pd, va, &pte))
		return;
	if (!pte.present && !pte.zcomp)
		return;
	pindex = v->off / PAGE_SIZE + (va - v->start) / PAGE_SIZE;
	pmap_as_unmap(pd, va);
	if (pte.zcomp) {
		/* Not hardware-present: no stale TLB translation to wait for. */
		zcomp_free_slot(pte.pa >> 12);
		return;
	}
	r = &b->r[b->n++];
	r->pa = pte.pa;
	r->vid = v->vid;
	r->pindex = pindex;
	r->shared = (v->vp != 0 && (v->flags & MAP_SHARED));
	if (b->n == VMA_UNMAP_BATCH)
		unmap_batch_flush(b);
}

/* 中文：munmap 核心：找到起始地址处的 VMA，逐页解除映射；共享页释放页缓存引用，私有页释放物理页，并收缩或清空 VMA */
/* EN: munmap core: find the VMA at addr, unmap pages; shared pages drop page-cache references,
 * private pages are freed, then shrink or clear the VMA
 */
int
do_munmap(unsigned addr, unsigned len)
{
	struct kvma *v = vma_find(cur, addr);
	struct unmap_batch b;
	unsigned i;

	if (v == 0 || addr != v->start)
		return (-EINVAL);
	if (len == 0 || len > v->len)
		len = v->len;
	len = (len + PAGE_SIZE - 1) & ~(PAGE_SIZE - 1);
	b.n = 0;
	for (i = 0; i < len; i += PAGE_SIZE)
		vma_unmap_page(cur->uk_pd, v, addr + i, &b);
	unmap_batch_flush(&b);
	if (len >= v->len) {
		if (v->vp)
			vn_put(v->vp);
		bzero(v, sizeof(*v));
	} else {
		v->start += len;
		v->len -= len;
		v->off += len;
	}
	return (0);
}

/*
 * fork() copies VMA descriptions, not pagecache ownership.  The port's COW
 * clone has nevertheless taken a physical reference for every present PTE.
 * Undo that clone for MAP_SHARED file VMAs in the child and restore the
 * parent's writable PTE: shared file pages are cache-owned, not anonymous
 * COW pages.  The child refaults through its inherited VMA and takes its own
 * pagecache pin.  Private file and anonymous mappings keep normal COW rules.
 */
int
mmap_copy_fork(struct process *child, struct process *parent)
{
	struct kvma *cv, *pv;
	int i;

	child->uk_p_mmap_base = parent->uk_p_mmap_base;
	for (i = 0; i < NMAP; i++) {
		pv = &parent->uk_p_vma[i];
		cv = &child->uk_p_vma[i];
		if (!pv->used)
			continue;
		*cv = *pv;
		if (cv->vp != 0)
			vn_ref(cv->vp);
		if (cv->vp != 0 && (cv->flags & MAP_SHARED)) {
			unsigned k;

			for (k = 0; k < cv->len; k += PAGE_SIZE) {
				unsigned va = cv->start + k;
				struct pmap_pte pte;

				if (pmap_as_lookup(child->uk_pd, va, &pte) &&
				    pte.present) {
					pmap_as_unmap(child->uk_pd, va);
					page_put(pte.pa);
				}
				if (pmap_as_lookup(parent->uk_pd, va, &pte) &&
				    pte.present && pte.cow)
					(void)pmap_as_replace(parent->uk_pd, va,
					    pte.pa, cv->prot);
			}
		}
	}
	return (0);
}


/*
 * msync(addr, len): write a MAP_SHARED file mapping back through the vnode.
 * The ISO9660 root is read-only, so only tmpfs mappings can succeed.
 */
/* 中文：msync 核心：把 MAP_SHARED 文件映射的脏页经 vnode write 写回，仅 tmpfs 可写成功，ISO9660 只读则跳过 */
/* EN: msync core: write back dirty MAP_SHARED file-mapping pages via vnode write; only tmpfs
 * succeeds, read-only ISO9660 is skipped
 */
int
do_msync(unsigned addr, unsigned len)
{
	struct kvma *v = vma_find(cur, addr);
	unsigned i;

	if (v == 0)
		return (-EINVAL);
	if (v->vp == 0 || !(v->flags & MAP_SHARED))
		return (0);
	if (len == 0 || len > v->len)
		len = v->len;
	len = (len + PAGE_SIZE - 1) & ~(PAGE_SIZE - 1);
	for (i = 0; i < len; i += PAGE_SIZE) {
		unsigned pindex = v->off / PAGE_SIZE + i / PAGE_SIZE;
		unsigned char *src;
		unsigned mode = 0, size = 0, n;
		unsigned pa = pagecache_get(v->vp, pindex, &src);

		if (pa == 0)
			continue;
		v->vp->ops->getattr(v->vp, &mode, &size);
		n = 0;
		if (size > pindex * PAGE_SIZE) {
			n = size - pindex * PAGE_SIZE;
			if (n > PAGE_SIZE)
				n = PAGE_SIZE;
		}
		if (n > 0 && v->vp->ops->write != 0)
			(void)v->vp->ops->write(v->vp, pindex * PAGE_SIZE,
			    src, n);
		pagecache_unref(v->vp, pindex);
	}
	return (0);
}


/*
 * Drop all mappings before the address space goes away.  Shared pages belong
 * to the page cache: unmap the PTE (free_address_space() must not free them)
 * and drop the page reference.  Private pages are owned by the process and
 * are left for free_address_space().
 */
/* 中文：地址空间销毁前清理所有映射：共享页解除映射并释放页缓存引用，私有页留给 free_address_space 处理 */
/* EN: Drop all mappings before the address space goes away: unmap shared pages and drop cache
 * references, leaving private pages to free_address_space
 */
void
mmap_teardown(struct process *p)
{
	struct unmap_batch b;
	int i;
	unsigned k;

	b.n = 0;
	for (i = 0; i < NMAP; i++) {
		struct kvma *v = &p->uk_p_vma[i];

		if (!v->used)
			continue;
		for (k = 0; k < v->len; k += PAGE_SIZE)
			vma_unmap_page(p->uk_pd, v, v->start + k, &b);
		unmap_batch_flush(&b);
		if (v->vp)
			vn_put(v->vp);
		bzero(v, sizeof(*v));
	}
	p->uk_p_mmap_base = mmap_base;
}
