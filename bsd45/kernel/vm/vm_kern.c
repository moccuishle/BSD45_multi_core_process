/*
 * vm_kern.c - split out of kernel/sys/usermode.c (S534).
 * 由 usermode.c 按 4.5BSD 模块拆分，逻辑与拆分前逐行等价。
 */
#include <sys/um_private.h>


/*
 * Reserve `size` bytes of contiguous physical memory from the bump allocator
 * and map it at `va` in the kernel's SYSTEM window (VA = KERNBASE + PA is an
 * identity map, but these tables need a *fixed* VA, so each page is mapped
 * explicitly).  The process table and the TCB pool are allocated this way so
 * their capacity is a memory question, not an image-layout question.
 * 从 bump 分配器预留一段连续物理内存并映射到固定内核 VA。进程表与 TCB 池
 * 都这样分配，容量只受内存限制，不再受镜像布局限制。
 */
/*
 * Range mapping of contiguous physical memory at a fixed kernel VA: opening
 * the covering 4 MB page table and installing the PTEs is arch-specific and
 * moved to pmap_as_kern_map(); the allocation policy stays here.
 * 把连续物理内存映射到固定内核 VA：开 4MB 页表并装 PTE 属于端口细节，已移到
 * pmap_as_kern_map()；分配策略留在这里。
 */
void *
kern_table_alloc(unsigned long va, unsigned size)
{
	unsigned n = (size + PAGE_SIZE - 1) / PAGE_SIZE;
	unsigned pa0, pa;
	unsigned i;

	if (n == 0)
		return ((void *)va);
	page_diag_kern += n;
	pa0 = page_alloc();
	for (i = 1; i < n; i++) {
		pa = page_alloc();
		if (pa != pa0 + i * PAGE_SIZE)
			panic("kern_table_alloc: non-contiguous pages at %x", pa);
	}
	pmap_as_kern_map(va, n * PAGE_SIZE, pa0);
	bzero((void *)va, n * PAGE_SIZE);
	return ((void *)va);
}

static unsigned cd_mapped;		/* bytes mapped at CD_IMAGE_VA */

/* Ports that have not enlarged the CD window keep the historical 4 MB cap. */
#ifndef KVA_CD_IMAGE_SIZE
#define	KVA_CD_IMAGE_SIZE	(4u * 1024 * 1024)
#endif

static int cd_pdes_open;		/* S576: upper PDEs pre-opened */

/*
 * S576: open the page-directory entries of the CD window once, before the
 * first user page directory exists.  pmap_as_create() copies kernel PDEs
 * 0x3ec..0x3fd into each new user directory at creation time, and
 * syscalls/exec never switch to the kernel CR3: a PDE that
 * pmap_as_kern_map() opened only when cd_mapped() first grew past 4 MB
 * would land in kernel_pmap alone, and a process whose PD was copied while
 * that slot was still empty would fault reading the image.  Mapping one
 * page per 4 MB slot (slot 0's PDE is created by cd_map()'s own first
 * mapping, still before user_pd_create()) puts all the PDEs in place up
 * front; pmap_as_kern_map() reuses an existing PDE, so the shared page
 * tables stay the same as the window grows.  The placeholder pages of the
 * upper slots are replaced by cd_map()'s real pages when it gets there.
 */
static void
cd_open_pdes(void)
{
	unsigned i;

	if (cd_pdes_open)
		return;
	for (i = 4 * 1024 * 1024; i < KVA_CD_IMAGE_SIZE; i += 4 * 1024 * 1024) {
		unsigned pa = page_alloc();

		if (pa == 0)
			return;		/* retry on a later cd_map() call */
		pmap_as_kern_map(CD_IMAGE_VA + i, PAGE_SIZE, pa);
	}
	cd_pdes_open = 1;
}


/*
 * Map (lazily) a kernel window big enough for one image read from the
 * ISO9660 root.  Physical pages come from the bump allocator, so they are
 * contiguous, but we map them one page at a time.
 */
/* 中文：惰性映射一块内核窗口，用于容纳从 ISO9660 根读取的单个映像；超限返回 0，否则返回窗口虚拟地址 */
/* EN: Lazily map a kernel window large enough for one image read from the ISO9660 root;
 * returns 0 if too large, else the window VA
 */
unsigned char *
cd_map(unsigned size)
{
	unsigned need = (size + PAGE_SIZE - 1) & ~(PAGE_SIZE - 1);
	unsigned i;

	if (need == 0 || need > KVA_CD_IMAGE_SIZE)
		return (0);
	cd_open_pdes();
	/*
	 * S557: the window only ever grows.  Assigning need when the new request
	 * is smaller used to move the cursor backwards, so the next larger
	 * request re-mapped the same slots with fresh pages and dropped the old
	 * ones: alternating two images whose page counts differ leaked one page
	 * per switch (pthread 27 pages / true 26 -> inuse climbed forever while
	 * every other pool stayed flat).
	 * 中文：窗口只增不减。请求变小时若把游标跟着改小，下一次更大的请求会把
	 * 同一槽位重新映射并丢掉旧页——两个页数不同的映像交替执行就每次漏一页。
	 */
	if (need <= cd_mapped)
		return ((unsigned char *)CD_IMAGE_VA);
	for (i = cd_mapped; i < need; i += PAGE_SIZE) {
		unsigned pa = page_alloc();

		if (pa == 0)
			return (0);	/* keep cd_mapped: prior mappings stay valid */
		page_diag_cd++;
		pmap_as_kern_map(CD_IMAGE_VA + i, PAGE_SIZE, pa);
	}
	cd_mapped = need;
	return ((unsigned char *)CD_IMAGE_VA);
}
