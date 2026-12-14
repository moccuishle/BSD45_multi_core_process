/*
 * vm_init.c - split out of kernel/sys/usermode.c (S534).
 * 由 usermode.c 按 4.5BSD 模块拆分，逻辑与拆分前逐行等价。
 */
#include <sys/um_private.h>

unsigned short	*page_ref;	/* one refcount per physical page */

unsigned	page_ref_pages;		/* entries actually mapped */

/*
 * S574 item 9: free bitmap.  One bit per tracked physical page: 1 means the
 * page is on the free list, 0 means allocated (or untracked).  Allocated
 * before any user page exists, so the pages it takes themselves read as
 * allocated, which is correct.
 * 中文：每页 1 bit 的空闲位图。1 表示在空闲链表上，0 表示已分配（或未跟踪）。
 * 在建表期间拿走的物理页自身读为已分配，这正是期望状态。
 */
unsigned char	*page_free_bm;
unsigned	page_bm_pages;
unsigned	page_diag_df;	/* rejected double-free / second-enqueue attempts */


/*
 * Size and map the COW refcount table for this machine.  Called once from
 * main() right after page_alloc_set_floor(), i.e. before the first user
 * page can be shared.  The window is 1 MB (4 GB of RAM, the 32-bit limit);
 * the table costs one byte per page, so a 512 MB guest maps 128 KB and a
 * 4 GB guest maps the full 1 MB.  Pages allocated while the table is being
 * set up are not refcounted (page_ref is still 0), which is exactly right:
 * they are permanent kernel tables and are never COW-shared.
 * 按本机内存为 COW 引用计数表定容并映射。由 main() 在 page_alloc_set_floor()
 * 之后调用一次，早于任何用户页被共享。窗口 1MB（覆盖 4GB，即 32 位上限），
 * 表每页 1 字节：512MB guest 映射 128KB，4GB guest 恰好用满 1MB。建表期间分配
 * 的页不做引用计数（此时 page_ref 仍为 0），这正是期望行为——它们是永不共享
 * 的内核表。
 */
void
page_ref_init(void)
{
	unsigned pages, bytes;

	pages = (physmem > 0) ? (unsigned)physmem : (0x4000000u >> 12);
	if (pages > PAGE_REF_MAX)
		pages = PAGE_REF_MAX;
	bytes = pages * (unsigned)sizeof(unsigned short);
	bytes = (bytes + PAGE_SIZE - 1) & ~(PAGE_SIZE - 1);
	(void)kern_table_alloc(PAGE_REF_VA, bytes);
	page_ref_pages = pages;
	page_ref = (unsigned short *)(unsigned long)PAGE_REF_VA;
	printf("usermode: COW refcount %d pages (%d KB, 16-bit) at %x\n",
	    pages, bytes / 1024, PAGE_REF_VA);
}

/*
 * Map and zero the free bitmap for this machine.  Called once from main()
 * right after page_ref_init(): the refcount table and this bitmap are both
 * fixed kernel table windows carved out of the physical pools mem_plan.c
 * sets up, and neither grows the kheap/uheap/mmap split.  Sizing follows the
 * same clamp as the refcount table: the BIOS-reported physmem, capped at
 * PAGE_REF_MAX pages.  128 MB / 4 KiB = 32768 pages -> 4 KiB; 4 GB -> 128 KiB.
 * 中文：按本机内存定容并映射空闲位图。main() 在 page_ref_init() 之后调用一次。
 * 两者都是 mem_plan.c 物理池之上的固定内核表窗口，不扩张 kheap/uheap/mmap
 * 划分。页数与引用表同口径：BIOS 上报 physmem，封顶 PAGE_REF_MAX 页。
 */
void
page_free_bitmap_init(void)
{
	unsigned pages, bytes;

	/* Port without a dedicated bitmap window (KVA_FREE_BITMAP == 0): leave
	 * the table pointer NULL.  The accessors then read every frame as
	 * allocated and drop writes, so no legitimate release can be misjudged. */
	if (PAGE_BITMAP_VA == 0u) {
		page_free_bm = 0;
		page_bm_pages = 0;
		printf("usermode: free bitmap disabled (no window on this port)\n");
		return;
	}
	pages = (physmem > 0) ? (unsigned)physmem : (0x4000000u >> 12);
	if (pages > PAGE_REF_MAX)
		pages = PAGE_REF_MAX;
	bytes = (pages + 7u) / 8u;
	bytes = (bytes + PAGE_SIZE - 1) & ~(PAGE_SIZE - 1);
	(void)kern_table_alloc(PAGE_BITMAP_VA, bytes);
	page_bm_pages = pages;
	page_free_bm = (unsigned char *)(unsigned long)PAGE_BITMAP_VA;
	bzero(page_free_bm, bytes);
	printf("usermode: free bitmap %d pages (%d KB, 1 bit/page) at %x\n",
	    pages, bytes / 1024, PAGE_BITMAP_VA);
}
