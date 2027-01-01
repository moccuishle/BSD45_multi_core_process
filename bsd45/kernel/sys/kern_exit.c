/*
 * kern_exit.c - split out of kernel/sys/usermode.c (S534).
 * 由 usermode.c 按 4.5BSD 模块拆分，逻辑与拆分前逐行等价。
 */
#include <net_hooks.h>
#include <sys/um_private.h>
#include <sys/kdebug.h>
extern int bsd45_dbg_verbose;

/* static forward declarations (same file only) */
static int wait4_reap(struct process *self, int want, unsigned statusp, int options, struct sysregs *r);
static void wait4_hand_over(struct process *p, struct process *child, int code);
static int wait4_wake_parent(struct process *child, int code);

/* S574: how often the post-block re-scan produced the result itself (bounded
 * print, so a soak log shows the path was exercised without flooding). */
static int wait4_inplace;


/*
 * S425: make sure no CPU can still be running on this address space before
 * the page directory is handed back to the allocator.
 *
 * S423 fixed the single-CPU half of this (the exiting thread switched to
 * IdlePTD before publishing KT_ZOMBIE), but with threads the *siblings*
 * matter too: they are running on other CPUs with this PD loaded.  Once
 * free_address_space() returns the directory page to the pool, those CPUs
 * fault while fetching the page-fault entry itself (_Xpage is only mapped
 * through the PD) -> double -> triple fault.
 *
 * t_oncpu is exactly the "some CPU may still be on this TCB's stack" flag,
 * and a CPU clears it only after switching off that stack (and therefore
 * off this CR3), so waiting for it to reach -1 is the right barrier.
 *
 * Returns 1 when the address space is quiesced, 0 on timeout - the caller
 * then leaks the directory instead of corrupting a live CPU.
 */
int
addrspace_quiesce(struct process *p)
{
	struct kthread *skip = cur_thread;
	int i, cid = cpu_id(), busy;
	unsigned deadline;

	if (!smp_enabled)
		return (1);
	/*
	 * This CPU is running on `skip`'s stack, so any other TCB it still
	 * "owns" is by definition off-stack and can be dropped right now.
	 */
	for (i = 0; i < nkthread; i++) {
		struct kthread *t = &kthreads[i];

		if (!t->t_used || t->t_proc != p || t == skip)
			continue;
		if (t->t_oncpu == cid)
			kthread_release_cpu(t);
		else if (t->t_oncpu >= 0)
			smp_resched_cpu(t->t_oncpu);
	}
	deadline = clock_get_ticks() + QUIESCE_TICKS;
	for (;;) {
		busy = -1;
		for (i = 0; i < nkthread; i++) {
			struct kthread *t = &kthreads[i];

			if (!t->t_used || t->t_proc != p || t == skip)
				continue;
			/*
			 * S434: a TCB that is no longer runnable cannot be on any
			 * stack.  proc_exit() retires the siblings with
			 * sched_unrunnable(t, KT_ZOMBIE) before calling this
			 * quiesce, and only a runnable TCB may be resumed - so the
			 * check below must look at it *before* the t_oncpu mark.
			 *
			 * S439d: kthread_user_free() now clears t_oncpu at the
			 * moment it publishes KT_FREE, so a dead thread can no
			 * longer hold a claim that blocks this wait.  Stack
			 * publication is tracked separately in t_reap_cpu.
			 * The runnable test below still matters: a zombie/ FREE
			 * TCB is never resumed, so even a stale claim on one must
			 * not wedge the exit ("pid 17: address space busy").
			 */
			if (!KT_IS_RUN(t->t_state))
				continue;
			if (t->t_oncpu >= 0) {
				/*
				 * S424: a CPU parked in the idle loop has
				 * already switched CR3 to IdlePTD, so it is
				 * off this address space even though it still
				 * owns the TCB.
				 */
				if (sched_cpu[t->t_oncpu].sc_parked)
					continue;
				busy = i;
				break;
			}
		}
		if (busy < 0)
			return (1);
		if ((int)(clock_get_ticks() - deadline) >= 0) {
			printf("smp: pid %d: address space busy (tid %d cpu %d),"
			    " directory leaked\n", p->uk_pid,
			    kthreads[busy].t_tid, kthreads[busy].t_oncpu);
			return (0);
		}
		/*
		 * A sibling may be spinning in smp_bkl_enter() with our CR3
		 * loaded; it cannot make progress while we hold the BKL, so
		 * let it through.  The process is P_EXITING, so nothing can
		 * dispatch it or reap it while the lock is dropped.
		 */
		smp_bkl_drop();
		smp_bkl_enter();
	}
}


/* 中文：进程退出：唤醒 vfork/wait4 等待者并写状态，关闭所有 fd、释放线程与 mmap 及地址空间，置为僵尸或空闲 */
/* EN: Process exit: wake vfork/wait4 waiters with status, close all fds, free
 * thread/mmap/address space, then mark zombie or free
 */
/*
 * S574: hand one exiting child over to a parent that is blocked in wait4.
 *
 * Everything the woken parent needs - the 4-byte status in its own address
 * space, the pid in uk_regs, and the cleared wait arm - is written here, then
 * the parent is made runnable.  Called from two places in proc_exit(): the
 * loop at the top (parent already asleep) and the tail after the zombie state
 * is published (parent arrived while this child was still exiting).  Both
 * callers run with the BKL, which is what makes the pair airtight: the
 * parent's scan-then-arm section and this hand-over cannot interleave, so
 * exactly one of them sees the other.
 * 中文：把一个正在退出的子进程交给阻塞在 wait4 里的父进程：状态 4 字节写进父
 * 进程自己的地址空间、pid 写进 uk_regs、撤掉等待标记，然后唤醒父进程。
 * proc_exit() 在两个地方调用它——开头的循环（父进程已睡下）和发布僵尸状态之后
 * 的尾部（父进程在本子进程还在退出时才到位）。两处都在 BKL 里，这正是关键：
 * 父进程"扫描→置标记→阻塞"这一整段与这里的交接不可能交错，所以两者必有且
 * 只有一个看见对方。
 */
static void
wait4_hand_over(struct process *p, struct process *child, int code)
{
	int st;

	/*
	 * S7.8.2.1: the 4-byte status goes through the SCRATCH
	 * windows.  7.8.2 could not do this: map_page() then went
	 * through pmap_enter_internal(), whose splimp()/splx()
	 * bracket writes the global 8259A PIC mask and ends with
	 * sti, unbalancing proc_exit()'s critical section (pid 1
	 * died with sig 11 every ~120 soak rounds).  map_page() now
	 * rewrites the window PTE in place (pmap_kmap_fast) and
	 * touches neither the PIC nor CR3, and user_copy_noswitch()
	 * holds the per-CPU preemption count across map+copy so no
	 * thread can steal the window in between.
	 * A COW page still falls back to the old switch: it has to
	 * be privatised for the parent, which only user_page_fault()
	 * does, and only for cur.
	 */
	/* 中文：S7.8.2.1：4 字节退出状态改经 SCRATCH 窗口写入。7.8.2 做不到是因为 map_page() 走
	 * pmap_enter_internal()，后者用 splimp()/splx() 写全局 8259 PIC 掩码并以 sti 结束，打乱了
	 * proc_exit() 的临界区（约 120 轮 soak 必崩，pid 1 收 sig 11）。现在 map_page() 直接改窗口
	 * PTE（pmap_kmap_fast），既不碰 PIC 也不动 CR3；user_copy_noswitch() 在
	 * map+拷贝全程持有每核抢占计数，别的线程无法中途抢走窗口。COW
	 * 页仍回退老路径：它必须替父进程私有化，而只有 user_page_fault() 会做、且只对 cur 做。
	 */
	if (p->uk_wait_status != 0 && user_ok(p->uk_wait_status, 4)) {
		st = child->uk_p_termsig ?
		    (child->uk_p_termsig & 0x7f) : ((code & 0xff) << 8);

		if (user_copy_noswitch(p->uk_pd, p->uk_wait_status,
		    &st, 4, 1) != 0) {
			unsigned save = hal_address_space_current();

			hal_address_space_activate(p->uk_pd);
			*(int *)p->uk_wait_status = st;
			hal_address_space_activate(save);
			cur_pd = save;
		}
	}
	tf_ret(&p->uk_regs) = child->uk_pid;
	/*
	 * S574: disarm before the wake.  The parent is about to be dispatched
	 * and will return from wait4() by itself, so the next child to exit
	 * must not repeat this write.
	 * 中文：唤醒前先撤标记。父进程马上会被派发、自己从 wait4 返回，下一个
	 * 子进程退出不得再重复这次写入。
	 */
	p->uk_wait4 = 0;
	p->uk_wait_pid = 0;
	p->uk_wait_status = 0;
	p->uk_wait_options = 0;
	proc_wake(p);
}

/*
 * S574: is there a parent that is blocked in wait4 and is waiting for this
 * child?  If so, hand the child over and report 1 (the caller may then release
 * its own slot: nobody is left to reap it).
 * 中文：是否有父进程正阻塞在 wait4 里、等的就是这个子进程？有就交接并返回 1
 * （调用方随即可以释放自己的槽位：已经没人需要回收它了）。
 */
static int
wait4_wake_parent(struct process *child, int code)
{
	struct process *p;
	int i;

	for (i = 0; i < NPROC; i++) {
		p = &procs[i];
		if (p == child || p->uk_state != P_BLOCKED ||
		    p->uk_pid != child->uk_ppid || !p->uk_wait4)
			continue;
		if (p->uk_wait_pid != 0 && p->uk_wait_pid != child->uk_pid)
			continue;
		wait4_hand_over(p, child, code);
		return (1);
	}
	return (0);
}

void
proc_exit(int code)
{
	struct process *p;
	int i, reaped = 0;

	/*
	 * S574: an exiting process gives its pipe-wait credit back before it
	 * stops looking like a waiter.  P_EXITING below already makes it
	 * invisible to pipe_waiter(), so this must run first or rwait/wwait
	 * would keep reporting a waiter that no longer exists.
	 * 中文：退出进程在"不再像等待者"之前先退还管道等待额度。下面的
	 * P_EXITING 会让它对 pipe_waiter() 失明，所以这行必须在前。
	 */
	pipe_wait_cancel(cur);
	net_wait_cancel_proc(cur);

	for (i = 0; i < NPROC; i++) {
		p = &procs[i];
		/*
		 * S574: only a parent that is blocked *in wait4* may be woken
		 * here.  P_BLOCKED alone also covers a pipe read/write or an
		 * aio wait, and waking one of those would write this 4-byte
		 * status into whatever pointer the earlier wait4 left in
		 * uk_wait_status and hand its syscall a pid as the result.
		 * 中文：只有**阻塞在 wait4 里**的父进程才能在这里被唤醒。P_BLOCKED
		 * 也覆盖管道读/写、aio 等待，唤醒那些会把 4 字节退出状态写进上一次
		 * wait4 残留的 uk_wait_status 指针，并让那个系统调用拿一个 pid 当
		 * 返回值。
		 */
		if (p->uk_state != P_BLOCKED || p->uk_pid != cur->uk_ppid)
			continue;
		if (p->uk_vfork_wait) {
			p->uk_vfork_wait = 0;
			tf_ret(&p->uk_regs) = cur->uk_pid;
			proc_wake(p);
			continue;
		}
		if (!p->uk_wait4)
			continue;
		if (p->uk_wait_pid != 0 && p->uk_wait_pid != cur->uk_pid)
			continue;
		wait4_hand_over(p, cur, code);
		reaped = 1;		/* the parent's wait4 gets the status */
	}

	/*
	 * S425: retire every sibling thread first.  A CPU may only resume a
	 * KT_RUNNABLE thread, so flipping them to KT_ZOMBIE is what stops new
	 * dispatches while the address space is torn down underneath them.
	 */
	cur->uk_state = P_EXITING;
	for (i = 0; i < nkthread; i++) {
		struct kthread *t = &kthreads[i];

		if (!t->t_used || t->t_proc != cur || t == cur_thread)
			continue;
		sched_unrunnable(t, KT_ZOMBIE);	/* S428: off the queue */
	}
	if (!addrspace_quiesce(cur)) {
		/*
		 * Degraded mode: a CPU is still on our CR3.  Keep the
		 * directory alive (leak it) rather than hand a live CPU a
		 * freed page table.
		 */
		cur->uk_pd_pinned = 1;
	}


	{
		int fd;

		for (fd = 0; fd < NFD; fd++)
			if (cur->uk_fds[fd].used)
				fd_close(fd);
	}
	/* S300: close this process's IPC ports; wake waiters with EIO */
	ipc_proc_exit((unsigned)cur->uk_pid);
	/*
	 * S7.8.6: before the address space goes away, detach every in-flight
	 * aio read.  Their destination VAs stop being meaningful here; a
	 * completion that still tried to copy out would write into whatever
	 * process gets this slot next.
	 * 中文：地址空间消失之前先摘掉所有在途的异步读。它们的目标地址从这里开始
	 * 就没有意义了；仍然去拷回的完成会写进下一个拿到这个槽位的进程。
	 */
	aio_proc_exit(cur);
	/*
	 * S17: release mmap bookkeeping first.  Shared page-cache pages must
	 * be unmapped here so free_address_space() does not return them to the
	 * page pool; private pages are left for it to free.
	 */
	mmap_teardown(cur);
	/*
	 * S10.1: give the address space back.  Switch to the kernel page
	 * directory first - the user PD is about to be freed and we are
	 * still running on its kernel-stack mapping (0x3f6 is shared, so the
	 * stack itself stays valid on IdlePTD).
	 */
	if (cur->uk_pd != 0) {
		unsigned save = cur->uk_pd;

		/* CR3 wants the *physical* address (IdlePTD), not pm_pdir's VA */
		hal_address_space_activate(hal_address_space_idle());
		cur_pd = hal_address_space_idle();
		if (!cur->uk_pd_pinned)
			free_address_space(save, "proc_exit");
		cur->uk_pd = 0;
	}

	/*
	 * S425: release every TCB of this process, not just the main one.
	 * thread_exit_current() can reach here from any thread (the last one
	 * to exit finishes the process), so the siblings - including the
	 * early-exited main thread, which used to be left as a zombie no one
	 * could ever reap - have to be freed here.  The current TCB goes
	 * last: kthread_user_free() then takes the deferred path, so its
	 * stack is only republished after this CPU has switched off it.
	 */
	for (i = 0; i < nkthread; i++) {
		struct kthread *t = &kthreads[i];

		if (t == cur_thread || !t->t_used || t->t_proc != cur)
			continue;
		kthread_user_free(t);
	}
	cur->uk_p_thread = 0;
	if (cur_thread != 0)
		kthread_user_free(cur_thread);
	/*
	 * S425: orphans.  Nothing reaps on behalf of a dead parent, so a
	 * child whose parent disappears would keep pointing at a pid that no
	 * longer waits for it: its own zombie would never be collected and
	 * its children would be un-waitable forever (NPROC is 1024).  Adopt
	 * live children to init and release the slots of children that are
	 * already zombies - nobody is left to read their status.
	 */
	if (cur->uk_pid != 1) {
		for (i = 0; i < NPROC; i++) {
			struct process *c = &procs[i];

			if (c == cur || c->uk_state == P_FREE ||
			    c->uk_ppid != cur->uk_pid)
				continue;
			c->uk_ppid = 1;		/* adopted by init */
			if (c->uk_state == P_ZOMBIE)
				c->uk_state = P_FREE;	/* nobody to reap it */
		}
	}
	cur->uk_exitcode = code;
	if (cur->uk_ppid == 0) {
		cur->uk_state = P_FREE;
		printf("\n[user exit %d]\n", code);
		mem_report();		/* the whole workload is gone: idle snapshot */
		/*
		 * S433: the run is over - dump the per-CPU summary here.
		 * `smpinfo` is a monitor command and the monitor is gone once
		 * the shell is running, so without this the switch counts of
		 * a finished soak could only be read by guessing when CPU 0
		 * first goes idle.  A/B runs (§7.7) compare exactly these
		 * numbers, so they have to be in the log.
		 * 跑完就在这里打一次每核汇总：`smpinfo` 是监视器命令，shell 一
		 * 起来监视器就没了，否则 soak 结束时的 switch 计数只能靠"CPU0
		 * 第一次空转"去猜。§7.7 的 A/B 对比用的正是这些数字。
		 */
		if (debug_kernel && smp_enabled && ncpu > 1)
			smp_print();
		for (;;)
			hal_cpu_halt();
	}
	/*
	 * S425: if there is no parent left to wait for us, do not leave a
	 * zombie behind - free the slot now.  `reaped` means a parent was
	 * blocked in wait4() and already got the pid and status above.
	 */
	p = proc_find(cur->uk_ppid);
	if (reaped || p == 0 || p->uk_state == P_FREE ||
	    p->uk_state == P_EXITING)
		cur->uk_state = P_FREE;
	else
		cur->uk_state = P_ZOMBIE;
	/*
	 * S574: publish first, then wake - the second half of the hand-over.
	 *
	 * The loop at the top of this function ran while this child was still
	 * P_EXITING, so a parent that scanned before that and then armed and
	 * blocked would see no zombie and, because that scan of the child is
	 * over, never be woken: the parent sleeps with a zombie child and the
	 * whole shell waits forever.  Measured exactly once per rdstress run
	 * (`/bin/rdstress` children finish in microseconds, so the parent
	 * reaches wait4 while the last child is still in proc_exit) and it is
	 * the same shape as the OOM `wait4` stall.
	 *
	 * Now that the zombie state is visible, look again.  Both this check
	 * and the parent's scan-then-block run under the BKL, so they cannot
	 * interleave and one of them is guaranteed to see the other.
	 * 中文：先发布僵尸状态，再唤醒——交接的另一半。本函数开头的那个循环运行时，
	 * 本子进程仍是 P_EXITING；父进程若在那之前扫描、然后置标记并阻塞，就既看不
	 * 到僵尸、又已经"扫过"这个槽位，于是永远等不到唤醒：父进程抱着僵尸子进程
	 * 睡死，整个 shell 跟着挂住。rdstress 每次都能命中（`/bin/rdstress` 的子进程
	 * 几微秒就跑完，父进程进入 wait4 时最后一个子进程还在 proc_exit 里），与 OOM
	 * 的 `wait4` 停滞是同一个形状。
	 *
	 * 现在僵尸状态已经可见，再查一次。这一次检查和父进程"扫描→置标记→阻塞"都在
	 * BKL 里，不可能交错，两者必有且只有一个看见对方。
	 */
	if (cur->uk_state == P_ZOMBIE) {
		/*
		 * addrspace_quiesce() above may have dropped the BKL, so take
		 * it for the check explicitly; nesting is counted, so this is
		 * free when it is already held.
		 * 中文：上面的 addrspace_quiesce() 可能放过 BKL，这里显式再取一次；
		 * 嵌套会计数，已持有时等于空操作。
		 */
		smp_bkl_enter();
		if (wait4_wake_parent(cur, code)) {
			/*
			 * The parent took the pid and the status; nobody is
			 * left to reap this slot.
			 * 中文：父进程已经拿走 pid 和状态，没有回收者了，直接释放槽位。
			 */
			cur->uk_state = P_FREE;
		}
		smp_bkl_exit();
	}
	proc_sched();
}

/* 中文：wait4 实现：回收指定（或任意）僵尸/停止子进程并写状态，无子进程返回 ECHILD，WNOHANG 立即返回，否则阻塞调度 */
/* EN: wait4 implementation: reap a specific (or any) zombie/stopped child and write status;
 * ECHILD if none, WNOHANG returns immediately, else block and schedule
 */
/*
 * S434: one reap attempt for do_wait4(); returns 1 when it produced a result
 * in r->eax.  Split out of do_wait4() so the wait path can run the *same*
 * scan twice: once before blocking (fast path) and once after publishing
 * P_BLOCKED.  See the comment at the second call - that re-check is what
 * closes the check-then-block race with proc_exit() on another CPU.
 */
static int
wait4_reap(struct process *self, int want, unsigned statusp, int options,
    struct sysregs *r)
{
	struct process *p;
	int i, pid;

	for (i = 0; i < NPROC; i++) {
		p = &procs[i];
		if (p->uk_state == P_FREE || p->uk_ppid != self->uk_pid)
			continue;
		if (want > 0 && p->uk_pid != want)
			continue;
		pid = p->uk_pid;
		if (p->uk_state == P_ZOMBIE) {
			if (statusp != 0 && user_ok(statusp, 4))
				*(int *)statusp = p->uk_p_termsig ?
				    (p->uk_p_termsig & 0x7f) :
				    ((p->uk_exitcode & 0xff) << 8);
			p->uk_state = P_FREE;
			tf_ret(r) = pid;
			return (1);
		}
		if (p->uk_state == P_STOPPED &&
		    ((options & WUNTRACED) || p->uk_ptrace)) {
			/*
			 * S574/A: report a stop exactly once.  Before this marker
			 * the scan below re-reported the same P_STOPPED pid on every
			 * wait4, so a parent waiting with WUNTRACED kept getting the
			 * same pid back instead of blocking; ash's nonblocking reap
			 * loop then spun on the one stopped job.  The marker is
			 * cleared again when the child resumes, is killed, or stops
			 * afresh (see kern_sig.c).
			 * 中文：停止状态只报一次。旧逻辑每次扫描都重报同一个停止 pid，
			 * 父进程不阻塞；恢复/强杀/重新 stop 时清位。
			 */
			if (p->uk_p_stopreported)
				continue;
			if (statusp != 0 && user_ok(statusp, 4))
				*(int *)statusp =
				    ((p->uk_p_stopsig & 0xff) << 8) | 0x7f;
			if (bsd45_dbg_verbose)
				printf("WAIT4REAP pid=%d st=%d sig=%d ptrace=%d\n",
				    pid, p->uk_state, p->uk_p_stopsig, p->uk_ptrace);
			p->uk_p_stopreported = 1;
			tf_ret(r) = pid;
			return (1);
		}
	}
	return (0);
}


int
do_wait4(int want, unsigned statusp, int options, struct sysregs *r)
{

	/*
	 * S463: loop, and only ever return a *reaped* child (or an error).
	 *
	 * The old code blocked, and after being woken it fell straight through
	 * to `r->eax = 0; return 0` - a successful return with no status,
	 * which POSIX forbids without WNOHANG.  Whoever called it (ash's
	 * waitpid, libc wait4) then sees "resumed but nothing happened" and
	 * comes straight back: one command in this port measured the shell at
	 * 20 002 context switches and ~20 000 kernel entries for a single
	 * `fdbench t 1`, i.e. one syscall + one switch per wakeup.
	 * 中文：循环，且只在**真的回收到子进程**（或出错）时才返回。原代码阻塞，
	 * 被唤醒后直接落到 `r->eax = 0; return 0`——没有 WNOHANG 却"成功返回且无
	 * 状态"，POSIX 不允许。调用方（ash 的 waitpid、libc wait4）因此认为
	 * "醒了但什么都没发生"，立刻再进来一次：本端口实测一条 `fdbench t 1`
	 * 就让 shell 付出 20 002 次上下文切换、约 2 万次内核入口，即每次唤醒
	 * 一次系统调用加一次切换。
	 */
	for (;;) {
		/*
		 * S574: entering wait4 means "not blocked in wait4" until the
		 * arm below.  Closes the case where the previous wait4 was
		 * interrupted by a signal: it left the arm set, and a later
		 * pipe read must not be woken by a child exit.
		 * 中文：一进 wait4 就表示"当前并未阻塞在 wait4 里"，直到下面重新置位。
		 * 这一句覆盖住"上一次 wait4 被信号打断、标记还留着"的情形：之后读管道
		 * 不能再被子进程退出唤醒。
		 */
		cur->uk_wait4 = 0;
		cur->uk_wait_pid = 0;
		cur->uk_wait_status = 0;
		cur->uk_wait_options = 0;
		if (wait4_reap(cur, want, statusp, options, r))
			return (0);
		if (proc_children(cur->uk_pid) == 0) {
			tf_ret(r) = (unsigned)-ECHILD;
			return (0);
		}
		if (options & WNOHANG) {
			tf_ret(r) = 0;
			return (0);
		}
		cur->uk_regs = *r;
		cur->uk_wait_pid = (want > 0) ? want : 0;
		cur->uk_wait_status = statusp;
		cur->uk_wait_options = options;
		/*
		 * S574: arm last, right before the block.  This is the flag
		 * proc_exit() consults, so it must describe the truthful state:
		 * it goes up only when nothing was reapable and we really are
		 * about to sleep.
		 * 中文：最后才置位，就在阻塞之前。这是 proc_exit 判定的标记，必须
		 * 如实描述：只有在无可回收子进程、确实要睡下去时才置。
		 */
		cur->uk_wait4 = 1;
		kthread_block_tcb(0);
		/*
		 * S434: re-check *after* publishing P_BLOCKED.
		 *
		 * The scan above and the block below are two steps, and a child
		 * running on another CPU can exit in between: proc_exit() only
		 * wakes a parent that is already P_BLOCKED, so it looked at us
		 * while we were still P_RUN, found nobody to wake, and went away.
		 * We would then sleep with a zombie child and no waker - the shell
		 * of every soak loop hung at the "wait for the last command" step,
		 * with all 8 CPUs idle.
		 *
		 * With P_BLOCKED published, an exit from here on *does* wake us
		 * (proc_wake() restores the TCB to KT_RUNNABLE), so one re-scan
		 * closes the window from both sides: anything that happened before
		 * it, we find here; anything after it, finds us.
		 *
		 * Same BKL note as the first call: this is still inside the
		 * syscall, no lock is held across a context switch.
		 *
		 * S574: a child that dies from a user fault runs proc_exit()
		 * from the trap path *without* the BKL, so this window really is
		 * reachable - and the old code closed it with proc_wake(cur),
		 * which was wrong twice over: it put this very TCB on a run
		 * queue while this CPU was still executing it, and it resumed
		 * with the uk_regs snapshot taken above whose eax still held the
		 * syscall number (7).  The observed failure was exactly
		 * `oom wait4 FAIL got 7`: a second, phantom return from a
		 * wait4() that had already returned, or a run queue left
		 * holding a ghost entry (the intermittent "stall").
		 * 中文：无 BKL 的用户态缺页路径也会调 proc_exit，这道窗口是真的能
		 * 命中的。老代码用 proc_wake(cur) 关窗口，错了两次：它把**本核正在
		 * 执行**的 TCB 挂到运行队列上，而且恢复用的是上面那份 uk_regs 快照，
		 * 其中 eax 还是系统调用号 7。现场正是 `oom wait4 FAIL got 7`——
		 * 一个已经返回过的 wait4 又"返回"了一次，或者运行队列里留下一个幽灵
		 * 节点（间歇性"停滞"）。
		 *
		 * The fix is to undo the block *in place*: this CPU owns the TCB and
		 * is running it, so it must go back to KT_RUNNING without ever
		 * entering a run queue.
		 * 中文：修法是**就地**撤销阻塞：本核持有并正在执行这个 TCB，它必须
		 * 直接回到 KT_RUNNING，绝不经过运行队列。
		 */
		if (wait4_reap(cur, want, statusp, options, r)) {
			cur->uk_wait4 = 0;
			cur->uk_wait_pid = 0;
			cur->uk_wait_status = 0;
			cur->uk_wait_options = 0;
			cur->uk_state = P_RUN;
			if (!sched_running(cur_thread, cpu_id()))
				printf("wait4: pid %d cannot re-claim its own TCB\n",
				    cur->uk_pid);
			if (wait4_inplace++ < 4)
				printf("wait4: pid %d reaped %d after block (in place)\n",
				    cur->uk_pid, (int)tf_ret(r));
			return (0);
		}
		proc_sched();
		/*
		 * S463: woken without a reapable child (a spurious wakeup, a
		 * stopped sibling, another waiter).  Block again instead of
		 * reporting success with no status.
		 * 中文：唤醒后仍没有可回收的子进程（伪唤醒、兄弟进程被停止、别的等待
		 * 者）。重新阻塞，而不是"无状态的成功返回"。
		 */
	}
}
