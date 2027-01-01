/*
 * kern_fork.c - split out of kernel/sys/usermode.c (S534).
 * 由 usermode.c 按 4.5BSD 模块拆分，逻辑与拆分前逐行等价。
 */
#include <net_hooks.h>
#include <sys/um_private.h>


/* 中文：fork 实现：分配子进程、COW 克隆地址空间、继承 fd/管道/工作目录、复制上下文，子进程返回 0，父进程返回子 pid */
/* EN: fork implementation: allocate a child, COW-clone its address space, inherit
 * fds/pipes/cwd, copy context; child returns 0, parent returns child pid
 */
int
do_fork(struct sysregs *r)
{
	struct process *p;
	unsigned pd;
	int error;

	/* Compressed PTEs own pool slots and are invisible to the COW walk.
	 * Materialize them before taking the child address-space snapshot. */
	error = vm_prepare_fork();
	if (error != 0)
		return (error);
	if ((p = proc_alloc()) == 0)
		return (-EAGAIN);
	pd = copy_address_space_cow(cur->uk_pd);
	if (pd == 0) {
		p->uk_state = P_FREE;
		return (-ENOMEM);
	}
	hal_address_space_activate(cur->uk_pd);		/* flush the parent's stale writable TLBs */
	/*
	 * S7.9.5: copy_address_space_cow() cleared PG_RW on every writable
	 * parent PTE.  That sweep only flushed *this* CPU; a sibling thread of
	 * the parent on another CPU would keep its writable translation and
	 * write through to a page the child now also maps - fork() semantics
	 * silently broken, and the COW refcount never split.  One broadcast.
	 * 中文：copy_address_space_cow() 把父进程每个可写 PTE 的 PG_RW 都清掉了。
	 * 那一趟只冲刷了**本核**；父进程在别的核上的兄弟线程仍持有可写翻译，会
	 * 直接写进子进程也映射着的页——fork 语义被悄悄破坏，COW 引用计数也不再
	 * 分裂。一次广播解决。
	 */
	smp_tlb_shootdown_all();
	p->uk_state = P_RUN;
	p->uk_pid = atomic_fetch_add(&next_pid, 1);
	p->uk_ppid = cur->uk_pid;
	p->uk_pd = pd;
	(void)proc_add_thread(p, p->uk_pid);	p->uk_p_next_tid = TID_USER_BASE + p->uk_pid * TID_STRIDE;
	p->uk_brk_mapped = cur->uk_brk_mapped;
	(void)mmap_copy_fork(p, cur);
	bcopy(cur->uk_p_cwd, p->uk_p_cwd, sizeof(p->uk_p_cwd));
	bcopy(cur->uk_p_comm, p->uk_p_comm, sizeof(p->uk_p_comm));
	{
		int i;

		/*
		 * §7.2.1 item 7: copy the table and take the references in one
		 * fd_lock section.  A sibling thread of the parent may be in
		 * close(2) right now (it drops the BKL), and the vnode whose
		 * descriptor we just copied could reach ref 0 before our
		 * vn_ref() -- which would resurrect a freed vnode.
		 * 中文：拷贝 fd 表与取引用在同一段 fd_lock 内完成。父进程的兄弟
		 * 线程此刻可能正在 close(2)（它会放掉 BKL），我们刚拷过来的那个
		 * 描述符的 vnode 可能在 vn_ref() 之前就降到 ref 0，从而被复活。
		 */
		qspin_lock(fd_lock_of(cur));
		for (i = 0; i < NFD; i++) {
			qspin_lock(fd_slot_lock(cur, i));
			p->uk_fds[i] = cur->uk_fds[i];
			if (p->uk_fds[i].used && p->uk_fds[i].vp != 0)
				vn_ref(p->uk_fds[i].vp);
			qspin_unlock(fd_slot_lock(cur, i));
		}
		for (i = 0; i < NFD; i++)
			if (p->uk_fds[i].used && p->uk_fds[i].type == FD_PIPE &&
			    p->uk_fds[i].pipeidx >= 0)
				pipe_addref(&pipes[p->uk_fds[i].pipeidx],
				    p->uk_fds[i].rw);
		for (i = 0; i < NFD; i++)
			if (p->uk_fds[i].used &&
			    p->uk_fds[i].type == FD_SOCKET &&
			    p->uk_fds[i].sockidx >= 0)
				net_socket_addref(p->uk_fds[i].sockidx);
		qspin_unlock(fd_lock_of(cur));
	}
	p->uk_regs = *r;
	tf_ret(&p->uk_regs) = 0;		/* the child returns 0 from fork() */
	/*
	 * S413: publish the child last.  The TCB was created KT_BLOCK, so no
	 * CPU could dispatch it while uk_pd / uk_regs were still being filled;
	 * flipping it to KT_RUNNABLE here is the single point where the child
	 * becomes visible to every scheduler.
	 * S413：最后才发布子进程。TCB 建出来是 KT_BLOCK，填 uk_pd / uk_regs 期间
	 * 没有核能派发它；这里置 KT_RUNNABLE 是子进程对所有调度器可见的唯一时刻。
	 */
	if (p->uk_p_thread != 0) {
		int tc = sched_place_cpu();

		sched_runnable(p->uk_p_thread, tc);
		sched_wake_cpu(tc);	/* S434: the child starts on `tc` */
	}

	return (p->uk_pid);
}


/* 中文：vfork 实现：用 COW 私有拷贝共享地址空间，父进程阻塞直到子进程 exec/exit，子进程返回 0 */
/* EN: vfork implementation: use a COW private copy of the shared address space, block the
 * parent until the child execs/exits, child returns 0
 */
int
do_vfork(struct sysregs *r)
{
	struct process *p;
	unsigned pd;
	int error;

	error = vm_prepare_fork();
	if (error != 0)
		return (error);
	if ((p = proc_alloc()) == 0)
		return (-EAGAIN);
	/*
	 * A strict vfork shares the address space, but our userland has no
	 * way to protect the parent's stack frame while the child runs (the
	 * child's own libc calls would clobber it).  A private copy plus the
	 * "parent waits for exec/exit" rule is a safe superset.  The private
	 * copy is COW, so vfork is cheap until either side writes.
	 */
	pd = copy_address_space_cow(cur->uk_pd);
	if (pd == 0) {
		p->uk_state = P_FREE;
		return (-ENOMEM);
	}
	hal_address_space_activate(cur->uk_pd);
	p->uk_state = P_RUN;
	p->uk_pid = atomic_fetch_add(&next_pid, 1);
	p->uk_ppid = cur->uk_pid;
	p->uk_pd = pd;
	(void)proc_add_thread(p, p->uk_pid);
	p->uk_p_next_tid = TID_USER_BASE + p->uk_pid * TID_STRIDE;
	p->uk_brk_mapped = cur->uk_brk_mapped;
	(void)mmap_copy_fork(p, cur);
	bcopy(cur->uk_p_cwd, p->uk_p_cwd, sizeof(p->uk_p_cwd));
	bcopy(cur->uk_p_comm, p->uk_p_comm, sizeof(p->uk_p_comm));
	{
		int i;

		/*
		 * vfork gives the child a private copy of the descriptor table, so
		 * it must take its own vnode and pipe references just like do_fork:
		 * otherwise the child's close/exit drops the parent's references
		 * and frees vnodes the parent still has open.
		 */
		qspin_lock(fd_lock_of(cur));
		for (i = 0; i < NFD; i++) {
			qspin_lock(fd_slot_lock(cur, i));
			p->uk_fds[i] = cur->uk_fds[i];
			if (p->uk_fds[i].used && p->uk_fds[i].vp != 0)
				vn_ref(p->uk_fds[i].vp);
			qspin_unlock(fd_slot_lock(cur, i));
		}
		for (i = 0; i < NFD; i++)
			if (p->uk_fds[i].used && p->uk_fds[i].type == FD_PIPE &&
			    p->uk_fds[i].pipeidx >= 0)
				pipe_addref(&pipes[p->uk_fds[i].pipeidx],
				    p->uk_fds[i].rw);
		for (i = 0; i < NFD; i++)
			if (p->uk_fds[i].used &&
			    p->uk_fds[i].type == FD_SOCKET &&
			    p->uk_fds[i].sockidx >= 0)
				net_socket_addref(p->uk_fds[i].sockidx);
		qspin_unlock(fd_lock_of(cur));
	}
	p->uk_regs = *r;
	tf_ret(&p->uk_regs) = 0;
	p->uk_vfork_child = 1;
	/* S413: same publish-last rule as do_fork(). */
	if (p->uk_p_thread != 0) {
		int tc = sched_place_cpu();

		sched_runnable(p->uk_p_thread, tc);	/* S434: placement */
		sched_wake_cpu(tc);
	}

	/* the parent blocks until the child execs or exits */
	cur->uk_regs = *r;
	kthread_block_tcb(0);
	cur->uk_vfork_wait = 1;
	proc_sched();
	return (0);
}
