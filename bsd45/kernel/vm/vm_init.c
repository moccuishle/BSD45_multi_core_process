/*
 * vm_init.c - split out of kernel/sys/usermode.c (S534).
 * 由 usermode.c 按 4.5BSD 模块拆分，逻辑与拆分前逐行等价。
 */
#include <sys/um_private.h>

unsigned short	*page_ref;	/* one refcount per physical page */

unsigned	page_ref_pages;		/* entries actually mapped */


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

