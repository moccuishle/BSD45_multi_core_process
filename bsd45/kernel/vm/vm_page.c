/*
 * vm_page.c - split out of kernel/sys/usermode.c (S534).
 * 由 usermode.c 按 4.5BSD 模块拆分，逻辑与拆分前逐行等价。
 */
#include <sys/um_private.h>

/* static forward declarations (same file only) */
static void page_ref_set(unsigned pa, unsigned v);
static unsigned page_ref_add(unsigned pa, int delta);

/*
 * S574 item 9: free bitmap accessors.  Bit 1 = frame on the free list; 0 =
 * allocated (or untracked).  When the table is missing or the index is past
 * the mapped range, the frame reads as allocated and writes are dropped: the
 * bitmap must never turn a legitimate release into a false double-free.
 * 中文：空闲位图读写。1 = 在空闲链表上；0 = 已分配（或未跟踪）。表缺失或
 * 索引越界时读为已分配、写丢弃，位图绝不能把正常释放误判成重复释放。
 */
static int bm_free_test(unsigned pa);
static void bm_free_set(unsigned pa);
static void bm_free_clear(unsigned pa);

static int
bm_free_test(unsigned pa)
{
	unsigned i = pa >> 12;

	if (page_free_bm == 0 || i >= page_bm_pages)
		return (0);
	return ((page_free_bm[i >> 3] >> (i & 7)) & 1u);
}

static void
bm_free_set(unsigned pa)
{
	unsigned i = pa >> 12;

	if (page_free_bm == 0 || i >= page_bm_pages)
		return;
	page_free_bm[i >> 3] |= 1u << (i & 7);
}

static void
bm_free_clear(unsigned pa)
{
	unsigned i = pa >> 12;

	if (page_free_bm == 0 || i >= page_bm_pages)
		return;
	page_free_bm[i >> 3] &= ~(1u << (i & 7));
}


unsigned next_pa;	/* first free physical page, set by main() */

unsigned page_alloc(void);

void page_free(unsigned pa);


/* 中文：由 main() 在启动时调用，把 bump 分配器的起点定在内核镜像末尾之后 */
/* EN: Called by main() at boot: start the bump allocator after the kernel image */
void
page_alloc_set_floor(unsigned pa)
{

	pa = (pa + PAGE_SIZE - 1) & ~(PAGE_SIZE - 1);
	if (pa < 0x200000)
		pa = 0x200000;		/* keep the old floor for a small kernel */
	if (pa > next_pa)
		next_pa = pa;
}


/*
 * S430: guard for the page allocator.  The free list, the bump pointer and
 * the counters are global, and user_page_fault() now has a branch that runs
 * *without* the big kernel lock, so they can no longer rely on it.  This is
 * the first piece of the BKL split (#10): a subsystem lock that is correct on
 * its own, so the BKL can be dropped path by path instead of all at once.
 */
struct qspinlock	page_lock;

static unsigned page_free_list;

unsigned page_nalloc, page_nfree, page_ninuse;
unsigned page_runtime_ready, page_diag_oom;

/* S557: 见 um_private.h 的说明——按用户地址空间的分/收两条路径分开计数。 */
unsigned page_diag_exec, page_diag_fault, page_diag_pt;
unsigned page_diag_release;
unsigned page_diag_exec_free, page_diag_exec_skip;
unsigned page_diag_pt_free;
unsigned page_diag_kstack, page_diag_cd, page_diag_kern, page_diag_aio;
/* S572: invalid/double releases are quarantined, never put on the free list. */
unsigned page_diag_bad_ref, page_diag_bad_free;
unsigned page_diag_tlb_pin, as_diag_deferred, as_diag_reclaimed, as_diag_leak;
/* S574-B: address spaces dropped because the deferred-reclaim queue was full. */
unsigned as_diag_qfull;


/* 中文：把物理地址换算为 COW 引用计数表索引，超出表覆盖范围返回 0 */
/* EN: Convert a physical address into an index in the COW reference-count table, returning 0
 * when out of range
 */
unsigned
page_index(unsigned pa)
{
	unsigned i = pa >> 12;

	if (page_ref == 0 || i >= page_ref_pages)
		return (0);
	return (i);
}


/* 中文：设置物理页的 COW 引用计数值，超出表范围则忽略 */
/* EN: Set the COW reference count for a physical page, ignoring pages outside the table */
static void
page_ref_set(unsigned pa, unsigned v)
{
	unsigned i = page_index(pa);

	if (i != 0)
		page_ref[i] = (unsigned short)v;
}


/* 中文：读取物理页的 COW 引用计数，超出表范围的页视作独占返回 1 */
/* EN: Get the COW reference count of a physical page, returning 1 (treated as unshared) for
 * pages outside the table
 */
unsigned
page_ref_get(unsigned pa)
{
	unsigned i = page_index(pa);

	return (i != 0 ? page_ref[i] : 1);
}


/*
 * S431: atomic 16-bit add.  The refcounts are read and written from more
 * than one CPU now (a fork on CPU A bumps the count while the other process
 * on CPU B drops it in exit), and a plain ++ compiles to load/add/store, so
 * two CPUs could lose an increment and page_put() would then free a page
 * that is still mapped.
 * S432: the `lock xaddw` that used to be inlined here moved to
 * the port's atomic.c (atomic_xadd16) - asmble.md keeps all assembly under
 * arch/.  Same instruction, same "returns the old value" contract, which is
 * what the "am I the last user" decision below needs.
 * 16 位原子加。引用计数现在会被多个 CPU 触碰（A 核 fork 时加，B 核 exit 时减），
 * 普通 ++ 会编译成 load/add/store，两个 CPU 可能丢掉一次自增，page_put() 就会
 * 释放仍在映射的页。S432：原先内联在这里的 `lock xaddw` 移到
 * the port's atomic.c（atomic_xadd16），语义不变——仍返回旧值。
 */
static unsigned
page_ref_add(unsigned pa, int delta)
{
	unsigned i = page_index(pa);

	if (i == 0)
		return (0);
	return ((unsigned)atomic_xadd16(&page_ref[i], delta));
}


/* 中文：递增物理页的 COW 引用计数（原子），超出表范围则忽略 */
/* EN: Atomically increment a physical page's COW reference count, ignoring pages outside the
 * table
 */
void
page_ref_inc(unsigned pa)
{

	(void)page_ref_add(pa, 1);
}


/* 中文：释放对物理页的一次引用（原子）：旧值大于 1 只递减，否则清零并放回空闲链表 */
/* EN: Release one reference to a physical page (atomically): decrement when the old value was
 * above 1, otherwise clear it and return the page to the free list
 */
void
page_put(unsigned pa)
{
	unsigned old;

	if (pa == 0 || (pa & (PAGE_SIZE - 1)) != 0 || pa < 0x100000 ||
	    pa >= mem_phys_limit) {
		page_diag_bad_ref++;
		printf("page: bad put pa %x pid %d tid %d cpu %d pc %p\n", pa,
		    cur != 0 ? cur->uk_pid : -1,
		    cur_thread != 0 ? cur_thread->t_tid : -1, cpu_id(),
		    __builtin_return_address(0));
		return;
	}
	/*
	 * Pages outside the reference table keep the historical "exclusive
	 * owner" behaviour.  Test coverage directly: page_index() returns 0
	 * both for an out-of-range index and for a missing table, and 0 is
	 * also a valid index on ports whose RAM starts at physical zero.
	 */
	if (page_ref == 0 || (pa >> 12) >= page_ref_pages) {
		page_free(pa);
		return;
	}
	old = page_ref_get(pa);
	if (old == 0) {
		page_diag_bad_ref++;
		printf("page: double put pa %x pid %d tid %d cpu %d pc %p\n", pa,
		    cur != 0 ? cur->uk_pid : -1,
		    cur_thread != 0 ? cur_thread->t_tid : -1, cpu_id(),
		    __builtin_return_address(0));
		return;
	}
	old = page_ref_add(pa, -1);
	if (old == 0) {
		page_diag_bad_ref++;
		return;			/* another CPU already dropped it */
	}
	if (old > 1)
		return;			/* another mapping still uses it */
	page_ref_set(pa, 0);
	page_free(pa);
}


unsigned
page_alloc(void)
{
	unsigned pa;
	void *ret = __builtin_return_address(0);

	/*
	 * S430: pop under page_lock.  The reclaim hook stays *outside* it -
	 * zcomp_reclaim() frees pages through page_free(), and taking the lock
	 * there would self-deadlock on a non-recursive spinlock.
	 */
	qspin_lock(&page_lock);
	while (page_free_list != 0) {
		unsigned *p = (unsigned *)pmap_as_kmap(page_free_list);

		pa = page_free_list;
		page_free_list = *p;
		if (pa < 0x100000) {		/* S7.8.5.5: never */
			qspin_unlock(&page_lock);
			page_low_report("alloc", pa, ret);
			page_low_warn--;
			qspin_lock(&page_lock);
			continue;
		}
		page_nalloc++;
		page_ninuse++;
		page_ref_set(pa, 1);
		bm_free_clear(pa);
		qspin_unlock(&page_lock);
		return (pa);
	}
	qspin_unlock(&page_lock);

	/*
	 * Memory-pressure hook: before bumping into more RAM, try to compress
	 * a few private anonymous pages.  The compressed pages stay in RAM,
	 * so this trades CPU for headroom instead of going to swap (there is
	 * no swap device in this port).
	 * 内存压力钩子：在继续向物理内存推进之前，先压缩少量进程私有匿名页。
	 * 压缩后的页仍在 RAM 中，用 CPU 换空间，而不是写 swap（本端口没有
	 * swap 设备）。
	 */
	if (page_ninuse > (unsigned)reclaim_watermark() &&
	    !in_zcomp && !in_fault && cur != 0)
		(void)zcomp_reclaim(8);

	qspin_lock(&page_lock);
	while (page_free_list != 0) {
		unsigned *p = (unsigned *)pmap_as_kmap(page_free_list);

		pa = page_free_list;
		page_free_list = *p;
		if (pa < 0x100000) {		/* S7.8.5.5: never */
			qspin_unlock(&page_lock);
			page_low_report("alloc", pa, ret);
			page_low_warn--;
			qspin_lock(&page_lock);
			continue;
		}
		page_nalloc++;
		page_ninuse++;
		page_ref_set(pa, 1);
		bm_free_clear(pa);
		qspin_unlock(&page_lock);
		return (pa);
	}
	pa = next_pa;
	if (pa == 0)
		panic("usermode: page_alloc before page_alloc_set_floor");
	next_pa += PAGE_SIZE;
	/*
	 * Ceiling comes from the boot memory plan (S411), which uses 64-bit
	 * arithmetic on the BIOS/E801 page count.  The old `physmem << 12`
	 * expression wrapped to 0 on a 4 GB guest and disabled the check.
	 * 上界来自启动内存规划（S411），用 64 位运算处理 BIOS/E801 页数；
	 * 旧的 `physmem << 12` 在 4GB guest 上会回绕成 0，等于取消检查。
	 */
	if ((unsigned long long)next_pa >= (unsigned long long)mem_phys_limit) {
		/* S574: runtime callers propagate 0 and fail the current operation;
		 * early boot still cannot continue without physical memory. */
		if (!page_runtime_ready)
			panic("usermode: out of physical memory");
		if (page_diag_oom++ == 0)
			printf("vm: first runtime OOM allocation failure (pid %d)\n",
			    cur ? cur->uk_pid : -1);
		next_pa = pa;
		qspin_unlock(&page_lock);
		return (0);
	}
	page_nalloc++;
	page_ninuse++;
	page_ref_set(pa, 1);
	bm_free_clear(pa);	/* S574 item 9: bump frame starts allocated */
	qspin_unlock(&page_lock);
	return (pa);
}


/* 中文：释放一页物理内存：忽略非法地址，把页压入 LIFO 空闲链表并更新引用计数与统计 */
/* EN: Free a physical page: ignore invalid addresses, push it on the LIFO free list and update
 * refcount and statistics
 */
void
page_free(unsigned pa)
{
	unsigned *p;

	if (pa == 0 || (pa & (PAGE_SIZE - 1)) != 0 ||
	    pa >= mem_phys_limit) {
		page_diag_bad_free++;
		printf("page: invalid free pa %x pc %p\n", pa,
		    __builtin_return_address(0));
		return;
	}
	/*
	 * S7.8.5.5: a page below 1 MB is never ours to give away - refuse it
	 * and name the caller.  See page_low_report() for why this is the
	 * 0x07200720 wild jump (VGA text buffer in a user stack).
	 * 中文：1MB 以下的页从来不属于可分配范围——拒绝，并报出调用者。原因见
	 * page_low_report()：这正是 0x07200720 野跳（用户栈里出现 VGA 文本缓冲）。
	 */
	if (pa < 0x100000) {
		page_low_report("free", pa, __builtin_return_address(0));
		return;
	}
	/* S7.8.5.7: never give a kernel page table back to the pool */
	page_pt_report("free", pa & ~(PAGE_SIZE - 1), __builtin_return_address(0));
	/*
	 * S439: a page that reaches the free list with a live reference count
	 * is the source of every "the process's own text page vanished" crash
	 * on this port.  Whoever still maps it keeps using memory that the
	 * next allocation hands to somebody else - and once that somebody is
	 * a page table, the victim reads physical addresses (0x7200720 in the
	 * last soak was a page directory) and dies with SIGSEGV several
	 * rounds later, far from the free.
	 *
	 * A legitimate free always sees ref == 1 (a page we just allocated)
	 * or 0 (page_put() decremented it to zero first), so ref > 1 here is
	 * never right: say so, with the process that did it.
	 * 中文：带着活引用计数回到空闲链表的页，是本端所有"进程自己的代码页消失"
	 * 崩溃的来源：还映射着它的那一方会继续用一块下一轮就发给别人的内存——一旦
	 * 拿到它的是页表，受害者就会读到物理地址（上次 soak 里的 0x7200720 是一个
	 * 页目录）并在若干轮之后死掉，离真正释放它的地方很远。
	 * 合法的释放看到的计数一定是 1（刚分配的页）或 0（page_put 已经减到 0），
	 * 所以这里 > 1 从来不对：打出来，并带上做这件事的进程。
	 */
	if (page_ref_get(pa) > 1)
		printf("page: free %x ref %u pid %d tid %d cpu %d\n", pa,
		    page_ref_get(pa), cur != 0 ? cur->uk_pid : -1,
		    cur_thread != 0 ? cur_thread->t_tid : -1, cpu_id());
	/*
	 * S7.8.5 probe: a page directory has no extra reference of its own -
	 * page_alloc() hands it out with ref 1 and the owner keeps it until
	 * free_address_space() - so the "ref > 1" test above can never catch a
	 * directory that is freed while another process still runs on it.
	 * That is exactly the shell crash: its PD frame ended up holding three
	 * kernel PDEs and nothing else.  Ask the process table instead: is this
	 * frame the live PD of a process other than the one doing the free?
	 * 中文：页目录帧自己不带额外引用——page_alloc() 给它 ref 1，属主一直用到
	 * free_address_space()——所以上面的 "ref > 1" 抓不到"别的进程还在用的页目录
	 * 被释放"。shell 崩溃正是如此：它的页目录帧里只剩 3 个内核 PDE。改成问进程
	 * 表：这一帧是不是"除施放者之外某个活进程"的页目录？
	 */
	{
		int k;

		for (k = 0; k < NPROC; k++) {
			struct process *q = &procs[k];

			if (q == cur || q->uk_state == P_FREE ||
			    q->uk_pd == 0 || q->uk_pd != pa)
				continue;
			printf("page: free LIVE PD %x of pid %d by pid %d "
			    "tid %d cpu %d\n", pa, q->uk_pid,
			    cur != 0 ? cur->uk_pid : -1,
			    cur_thread != 0 ? cur_thread->t_tid : -1,
			    cpu_id());
			break;
		}
	}
	/*
	 * S574 item 9: free bitmap duplicate check, inside the same page_lock
	 * critical section that splices the list below.  The frame already shows
	 * as free in the bitmap, which means one of two things happened:
	 *   - a legal release was followed by another free of the same PA
	 *     ("double free");
	 *   - an already-free frame still sitting on the list was enqueued a
	 *     second time ("second enqueue").
	 *
	 * Locking decision: test and set live under page_lock together with the
	 * list mutation, so two CPUs freeing the same frame serialize here: the
	 * first enqueuer sets the bit, the second sees it set and is rejected.
	 * No new lock is taken and the existing outer -> page_lock order
	 * (bio/tmpfs/pc -> page_lock, see the comments in those files) is
	 * unchanged.  The rejection counter is bumped under the lock; the
	 * diagnostic line is printed after releasing it, so a spinlock is never
	 * held across console output.
	 *
	 * Why we can only reject, not fix: the free-list link lives in the first
	 * word of the freed frame.  A second push would splice that same word in
	 * twice, so the LIFO list would cycle or merge and every later alloc/free
	 * would walk a corrupted list.  This allocator keeps no per-node ownership
	 * record, so there is no safe way to detach the existing list entry; the
	 * only correct action is to count the attempt, leave the existing list
	 * and bit untouched, and return without enqueuing.  Do not call
	 * page_ref_set() here either: the frame already reads free in the ref
	 * table (or is untracked), and touching it would only add a second write
	 * to a frame we do not own for this release.
	 *
	 * Residual race: a free racing an allocation of the same PA is an
	 * ownership problem the refcount path (page_put) already guards; the
	 * bitmap does not attempt to arbitrate that.  A free that arrives while
	 * the frame is legitimately allocated reads bit 0 and is accepted, so
	 * the bitmap never turns a legal release into a false double-free.
	 * 中文：位图重复检查，与下方链表挂接同在 page_lock 临界区内。帧已置空闲只
	 * 可能是：合法释放后又对同一 PA 释放一次（double free）；或仍在链上的帧被
	 * 二次入链。加锁判断：查位与位置同在 page_lock 下、与链表变更串行，两核同释
	 * 一帧时先入链者置位，后到者见位已置被拒。不新增锁，既有 外层 -> page_lock
	 * 锁序不变。拒绝计数在锁内加，诊断行在解锁后打印，自旋锁不跨控制台输出。
	 * 只能拒绝不能修：链表链接字在被释帧首字，二次挂接会把同一链接字挂两次，
	 * LIFO 链表成环/合并；分配器不存逐节点归属记录，无法安全摘出旧表项，只能
	 * 计数、链表与位不动、不入链，也不改引用计数表。残余：与分配竞态的同一 PA
	 * 释放属引用计数路径已负责的归属问题，位图不做仲裁；合法分配态的帧读位 0
	 * 被接受，不会误判正常释放。
	 */
	qspin_lock(&page_lock);
	if (bm_free_test(pa)) {
		page_diag_df++;
		qspin_unlock(&page_lock);
		printf("page: double-free/second-enqueue pa %x pid %d tid %d cpu %d pc %p\n",
		    pa, cur != 0 ? cur->uk_pid : -1,
		    cur_thread != 0 ? cur_thread->t_tid : -1, cpu_id(),
		    __builtin_return_address(0));
		return;
	}
	p = (unsigned *)pmap_as_kmap(pa);
	*p = page_free_list;
	page_free_list = pa;
	bm_free_set(pa);	/* S574 item 9: record the frame as on the free list */
	page_ref_set(pa, 0);
	page_nfree++;
	if (page_ninuse > 0)
		page_ninuse--;
	qspin_unlock(&page_lock);
}


/*
 * Exported to the pmap layer (<sys/phy_page.h>).  Thin wrappers so the
 * allocator's internal bookkeeping stays private: pmap_as.c builds page
 * tables and clones address spaces, and therefore consumes physical pages.
 * The names deliberately avoid vm_page_* (see the header).
 * 导出给 pmap 层（<sys/phy_page.h>）。薄包装，分配器内部记账保持私有：
 * pmap_as.c 建页表、克隆地址空间，因此要消费物理页。名字刻意避开
 * vm_page_*（见头文件）。
 */
unsigned
phy_page_alloc(void)
{

	return (page_alloc());
}


void
phy_page_free(unsigned pa)
{

	page_free(pa);
}


void
phy_page_put(unsigned pa)
{

	page_put(pa);
}


void
phy_page_ref_inc(unsigned pa)
{

	page_ref_inc(pa);
}


unsigned
phy_page_ref_get(unsigned pa)
{

	return (page_ref_get(pa));
}


/* 中文：把物理页 pa 映射到临时窗口并整页清零 */
/* EN: Map physical page pa into the scratch window and zero the entire page */
void
zero_page(unsigned pa)
{
	char *p = pmap_as_kmap(pa);
	int i;

	for (i = 0; i < PAGE_SIZE; i++)
		p[i] = 0;
}
