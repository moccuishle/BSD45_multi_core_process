/*
 * vm_fault.c - split out of kernel/sys/usermode.c (S534).
 * 由 usermode.c 按 4.5BSD 模块拆分，逻辑与拆分前逐行等价。
 */
#include <sys/um_private.h>
extern int bsd45_dbg_verbose;

/* static forward declarations (same file only) */
static int demand_zero_addr(unsigned va);
static int user_page_fault_locked(unsigned va, unsigned err);
static void user_stack_dump(unsigned usp);
static void user_fault_dump(unsigned pc, unsigned va, unsigned usp);

unsigned	cow_faults;

unsigned	cow_copies;

unsigned	cow_shared;


/*
 * S410: set while a user page fault is being handled.
 *
 * page_alloc() reclaims by compressing private anonymous pages of the current
 * process.  Doing that inside the fault path livelocks: the fault allocates a
 * page (triggering reclaim), reclaim compresses the page the handler is about
 * to write or the page the retried instruction is about to touch, the
 * instruction faults again, and the two chase each other.  With 1000 children
 * this wedged the machine at child 417 with CR2 pinned on one stack page.
 * 用户缺页处理期间置位。page_alloc() 的回收会压缩当前进程的私有匿名页，若在
 * 缺页路径里做，就会自锁：缺页分配一页（触发回收），回收又压缩了处理程序即将
 * 写入的页或重试指令要访问的页，指令再次缺页，两者互相追逐。1000 个子进程时
 * 机器就卡在第 417 个，CR2 固定在某一个栈页上。
 */
/*
 * S431: per CPU.  It used to be one global flag, which meant a fault on CPU
 * A also silenced reclaim for a faulting CPU B - and, worse, CPU B clearing
 * the flag when it finished re-enabled reclaim inside CPU A's handler, which
 * is exactly the livelock described above.  Only the CPU that is actually
 * inside its own fault handler may suppress its own reclaim.
 * 改为每 CPU 一份。原来是全局标志：A 核缺页会让 B 核的缺页也失去保护；更糟的是
 * B 核退出处理时把标志清掉，A 核的处理程序里回收又被放开，正是上面那种活锁。
 * 只有真正处在自己缺页处理中的 CPU 才能抑制自己的回收。
 */
int in_fault_cpu[MAXCPU];


/* 中文：按需填充 mmap 映射页：匿名映射分配零页，共享文件映射页缓存页本身，私有映射拷贝一份并解除页缓存引用 */
/* EN: Demand-fill an mmap page: anonymous mappings get a zeroed page, shared file mappings map
 * the cache page itself, private mappings copy it and drop the cache reference
 */
int
mmap_fault(unsigned va)
{
	struct kvma *v = vma_find(cur, va);
	unsigned idx, pa;
	unsigned char *src;
	int maprc;

	if (v == 0) {
		static int nv_log;
		if (bsd45_dbg_verbose && nv_log++ < 8)
			printf("mmap_fault: no vma va=%x\n", va);
		return (0);
	}
	if (va >= 0x49040000 && va < 0x49070000) {
		static int pv_log;
		if (bsd45_dbg_verbose && pv_log++ < 40)
			printf("mmap_fault: va=%x prot=%x flags=%x vma=%x+%x\n",
			    va, v->prot, v->flags, v->start, v->len);
	}
	idx = (v->off + (va - v->start)) / PAGE_SIZE;
	if (v->vp == 0) {
		/* anonymous mapping: zero page on first touch */
		pa = page_alloc();
		if (pa == 0)
			return (0);
		page_diag_fault++;	/* S557 */
		zero_page(pa);
		/* S431: a concurrent touch of the same page may have won.
		 * A negative result is allocation failure, not a lost race. */
		maprc = user_map_if_absent(cur->uk_pd, va, pa, v->prot);
		if (maprc <= 0)
			page_free(pa);
		return (maprc < 0 ? 0 : 1);
	}
	pa = pagecache_get(v->vp, idx, &src);
	if (pa == 0)
		return (0);
	if (v->flags & MAP_SHARED) {
		/* shared file page: the PTE owns this cache pin exactly once */
		maprc = user_map_if_absent(cur->uk_pd, va, pa, v->prot);
		if (maprc <= 0)
			pagecache_unref(v->vp, idx);
		return (maprc < 0 ? 0 : 1);
	}
	/* private file page: copy the cache page into a process-owned page */
	{
		unsigned pa2 = page_alloc();
		char *dst;

		if (pa2 == 0) {
			pagecache_unref(v->vp, idx);
			return (0);
		}
		dst = pmap_as_kmap(pa2);
		page_diag_fault++;	/* S557 */
		zero_page(pa2);
		bcopy(src, dst, PAGE_SIZE);
		/* S431: idempotent install; on a lost race drop our copy but
		 * still give back the page-cache reference taken above. */
		maprc = user_map_if_absent(cur->uk_pd, va, pa2, v->prot);
		if (maprc <= 0)
			page_free(pa2);
		pagecache_unref(v->vp, idx);
		if (maprc < 0)
			return (0);
	}
	return (1);
}


/* 中文：压缩页缺页重填：把 PG_ZCOMP 压缩槽的页解压回物理页，重装 PTE 并激活地址空间；失败返回 0 */
/* EN: Refill a compressed-page fault: decompress a PG_ZCOMP slot back into a physical page,
 * reinstall the PTE and activate the address space; returns 0 on failure
 */
int
zcomp_refault(unsigned va)
{
	struct pmap_pte p;
	unsigned slot, pa;
	char *dst;

	/*
	 * S431: check the compressed PTE and install the new one under the
	 * pmap lock.  Without it two CPUs faulting the same slot could both
	 * decompress it and the loser would overwrite the winner's PTE,
	 * leaking a page and (because zcomp_load() frees the slot) losing the
	 * data of the mapping that had just been made present.
	 * 在 pmap 锁内检查压缩 PTE 并安装新 PTE。否则两个 CPU 同时缺页到同一个
	 * 槽时会各解压一遍，后写者覆盖先写者的 PTE，泄漏一页；而 zcomp_load()
	 * 已经释放了槽，刚变成 present 的那个映射的数据也随之丢失。
	 */
	pmap_as_lock();
	if (!pmap_as_lookup(cur->uk_pd, va & ~(PAGE_SIZE - 1), &p)) {
		pmap_as_unlock();
		return (0);
	}
	if (p.present) {
		/*
		 * Already present and not COW: either another thread of this
		 * process fixed it, or this is a protection fault (write to a
		 * read-only page).  Keep the original verdict - "not handled" -
		 * because claiming success here would retry the instruction,
		 * and this port never shoots down TLB entries of other CPUs
		 * (ipi_tlb stays 0), so a stale read-only entry would fault
		 * again forever.
		 * 已 present 且不是 COW：要么别的线程修好了，要么这是保护性错误
		 * （写只读页）。维持原判"未处理"：报成功会重试指令，而本端口从不
		 * 给别的核冲刷 TLB（ipi_tlb 恒为 0），过期的只读表项会让它一直
		 * 缺页下去。
		 */
		pmap_as_unlock();
		return (0);
	}
	if (!p.zcomp) {
		pmap_as_unlock();
		return (0);
	}
	slot = p.pa >> 12;
	pa = page_alloc();
	if (pa == 0) {
		pmap_as_unlock();
		return (0);		/* keep the compressed slot for retry */
	}
	page_diag_fault++;		/* S557 */
	dst = pmap_as_kmap(pa);
	if (zcomp_load(slot, dst) < 0) {
		page_put(pa);
		pmap_as_unmap(cur->uk_pd, va & ~(PAGE_SIZE - 1));
		pmap_as_unlock();
		return (0);
	}
	(void)pmap_as_replace(cur->uk_pd, va & ~(PAGE_SIZE - 1), pa,
	    PROT_READ | PROT_WRITE);
	pmap_as_unlock();
	/*
	 * S7.9.5: the slot just became a present page.  A sibling thread that
	 * still caches "not present" for this address would refault and
	 * decompress the same slot a second time - allocating and leaking a
	 * second frame while both CPUs believe they own the page.  Flush the
	 * other CPUs, not just this one.
	 * 中文：这个槽刚变成 present 页。仍缓存着"不存在"的兄弟线程会再次缺页、
	 * 把同一个槽解压第二遍——多分配并泄漏一张帧，而两个核都以为自己拥有这一页。
	 * 要冲刷别的核，不只是本核。
	 */
	smp_tlb_shootdown(va & ~(PAGE_SIZE - 1));
	if (hal_address_space_current() != cur->uk_pd)
		hal_address_space_activate(cur->uk_pd);
	return (1);
}


/*
 * COW clone walks only hardware-present PTEs.  Materialize compressed
 * entries before fork so they are neither silently dropped nor copied
 * without their slot ownership.  The pages become ordinary anonymous COW
 * pages; a later reclaim pass may compress them again independently.
 */
int
vm_prepare_fork(void)
{
	struct pmap_pte pte;
	unsigned va = 0;

	while (pmap_as_next(cur->uk_pd, va, PMAP_AS_USER_LIMIT, &va, &pte)) {
		if (pte.zcomp && !zcomp_refault(va))
			return (-ENOMEM);
		va += PAGE_SIZE;
	}
	return (0);
}


/*
 * Demand-zero heap page: a not-present access below the current brk gets a
 * fresh zero page mapped read/write.  Anything outside [heap_start, brk)
 * is still an invalid access and becomes SIGSEGV.
 * 按需零页：访问当前 brk 以下但尚未映射的地址时，分配并映射一个零页；
 * 堆范围之外的访问仍是非法访问，最终投递 SIGSEGV。
 */
/*
 * Is this an address demand_page() may zero-fill?  Split out so callers can
 * ask the question before touching anything.
 * 这个地址是否属于 demand_page() 可以零填的范围？单独抽出来，方便调用方在动手
 * 之前先判断。
 */
static int
demand_zero_addr(unsigned va)
{
	unsigned page = va & ~(PAGE_SIZE - 1);
	unsigned tbase, tend;

	if (cur == 0)
		return (0);
	if (page >= USER_HEAP_START && page < cur->uk_brk_mapped)
		return (1);		/* heap */

	/*
	 * S573: reserve the lowest page of every fixed stack slot as a
	 * guard.  Stack growth is downward, so an overflow faults here
	 * instead of obtaining a page in the neighbouring slot.  Threads
	 * share the process address space: do NOT reject an address merely
	 * because it belongs to another tid's slot.  Custom stacks supplied
	 * to thread_create() are outside this allocator and are not covered.
	 */
	tbase = USER_STACK_TOP - USER_STACK_SIZE;
	if (page == tbase)
		return (0);
	if (page > tbase && page < USER_STACK_TOP)
		return (1);		/* main 2 MB stack (S411) */

	tbase = UTHREAD_STACK_BASE;
	tend = tbase + UTHREAD_STACKS * UTHREAD_STACK_SIZE;
	if (page >= tbase && page < tend) {
		if ((page - tbase) % UTHREAD_STACK_SIZE == 0)
			return (0);	/* bottom page of a thread slot */
		return (1);
	}
	return (0);
}


/* 中文：按需零页缺页处理：堆或栈范围内的未映射访问分配一个零页映射并激活地址空间，范围外返回 0 */
/* EN: Handle demand-zero faults: map a fresh zeroed page for unmapped heap/stack accesses and
 * activate the address space, returning 0 outside those ranges
 */
int
demand_page(unsigned va)
{
	unsigned page = va & ~(PAGE_SIZE - 1);
	unsigned pa;
	int maprc;

	if (!demand_zero_addr(va))
		return (0);
	pa = page_alloc();
	if (pa == 0)
		return (0);
	page_diag_fault++;		/* S557 */
	zero_page(pa);
	maprc = user_map_if_absent(cur->uk_pd, page, pa,
	    PROT_READ | PROT_WRITE);
	if (maprc <= 0)
		page_free(pa);		/* lost race or PT allocation failure */
	if (maprc < 0)
		return (0);
	hal_address_space_activate(cur->uk_pd);
	return (1);
}


/*
 * Write fault on a COW page: if we are the last user just make it
 * writable, otherwise allocate and copy.  Returns 1 when handled.
 *
 * S431: read the COW PTE, take ownership and install the result as one pmap
 * critical section.  Two threads of the same process faulting on one shared
 * page used to be serialized by the BKL; the pmap lock keeps that ordering.
 * The loser sees a PTE that is already private, and reports "not handled" -
 * unchanged from before, because this port never shoots down another CPU's
 * TLB entry and claiming success could retry a stale read-only mapping
 * forever.
 * 把"读 COW PTE、取得所有权、写回结果"合成一段 pmap 临界区。后到者看到 PTE
 * 已经私有，仍按"未处理"返回——本端口不给别的核冲刷 TLB，报成功可能让过期的
 * 只读映射无限重试。
 */
int
cow_fault(unsigned va)
{
	struct pmap_pte p;
	unsigned pa, npa;
	char *s, *d;

	pmap_as_lock();
	if (!pmap_as_lookup(cur->uk_pd, va & ~(PAGE_SIZE - 1), &p)) {
		pmap_as_unlock();
		return (0);
	}
	if (p.present && !p.cow) {
		/*
		 * Present and not COW: either another thread of this process
		 * already fixed it, or this is a write to a read-only page.
		 * Keep the original verdict ("not handled"); claiming success
		 * would retry the instruction, and this port never shoots down
		 * another CPU's TLB entry (ipi_tlb stays 0), so a stale
		 * read-only entry would fault forever.
		 * 已 present 且不是 COW：要么别的线程已修好，要么这是写只读页。
		 * 维持原判"未处理"：报成功会重试指令，而本端口不给别的核冲刷 TLB
		 * （ipi_tlb 恒为 0），过期的只读表项会让它一直缺页。
		 */
		pmap_as_unlock();
		return (0);
	}
	if (!p.present) {
		pmap_as_unlock();
		return (0);
	}
	pa = p.pa;
	cow_faults++;
	if (page_ref_get(pa) <= 1) {
		/* sole owner: keep the page, drop the COW marker */
		pmap_as_make_writable(cur->uk_pd, va & ~(PAGE_SIZE - 1));
	} else {
		npa = page_alloc();
		if (npa == 0) {
			pmap_as_unlock();
			return (0);	/* original COW PTE and ref stay intact */
		}
		page_diag_fault++;	/* S557 */
		s = pmap_as_kmap(pa);
		d = pmap_as_kmap_alt(npa);
		bcopy(s, d, PAGE_SIZE);
		page_put(pa);
		(void)pmap_as_replace(cur->uk_pd, va & ~(PAGE_SIZE - 1),
		    npa, PROT_READ | PROT_WRITE);
		cow_copies++;
	}
	pmap_as_unlock();
	/*
	 * S7.9.5: the entry changed from read-only-COW to writable, or to a
	 * private copy.  A sibling thread of this process may be running this
	 * very page on another CPU with the old translation cached; without a
	 * shootdown it keeps writing through the stale read-only entry, which
	 * either faults forever or - worse - writes into the frame this CPU just
	 * handed to the child.  Reloading CR3 locally only fixes this CPU.
	 * 中文：这一项从"只读-COW"变成可写，或换成了私有副本。本进程的兄弟线程
	 * 可能正在另一个核上跑同一页，TLB 里还是旧翻译；不冲刷它就会一直用过期
	 * 的只读项，要么反复缺页，要么更糟——写进本核刚交给子进程的那张帧。
	 * 只在本核重载 CR3 只修了本核。
	 */
	smp_tlb_shootdown(va & ~(PAGE_SIZE - 1));
	if (hal_address_space_current() != cur->uk_pd)
		hal_address_space_activate(cur->uk_pd);
	return (1);
}


/* 中文：用户态缺页入口：非 present 页交给压缩重填/按需零页/mmap 缺页处理，COW 写故障则独占或复制页，返回是否处理成功 */
/* EN: User page-fault entry: route not-present faults to zcomp/demand-zero/mmap handlers and
 * handle COW write faults by taking ownership or copying, returning whether handled
 */
static int user_page_fault_locked(unsigned, unsigned);


static unsigned pf_single, pf_multi;	/* S473: fault buckets, see S471 block */

int
user_page_fault(unsigned va, unsigned err)
{
	int r;

	/*
	 * S410: mark the fault path so page_alloc() does not try to reclaim
	 * (compress) pages out from under the handler.  See in_fault.
	 * S410：标记缺页路径，避免 page_alloc() 在处理过程中压缩页面（见 in_fault）。
	 */
	/*
	 * S413: a page fault edits page tables, the zcomp cache and the COW
	 * tables - all still single-writer structures, and page_alloc() reaches
	 * malloc() through pmap_enter() (which only masks interrupts, never
	 * takes an SMP lock).  Take the BKL like a syscall; nesting is counted,
	 * so a fault inside a syscall (ucopyin) is free.  P3 (faults off the
	 * BKL) has to wait until that allocator path is SMP-safe - see §7.3.
	 * S413：缺页要改页表、zcomp 缓存和 COW 表，且 page_alloc() 经 pmap_enter()
	 * 会走到 malloc()（后者只关中断、没有 SMP 锁）。所以和系统调用一样进
	 * BKL；嵌套会计数，系统调用内部缺页不额外加锁。P3（缺页离开 BKL）必须
	 * 等那条分配路径 SMP 安全之后再做，见 §7.3。
	 */
	/*
	 * S473: split the load by whether the faulting process has a sibling
	 * thread.  Single-threaded is the only subset a BKL-free path could
	 * take without first proving cross-CPU PTE invalidation, so the ratio
	 * of these two counters bounds what P3 could ever buy.
	 * 中文：按"缺页进程是否有兄弟线程"分桶。只有单线程这一子集才能在未证明
	 * 跨核 PTE 失效之前做成免 BKL，所以这两个计数的比值就是 P3 的收益上界。
	 */
	if (cur != 0) {
		if (cur->uk_p_nthreads <= 1)
			pf_single++;
		else
			pf_multi++;
	}
	smp_bkl_enter();
	in_fault = 1;
	r = user_page_fault_locked(va, err);
	in_fault = 0;
	smp_bkl_exit();
	return (r);
}


/*
 * S471: fault-type profile, for sizing P3 (page faults off the BKL) instead of
 * guessing which handler dominates.  Counters only - no behaviour change.
 *
 * Why this exists: P3 was attempted twice (§7.3, S430) and both attempts ended
 * in triple faults, because the fault handlers reach page_alloc() -> pmap_enter()
 * -> malloc(), which is only "interrupts masked", not SMP-safe.  Before touching
 * the locking again we need to know what the faults actually are: a COW fault
 * needs the COW table and a copy, a zero-fill needs a page from the allocator,
 * a zcomp refault needs the decompressor - they have very different prerequisites.
 *
 * 中文：缺页类型画像，用来给 P3（缺页离开 BKL）定量，而不是靠猜。只加计数、不改行为。
 * P3 在 §7.3/S430 试过两次都以 triple fault 收场，因为处理路径经 page_alloc() →
 * pmap_enter() → malloc()，而那条分配路径只关中断、不是 SMP 安全的。再动锁之前要
 * 先知道缺页到底是什么：COW 要 COW 表与一次拷贝，零页填充要向分配器要页，
 * zcomp 重缺页要解压器——三者前置条件完全不同。
 */
static unsigned pf_notuser, pf_present_ro, pf_zcomp, pf_demand, pf_mmap, pf_cow;

/*
 * S473: how much of the fault load could even be *considered* for a BKL-free
 * path.  A fault taken by a single-threaded process cannot race with another
 * CPU in the same address space (only one CPU can be in that pd at a time), so
 * it is the only subset that could be made safe without solving cross-CPU PTE
 * invalidation first.  A multi-threaded process needs the full shootdown
 * audit.  Splitting the counts here turns "is P3 worth it" into a number.
 * 中文：S473——把缺页按"单线程进程 / 多线程进程"分桶。单线程进程的缺页不可能与
 * 另一个核在同一地址空间竞争（同一 pd 同时只可能有一个核在跑），这是唯一
 * 不需要先解决跨核 PTE 失效就能做安全子集的部分；多线程进程则必须等完整的
 * shootdown 审计。分桶之后"P3 值不值得做"就是一个数字问题。
 */

void
cow_print(void)
{

	printf("cow: shared %d faults %d copies %d\n",
	    cow_shared, cow_faults, cow_copies);
	printf("pf: notuser %u present_ro %u zcomp %u demand %u mmap %u cow %u "
	    "single %u multi %u\n",
	    pf_notuser, pf_present_ro, pf_zcomp, pf_demand, pf_mmap, pf_cow,
	    pf_single, pf_multi);
}


static int
user_page_fault_locked(unsigned va, unsigned err)
{

	if (cur == 0)
		return (0);
	if ((err & 4) == 0) {		/* not a user access */
		pf_notuser++;
		return (0);
	}
	if ((err & 1) == 0) {		/* not present: compressed/heap/stack/mmap */
		if (zcomp_refault(va)) {
			pf_zcomp++;
			return (1);
		}
		if (demand_page(va)) {
			pf_demand++;
			return (1);
		}
		if (mmap_fault(va & ~(PAGE_SIZE - 1))) {
			pf_mmap++;
			return (1);
		}
		return (0);
	}
	if ((err & 7) != 7) {		/* present + write + user */
		pf_present_ro++;
		return (0);
	}
	pf_cow++;
	return (cow_fault(va));
}


/*
 * A user-mode exception (SIGSEGV/SIGFPE/SIGILL/...).  os.md mechanism 1:
 * the application dies, the kernel survives.  The faulting process is
 * terminated with the signal recorded in p_termsig so wait4() reports
 * WIFSIGNALED; the scheduler then runs another thread.
 */
/* 中文：用户态异常（SIGSEGV 等）处理：记录 p_termsig、终止该进程所有线程并调用 proc_exit，保证应用死而内核存活 */
/* EN: Handle a user-mode exception: record p_termsig, terminate all threads and call proc_exit
 * so the app dies but the kernel survives
 */
/*
 * S7.8.5: defined with the user_ok() walkers further down; the fault dump
 * below needs it and sits above them in the file.
 * 中文：与下面的 user_ok() 遍历器定义在一起；故障转储在文件中位置更靠上，故前置声明。
 */
int user_pte_val(unsigned pdpa, unsigned va, struct pmap_pte *p,
    const char *who);


/*
 * S7.8.5.4: read what the user stack actually holds at the fault.
 *
 * The wild jump has two very different causes and the fault tuple alone
 * cannot separate them: either one slot (a saved return address) was
 * overwritten, or the whole page was replaced by another page's contents
 * (which is also how `ls /bin` loses its argv in the same boot - the shell
 * reads its own variables out of a page that now belongs to someone else).
 * Printing the dwords around the user esp answers that: one bad slot means a
 * stray store, a page full of one repeated value means the page was reused
 * underneath.  Reading is safe here because the directory entry was just
 * checked present, and the window is closed with preemption off so the CR3
 * cannot change under the read.
 * 中文：把用户栈在故障时刻的真实内容打出来。野跳有两种完全不同的成因，单看
 * 故障三元组分不开：要么某个槽（保存的返回地址）被单独写坏，要么整页被换成了
 * 别人的页内容（同一批坏启动里 `ls /bin` 丢 argv 也是这个形态——shell 从一块已经
 * 属于别人的页里读自己的变量）。打印用户 esp 附近的若干双字即可分辨：单个坏槽
 * = 一次野写；整页都是同一个重复值 = 页在脚下被回收复用。因为页目录项刚验过
 * present，读是安全的；禁用抢占保证读的期间 CR3 不会被换走。
 */
static void
user_stack_dump(unsigned usp)
{
	unsigned a, base;
	struct pmap_pte p;
	int i, n = 24, printed = 0;

	if (usp < USER_LOAD || usp >= 0xC0000000)
		return;
	base = usp & ~3u;
	printf("  fault dump user esp %08x:", base);
	preempt_disable();
	for (i = 0; i < n; i++) {
		a = base + i * 4;

		if ((i == 0 || (a & (PAGE_SIZE - 1)) == 0) &&
		    (!user_pte_val(cur->uk_pd, a, &p, "faultdump.stack") ||
		    !p.present)) {
			printf(" [%08x unmapped]", a);
			break;
		}
		printf(" %08x", *(volatile unsigned *)a);
		printed++;
	}
	preempt_enable();
	if (printed > 0)
		printf("\n");
}


/*
 * S7.8.5: fault-site dump.  "sig 11 eip 7200720" alone cannot say whether the
 * user page was replaced, never mapped, or mapped to the wrong frame, and the
 * difference decides where to look next.  Print the live PTE and the page
 * reference count for the three addresses that matter: the faulting va, the
 * faulting eip and the top of the user stack.
 * 中文：故障现场转储。只看到 "sig 11 eip 7200720" 无法判断用户页是被替换、从未
 * 映射，还是映射到了错误的物理帧，而这三者的下一步完全不同。这里打印三个地址
 * 的活 PTE 与页引用计数：出错的 va、出错的 eip、用户栈顶。
 */
static void
user_fault_dump(unsigned pc, unsigned va, unsigned usp)
{
	static const char *what[3] = { "va", "pc", "stack" };
	unsigned addr[3];
	struct pmap_pte p;
	int i;

	/*
	 * S7.8.5: which directory are we even looking at?  "no page table"
	 * for the *stack top* means the directory lost its user entries (or
	 * cur->uk_pd points somewhere else).  The port prints the directory
	 * frame, how many user PDEs are present, the entries that matter and
	 * the CR3 the CPU is actually running on.
	 * 中文：先确认看的是哪个页目录。连*用户栈顶*都没有页表，意味着目录里的用户项
	 * 没了（或者 cur->uk_pd 指到了别处）。端口打印目录物理帧、现有用户 PDE 个数、
	 * 关键项，以及 CPU 当前真正的 CR3。
	 */
	pmap_as_debug_dump(cur->uk_pd, pc, va, usp);

	addr[0] = va;
	addr[1] = pc;
	/*
	 * The stack page is the one holding usp, NOT 0xbfffff00: the user
	 * stack grows down from 0xc0000000, so a live usp of 0xbfbffe14 lives
	 * in PDE 0x2fe while 0x2ff is legitimately absent.  Dumping 0x2ff
	 * always said "no page table" and hid the real page.
	 * 中文：要看的是 usp 所在页，不是 0xbfffff00：用户栈从 0xc0000000 向下长，
	 * 活的 usp（0xbfbffe14）落在 PDE 0x2fe，0x2ff 本来就该缺。一直打 0x2ff
	 * 只会得到 "no page table"，把真正的页挡住了。
	 */
	addr[2] = usp != 0 ? usp : 0xbfffff00;
	for (i = 0; i < 3; i++) {
		unsigned a = addr[i] & ~(PAGE_SIZE - 1);

		if (!pmap_as_lookup(cur->uk_pd, a, &p)) {
			printf("  fault dump %-5s %08x: no page table\n",
			    what[i], addr[i]);
			continue;
		}
		if (!p.present) {
			printf("  fault dump %-5s %08x: PTE %08x not present\n",
			    what[i], addr[i], p.raw);
			continue;
		}
		printf("  fault dump %-5s %08x: PTE %08x frame %x ref %d%s%s\n",
		    what[i], addr[i], p.raw, p.pa,
		    page_ref_get(p.pa),
		    p.writable ? " rw" : " ro",
		    p.cow ? " cow" : "");
	}
	user_stack_dump(usp);
}


void
user_fault(int sig, unsigned pc, unsigned va, unsigned usp, unsigned err)
{
	int i;

	if (cur == 0) {
		printf("\nfault in kernel context: sig %d pc %x va %x\n",
		    sig, pc, va);
		for (;;)
			hal_cpu_halt();
	}
	/*
	 * S438: name the thread, not just the process.  pthmain has three
	 * threads with one pid, and "pid 2 sig 11 eip 1" says nothing about
	 * which of them jumped to address 1 - or whether the CPU believed it
	 * was running a TCB that another CPU had already resumed.  The TCB
	 * dump that follows answers exactly that.
	 * 中文：要指出线程而不只是进程。pthmain 有三个线程共用一个 pid，
	 * "pid 2 sig 11 eip 1" 完全看不出是哪一个跳到了地址 1——也看不出这颗 CPU
	 * 是不是在跑一个已经被别的核恢复过的 TCB。后面的 TCB 转储正是回答这个的。
	 */
	printf("\nuser fault: pid %d tid %d sig %d pc %x va %x "
	    "(cpu %d state %d oncpu %d rq %d)\n",
	    cur->uk_pid,
	    cur_thread != 0 ? cur_thread->t_tid : -1, sig, pc, va,
	    cpu_id(),
	    cur_thread != 0 ? cur_thread->t_state : -1,
	    cur_thread != 0 ? cur_thread->t_oncpu : -1,
	    cur_thread != 0 ? cur_thread->t_runq_cpu : -1);
	/*
	 * S462-diagnostic: the decisive split for the intermittent sig 11.
	 * `err` says whether this was a not-present fetch fault (P=0 -> the
	 * CPU's live page directory lacks the mapping) or a present write
	 * fault (P=1/W=1 -> the cow_fault path).  `live_pd vs ukpd` says
	 * whether the faulting CPU is running with the process's own address
	 * space: if they differ, the TCB was resumed on a core whose CR3 still
	 * points at the old/other directory (the S459 exec-vs-migration
	 * window), and the PTE "present RO" printed below belongs to a
	 * directory the faulting instruction never used.
	 */
	{
		unsigned livepd = hal_address_space_current();

		printf("  fault diag: err %x  live_cr3 %x  ukpd %x  "
		    "root==ukpd %d\n", err, livepd, cur->uk_pd,
		    livepd == cur->uk_pd);
	}
	kthread_dump_all("user fault");
	user_fault_dump(pc, va, usp);
	cur->uk_p_termsig = sig;
	/* a thread-fatal signal ends the whole process (os.md 9.2/9.4) */
	for (i = 0; i < nkthread; i++) {
		struct kthread *t = &kthreads[i];

		if (t->t_used && t->t_proc == cur && t->t_tid != cur->uk_pid) {
			sched_unrunnable(t, KT_ZOMBIE);
			t->t_exitcode = 128 + sig;
		}
	}
	proc_exit(0);
}


/*
 * S7.8.5: read ONE user PTE and return its translated value, never a window
 * pointer.
 *
 * The old helper mapped the page table into SCRATCH_PT and returned a
 * pointer into that per-CPU window; a clock tick between the map and the
 * dereference let the next thread repoint the window, so the resumed walker
 * read a PTE out of an unrelated page table.  A misread "not present" is not
 * harmless - user_ok() then calls demand_page(), which installs a fresh zero
 * page over a live user page: argv strings turn into zeros (`ls /bin` exec'd
 * with argc 0) and a later return through that page jumps into whatever the
 * page now holds (the shell died at eip 7200720, a page-free-list pointer).
 * The port's lookup now keeps preemption off across map+read itself and only
 * a value leaves it.
 * 中文：S7.8.5：只读取一个用户 PTE 的翻译值，绝不把窗口指针带出去。
 *
 * 旧辅助函数把页表映射进 SCRATCH_PT 并返回每 CPU 窗口内的指针；时钟中断在
 * "映射"与"解引用"之间切走遍历者，恢复后读到的是别的页表里的 PTE。误判成
 * "不存在"并非无害——user_ok() 随后 demand_page() 会在活着的用户页上装一张
 * 新零页：argv 变成 0（`ls /bin` 以 argc 0 执行），之后从该页返回就跳到页里
 * 现在的内容（shell 死在 eip 7200720，一个页空闲链指针）。现在端口的 lookup
 * 自己在映射+读期间关抢占，只把值带出来。
 */
int
user_pte_val(unsigned pdpa, unsigned va, struct pmap_pte *p, const char *who)
{

	(void)who;
	return (pmap_as_lookup(pdpa, va, p));
}
