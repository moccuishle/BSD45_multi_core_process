/*
 * vm_pageout.c - split out of kernel/sys/usermode.c (S534).
 * 由 usermode.c 按 4.5BSD 模块拆分，逻辑与拆分前逐行等价。
 */
#include <sys/um_private.h>


int zcomp_reclaim(int n);

int in_zcomp;

int
reclaim_watermark(void)
{
	unsigned hi = (physmem > 0) ? ((unsigned)physmem / 4u * 3u) : 0;

	return ((int)(hi > RECLAIM_FLOOR ? hi : RECLAIM_FLOOR));
}


/* 中文：回收最多 n 个当前进程的私有匿名页：把候选页压缩进 zcomp 池并以 PG_ZCOMP 项替换 PTE，释放原物理页 */
/* EN: Reclaim up to n private anonymous pages of the current process: compress candidates into
 * the zcomp pool, replace their PTEs with PG_ZCOMP entries and free the pages
 */
int
zcomp_reclaim(int n)
{
	struct pmap_pte p;
	unsigned va = 0, limit = PMAP_AS_USER_LIMIT;
	int done = 0;

	if (in_zcomp || cur == 0)
		return (0);
	in_zcomp = 1;
	/*
	 * S431: the candidate scan and the PTE rewrite are one critical
	 * section with the pmap lock, and page_put() inside it can recurse
	 * back into page_alloc() - which is why the pmap lock is recursive on
	 * the owning CPU.  in_zcomp still keeps that recursion from looping.
	 * 候选扫描与 PTE 改写合成一段 pmap 临界区；里面的 page_put() 可能递归回到
	 * page_alloc()，这正是 pmap 锁对持有 CPU 可递归的原因。in_zcomp 仍然
	 * 阻止这种递归无限套下去。
	 */
	pmap_as_lock();
	while (n > 0 &&
	    pmap_as_next(cur->uk_pd, va, limit, &va, &p)) {
		unsigned pa, slot, len;
		unsigned char *src;

		if (!p.present || !p.writable || !p.user || p.cow) {
			va += PAGE_SIZE;
			continue;
		}
		if (vma_find(cur, va) != 0) {
			va += PAGE_SIZE;
			continue;
		}
		pa = p.pa;
		if (page_ref_get(pa) > 1) {
			va += PAGE_SIZE;
			continue;
		}
		src = pmap_as_kmap(pa);
		if (zcomp_store(src, &slot, &len) < 0) {
			va += PAGE_SIZE;
			continue;
		}
		pmap_as_set_compressed(cur->uk_pd, va, slot);
		page_put(pa);
		hal_address_space_activate(cur->uk_pd);
		done++;
		n--;
		va += PAGE_SIZE;
	}
	in_zcomp = 0;
	pmap_as_unlock();
	/*
	 * S7.9.5: this pass replaced present writable PTEs with PG_ZCOMP
	 * entries and freed the frames behind them.  A sibling thread on another
	 * CPU that still has one of those pages in its TLB will write straight
	 * into a frame that is now in the compressed pool (and may already have
	 * been recycled).  One broadcast covers every page the sweep touched.
	 * 中文：这一趟把 present 可写 PTE 换成了 PG_ZCOMP 项，并释放了背后的帧。
	 * 另一个核上的兄弟线程若 TLB 里还有这些页，就会直接写进已经进了压缩池
	 * （甚至已被回收）的帧。改过多少页，一次广播全覆盖。
	 */
	if (done > 0)
		smp_tlb_shootdown_all();
	return (done);
}
