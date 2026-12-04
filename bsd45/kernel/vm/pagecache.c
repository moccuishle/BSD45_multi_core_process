/*
 * pagecache.c - S17: the file page cache (this port's vnode_pager).
 *
 * 4.5BSD splits this over vm_object.c / vm_page.c / vnode_pager.c.  Those
 * files need the whole vm_map/pager machinery, which this port does not
 * have, so the same job is done here in the port's terms:
 *
 *	- NPCACHE 4K pages, one physical page each, mapped into a kernel
 *	  window with pmap_map();
 *	- a hash table (cache key, page index) and a clock eviction hand;
 *	- a miss fills the page with vp->ops->readraw(), i.e. the backend's
 *	  uncached read (ISO9660: buffer cache; tmpfs: node data page);
 *	- read() is layered on pagecache_read(), so a second cat/exec of the
 *	  same file is served from memory;
 *	- mmap() gets a referenced page from pagecache_get() and maps it into
 *	  the user page directory (MAP_SHARED); MAP_PRIVATE gets a copy.
 *
 * Cache key: an ISO9660 file is immutable and identified by its LBA, so
 * pages survive close/reopen (pagecache_key() = v_key).  tmpfs is mutable,
 * so its pages are keyed on the vnode id and dropped when the vnode dies.
 *
 * Pages are preallocated at boot so the cache cannot "leak" pages into the
 * S10.1 accounting: page inuse returns to the same baseline.
 *
 * Layer rule: this file talks to vnodeops and the page allocator only.
 */

#include <sys/param.h>
#include <sys/systm.h>
#include <sys/errno.h>
#include <sys/smp.h>

/*
 * S7.8.5.8: the window PTE probe below needs pmap_pte(kernel_pmap, va).
 * <machine/pmap.h> cannot be included here (it wants vm types such as
 * boolean_t and simple_lock_data_t that this file does not carry), and the
 * only thing required is the kernel directory's address, so both are
 * declared locally - pmap_pte() is unprototyped in this port anyway.
 * 中文：下面的窗口 PTE 校验需要 pmap_pte(kernel_pmap, va)。<machine/pmap.h>
 * 在本文件里展不开（它要 boolean_t / simple_lock_data_t 等 vm 类型），而这里
 * 只需要内核页目录的地址，所以就地声明——本端口的 pmap_pte() 本来也是无原型的。
 */
struct pmap;
extern struct pmap	kernel_pmap_store;
extern struct pte	*pmap_pte();
#define	kernel_pmap	(&kernel_pmap_store)
#ifndef	PG_FRAME
#define	PG_FRAME	0xfffff000
#endif

#include "vfs.h"
#include "thread/kthread.h"

#ifndef PAGE_SIZE
#define	PAGE_SIZE	4096
#endif
#ifndef VM_PROT_READ
#define	VM_PROT_READ	0x1
#define	VM_PROT_WRITE	0x2
#endif

extern void pmap_map(vm_offset_t, vm_offset_t, vm_offset_t, int);
extern void bcopy(const void *, void *, unsigned);
extern void bzero(void *, unsigned);

#define	NPCACHE		128
#define	PCHASH		32
#define	PCACHE_VA	0xFE900000

struct pcent {
	int		used;
	int		refs;		/* mappings / in-flight reads */
	int		recent;		/* S464: clock hand has not passed it yet */
	int		stale;		/* S7.8.5: invalidated while refs != 0 */
	unsigned	key;		/* pagecache_key() of the vnode */
	unsigned	pindex;
	unsigned	pa;
	unsigned char	*va;
	int		hnext;
};

static struct pcent pcs[NPCACHE];
static int pc_hash[PCHASH];
static int pc_hand;		/* S464: clock hand for eviction */
static int pc_inited;

static unsigned pc_hits, pc_misses, pc_fills, pc_evicts;

/*
 * S7.8.5 probe (temporary): aiotest's "data mismatch" shows an all-zero
 * read-back.  If this fires while tmpfs's own readraw probe does NOT,
 * the zeros came from the cache layer (a cached page served stale/zero
 * content), not from the backend.  Silent when data is nonzero.
 * 探针（临时）：若本探针打印而 tmpfs 的 readraw 探针不打印，说明零来自
 * 缓存层（缓存页提供了过期/零内容）而不是后端。数据非零时静默。
 */
static int	pc_probe_zero;
/*
 * S7.8.5.5: the zero-serving probe above cannot tell a stale HIT from a
 * fill whose backend returned nothing.  Record what the last pagecache_get()
 * did for the *same CPU* and print it with the zeros: a hit means the key was
 * already cached (so the entry survived the write's purge), a fill with
 * rv == 0 means the backend had nothing at that offset.
 * 中文：上面的零页探针分不清"命中了过期缓存"和"填充时后端什么都没返回"。这里
 * 记下本 CPU 上一次 pagecache_get() 做了什么，并随零页一起打印：命中说明该 key
 * 早已在缓存里（条目扛过了写的 purge），填充且 rv == 0 说明后端在该偏移没有数据。
 */
struct pc_lastget {
	int	hit;
	int	rv;
	int	stale;
	unsigned size;
	unsigned off;
};

static struct pc_lastget	pc_lastget[16];

/*
 * P2: page-cache table lock.  It covers the hash buckets, the eviction
 * hand, refs
 * and the hit/miss counters.  The fill path drops it around
 * ops->readraw(), which is synchronous ATAPI PIO: holding a spinlock
 * across that read would spin every other CPU for the whole transfer.
 * Lock order: vfs_lock -> pc_lock (vn_free -> pagecache_purge_vp);
 * pc_lock -> page_lock (pagecache_init -> vfs_page_alloc).
 */
/* 中文：P2 页缓存表锁：保护哈希桶、淘汰时钟指针、refs 与命中计数；填充路径在 ops->readraw() 前后放锁，避免持锁做 ATAPI 同步 PIO。 */
static struct qspinlock pc_lock;

/* A read-only backend with a stable identity may use its v_key. */
/* EN: Returns 0 for a null vnode, else the vnode's stable v_key when set (immutable extents) or its v_id for tmpfs, the key used by the hash and the clock. */
/* 中文：空 vnode 返回 0；否则优先返回已设置的稳定 v_key（不可变数据区），tmpfs 则返回 v_id，作为哈希与淘汰时钟使用的键。 */
unsigned
pagecache_key(struct vnode *vp)
{

	if (vp == 0)
		return (0);
	if (vp->v_key != 0)
		return (vp->v_key);
	return (vp->v_id);		/* tmpfs: tied to this vnode */
}

/* EN: Computes the hash bucket index as (key * 2654435761 + pindex) % PCHASH. */
/* 中文：按 (key * 2654435761 + pindex) % PCHASH 计算哈希桶下标。 */
static unsigned
pc_hashfn(unsigned key, unsigned pindex)
{

	return ((key * 2654435761u + pindex) % PCHASH);
}

/* ---------------------------------------------------------------- clock */

/*
 * S464: eviction is a clock (second chance) over the entry array instead of
 * a doubly linked LRU list.
 *
 * Why this exists.  The old list was mutated on *every hit*: pagecache_get()
 * called pc_lru_del() to take a referenced entry off the eviction list, and
 * pagecache_unref_key() called pc_lru_add() to put it back once refs reached
 * zero.  Under fdbench mode 0/7 (six threads reading the same file) that is
 * two list splices plus two acquisitions of the one global pc_lock per page
 * read, and the probe measured `qspin: hot 0xfe192040 (_pc_lock) contended
 * 394401` with 17.6 M spin iterations - the page cache, not the vnode layer,
 * was the serialisation point for read().
 *
 * A hit now touches one bit (e->recent) and no list at all, so the critical
 * section is a hash walk plus refs++ and nothing else.  The eviction order
 * is reproduced by a hand that walks the array clearing recent bits (second
 * chance) until it finds an entry that is neither referenced nor recent.
 * That is the classic clock approximation of LRU, and because it only runs
 * when the cache is full it costs nothing on the hot path.
 *
 * Invariant: `used` means "holds a cached page and is visible to pc_find()".
 * `refs > 0` means "referenced" and such an entry is never a victim.  The
 * entry being filled is off-hash with refs == 1, so neither pc_find() nor
 * the hand can reach it.
 */
/* 中文：S464：淘汰改为对条目数组做时钟（二次机会）扫描，不再维护双向 LRU 链。
 * 旧链在每次命中都要动：get 时摘链、unref 归零时挂回，等于每次读页要两次链表
 * 拼接加两次全局 pc_lock，实测 mode 0/7 下 _pc_lock 争抢 394401 次、自旋 1760
 * 万次——读路径的串行点就是它。现在命中只置一个 recent 位，临界区只剩哈希查找
 * 与 refs++；淘汰顺序由一只时钟指针扫数组清 recent 位、找到既无引用也不 recent
 * 的条目来复现，只在缓存满时运行。
 */

/*
 * Every pc_* helper below runs with pc_lock held; they are the "locked"
 * half of the API and never touch a device or the page allocator.
 */
/* 中文：下面所有 pc_* 辅助函数都在持有 pc_lock 时调用，属于已加锁的内部接口，不访问设备与页分配器。 */

/* ---------------------------------------------------------------- hash */

/* EN: Walks the hash bucket chain for (key, pindex) and returns the index of the first used entry whose key and page index match, or -1 when absent. */
/* 中文：沿 (key, pindex) 对应的哈希桶链查找，返回首个 used 且 key 与页索引均匹配的条目下标，未命中返回 -1。 */
static int
pc_find(unsigned key, unsigned pindex)
{
	int i;

	for (i = pc_hash[pc_hashfn(key, pindex)]; i >= 0; i = pcs[i].hnext)
		if (pcs[i].used && !pcs[i].stale && pcs[i].key == key &&
		    pcs[i].pindex == pindex)
			return (i);
	return (-1);
}

/*
 * S7.8.5: find an entry for (key, pindex) even when it is stale or off the
 * hash.  pagecache_purge_vp() no longer drops a referenced page on the
 * spot - it marks it stale so the holder's copy is not freed under it - and
 * the release therefore has to happen when that last reference goes away.
 * The unref path cannot rely on pc_find() for that: a stale entry is
 * deliberately invisible to lookups, and an in-flight fill was never hashed
 * at all.  Non-stale entries win: a page that was refilled after the purge
 * is the one the reader meant to release.
 * 中文：S7.8.5：即使条目已失效或根本不在哈希链上，也要按 (key, pindex) 找到它。
 * purge 不再当场回收被引用的页（否则使用者手里的副本会被抽走），而是标记失效，
 * 由最后一个引用释放时再回收；unref 因此不能用 pc_find()（失效条目对查找不可见，
 * 填充中的条目从未入链）。优先匹配未失效的条目：purge 之后重新填充的那张才是
 * 读者要释放的。
 */
static int
pc_find_any(unsigned key, unsigned pindex)
{
	int i, stale = -1;

	for (i = 0; i < NPCACHE; i++) {
		if (!pcs[i].used || pcs[i].key != key ||
		    pcs[i].pindex != pindex)
			continue;
		if (!pcs[i].stale)
			return (i);
		if (stale < 0)
			stale = i;
	}
	return (stale);
}

/* EN: Unlinks entry i from its hash bucket by chasing the chain pointers, so later pc_find() calls for that key and pindex no longer see it. */
/* 中文：沿桶链指针把条目 i 从其哈希桶中摘除，使后续对该 key 与页索引的 pc_find() 不再命中。 */
static void
pc_hash_remove(int i)
{
	int b = pc_hashfn(pcs[i].key, pcs[i].pindex);
	int *pp = &pc_hash[b];

	while (*pp >= 0) {
		if (*pp == i) {
			*pp = pcs[i].hnext;
			pcs[i].hnext = -1;
			return;
		}
		pp = &pcs[*pp].hnext;
	}
}

/* EN: Pushes entry i onto the head of the bucket selected by pc_hashfn() from its key and pindex, making it visible to pc_find(). */
/* 中文：按条目的 key 与 pindex 经 pc_hashfn() 定位桶，把条目 i 头插入该桶，使其可被 pc_find() 查到。 */
static void
pc_hash_insert(int i)
{
	int b = pc_hashfn(pcs[i].key, pcs[i].pindex);

	pcs[i].hnext = pc_hash[b];
	pc_hash[b] = i;
}

/* EN: If entry i is used, unhooks it from the hash and clears used/refs/recent/stale/key/pindex; the page frame itself is kept for reuse. */
/* 中文：若条目 i 正在使用，则将其从哈希表摘除并清空 used/refs/recent/stale/key/pindex；页帧本身保留以便复用。 */
static void
pc_release(int i)
{
	struct pcent *e = &pcs[i];

	if (!e->used)
		return;
	pc_hash_remove(i);
	e->used = 0;
	e->refs = 0;
	e->recent = 0;
	e->stale = 0;
	e->key = e->pindex = 0;
}

/*
 * Pick a victim for a new page: a free entry if there is one, otherwise the
 * first entry the clock hand reaches that has no references and has had its
 * recent bit cleared by an earlier pass.
 *
 * A referenced entry is never taken (it is mapped into a process or being
 * copied), so returning -1 still means "cache full".  Stale entries with
 * refs == 0 are released by pagecache_purge_vp() and cannot linger here.
 */
/* EN: Returns a free or unreferenced, non-recent entry index, clearing recent bits as the hand advances; -1 when nothing is evictable. */
/* 中文：返回空闲、或"无引用且 recent 已被清过"的条目下标，随指针前进清 recent 位；没有可淘汰条目时返回 -1。 */
static int
pc_take(void)
{
	int n, i;

	/*
	 * Two passes: the first may only clear recent bits (that is the
	 * "second chance"), so allow a second sweep over the whole array -
	 * after a full pass nothing is recent any more and the first
	 * unreferenced entry is a valid victim.  Bounding at 2 * NPCACHE
	 * keeps the worst case finite and, more importantly, means one call
	 * can always evict when the cache is full of merely-recent pages;
	 * otherwise a read burst could see a spurious -ENOMEM.
	 */
	for (n = 0; n < NPCACHE * 2; n++) {
		i = pc_hand;
		pc_hand = (pc_hand + 1) % NPCACHE;
		if (!pcs[i].used)
			return (i);		/* never held a page: free slot */
		if (pcs[i].refs > 0 || pcs[i].stale)
			continue;		/* busy: not a victim */
		if (pcs[i].recent) {
			pcs[i].recent = 0;	/* second chance */
			continue;
		}
		pc_hash_remove(i);
		pcs[i].used = 0;
		pcs[i].refs = 0;
		pcs[i].key = pcs[i].pindex = 0;
		pc_evicts++;
		return (i);
	}
	return (-1);
}

/* ---------------------------------------------------------------- init */

/* EN: Idempotent setup: clears the hash buckets and resets the clock hand, allocates and kernel-maps one page per NPCACHE entry at PCACHE_VA, and zeroes all counters. */
/* 中文：幂等的一次性初始化：清空哈希桶并复位淘汰时钟指针，为 NPCACHE 个条目各分配一个物理页并映射到 PCACHE_VA，并将各计数清零。 */
void
pagecache_init(void)
{
	int i;

	if (pc_inited)
		return;
	/*
	 * Runs from vfs_init() while the machine is still uniprocessor
	 * (before smp_init() starts the APs), so the table needs no lock
	 * here; pc_inited is raised last so a late caller never sees a
	 * half-built cache.
	 */
	/* 中文：本函数由 vfs_init() 在单 CPU 阶段调用（smp_init() 尚未启动 AP），因此无需加锁；pc_inited 最后置位，避免其它 CPU 看到半成品。 */
	for (i = 0; i < PCHASH; i++)
		pc_hash[i] = -1;
	pc_hand = 0;
	for (i = 0; i < NPCACHE; i++) {
		struct pcent *e = &pcs[i];

		bzero(e, sizeof(*e));
		e->pa = vfs_page_alloc();
		e->va = (unsigned char *)(PCACHE_VA + i * PAGE_SIZE);
		pmap_map((vm_offset_t)e->va, (vm_offset_t)e->pa,
		    (vm_offset_t)e->pa + PAGE_SIZE,
		    VM_PROT_READ | VM_PROT_WRITE);
		e->hnext = -1;
	}
	pc_hits = pc_misses = pc_fills = pc_evicts = 0;
	pc_inited = 1;
}

/* ---------------------------------------------------------------- API */

/*
 * Get file page `pindex' of vp, filling it from the backend on a miss.
 * Returns its physical address and stores the kernel VA in *vap; the page
 * comes back referenced, so the caller must pagecache_unref() it.
 */
/* EN: Fetches page pindex of vp: hit marks it recent and bumps pc_hits/refs; miss recycles a clock victim, fills it via ops->readraw and hashes it; returns pa and *vap, 0 when full (schedules SOFT_RECLAIM). */
/* 中文：查找 vp 的页 pindex：命中则置 recent 位并累加 pc_hits、增加引用；未命中则按时钟取一个牺牲者清零、经 ops->readraw 填充、插入哈希并累加 misses/fills；返回物理地址并置 *vap，缓存满时调度 SOFT_RECLAIM 并返回 0。 */
unsigned
pagecache_get(struct vnode *vp, unsigned pindex, unsigned char **vap)
{
	struct pcent *e;
	unsigned key, mode = 0, size = 0, start, n;
	int i, rv;

	if (!pc_inited)
		pagecache_init();
	if (vp == 0 || vap == 0)
		return (0);
	key = pagecache_key(vp);
	if (key == 0)
		return (0);
	qspin_lock(&pc_lock);
	i = pc_find(key, pindex);
	if (i >= 0) {
		e = &pcs[i];
		pc_hits++;
		e->recent = 1;		/* S464: second chance, no list splice */
		e->refs++;
		*vap = e->va;
		{
			struct pc_lastget *g = &pc_lastget[cpu_id() & 15];

			g->hit = 1;
			g->rv = -1;
			g->stale = e->stale;
			g->size = 0;
			g->off = pindex;
		}
		qspin_unlock(&pc_lock);
		return (e->pa);
	}
	i = pc_take();
	if (i < 0) {
		qspin_unlock(&pc_lock);
		/* S21: ask the softirq thread to reclaim in its own context */
		softint_schedule(SOFT_RECLAIM);
		return (0);
	}
	/*
	 * Take ownership of the entry for the fill: it is off the hash with
	 * refs=1, so pc_find() cannot see it, pc_take() cannot recycle it
	 * and purge skips it (refs != 0).  The read below
	 * therefore runs with no lock held.
	 */
	/* 中文：填充期间独占该条目：它已脱离哈希且 refs=1，pc_find() 看不到、pc_take() 拿不走、purge 会跳过，故下面的读操作无需持锁。 */
	e = &pcs[i];
	e->used = 1;
	e->key = key;
	e->pindex = pindex;
	e->refs = 1;
	qspin_unlock(&pc_lock);

	bzero(e->va, PAGE_SIZE);
	if (vp->ops->getattr)
		vp->ops->getattr(vp, &mode, &size);
	start = pindex * PAGE_SIZE;
	n = (size > start) ? (size - start) : 0;
	if (n > PAGE_SIZE)
		n = PAGE_SIZE;
	rv = 0;
	if (n > 0 && vp->ops->readraw != 0)
		rv = vp->ops->readraw(vp, start, e->va, n);
	{
		struct pc_lastget *g = &pc_lastget[cpu_id() & 15];

		g->hit = 0;
		g->rv = rv;
		g->stale = 0;
		g->size = size;
		g->off = start;
	}

	qspin_lock(&pc_lock);
	if (rv < 0) {
		e->used = 0;
		e->refs = 0;
		e->recent = 0;
		e->stale = 0;
		e->key = e->pindex = 0;
		qspin_unlock(&pc_lock);
		return (0);
	}
	/*
	 * S7.8.5: a write may have purged this file while the fill above was
	 * reading the backend (the entry is off-hash then, so purge can only
	 * find it by key and can only mark it).  Hashing it now would put the
	 * pre-write contents back in the cache under the very key the write
	 * just invalidated - which is exactly how aiotest's read-back became
	 * all zeros.  Keep the page for this caller only; pagecache_unref_key()
	 * sees the stale flag and releases it instead of making it cacheable.
	 * 中文：上面读后端期间，一次写可能已经 purge 了本文件（此时条目不在哈希链上，
	 * purge 只能按键扫描并标记）。此刻入链就等于把写前的旧内容重新挂回刚被作废的
	 * key 上——aiotest 回读全零正是这么来的。此页只留给本次调用者；
	 * unref 看到 stale 会直接回收而不让它留在缓存里。
	 */
	if (!e->stale)
		pc_hash_insert(i);
	/*
	 * S464: a page that was just filled counts as recently used, or the
	 * clock hand would find it (unreferenced, recent == 0) on the very
	 * next miss and throw away the page we just paid a backend read for.
	 */
	e->recent = 1;
	pc_misses++;
	pc_fills++;
	*vap = e->va;
	qspin_unlock(&pc_lock);
	return (e->pa);
}

/*
 * Copy len bytes at file offset off through the page cache.  Returns the
 * number of bytes copied, or -ENOMEM if the cache has no unreferenced page.
 */
/* EN: Copies len bytes at offset off through the page cache, clamped to st_size, calling pagecache_get() and pagecache_unref_key(); returns bytes copied, or -ENOMEM if no page is free. */
/* 中文：把 vp 在偏移 off 处的 len 字节经页缓存复制到 buf，先用 ops->getattr 按 st_size 截断，逐页调用 pagecache_get() 与 pagecache_unref_key()；返回复制字节数，首片页即不可得时返回 -ENOMEM。 */
int
pagecache_read(struct vnode *vp, unsigned off, void *buf, unsigned len)
{
	unsigned done = 0, key, mode = 0, size = 0;
	char *p = (char *)buf;

	/*
	 * Clamp to EOF here: the page cache zero-fills the tail of the last
	 * page (mmap relies on that), but read(2) must stop at st_size or a
	 * cat would loop forever on zero bytes.
	 */
	if (vp->ops->getattr)
		vp->ops->getattr(vp, &mode, &size);
	if (off >= size)
		return (0);
	if (len > size - off)
		len = size - off;
	key = pagecache_key(vp);
	while (done < len) {
		unsigned pindex = (off + done) / PAGE_SIZE;
		unsigned poff = (off + done) % PAGE_SIZE;
		unsigned n = PAGE_SIZE - poff;
		unsigned char *va;
		unsigned pa;

		if (n > len - done)
			n = len - done;
		pa = pagecache_get(vp, pindex, &va);
		if (pa == 0)
			return (done > 0 ? (int)done : -ENOMEM);
		bcopy(va + poff, p + done, n);
		{
			unsigned k, zi = 1;
			const unsigned char *q = (const unsigned char *)va;

			for (k = 0; k < n; k++)
				if (q[poff + k] != 0) {
					zi = 0;
					break;
				}
			if (zi && n > 0 && pc_probe_zero++ < 16) {
				struct pc_lastget *g = &pc_lastget[cpu_id() & 15];

				printf("pagecache: served zeros key %x pindex %u "
				    "off %u len %u hit %d rv %d stale %d "
				    "fsize %u foff %u\n", key, pindex, off,
				    len, g->hit, g->rv, g->stale, g->size,
				    g->off);
				/*
				 * S7.8.5.8: is the window still mapped to
				 * the entry's own page?  If yes, another
				 * owner really zeroed this frame; if no,
				 * the window PTE was stolen - the same
				 * failure as the console's PTE ending up
				 * pointing at a user stack page.
				 * 中文：窗口是否还映射着条目自己的页？是，说明
				 * 这块帧被别的属主真的清零了；否，说明窗口 PTE
				 * 被改指了——和控制台 PTE 指到用户栈页同一个
				 * 故障。
				 */
				{
					struct pte *wpte;
					unsigned f;

					wpte = pmap_pte(kernel_pmap,
					    (vm_offset_t)va);
					f = (wpte != 0) ? (*(unsigned *)wpte &
					    PG_FRAME) : 0;
					printf("pagecache: window %p: pte "
					    "frame %x expected %x\n", va, f,
					    pa);
				}
			}
		}
		pagecache_unref_key(key, pindex);
		done += n;
	}
	return ((int)done);
}

/* EN: Drops one reference on the (key, pindex) entry, releasing it when that was the last one and it was marked stale; returns 1 if found, 0 if uninitialised, key 0 or not cached. */
/* 中文：释放 (key, pindex) 条目的一次引用；归零且已被标记 stale 时直接回收，否则留在缓存里等时钟扫到；找到返回 1，未初始化、key 为 0 或未缓存则返回 0。 */
unsigned
pagecache_unref_key(unsigned key, unsigned pindex)
{
	int i;

	if (!pc_inited || key == 0)
		return (0);
	qspin_lock(&pc_lock);
	i = pc_find_any(key, pindex);
	if (i < 0) {
		qspin_unlock(&pc_lock);
		return (0);
	}
	if (pcs[i].refs > 0) {
		pcs[i].refs--;
		if (pcs[i].refs == 0) {
			/* S7.8.5: purge marked it while we held the last ref */
			if (pcs[i].stale)
				pc_release(i);
			/* S464: otherwise it stays cached and recent; the
			 * clock hand decides when it becomes a victim. */
		}
	}
	qspin_unlock(&pc_lock);
	return (1);
}

/* EN: Thin wrapper over pagecache_unref_key() that derives the key from vp with pagecache_key() and returns 0 for a null vnode. */
/* 中文：对 pagecache_unref_key() 的简单封装：用 pagecache_key() 从 vp 求出键，vp 为空时返回 0。 */
unsigned
pagecache_unref(struct vnode *vp, unsigned pindex)
{

	return (vp ? pagecache_unref_key(pagecache_key(vp), pindex) : 0);
}

/*
 * Invalidate every cached page of a vnode.  Only called for mutable (tmpfs)
 * vnodes; ISO9660 pages are immutable and keyed by LBA.
 *
 * S7.8.5: this used to skip every entry with refs != 0 and leave it cached,
 * and nothing ever invalidated it afterwards.  A write() that purged while a
 * read of the same file held a reference therefore left the pre-write page
 * in the cache for good, so later reads returned stale data (aiotest read
 * back zeros right after a successful write - 200/200 in a bad boot).  The
 * skip also missed in-flight fills: they sit off the hash with refs == 1, so
 * the purge could not see them and the fill hashed its stale page right
 * after the purge had run.
 *
 * Now purge always invalidates: an unreferenced entry is released at once, a
 * referenced one is unhashed and flagged stale (lookups already miss it) and
 * its last pagecache_unref_key() releases it.  A fill in flight sees the
 * flag and does not hash the pre-write contents.
 * 中文：本函数作废某 vnode 的全部缓存页，只对可变（tmpfs）vnode 调用；
 * ISO9660 的页不可变、按 LBA 作键。
 *
 * S7.8.5：旧实现对 refs != 0 的条目直接跳过并留在缓存里，事后没有任何路径
 * 再作废它——"写在读持有引用时 purge"会把写前的页永久留在缓存，之后每次读都
 * 拿到旧数据（aiotest 写成功后回读全零，坏启动里 200/200 全中）；它同样漏掉
 * 填充中的条目：那种条目不在哈希链上、refs == 1，purge 看不见，填充随后把旧页
 * 挂回刚被作废的键。
 *
 * 现在 purge 一律作废：无引用者立即回收；有引用者摘链并标记 stale（查找已不再
 * 命中），由最后一次 unref 回收；正在填充的条目看到标记就不入链。
 */
/* EN: Invalidates every page of a mutable vnode: unreferenced entries are released now, referenced ones are unhashed and marked stale for the last unref, and off-hash fills are flagged so they do not cache pre-write data. */
/* 中文：作废可变 vnode 的全部页：无引用条目立即回收，有引用的摘链标记 stale 交给最后一次 unref，填充中的条目只作标记以免缓存写前数据。 */
void
pagecache_purge_vp(struct vnode *vp)
{
	unsigned key;
	int i;

	if (!pc_inited || vp == 0)
		return;
	if (vp->v_key != 0)
		return;			/* immutable: keep the pages */
	key = vp->v_id;
	if (key == 0)
		return;
	qspin_lock(&pc_lock);
	for (i = 0; i < NPCACHE; i++) {
		if (!pcs[i].used || pcs[i].key != key)
			continue;
		if (pcs[i].refs == 0) {
			pc_release(i);
			continue;
		}
		/* in use: hide it from lookups now, free on the last unref */
		pc_hash_remove(i);
		pcs[i].stale = 1;
	}
	qspin_unlock(&pc_lock);
}

/* EN: Counts used entries and reports NPCACHE as total plus the accumulated hit, miss, fill and evict counters through the six output pointers. */
/* 中文：统计 used 条目数，并通过六个输出指针返回总条目数 NPCACHE 以及累计的命中、缺失、填充、淘汰计数。 */
void
pagecache_stats(unsigned *total, unsigned *used, unsigned *hits,
    unsigned *misses, unsigned *fills, unsigned *evicts)
{
	int i, nused = 0;

	qspin_lock(&pc_lock);
	for (i = 0; i < NPCACHE; i++)
		nused += pcs[i].used;
	*total = NPCACHE;
	*used = nused;
	*hits = pc_hits;
	*misses = pc_misses;
	*fills = pc_fills;
	*evicts = pc_evicts;
	qspin_unlock(&pc_lock);
}

/*
 * S21: drop up to n unreferenced cached pages.  Called by the softirq
 * thread's reclaim handler, not by the allocating thread.
 */
/* EN: Evicts up to n unreferenced cached pages by repeatedly calling pc_take() and returns how many were evicted; the eviction count is already booked in pc_evicts by pc_take(). */
/* 中文：反复调用 pc_take() 最多淘汰 n 个未被引用的缓存页并返回实际淘汰数；淘汰计数已由 pc_take() 记入 pc_evicts。 */
int
pagecache_reclaim(unsigned n)
{
	int i, count = 0;

	if (!pc_inited)
		return (0);
	qspin_lock(&pc_lock);
	while (count < (int)n) {
		i = pc_take();
		if (i < 0)
			break;
		count++;
	}
	qspin_unlock(&pc_lock);
	if (count > 0)
		pc_evicts += 0;		/* pc_take already counted */
	return (count);
}
