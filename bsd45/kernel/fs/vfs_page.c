/*
 * vfs_page.c - split out of kernel/sys/usermode.c (S534).
 * 由 usermode.c 按 4.5BSD 模块拆分，逻辑与拆分前逐行等价。
 */
#include <sys/um_private.h>


/* 中文：VFS 物理页分配包装：分配一页并返回其物理地址 */
/* EN: VFS physical page allocation wrapper: allocate one page and return its physical address */
unsigned
vfs_page_alloc(void)
{

	return (page_alloc());
}


/* 中文：VFS 物理页释放包装：归还一页物理内存 */
/* EN: VFS physical page free wrapper: return one physical page to the allocator */
void
vfs_page_free(unsigned pa)
{

	page_free(pa);
}


/*
 * Drop a kernel-window mapping (TMPFS_VA style).
 *
 * S7.8.5 NOTE: this clears the PTE directly, which leaves the pv_table entry
 * that pmap_map() registered for (kernel_pmap, va) in place.  The next
 * pmap_map() at the same VA then sees opa == 0 (no pmap_remove()) and adds a
 * second entry for that VA, so every tmpfs truncate/rewrite cycle leaks one
 * entry that still claims the VA maps the old page.  Routing this through
 * pmap_remove() fixes the accounting, and it was tried: the aiotest failure
 * rate in a 200-round soak went from ~17-30% to ~69%, so it is reverted
 * until the underlying corruption is understood (see RESUME-TASK.md 7.8.5).
 * Do not "fix" this silently again - measure first.
 * 中文：这里直接清 PTE，会把 pmap_map() 为 (kernel_pmap, va) 登记的 pv 项留下。
 * 下次在同一 VA 上 pmap_map() 看到 opa == 0（不会调 pmap_remove），于是又插一条
 * 同 VA 的项，因此每次 tmpfs truncate/重写都会漏一条"该 VA 仍映射旧页"的项。
 * 改走 pmap_remove() 能修正记账，也确实试过：200 轮 soak 里 aiotest 的失败率
 * 从约 17–30% 变成约 69%，所以在搞清底层损坏原因之前先撤回（见 RESUME-TASK.md
 * §7.8.5）。不要再悄悄"顺手修"这里——先测。
 */
void
vfs_page_unmap(unsigned va)
{

	pmap_as_kern_clear(va);
}


/* 中文：返回页分配器的统计：已分配、已释放与当前在用页数 */
/* EN: Return page allocator statistics: pages allocated, freed and currently in use */
void
vfs_page_stats(unsigned *nalloc, unsigned *nfreed, unsigned *ninuse)
{

	*nalloc = page_nalloc;
	*nfreed = page_nfree;
	*ninuse = page_ninuse;
}

