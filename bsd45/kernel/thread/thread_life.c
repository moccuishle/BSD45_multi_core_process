/*
 * thread_life.c - split out of kernel/sys/usermode.c (S534).
 * 由 usermode.c 按 4.5BSD 模块拆分，逻辑与拆分前逐行等价。
 */
#include <net_hooks.h>
#include <sys/um_private.h>
extern int bsd45_dbg_verbose;


/* EN: Accessor for the current user thread's TCB (used by preemption core). */
struct kthread *
cur_proc_kthread(void)
{

	return (cur_thread);
}


/*
 * KLT blocking primitives.  A block affects only the calling TCB, never the
 * whole process: sibling threads sharing the address space stay runnable.
 * proc->uk_state is kept in sync as a coarse "any thread blocked/waiting"
 * marker so the existing wait/wake code paths keep working, but runnability
 * is decided per TCB (t_state) by the scheduler.
 */

/* EN: Block the calling TCB with reason wchan; its process stays alive for siblings. */
void
kthread_block_tcb(void *wchan)
{
	struct kthread *t = cur_thread;

	/*
	 * Rule: a single-threaded process blocks as a whole (classic BSD
	 * wait/pipe semantics, all waiters/wakers key off proc state).  Only
	 * a process with >1 live threads blocks just the calling TCB, leaving
	 * its siblings runnable -- the KLT advantage over ULT.
	 */
	if (cur != 0 && cur->uk_p_nthreads <= 1) {
		cur->uk_state = P_BLOCKED;
		/*
		 * Also block the main TCB.  If t_state stays KT_RUNNING,
		 * proc_sched()'s fall-back-to-self branch (mt->t_state==KT_RUNNING)
		 * fires and immediately resumes the just-blocked process, so a
		 * blocking syscall would "return" with a stale eax instead of
		 * waiting for its waker.  proc_wake() restores KT_RUNNABLE.
		 * 中文：同时阻塞主 TCB。若 t_state 仍为 KT_RUNNING，proc_sched()
		 * 末尾的"回落自己"分支会立即恢复刚阻塞的进程，使阻塞中的系统调用
		 * 不等唤醒就带着旧 eax 返回。proc_wake() 会恢复 KT_RUNNABLE。
		 */
		if (t != 0)
			sched_unrunnable(t, KT_BLOCK);
		return;
	}
	if (t != 0) {
		if (bsd45_dbg_verbose && cur != 0 && cur->uk_p_nthreads > 1)
			printf("DBG KBLK tid=%d pid=%d sys=%u\n", t->t_tid,
			    cur->uk_pid, kern_cur_sysno[cpu_id()]);
		sched_unrunnable(t, KT_BLOCK);
		t->t_wchan = wchan;
	}
	/* multi-threaded: keep the process P_RUN so siblings keep running */
}


/* EN: Wake a process and restore its blocked TCB(s) to runnable. */
void
proc_wake(struct process *p)
{
	struct kthread *t;
	int i;

	if (p == 0)
		return;
	/*
	 * S425: never resurrect a process that is in the middle of proc_exit()
	 * (the teardown drops the BKL while it waits for other CPUs, so a
	 * concurrent wakeup really can land here) or one that is already gone.
	 */
	if (p->uk_state == P_FREE || p->uk_state == P_EXITING)
		return;
	/* A tracee parked for ptrace is resumed only by ptrace_resume(). */
	if (p->uk_state == P_STOPPED)
		return;
	p->uk_state = P_RUN;
	for (i = 0; i < nkthread; i++) {
		t = &kthreads[i];
		if (t->t_used && t->t_proc == p && KT_BASE(t->t_state) == KT_BLOCK) {
			t->t_sleep_ticks++;	/* account wake from sleep/I/O */
			sched_on_wake(t);	/* boost interactivity, pick quantum */
			/*
			 * S428: queue it where it last ran when that CPU still
			 * owns the TCB, otherwise locally and let stealing move
			 * it.  sched_runnable() is the only place that makes a
			 * user thread visible to the scheduler again.
			 */
			sched_runnable(t, t->t_oncpu >= 0 ? t->t_oncpu : cpu_id());
			t->t_wchan = 0;
			/*
			 * S413: the woken thread keeps running on the CPU that
			 * owns it.  Nudge that CPU so it re-runs its scheduler
			 * now instead of at the next tick.
			 */
			if (t->t_oncpu >= 0)
				smp_resched_cpu(t->t_oncpu);
		}
	}
}


/*
 * The native 4.5BSD service ABI.  Personalities call this after translating
 * their own call numbers; it is the only function that knows the syscall
 * switch internals.
 */
/*
 * S25: user threads.  The main thread's context remains in proc->regs (so
 * the existing fork/wait/pipe paths are unchanged); additional threads keep
 * their context in kthread.t_regs and are scheduled by the thread table.
 */
/* 中文：创建用户级线程：分配 tid 与用户栈（或采用指定栈顶）、生成 kthread、设置入口/参数/上下文并置为可运行，返回 tid */
/* EN: Create a user thread: allocate a tid and user stack (or use a given top), spawn a
 * kthread, set entry/arg/context and mark runnable, returning the tid
 */
int
thread_create(struct sysregs *r)
{
	struct kthread *t;
	int tid;
	unsigned sva, top;

	/*
	 * S411: each extra thread owns a fixed 2 MB user stack slot.  The
	 * slot is derived from the low tid bits and pages are demand-paged,
	 * so creating a thread costs no stack memory until it runs.  More
	 * than UTHREAD_STACKS threads per process would alias slots, so the
	 * 16-slot window is also the per-process thread cap (TID_STRIDE=16).
	 * S411：每个线程固定 2MB 用户栈槽，按 tid 低位取槽，页按需分配；
	 * 超过 16 个线程会槽位重叠，因此 16 槽窗口同时是单进程线程上限。
	 */
	if (cur->uk_p_nthreads >= UTHREAD_STACKS)
		return (-EAGAIN);
	tid = cur->uk_p_next_tid++;
	if (tf_arg3(r) != 0)
		top = tf_arg3(r);
	else {
		sva = UTHREAD_STACK_BASE +
		    ((unsigned)(tid & (UTHREAD_STACKS - 1)) * UTHREAD_STACK_SIZE);
		top = sva + UTHREAD_STACK_SIZE - 16;
	}
	t = kthread_user_spawn(cur, tid);
	if (t == 0)
		return (-EAGAIN);
	t->t_regs = *r;
	tf_pc(&t->t_regs) = tf_arg1(r);		/* entry */
	tf_ret(&t->t_regs) = tf_arg2(r);	/* arg */
	tf_sp(&t->t_regs) = top;		/* user stack top */
	tf_fp(&t->t_regs) = 0;
	t->t_sigmask = (cur_thread != 0) ? cur_thread->t_sigmask :
	    cur->uk_p_sigmask;
	/* S428: publish through the queue, see sched_runnable() */
	{
		int tc = sched_place_cpu();	/* S434: spread threads */

		sched_runnable(t, tc);
		sched_wake_cpu(tc);
	}
	/* kthread_user_spawn already linked t and bumped uk_p_nthreads */
	return (tid);
}


/* 中文：终止当前线程：主线程走 proc_exit，其余线程置僵尸、减少计数、唤醒 join 者，分离线程则释放，最后调度 */
/* EN: Exit the current thread: main thread calls proc_exit; others become zombie, decrement
 * count, wake joiners, free if detached, then schedule
 */
void
thread_exit_current(int code)
{
	struct kthread *t = cur_thread;
	int i;

	pipe_tcb_wait_cancel(t);	/* S582: refund poll wait credit */
	net_wait_cancel_tcb(t);
	if (t == 0 || t->t_tid == cur->uk_pid) {
		if (t == 0 || cur->uk_p_nthreads <= 1) {
			proc_exit(code);
			return;
		}
		/*
		 * S425: the main thread exits while its siblings are still
		 * alive.  The old code set KT_ZOMBIE and then called
		 * kthread_block_tcb(), whose multi-threaded branch rewrites
		 * t_state to KT_BLOCK - so the TCB was neither a zombie nor
		 * runnable, uk_p_nthreads was never decremented, and nothing
		 * ever finished the process when the last sibling exited:
		 * wait4() blocked forever and the address space leaked.
		 * Retire the TCB properly and hand the "finish the process"
		 * duty to the last thread to exit.
		 */
		cur->uk_exitcode = code;	/* the process status */
		cur->uk_p_maingone = 1;
		cur->uk_p_nthreads--;		/* S424: single owner */
		t->t_exitcode = code;
		hal_address_space_activate(hal_address_space_idle());
		cur_pd = hal_address_space_idle();
		sched_unrunnable(t, KT_ZOMBIE);	/* S428 */
		prio_restore(t);
		proc_sched();			/* zombie: not resumable */
		return;
	}
	/*
	 * Leave the user address space BEFORE publishing KT_ZOMBIE.  The main
	 * thread may free the whole address space as soon as thread_join()
	 * observes the zombie state; if this CPU then sat in proc_sched()
	 * with the process CR3 still loaded, the page-directory page would
	 * already be back in the allocator.  A later trap would fault while
	 * fetching _Xpage itself (the kernel PDE 0x3f8 is only present while
	 * the PD is alive), escalating to a double/triple fault - exactly the
	 * pthpre-exit crash.  Publish the zombie state only after CR3 is on
	 * the kernel directory.
	 */
	hal_address_space_activate(hal_address_space_idle());
	cur_pd = hal_address_space_idle();
	t->t_exitcode = code;
	sched_unrunnable(t, KT_ZOMBIE);	/* S428: off the queue */
	/* release inherited priority: the resource (this thread) is done */
	prio_restore(t);
	cur->uk_p_nthreads--;		/* S424: single owner of this counter */
	/*
	 * S425: this was the last live thread of the process.  Somebody has
	 * to run the process-level teardown now (nothing else will): the
	 * main thread may have exited long ago (uk_p_maingone) and is only
	 * waiting to be freed.  proc_exit() frees every remaining TCB,
	 * including this one, and never returns.
	 */
	if (cur->uk_p_nthreads <= 0) {
		proc_exit(cur->uk_p_maingone ? cur->uk_exitcode : code);
		return;
	}
	for (i = 0; i < nkthread; i++) {
		struct kthread *j = &kthreads[i];

		if (!j->t_used || j->t_join_tid != t->t_tid)
			continue;
		j->t_join_tid = 0;
		j->t_blocked_on = -1;	/* inherited priority released on wake */
		if (j->t_tid == j->t_proc->uk_pid) {
			tf_ret(&j->t_proc->uk_regs) = code;
			proc_wake(j->t_proc);
		} else {
			tf_ret(&j->t_regs) = code;
			sched_runnable(j, j->t_oncpu >= 0 ? j->t_oncpu :
			    cpu_id());
		}
	}
	if (t->t_detached) {
		/*
		 * Keep cur_thread == t across the free so kthread_user_free()
		 * takes the deferred path.  proc_sched() below keeps running
		 * on t's 16 KB stack; clearing cur_thread first (as the old
		 * code did) defeated the "this CPU is still on that stack"
		 * check and let a concurrent tcb_reserve()+kstack_alloc()
		 * bzero a live stack - the detached-thread form of TRAP 12.
		 */
		kthread_user_free(t);
	}
	proc_sched();
}


/* 中文：分离线程 tid：找不到返回 ESRCH，已被 join 返回 EINVAL，否则置分离标志 */
/* EN: Detach thread tid: ESRCH if not found, EINVAL if already joined, else set the detached
 * flag
 */
int
thread_detach(int tid)
{
	struct kthread *t;

	t = kthread_user_find(tid);
	if (t == 0)
		return (-ESRCH);
	if (t->t_join_tid != 0)
		return (-EINVAL);
	t->t_detached = 1;
	return (0);
}


/* 中文：等待线程 tid：已僵尸则取退出码并释放，否则当前线程记录 join_tid、保存上下文、阻塞并调度 */
/* EN: Join thread tid: if zombie take its exit code and free it, else record join_tid, save
 * context, block and schedule
 */
int
thread_join(int tid, struct sysregs *r)
{
	struct kthread *t, *jt;
	int code;

	t = kthread_user_find(tid);
	if (t == 0)
		return (-ESRCH);
	/*
	 * S464: wake-and-recheck, not wake-and-return.
	 *
	 * The S463b run left the joiner doing ~20001 rounds of "one syscall +
	 * one context switch" (`fdbench t 1 300000 6`: cpu3 tid 2), i.e. 442
	 * blocked and was resumed again immediately, so the old code fell
	 * straight through to `return (0)` with the target still alive and the
	 * libc fallback spin took over.  Anything that makes a KT_BLOCK TCB
	 * runnable - an unrelated proc_wake(), a queue handoff - has the same
	 * effect, so the block must be re-armed whenever we come back and the
	 * target is not a zombie yet.
	 *
	 * This also fixes a leak the old shape hid: the zombie TCB is freed
	 * only on the fast path, so a join that *did* block returned without
	 * ever calling kthread_user_free() - one TCB plus its kernel stack
	 * stayed allocated per blocking join.
	 * 中文：醒来必须重新检查目标，不能直接返回；否则提前唤醒（任何把
	 * KT_BLOCK 置回可运行的路径）会让 join 带着目标还活着返回，libc 的
	 * 兜底自旋接过空转。顺带修掉一个泄漏：僵尸 TCB 只在快路径释放，
	 * 真正阻塞过的 join 从不调用 kthread_user_free()，每次泄漏一个 TCB
	 * 和它的内核栈。
	 */
	join_calls++;
	for (;;) {
		if (!t->t_used) {
			/* detached and freed while we were blocked */
			return (-ESRCH);
		}
		if (KT_BASE(t->t_state) == KT_ZOMBIE) {
			code = t->t_exitcode;
			/*
			 * S424: uk_p_nthreads was already decremented when this
			 * TCB became a zombie (thread_exit_current), and
			 * kthread_user_free() no longer touches it.  The extra
			 * decrement that used to live here made a joined thread
			 * cost 2-3 counts, so a process with live runnable
			 * siblings could look single-threaded and have them
			 * frozen by a blocking sibling.
			 */
			kthread_user_free(t);
			return (code);
		}
		jt = cur_thread;
		if (jt == 0)
			return (-ESRCH);
		jt->t_join_tid = tid;
		jt->t_blocked_on = t->t_tid;
		/* priority inheritance: if the joiner outranks the joinee, lend
		 * it our priority so it finishes and releases us quickly. */
		prio_inherit(jt, t);
		if (jt->t_tid == cur->uk_pid) {
			cur->uk_regs = *r;
			kthread_block_tcb(0);
		} else {
			jt->t_regs = *r;
			sched_unrunnable(jt, KT_BLOCK);
		}
		proc_sched();
		/*
		 * Back on a CPU.  Either the joinee is a zombie (the real wake
		 * from thread_exit_current()) or something else made us
		 * runnable; count the latter and re-arm the block above.
		 */
		if (t->t_used && KT_BASE(t->t_state) != KT_ZOMBIE)
			join_spurious++;
	}
	return (0);
}


/* 中文：返回当前线程的 tid，无当前线程时返回进程 pid */
/* EN: Return the current thread's tid, or the process pid when there is no current thread */
int
thread_self(void)
{

	return (cur_thread != 0 ? cur_thread->t_tid : cur->uk_pid);
}


/* 中文：线程让出 CPU：保存当前上下文并置为可运行，然后调度其它线程 */
/* EN: Yield the CPU: save the current context and mark it runnable, then schedule another thread */
void
thread_yield(struct sysregs *r)
{

	if (cur_thread == 0)
		return;
	/*
	 * S577/gdb: the process is stopped for ptrace.  A sibling that reaches
	 * this safe point parks itself instead of resetting uk_state to P_RUN
	 * (which used to clobber P_STOPPED and spin forever).
	 */
	if (cur->uk_state == P_STOPPED) {
		if (cur_thread->t_tid == cur->uk_pid)
			cur->uk_regs = *r;
		else
			cur_thread->t_regs = *r;
		cur_thread->t_ptrace_stop = 1;
		cur_thread->t_wchan = 0;
		sched_unrunnable(cur_thread, KT_BLOCK);
		proc_sched();
		return;
	}
	if (cur_thread->t_tid == cur->uk_pid) {
		cur->uk_regs = *r;
		cur->uk_state = P_RUN;
	} else {
		cur_thread->t_regs = *r;
		/* S434: still on this CPU; proc_sched()/sched_tick() flip
		 * it to KT_RUNNABLE when the switch really happens. */
		cur_thread->t_state = KT_RUNNING;
	}
	proc_sched();
}
