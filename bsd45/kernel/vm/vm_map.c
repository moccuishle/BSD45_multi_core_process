/*
 * vm_map.c - split out of kernel/sys/usermode.c (S534).
 * 由 usermode.c 按 4.5BSD 模块拆分，逻辑与拆分前逐行等价。
 */
#include <sys/um_private.h>

/* static forward declarations (same file only) */
static unsigned copy_address_space(unsigned srcpd);


/*
 * S411: user VA layout, derived from the boot memory plan instead of the
 * old fixed 48 MB heap / 512 MB mmap constants.  Defaults match a 128 MB
 * machine so the values are sane before proc_table_init() runs.
 * S411：用户地址空间布局由启动内存规划推导，默认值对应 128MB。
 */
unsigned	user_heap_max = USER_HEAP_START + (64u * 1024u * 1024u);

unsigned	mmap_base = USER_HEAP_START + (64u * 1024u * 1024u);

unsigned	mmap_limit = USER_HEAP_START + (80u * 1024u * 1024u);

void	user_layout_init(void);


/*
 * KLT address-space switch: only reload CR3 when the selected thread belongs
 * to a different process.  Threads of one process share the page directory,
 * so a same-process switch updates only the TCB (kernel stack / registers).
 * resume_user() treats a pd of 0 as "keep current CR3".
 */
unsigned
switch_pd_for(struct process *p)
{
	unsigned live_pd = hal_address_space_current();

	/*
	 * S421: compare against the LIVE CR3, not the cached cur_pd.
	 * proc_exit() switches to the idle directory with a direct
	 * hal_address_space_activate() that does not touch cur_pd, so the
	 * cache can claim "already on p's PD" while CR3 actually points at
	 * the kernel directory.  Returning 0 then makes resume_user keep the
	 * wrong CR3 and the first user instruction faults #SS (seen only on
	 * APs running fork children under proctest).
	 */
	if (p->uk_pd != live_pd) {
		cur_pd = p->uk_pd;
		return (cur_pd);
	}
	cur_pd = live_pd;		/* resync cache with reality */
	return (0);			/* same address space: do not switch page tables */
}


/*
 * Release a whole user address space: every user page, every page table and
 * the page directory itself.  The caller must have switched CR3 away from
 * this directory first.  Entries at/above PPDROFF are kernel mappings and
 * are never touched.
 */
/* 中文：释放整个用户地址空间：逐个释放用户页、压缩页槽、页表与页目录，内核映射区不碰；调用前须已切换 CR3 */
/* EN: Release a whole user address space: free every user page, compressed-page slot, page
 * table and the directory; kernel mappings untouched; caller must have switched CR3 away first
 */
/*
 * Release a whole user address space: every user page, every compression
 * slot, then the page tables and the directory itself.  The caller must have
 * switched CR3 away from this directory first.  The walk itself is port-side
 * (pmap_as_next); what to do with a mapped page is VM policy, so it stays
 * here.
 * 释放整个用户地址空间：先处理每个用户页与压缩槽，再释放页表与页目录；
 * 调用前须已切走 CR3。遍历本身在端口侧（pmap_as_next），"映射页怎么处理"属于
 * VM 策略，留在这里。
 */
int
free_address_space(unsigned pdpa, const char *tag);
static int free_as_now(unsigned pdpa, const char *tag);

/*
 * ======================================================================
 * S574: 地址空间的延迟回收（deferred address-space reclaim）
 * S574: deferred address-space reclaim
 * ======================================================================
 *
 * 中文：free_as_now() 在"别的 CPU 还没确认换过 TLB"时只能拒绝（返回
 * EBUSY，且一个 PTE、一个页引用都没动，可以安全重试）。但以前两个调用方
 * （proc_exit、execve）都忽略返回值，于是一次 IPI 超时就永久泄漏整个地址
 * 空间。实测：千轮 soak 里 vmstat 出现 as-leaked 1，而同一次启动里
 * `ipi: tlb ... timeout` 本来就有 7–36 次——泄漏是被 IPI ack 超时率驱动的，
 * 不是管道或 wait4 引入的。
 *
 * 现在改成 R2 的形状：**先把"这个地址空间待回收"这件事发布出去
 * （入队），再在下一次安全点重试释放**。安全点就是"下一次有人释放地址
 * 空间"——exit 和 exec 都在不停地释放，所以队列实际上几毫秒内就会被清空；
 * 队列满（NASFREE）才退回"诚实地泄漏并计数"，不静默。
 *
 * EN: free_as_now() can only refuse while other CPUs have not confirmed a TLB
 * switch (EBUSY, with every PTE and page reference untouched, so retrying is
 * safe).  Both callers used to ignore that return value, so a single IPI
 * timeout leaked a whole address space for good - the soak showed as-leaked 1,
 * while the same boot counts 7-36 `ipi: tlb ... timeout` events, i.e. the leak
 * is driven by the IPI ack timeout rate, not by pipes or wait4.
 *
 * This is now the R2 shape: publish "this address space is pending" (enqueue)
 * first, then retry the release at the next safe point.  The safe point is
 * "the next address-space free" - exits and execs free constantly, so the
 * queue drains within milliseconds; only a full queue (NASFREE) falls back to
 * an honest, counted leak instead of a silent one.
 */
#define	NASFREE	32

static struct as_pending {
	unsigned	ap_pdpa;
	int		ap_pid;
} as_pending[NASFREE];
static int as_pending_n;
static int as_reclaim_busy;
static struct qspinlock as_pending_lock;

/*
 * S574-B: controlled-experiment switch.  When nonzero, as_pending_drain()
 * returns immediately and leaves every entry in the queue, so a burst of
 * deferred frees can be stacked until the queue actually fills and the
 * full-queue fallback is exercised for real (instead of every entry being
 * drained off by the next free).  Set from the monitor with `asnodrain 1`,
 * back to normal with `asnodrain 0`; it defaults to 0 (normal drain on every
 * free), and the fast path is one volatile read.
 *
 * The burst itself comes from the monitor too (`asfill N`), because the
 * monitor prompt is consumed by `shell` and never comes back -
 * start_userland() does not return - so a check that has to "fill the queue,
 * then restore the drain" cannot be split around a user shell.
 * 中文：受控试验开关；非零时 drain 直接返回、条目留在队列里，用来真打到
 * 队列满的降级路径。默认 0，快路径只是一次 volatile 读。灌队列的动作也由
 * monitor 提供（`asfill N`），因为一进 `shell` 就回不到 monitor，没法把
 * 「灌满 → 恢复」拆到用户 shell 两侧。
 */
volatile int as_drain_off;


/* 中文：把待回收地址空间入队；队列满返回 0 */
/* EN: Queue an address space for deferred reclaim; 0 when the queue is full */
static int
as_pending_push(unsigned pdpa, int pid)
{
	int i, ok = 0;

	qspin_lock(&as_pending_lock);
	for (i = 0; i < NASFREE; i++)
		if (as_pending[i].ap_pdpa == 0) {
			as_pending[i].ap_pdpa = pdpa;
			as_pending[i].ap_pid = pid;
			as_pending_n++;
			ok = 1;
			break;
		}
	qspin_unlock(&as_pending_lock);
	return (ok);
}


/* 中文：从队首取一个待回收地址空间；空返回 0 */
/* EN: Take one pending address space; 0 when the queue is empty */
static int
as_pending_pop(unsigned *pdpap, int *pidp)
{
	int i, ok = 0;

	qspin_lock(&as_pending_lock);
	for (i = 0; i < NASFREE; i++)
		if (as_pending[i].ap_pdpa != 0) {
			*pdpap = as_pending[i].ap_pdpa;
			*pidp = as_pending[i].ap_pid;
			as_pending[i].ap_pdpa = 0;
			as_pending[i].ap_pid = 0;
			as_pending_n--;
			ok = 1;
			break;
		}
	qspin_unlock(&as_pending_lock);
	return (ok);
}


/*
 * 中文：安全点重试回收。不可重入（free_as_now 失败会把条目放回队列，外层
 * 若再进来就会递归）；返回本次真正回收的数量。
 * EN: Retry at a safe point.  Non-reentrant (a failed free_as_now puts the
 * entry back, so a re-entering caller would recurse); returns how many were
 * really reclaimed this time.
 */
int
as_pending_drain(void)
{
	unsigned pdpa;
	int i, pid, done = 0;

	/*
	 * S574-B: experiment switch held.  Do not pop anything; entries stay
	 * queued so the queue can be driven to NASFREE on purpose.  The fast
	 * path is one volatile read.
	 * 中文：试验开关合上时不取条目，全部留在队列里，供受控试验堆到满。
	 */
	if (as_drain_off)
		return (0);
	if (as_pending_n <= 0)
		return (0);
	qspin_lock(&as_pending_lock);
	if (as_reclaim_busy || as_pending_n <= 0) {
		qspin_unlock(&as_pending_lock);
		return (0);
	}
	as_reclaim_busy = 1;
	qspin_unlock(&as_pending_lock);

	for (i = 0; i < NASFREE; i++) {
		if (!as_pending_pop(&pdpa, &pid))
			break;
		if (free_as_now(pdpa, "deferred") == 0) {
			as_diag_reclaimed++;
			done++;
			continue;
		}
		/*
		 * Still unsafe: put it back for the next safe point.  If even
		 * that fails the slot is gone, so the only honest thing left is
		 * to say so out loud in the counter.
		 * 中文：仍不安全就放回队列等下一个安全点；连槽位都拿不到时，
		 * 唯一诚实的做法是把这件事记进计数器并打到控制台。
		 *
		 * S574-B: 队列满时这个条目也是永久丢了——它的页与页目录不再
		 * 被任何人遍历或回收，也不会重新挂到分配器上；这里绝不再次
		 * 尝试释放（free_as_now 上次失败时一个 PTE、一个页引用都没动，
		 * 但现在也没有安全的重试入口了）。计入总的泄漏数与专门的
		 * 队列满计数，并打一行可见日志。
		 */
		if (as_pending_push(pdpa, pid)) {
			continue;
		}
		as_diag_qfull++;
		as_diag_leak++;
		printf("as-qfull: deferred AS pd %x pid %d lost on requeue "
		    "(leaked %u qfull %u pending %d)\n", pdpa, pid,
		    as_diag_leak, as_diag_qfull, as_pending_count());
	}

	qspin_lock(&as_pending_lock);
	as_reclaim_busy = 0;
	qspin_unlock(&as_pending_lock);
	return (done);
}


/*
 * 中文：队列里还有多少个待回收地址空间（供 vmstat/诊断读取）
 * EN: How many address spaces are pending reclaim (for vmstat/diagnostics)
 */
int
as_pending_count(void)
{

	return (as_pending_n);
}


/* 中文：真正释放（要求已切走 CR3）；失败时一个 PTE、一个页引用都没动，可重试 */
/* EN: The actual release (caller must have switched CR3 away); on failure no PTE and no page
 * reference has been touched, so retrying is safe
 */
static int
free_as_now(unsigned pdpa, const char *tag)
{
	struct pmap_pte p;
	unsigned va = 0;

	/* S574: never release a whole AS until every other active CPU has
	 * completed a full TLB invalidation after the caller left this PD.
	 * Failure leaves every PTE/page reference untouched for retry. */
	if (ipi_tlb_sync_all(50) != 0)
		return (EBUSY);

	/*
	 * S7.8.5 probe: the shell (pid 1) once died with its own page
	 * directory reduced to the 3 kernel PDEs - i.e. its address space was
	 * freed while it was still running.  Name the caller and the victim so
	 * the next soak says who did it instead of leaving it to inference.
	 * 中文：探针：shell（pid 1）曾带着"只剩 3 个内核 PDE"的页目录死去，
	 * 也就是它还在跑时地址空间就被释放了。这里打印调用者与受害者，
	 * 下次 soak 直接给出凶手，不必再靠推断。
	 */
	KDEBUG("free_address_space %x tag %s cur pd %x pid %d\n",
	    pdpa, tag, cur != 0 ? cur->uk_pd : 0,
	    cur != 0 ? cur->uk_pid : -1);

	pmap_as_lock();
	while (pmap_as_next(pdpa, va, PMAP_AS_USER_LIMIT, &va, &p)) {
		if (p.zcomp) {
			/* compressed page: release its pool slot */
			zcomp_free_slot(p.pa >> 12);
			page_diag_release++;
		} else if (p.present) {
			/*
			 * S557: 只把"这次 put 会真正回到空闲链表"的页计入 released。
			 * COW 共享页 put 之后引用仍 >0，不属于回收；把它们算进来会
			 * 让分配/回收两边都对不上，掩盖真正的漏页。
			 */
			if (page_ref_get(p.pa) <= 1)
				page_diag_release++;
			page_put(p.pa);
		}
		va += PAGE_SIZE;
	}
	pmap_as_destroy(pdpa);
	pmap_as_unlock();
	return (0);
}


/*
 * 中文：释放整个用户地址空间。IPI 屏障没等到确认时不泄漏，而是把地址空间
 * 入队、在下一次释放时重试（见上文 deferred reclaim）。
 * EN: Release a whole user address space.  When the IPI barrier does not get
 * its confirmation the space is queued instead of leaked, and retried on the
 * next free (see deferred reclaim above).
 */
int
free_address_space(unsigned pdpa, const char *tag)
{
	int r;

	if (pdpa == 0)
		return (EINVAL);
	/*
	 * Safe point: every free is a chance to reclaim what an earlier IPI
	 * timeout had to defer.  The fast path costs one volatile read.
	 * 中文：安全点：每次释放都顺手重试之前因 IPI 超时推迟的地址空间。
	 * 快路径只是一次 volatile 读。
	 */
	(void)as_pending_drain();
	r = free_as_now(pdpa, tag);
	if (r == 0)
		return (0);
	if (as_pending_push(pdpa, cur != 0 ? cur->uk_pid : -1)) {
		as_diag_deferred++;
		return (EBUSY);
	}
	/*
	 * Queue full: this one really is lost; count it, never hide it.
	 * 中文：队列满，这一个是真的丢了；计数，不隐瞒。
	 *
	 * What happens to this address space once the enqueue fails:
	 * 入队失败后这个地址空间的去向——
	 *  - free_as_now() 本次拒绝时没有动任何 PTE、页引用或页目录，所以
	 *    这里不能再安全地调它重试；
	 *  - 它的用户页、页表和页目录就此被扣留，既不遍历回收，也不会被
	 *    分配器重新发出去（PD 物理地址不会回到空闲链表）；进程侧已经
	 *    走过 exit/exec 的状态交接，不会再有任何人等待或访问这个地址
	 *    空间；
	 *  - 这是退回旧行为的诚实降级：计入总泄漏数 as_diag_leak 与专门的
	 *    队列满计数 as_diag_qfull，并打一行控制台日志；调用方收到
	 *    EBUSY。系统不崩，其余队列里的条目等 drain 恢复后照常回收。
	 */
	as_diag_qfull++;
	as_diag_leak++;
	printf("as-qfull: queue full, AS pd %x pid %d lost (leaked %u qfull %u pending %d)\n",
	    pdpa, cur != 0 ? cur->uk_pid : -1,
	    as_diag_leak, as_diag_qfull, as_pending_count());
	return (EBUSY);
}


/*
 * 中文：试验用：制造一次「地址空间释放被 IPI 屏障拒绝」并报告队列状态。
 * 先分配一个真实用户页目录（pmap_as_create），再按正常回收入口释放它——
 * 注入期间 free_as_now() 会在碰任何 PTE 之前就返回 EBUSY，所以这就是
 * proc_exit 走的那条延迟回收路径，只是不需要真起一个进程。
 * EN: Experiment helper: address-space releases that the IPI barrier refuses,
 * then report the queue.  A real user page directory is created and released
 * through the ordinary path; during the injection free_as_now() returns EBUSY
 * before touching any PTE, so this is the same deferred-reclaim path proc_exit
 * takes, without needing a real process.
 */
int
as_fill_queue(int n)
{
	int i, made = 0;
	unsigned pd;

	if (n <= 0)
		n = 1;
	for (i = 0; i < n; i++) {
		pd = user_pd_create();
		if (pd == 0) {
			printf("asfill: pmap_as_create failed at %d/%d\n", i, n);
			break;
		}
		(void)free_address_space(pd, "asfill");
		made++;
	}
	printf("asfill: %d release(s) attempted, pending %d deferred %u "
	    "reclaimed %u leaked %u qfull %u\n", made, as_pending_count(),
	    as_diag_deferred, as_diag_reclaimed, as_diag_leak,
	    as_diag_qfull);
	return (made);
}


/* 中文：创建用户页目录（分配清零一页并共享内核高端 PDE），返回其物理地址 */
/* EN: Create a user page directory (zeroed page sharing the kernel high-half PDEs), return its
 * physical address
 */
unsigned
user_pd_create(void)
{

	return (pmap_as_create());
}


/*
 * Map one user page in a *specific* page directory, always writable.  The
 * directory is passed explicitly because after a fork/exec the per-CPU
 * scratch window no longer points at the process being edited (that bug
 * silently unmapped the parent's heap).
 * 在指定页目录中映射一页，始终可写。必须显式传页目录：fork/exec 后每 CPU
 * 暂存窗口已不指向正在编辑的进程（那个 bug 曾静默解除父进程堆的映射）。
 */
int
user_map(unsigned pdpa, unsigned va, unsigned pa)
{

	return (pmap_as_map(pdpa, va, pa, PROT_READ | PROT_WRITE));
}


/*
 * S17: map/unmap a single user page with explicit write permission.  Used by
 * mmap()/munmap(); user_map() above stays the "always writable" helper used
 * by exec/brk/stack.
 * S17：按 explicit prot 映射单页，供 mmap/munmap；user_map 仍是 exec/brk/栈
 * 用的"始终可写"辅助。
 */

/*
 * S7.8.5 probe (temporary).  soak #2 killed aiotest with a corrupted user
 * stack (eip 0, then the shell at eip 7200720 - a page_free-list pointer,
 * per the S439 note) while none of the aio/tmpfs/pagecache data probes
 * fired, so the corruption is NOT on the aio data chain.  The remaining
 * suspects all walk user page tables through the per-CPU SCRATCH windows
 * with *no* preemption protection (user_ok / user_ok_w / user_pte_ptr
 * callers); a clock tick that preempts the walker lets the next thread
 * remap the window, and the suspended walker keeps going through a stale
 * pointer.  This probe re-reads the live SCRATCH_PT PTE right before the
 * window is used and complains when the frame no longer matches what
 * user_pte_ptr_pa() just mapped - catching the culprit no matter whether
 * it was a thread switch, an interrupt or a nested remap.  Silent when
 * everything holds.
 * 探针（临时）：soak #2 把 aiotest 打死（eip 0，随后 shell 死在
 * eip 7200720——按 S439 的注释这是页空闲链表指针），而 aio/tmpfs/pagecache
 * 数据探针全部沉默，所以坏的不在 aio 数据链上。剩下的嫌疑人都在无抢占
 * 保护的情况下经每 CPU SCRATCH 窗口遍历用户页表（user_ok / user_ok_w /
 * user_pte_ptr 的各调用点）：时钟中断抢先切走遍历者后，下一个线程重映射
 * 窗口，被挂起的遍历者醒来继续用悬空指针。本探针在窗口每次使用前重读
 * SCRATCH_PT 的活 PTE，页帧与 user_pte_ptr_pa() 刚映射的不符就喊出来——
 * 无论凶手是线程切换、中断还是嵌套重映射都能抓到。一切正常时完全静默。
 */
/*
 * The "window repointed" probe that used to sit here is gone: the port's
 * pmap_as_lookup() keeps preemption off across "map the table" and "read
 * the entry" itself, and user_copy_noswitch() already holds the preemption
 * count across its whole loop, so no thread switch can repoint the window
 * between the two steps any more.  Keeping a probe that reads the window it
 * just mapped would only compare a value with itself.
 * 这个"窗口被重指"探针已删除：端口的 pmap_as_lookup() 自己在"映射页表"与
 * "读表项"之间关抢占，user_copy_noswitch() 又整段持有抢占计数，两步之间已
 * 不可能切线程重指窗口。留一个"读刚映射的窗口"的探针只会拿一个值和它自己比。
 */

/*
 * S7.8.2: copy to/from another address space's user memory WITHOUT
 * switching CR3.  fork/exec/exit used to load the target page directory --
 * a per-CPU register -- just to touch a few bytes, which is why those paths
 * had to stay under the BKL: a second CPU still cached the old mapping
 * while we edited PTEs in someone else's space.
 *
 * The walk reuses the SCRATCH windows user_pte_ptr() already uses, and maps
 * the data page into SCRATCH_PAGE for the copy, so this CPU never leaves
 * its own address space and cur_pd never changes.
 *
 * Returns 0 on success; -EFAULT when a page in the range is missing; -EAGAIN
 * when a page carries PG_COW.  A COW page has to be privatised for the
 * *owner* process, and user_page_fault() only does that for cur, so the
 * caller must fall back to the CR3-switching path rather than write a page
 * that other processes still share.
 */
/* 中文：S7.8.2：不切 CR3 读写另一个地址空间的用户内存。fork/exec/exit 原来只为碰几个字节就加载目标页目录（每核寄存器），这正是那些路径必须留在 BKL 下的原因：另一个核的 TLB 还缓存着旧映射，而我们正在改别人地址空间的 PTE。
 * 遍历复用 user_pte_ptr() 已用的 SCRATCH 窗口，数据页映射进 SCRATCH_PAGE 后拷贝，本核始终不离开自己的地址空间，cur_pd 也不变。
 * 成功返回 0；范围内有页未映射返回 -EFAULT；页带 PG_COW 返回 -EAGAIN——COW 页必须为属主进程私有化，而 user_page_fault() 只对 cur 做这件事，所以调用方应回退到切 CR3 的老路径，而不是去写一个还被别的进程共享的页。 */
int
user_copy_noswitch(unsigned pdpa, unsigned va, void *kbuf, unsigned n,
    int touser)
{
	unsigned off, chunk;
	char *kv = (char *)kbuf;
	int rv = 0;

	/*
	 * Never walk a bogus page directory.  uk_pd is cleared to 0 when a
	 * process gives its address space back (proc_exit), and the old CR3
	 * path at least faulted loudly on that; a PTE walk would instead read
	 * the real-mode IVT at physical 0 and "find" a plausible garbage
	 * mapping, then scribble on whatever page it points at.
	 */
	if (pdpa == 0 || (pdpa & (PAGE_SIZE - 1)) != 0)
		return (-EFAULT);
	if (va < USER_LOAD || va >= 0xC0000000u || n > 0xC0000000u - va)
		return (-EFAULT);

	/*
	 * Same address space already loaded on this CPU: the VA is directly
	 * addressable.  Compare against the live CR3, not cur->uk_pd: a
	 * caller may have pointed cur at the owner without switching (see
	 * aio_complete_kiocb), and demand_page() may have switched behind
	 * its back.  I386_CR3PAT is 0, so the raw register is comparable.
	 */
	if (pdpa == hal_address_space_current()) {
		if (touser)
			bcopy(kv, (void *)va, n);
		else
			bcopy((const void *)va, kv, n);
		return (0);
	}

	/*
	 * S7.8.2.1: the SCRATCH windows are per-CPU scratch space, not
	 * per-thread.  If another thread on this CPU ran between the
	 * map_page() and the bcopy below, it would repoint the window and
	 * this copy would land in whatever page that thread had mapped -
	 * silent corruption of an unrelated page.  Shrink that window to a
	 * single copy (each iteration maps and copies immediately) and hold
	 * the preemption count across the whole loop so no thread switch can
	 * happen inside it.  This is the local, per-CPU count that
	 * qspin_lock() also uses; it does not touch the PIC, so unlike
	 * splhigh() it cannot stop the clock on other CPUs.
	 */
	preempt_disable();
	while (n > 0) {
		struct pmap_pte p;

		if (!pmap_as_lookup(pdpa, va, &p) || !p.present) {
			rv = -EFAULT;
			break;
		}
		if (p.cow) {
			rv = -EAGAIN;
			break;
		}
		off = va & (PAGE_SIZE - 1);
		chunk = PAGE_SIZE - off;
		if (chunk > n)
			chunk = n;
		{
			char *w = (char *)pmap_as_kmap(p.pa) + off;

			if (touser)
				bcopy(kv, w, chunk);
			else
				bcopy(w, kv, chunk);
		}
		va += chunk;
		kv += chunk;
		n -= chunk;
	}
	preempt_enable();
	return (rv);
}


/* 中文：在指定页目录中把 va 映射到 pa 并按 prot 设置写权限，供 mmap 使用（区别于始终可写的 user_map） */
/* EN: Map va to pa in a specific page directory with write permission per prot, used by mmap
 * (unlike the always-writable user_map)
 */
int
user_map_prot(unsigned pdpa, unsigned va, unsigned pa, int prot)
{

	return (pmap_as_map(pdpa, va, pa, prot));
}


/*
 * S431: install pa at va only when the PTE is still absent.  Two threads of
 * one process can take a fault on the same not-present page at the same
 * time (the per-thread stacks are per thread, but the heap is shared); with
 * a plain user_map() the second writer overwrote the first PTE and leaked a
 * page on every such race.  Returns 1 when the mapping was installed; 0
 * means somebody else got there first and the caller must free pa.
 * 仅在 PTE 仍为 absent 时安装 pa。同一进程的两个线程可能同时对同一个未映射页
 * 缺页（线程栈各一份，但堆是共享的）；用普通 user_map() 时后写者覆盖先写者的
 * PTE，每次竞争都泄漏一页。安装成功返回 1；返回 0 表示别人先到，调用方须
 * 释放 pa。
 */
int
user_map_if_absent(unsigned pdpa, unsigned va, unsigned pa, int prot)
{

	return (pmap_as_map_if_absent(pdpa, va, pa, prot));
}


/* 中文：解除用户地址 va 的映射：清对应页表项并刷新 TLB，供 munmap 使用 */
/* EN: Unmap user address va: clear its page-table entry and flush the TLB, used by munmap */
void
user_unmap(unsigned pdpa, unsigned va)
{

	pmap_as_unmap(pdpa, va);
}


/*
 * 中文：S300 KP-7 桥接——把物理页映射/解除映射到任意进程地址空间。
 * kipc.c 调用它们；包装静态 mmap 帮助函数，使共享页逻辑无需复制页表代码。
 * EN: S300 KP-7 bridge: map/unmap a physical page into an arbitrary process
 * address space.  kipc.c calls these; they wrap the static mmap helpers so
 * the shared-page logic can live outside usermode.c without duplicating
 * page-table code.
 */
void
user_map_shared(unsigned pdpa, unsigned va, unsigned pa, int prot)
{

	user_map_prot(pdpa, va & ~(PAGE_SIZE - 1), pa, prot);
	/* 中文：若映射进的是当前进程地址空间，重载 CR3 刷新 TLB，使新映射立即生效；
	 * 这与 mmap/uring 路径一致。映射到别的进程时不刷（对方切换时会自然加载新页表）。
	 * EN: If the mapping targets the current process, reload CR3 so the new mapping
	 * takes effect immediately (same as the mmap/uring paths).  For a different
	 * process we do not flush here; it will pick up the new page table on switch. */
	if (cur != 0 && cur->uk_pd == pdpa)
		hal_address_space_activate(cur->uk_pd);
}


/* 中文：解除由 user_map_shared 建立的映射 */
/* EN: Undo a mapping created by user_map_shared. */
void
user_unmap_shared(unsigned pdpa, unsigned va)
{

	user_unmap(pdpa, va & ~(PAGE_SIZE - 1));
	/* 中文：同样在映射属于当前进程时刷新 TLB（user_unmap 的 tlbflush 之外再保险）。
	 * EN: Likewise reload CR3 when the mapping belongs to the current process. */
	if (cur != 0 && cur->uk_pd == pdpa)
		hal_address_space_activate(cur->uk_pd);
}


/* 中文：S300 KP-7 桥接——把物理页暂映射到内核 scratch 窗口，返回可访问的内核虚址；
 * 供生产者在发送前填充共享页内容。调用方须先使用再让窗口被下一次调用覆盖。
 * EN: S300 KP-7 bridge: temporarily map a physical page into the kernel scratch
 * window and return an accessible kernel VA, so the producer can fill a shared
 * page before sending.  The caller must use it before the next call overwrites
 * the window.
 */
void *
user_scratch_window(unsigned pa)
{

	if (pa == 0)
		return (0);
	return (pmap_as_kmap(pa));
}


/* 中文：查出用户地址 va 当前映射的物理页，未映射或不存在返回 0 */
/* EN: Return the physical page currently mapped at user address va, or 0 if unmapped/absent */
unsigned
user_getpa(unsigned pdpa, unsigned va)
{
	struct pmap_pte p;

	if (!pmap_as_lookup(pdpa, va, &p) || !p.present)
		return (0);
	return (p.pa);
}


/* ---------------------------------------------------------------- mmap */

/* 中文：为进程 p 分配一个空闲的 VMA 槽位，用完返回 0 */
/* EN: Allocate a free VMA slot for process p, returning 0 when none is available */
struct kvma *
vma_alloc(struct process *p)
{
	int i;

	for (i = 0; i < NMAP; i++)
		if (!p->uk_p_vma[i].used)
			return (&p->uk_p_vma[i]);
	return (0);
}


/* 中文：查找包含地址 addr 的 VMA 槽位，找到返回指针，否则返回 0 */
/* EN: Find the VMA slot containing address addr, returning its pointer or 0 if none */
struct kvma *
vma_find(struct process *p, unsigned addr)
{
	int i;

	for (i = 0; i < NMAP; i++)
		if (p->uk_p_vma[i].used && addr >= p->uk_p_vma[i].start &&
		    addr < p->uk_p_vma[i].start + p->uk_p_vma[i].len)
			return (&p->uk_p_vma[i]);
	return (0);
}


/* 中文：检查 [start, start+len) 是否与进程 p 的任何已有 VMA 区间重叠 */
/* EN: Check whether [start, start+len) overlaps any existing VMA of process p */
int
vma_overlaps(struct process *p, unsigned start, unsigned len)
{
	int i;

	for (i = 0; i < NMAP; i++) {
		struct kvma *v = &p->uk_p_vma[i];

		if (!v->used)
			continue;
		if (start < v->start + v->len && v->start < start + len)
			return (1);
	}
	return (0);
}


/*
 * The second per-CPU scratch group (SCRATCH2_*) moved to
 * the port's pmap_as.c together with the first one.  The S462 note that
 * explained why its base must not alias the VGA text page is preserved
 * there.
 * 第二组每 CPU 暂存窗口（SCRATCH2_*）随第一组一起移到了
 * the port's pmap_as.c；解释其基址为何不能与 VGA 文本页重叠的 S462 说明
 * 也保存在那里。
 */

/*
 * Deep copy / COW clone of a user address space.  Both walks are port-side
 * (pmap_as_copy / pmap_as_copy_cow); what a shared page costs in refcounts
 * and which counter records it is VM policy, so that stays here.
 * 深拷贝/写时复制克隆：两趟遍历都在端口侧（pmap_as_copy /
 * pmap_as_copy_cow）；共享页的引用计数与统计口径属于 VM 策略，留在这里。
 */
static unsigned
copy_address_space(unsigned srcpd)
{

	return (pmap_as_copy(srcpd));
}


/*
 * os.md mechanism 2/3: fork() installs copy-on-write mappings instead of
 * copying every page.  Both parent and child point at the same physical
 * page (COW marker set, write permission clear); the first write in either
 * one faults and gets a private copy.  Pages that were already read-only
 * (text) are shared read-only as before.
 * 写时复制：父子指向同一物理页（置 COW、清写权限），首次写入缺页并私有复制；
 * 原本只读的（正文）照旧只读共享。
 */
unsigned
copy_address_space_cow(unsigned srcpd)
{
	unsigned shared = 0;
	unsigned dstpd;

	dstpd = pmap_as_copy_cow(srcpd, &shared);
	cow_shared += shared;
	return (dstpd);
}


/* 中文：分配一个空闲进程槽并初始化：设置 cwd、mmap 基址及 0/1/2 三个控制台 fd，返回进程指针或 0 */
/* EN: Allocate and init a free process slot: set cwd, mmap base and console fds 0/1/2,
 * returning its pointer or 0
 */
/*
 * S411: derive the user heap and mmap windows from the boot memory plan.
 *
 * heap   = [USER_HEAP_START, USER_HEAP_START + addressable/2)
 * mmap   = [heap_end, heap_end + addressable/8)
 * stacks = [UTHREAD_STACK_BASE, +32 MB) and the main 2 MB stack at the top
 *
 * All three are address-space caps; pages are demand-paged.  The clamp
 * below UTHREAD_STACK_BASE keeps a 24 GB policy from producing a 12 GB
 * heap that this 32-bit port could never map.
 * S411：由内存规划推导用户堆与 mmap 窗口，全部是地址空间上限，页按需分配。
 */
void
user_layout_init(void)
{
	unsigned base_kb, heap_bytes, mmap_bytes, max_heap;

	base_kb = mem_plan.addressable_kb;
	heap_bytes = (base_kb / 2u) * 1024u;
	mmap_bytes = (base_kb / 8u) * 1024u;
	max_heap = UTHREAD_STACK_BASE - USER_HEAP_START - 0x100000u;
	if (heap_bytes > max_heap)
		heap_bytes = max_heap;
	user_heap_max = USER_HEAP_START + heap_bytes;
	mmap_base = (user_heap_max + PAGE_SIZE - 1) & ~(PAGE_SIZE - 1);
	/*
	 * S577: the CLR execution engine (GC heap reservation plus many small
	 * VirtualAlloc code/data heaps) needs far more than addressable/8:
	 * with 2 GB RAM the old window was 256 MB and EEStartup exhausted it
	 * (uk_p_mmap_base reached 0x58ff2000, every 64 KB mmap returned
	 * ENOMEM).  Address space is only a cap (pages are demand-paged), so
	 * give mmap everything from the end of the heap up to the thread
	 * stack area, keeping a 1 MB guard below UTHREAD_STACK_BASE.
	 * S577：CLR EE 的 GC 预留 + 大量 64 KB VirtualAlloc 需要远大于
	 * addressable/8 的窗口（2 GB 内存时旧窗口仅 256 MB，EEStartup 即耗尽）；
	 * mmap 窗口只是地址上限、页面按需分配，这里扩到堆尾到线程栈区之间
	 * （UTHREAD_STACK_BASE 下留 1 MB 保护区）。
	 */
	if (mmap_base + 0x100000u + PAGE_SIZE >= UTHREAD_STACK_BASE)
		mmap_bytes = 0;
	else
		mmap_bytes = UTHREAD_STACK_BASE - mmap_base - 0x100000u;
	mmap_limit = mmap_base + mmap_bytes;
	printf("usermode: user VA heap %x-%x (%d MB), mmap %x-%x (%d MB)\n",
	    USER_HEAP_START, user_heap_max, (int)(heap_bytes >> 20),
	    mmap_base, mmap_limit, (int)(mmap_bytes >> 20));
}


/*
 * EN: Is this page directory still mapped by another live process?  vfork
 * shares one between parent and child until the child execs, so the child
 * must not release it.
 * 中文：这个页目录是否还被别的活进程映射着？vfork 在子进程 exec 之前父子共用
 * 一个页目录，所以子进程不能把它释放掉。
 */
int
pd_shared_with_other(unsigned pdpa, struct process *self)
{
	int i;

	for (i = 0; i < NPROC; i++) {
		struct process *q = &procs[i];

		if (q == self || q->uk_state == P_FREE || q->uk_pd != pdpa)
			continue;
		return (1);
	}
	return (0);
}
