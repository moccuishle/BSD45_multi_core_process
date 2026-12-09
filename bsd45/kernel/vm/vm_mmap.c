/*
 * vm_mmap.c - split out of kernel/sys/usermode.c (S534).
 * 由 usermode.c 按 4.5BSD 模块拆分，逻辑与拆分前逐行等价。
 */
#include <sys/um_private.h>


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
		if (start < mmap_base || start + len > mmap_limit ||
		    vma_overlaps(cur, start, len)) {
			if (vp)
				vn_put(vp);
			return (-EINVAL);
		}
	} else {
		start = (cur->uk_p_mmap_base + PAGE_SIZE - 1) &
		    ~(PAGE_SIZE - 1);
		if (start + len > mmap_limit) {
			if (vp)
				vn_put(vp);
			return (-ENOMEM);
		}
	}
	v = vma_alloc(cur);
	if (v == 0) {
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
	if (!(flags & MAP_FIXED))
		cur->uk_p_mmap_base = start + len;
	return ((int)start);
}


/* 中文：munmap 核心：找到起始地址处的 VMA，逐页解除映射；共享页释放页缓存引用，私有页释放物理页，并收缩或清空 VMA */
/* EN: munmap core: find the VMA at addr, unmap pages; shared pages drop page-cache references,
 * private pages are freed, then shrink or clear the VMA
 */
int
do_munmap(unsigned addr, unsigned len)
{
	struct kvma *v = vma_find(cur, addr);
	unsigned i;

	if (v == 0 || addr != v->start)
		return (-EINVAL);
	if (len == 0 || len > v->len)
		len = v->len;
	len = (len + PAGE_SIZE - 1) & ~(PAGE_SIZE - 1);
	for (i = 0; i < len; i += PAGE_SIZE) {
		unsigned va = addr + i;

		if (v->vp != 0 && (v->flags & MAP_SHARED)) {
			unsigned pa = user_getpa(cur->uk_pd, va);

			user_unmap(cur->uk_pd, va);
			if (pa)
				pagecache_unref_key(v->vid, i / PAGE_SIZE);
		} else {
			/*
			 * private/anon page is owned by the process
			 *
			 * S439: "private" does not mean "unshared".  After fork()
			 * every page - including the ones behind a MAP_PRIVATE
			 * vma - is COW-shared with the child, so its refcount is
			 * 2 and this process only owns one of them.  page_free()
			 * here returned the page to the free list with the other
			 * process still mapping it: the next allocation handed
			 * that page to somebody else and the survivor read,
			 * executed or stored into whatever landed there.  Only
			 * the last reference may free it, which is exactly what
			 * page_put() decides.
			 * 中文："私有"不等于"没有被共享"。fork() 之后包括
			 * MAP_PRIVATE 在内的每一页都与子进程 COW 共享，引用计数是 2，
			 * 本进程只拥有其中一份。这里用 page_free() 会把页直接放回空闲
			 * 链表，而另一个进程还映射着它：下一次分配把该页交给别人，活下来
			 * 的那个进程就会读到、执行到或写进别人放进去的内容。只有最后
			 * 一个引用才能释放，这正是 page_put() 的判断。
			 */
			unsigned pa = user_getpa(cur->uk_pd, va);

			user_unmap(cur->uk_pd, va);
			if (pa)
				page_put(pa);
		}
	}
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
	int i;
	unsigned k;

	for (i = 0; i < NMAP; i++) {
		struct kvma *v = &p->uk_p_vma[i];

		if (!v->used)
			continue;
		if (v->vp != 0 && (v->flags & MAP_SHARED)) {
			for (k = 0; k < v->len; k += PAGE_SIZE) {
				if (user_getpa(p->uk_pd, v->start + k) == 0)
					continue;
				user_unmap(p->uk_pd, v->start + k);
				pagecache_unref_key(v->vid,
				    v->off / PAGE_SIZE + k / PAGE_SIZE);
			}
		}
		if (v->vp)
			vn_put(v->vp);
		bzero(v, sizeof(*v));
	}
	p->uk_p_mmap_base = mmap_base;
}
