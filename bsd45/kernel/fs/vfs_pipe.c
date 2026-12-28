/*
 * vfs_pipe.c - split out of kernel/sys/usermode.c (S534).
 * 由 usermode.c 按 4.5BSD 模块拆分，逻辑与拆分前逐行等价。
 */
#include <sys/um_private.h>
extern int bsd45_dbg_verbose;

/* static forward declarations (same file only) */
static void pipe_copy(unsigned pd, unsigned va, const void *kbuf, unsigned n, int touser);
static struct sysregs *pipe_tcb_regs(struct kthread *t);


/*
 * S574: the pipe table lives in a fixed kernel VA window, not in .bss.
 * 8 x sizeof(struct pipe) is 33 KB, which is not much - but the image already
 * ended at 0xFE1FA000 with only a handful of pages before atdevbase (the
 * device window base, which tracks the image end) would push its 1 MB window
 * into the 0xFE300000 scratch group, and this round's struct field plus one
 * function crossed that line: the S462 boot guard panicked with "device
 * window ... overlaps scratch".  kern_table_alloc() at KVA_PIPE_TABLE (in the
 * free gap between the fd slot locks and the TCB pool) keeps the image size
 * out of the pipe code's way, exactly like procs[] / fd_slot_locks /
 * kthreads[].  pipes[i] and pp - pipes keep their meaning.
 * 中文：管道表放在固定内核 VA 窗口，不进 .bss。8 x sizeof(struct pipe) 只有
 * 33KB，但镜像末尾已在 0xFE1FA000，距 atdevbase（设备窗口基址随镜像末尾走）
 * 的 1MB 窗口压进 0xFE300000 scratch 只剩几页——本轮加一个结构体字段和一个
 * 函数就越界，S462 护栏 panic「device window ... overlaps scratch」。改用
 * kern_table_alloc 放到 KVA_PIPE_TABLE（fd 槽锁与 TCB 池之间的空档），
 * 管道代码不再影响镜像大小；pipes[i] 与 pp - pipes 语义不变。
 */
struct pipe *pipes;


/* 中文：把管道表映射到固定 VA 窗口并清零，开机早期调用一次 */
/* EN: Map the pipe table into its fixed VA window and zero it; called once early in boot */
void
pipe_table_init(void)
{

	if (pipes != 0)
		return;
	pipes = (struct pipe *)kern_table_alloc(KVA_PIPE_TABLE,
	    (unsigned)NPIPE * (unsigned)sizeof(struct pipe));
}


/*
 * P2: one lock for the eight-slot pipe table.  It covers slot allocation,
 * reader/writer counts, the ring positions and the blocked pid fields.
 * Rule: never call proc_sched()/block while holding it; mark the blocker,
 * drop the lock, then schedule.  Lock order: pipe_lock -> sc_rqlock (via
 * proc_wake/sched_runnable).  No path takes sc_rqlock and then pipe_lock.
 */
struct qspinlock pipe_lock;


/* 中文：分配一个空闲管道槽位并清零，返回管道指针，无空闲则返回 0 */
/* EN: Allocate and clear a free pipe slot, returning its pointer or 0 if none */
struct pipe *
pipe_alloc(void)
{
	struct pipe *pp = 0;
	int i;

	qspin_lock(&pipe_lock);
	for (i = 0; i < NPIPE; i++) {
		if (!pipes[i].used) {
			bzero(&pipes[i], sizeof(pipes[i]));
			pipes[i].used = 1;
			pp = &pipes[i];
			break;
		}
	}
	qspin_unlock(&pipe_lock);
	return (pp);
}


/* EN: Add one reader/writer reference to a pipe under pipe_lock. */
/* 中文：在 pipe_lock 保护下给管道增加一个读端/写端引用。 */
void
pipe_addref(struct pipe *pp, int rw)
{

	if (pp == 0)
		return;
	qspin_lock(&pipe_lock);
	if (rw == 1)
		pp->readers++;
	else if (rw == 2)
		pp->writers++;
	qspin_unlock(&pipe_lock);
}


/* 中文：在指定进程页目录下在内核缓冲与用户地址 va 之间拷贝 n 字节。S7.8.2 起先走不切 CR3 的
 * SCRATCH 直写；仅当目标页是 COW（需要为属主私有化）时才回退到临时切 CR3 的老路径。
 */
/* EN: Copy n bytes between a kernel buffer and user address va under a given page directory.
 * Since S7.8.2 this goes through the CR3-free SCRATCH path first and only falls back to the
 * old temporary-CR3 switch when a target page is COW (it must be privatised for its owner).
 */
static void
pipe_copy(unsigned pd, unsigned va, const void *kbuf, unsigned n, int touser)
{
	unsigned save;

	if (user_copy_noswitch(pd, va, (void *)kbuf, n, touser) == 0)
		return;
	save = hal_address_space_current();
	hal_address_space_activate(pd);
	if (touser)
		bcopy(kbuf, (void *)va, n);
	else
		bcopy((const void *)va, (void *)kbuf, n);
	hal_address_space_activate(save);
}


/*
 * ======================================================================
 * S574: 管道等待者的选择与结算
 * S574: choosing and settling a pipe waiter
 * ======================================================================
 *
 * 中文：pp->rpid/pp->wpid 只能记住一个等待者，多读者时其余的人永远醒不过来
 * （实测 12 个读者挤一条管道会导致全系统 [no runnable process]）。按
 * docs/block-wake-protocol.md 的 R1，睡下的进程自己记原因（uk_pipeidx +
 * uk_piperw），所以这里扫进程表才是权威，rpid/wpid 降级成快路径提示，
 * rwait/wwait 只回答"要不要扫"。调用方必须持 pipe_lock。
 *
 * EN: pp->rpid/pp->wpid can only remember one waiter, so with several blocked
 * readers the rest never wake (12 readers on one pipe deadlocked the whole
 * system with [no runnable process]).  R1 of docs/block-wake-protocol.md has
 * the sleeper record its own reason (uk_pipeidx + uk_piperw), so the scan is
 * authoritative, rpid/wpid are just a hint, and rwait/wwait only answer "is a
 * scan worth it".  Callers must hold pipe_lock.
 */
static struct process *
pipe_waiter(struct pipe *pp, int rw)
{
	struct process *p;
	int i, hint;

	hint = (rw == 1) ? pp->rpid : pp->wpid;
	if (hint != 0) {
		p = proc_find(hint);
		if (p != 0 && p->uk_state == P_BLOCKED &&
		    p->uk_pipeidx == pp - pipes && p->uk_piperw == rw)
			return (p);
		/* stale hint: drop it and fall through to the scan */
		/* 中文：提示已失效，清掉再扫 */
		if (rw == 1)
			pp->rpid = 0;
		else
			pp->wpid = 0;
	}
	if ((rw == 1 ? pp->rwait : pp->wwait) <= 0)
		return (0);
	for (i = 0; i < NPROC; i++) {
		p = &procs[i];
		if (p->uk_state != P_BLOCKED || p->uk_piperw != rw ||
		    p->uk_pipeidx != pp - pipes)
			continue;
		if (rw == 1)
			pp->rpid = p->uk_pid;
		else
			pp->wpid = p->uk_pid;
		return (p);
	}
	return (0);
}


/*
 * 中文：把一个等待者从管道记账里摘掉（计数、提示、进程侧标记一起闭合）。
 * EN: Take one waiter out of the pipe's books: counter, hint and the process'
 * own arm flag are closed together, so no path can leave a half-armed waiter.
 */
static void
pipe_waiter_done(struct pipe *pp, struct process *p, int rw)
{
	if (rw == 1 || rw == 3) {
		if (pp->rwait > 0)
			pp->rwait--;
		if (p != 0 && pp->rpid == p->uk_pid)
			pp->rpid = 0;
	} else if (rw == 2 || rw == 4) {
		if (pp->wwait > 0)
			pp->wwait--;
		if (p != 0 && pp->wpid == p->uk_pid)
			pp->wpid = 0;
	}
	if (p != 0)
		p->uk_piperw = 0;
}


/*
 * S577: wake processes blocked in the fd_poll() syscall (select/poll).
 * uk_piperw 3 = waiting for data, 4 = waiting for space.  They do not consume
 * or produce pipe bytes, so they are separate from the read/write waiters.
 */
static void
pipe_wake_pollers_locked(struct pipe *pp, int rw)
{
	struct kthread *t;
	struct process *p;
	int i, want = (rw == 1) ? 3 : 4;

	if ((rw == 1 ? pp->rwait : pp->wwait) <= 0)
		return;
	/* S577: waiters are TCBs, not processes.  kthread_block_tcb() only
	 * marks uk_state = P_BLOCKED for single-threaded processes; in a
	 * multi-threaded process it parks just the calling TCB and leaves the
	 * process P_RUN, so the old proc scan never found a thread blocked in
	 * poll() and never woke it.  Match on the TCB's own t_pipeidx/t_piperw
	 * and wake exactly that thread instead of proc_wake() (which would
	 * also wake every sibling blocked on something else). */
	for (i = 0; i < nkthread; i++) {
		t = &kthreads[i];
		if (!t->t_used || t->t_piperw != want ||
		    t->t_pipeidx != (int)(pp - pipes))
			continue;
		p = t->t_proc;
		if (p == 0 || KT_BASE(t->t_state) != KT_BLOCK)
			continue;
		if (p->uk_state == P_STOPPED || p->uk_state == P_FREE ||
		    p->uk_state == P_EXITING)
			continue;
		tf_ret(pipe_tcb_regs(t)) = 1;
		t->t_piperw = 0;
		t->t_pipeidx = -1;
		if (rw == 1)
			pp->rwait--;
		else
			pp->wwait--;
		if (p->uk_state == P_BLOCKED)
			p->uk_state = P_RUN;
		t->t_sleep_ticks++;
		sched_on_wake(t);
		sched_runnable(t, t->t_oncpu >= 0 ? t->t_oncpu : cpu_id());
		t->t_wchan = 0;
		if (t->t_oncpu >= 0)
			smp_resched_cpu(t->t_oncpu);
		if (bsd45_dbg_verbose)
			printf("DBG POLLWAKE pidx=%d tid=%d rw=%d\n",
			    (int)(pp - pipes), t->t_tid, want);
	}
}


/* ==================================================================== */
/* S400: IPC 会合（rendezvous）——用户态 recv 真正阻塞、send 直接投递      */
/* S400: IPC rendezvous - user recv blocks, send delivers directly        */
/* ==================================================================== */

/*
 * 中文：找到阻塞在 port 上的用户接收者并把消息写进它的用户缓冲，填好返回值后
 * 唤醒。返回 1 表示已投递。这类接收者在 ipc_recv  syscall 里保存了
 * uk_ipc_waiting/port/msguser 与完整 uk_regs，恢复后就像 syscall 正常返回。
 * EN: Find a user receiver blocked on port, write the message into its user
 * buffer, set the return value and wake it.  Returns 1 if delivered.  Such a
 * receiver saved uk_ipc_waiting/port/msguser plus full uk_regs in the recv
 * syscall; on resume it looks like the syscall returned normally.
 */
int
ipc_deliver_waiter(unsigned port, const struct ipc_msg *m)
{
	struct process *p;
	int i;

	for (i = 0; i < NPROC; i++) {
		p = &procs[i];
		if (p->uk_state != P_BLOCKED || !p->uk_ipc_waiting ||
		    p->uk_ipc_port != port)
			continue;
		/* 中文：在等待者页目录上下文把消息拷进它的用户缓冲 */
		/* EN: copy the message into the waiter's user buffer under its PD */
		pipe_copy(p->uk_pd, p->uk_ipc_msguser, m, sizeof(*m), 1);
		p->uk_ipc_waiting = 0;
		tf_ret(&p->uk_regs) = 0;
		proc_wake(p);
		return (1);
	}
	return (0);
}


/*
 * 中文：端口释放/服务退出时，给所有阻塞在该端口的用户接收者返回 -EIO，
 * 实现"服务崩溃 → 在飞请求返回 EIO"的故障隔离契约。
 * EN: On port release / service exit, fail all user receivers blocked on the
 * port with -EIO, implementing the "service crash -> in-flight EIO" contract.
 */
void
ipc_fail_waiters(unsigned port)
{
	struct process *p;
	int i;

	for (i = 0; i < NPROC; i++) {
		p = &procs[i];
		if (p->uk_state != P_BLOCKED || !p->uk_ipc_waiting ||
		    p->uk_ipc_port != port)
			continue;
		p->uk_ipc_waiting = 0;
		tf_ret(&p->uk_regs) = (unsigned)-EIO;
		proc_wake(p);
	}
}


/*
 * Hand pending data to a reader blocked inside read().  The copy happens in
 * the writer's context, so the reader's page directory is installed for the
 * duration; the kernel is mapped in both.
 */
/* 中文：把管道中待读数据交给阻塞的读者：在读者页目录上下文把数据拷入其缓冲，处理环形回绕，置结果并唤醒；eof 时返回 0 */
/* EN: Hand pending pipe data to a blocked reader: copy into its buffer under its page
 * directory handling ring wrap, set result and wake; EOF yields 0
 *
 * S574: a pipe may have several blocked readers (POSIX allows it, and the
 * OOM barrier test needs 12 of them).  R1 of docs/block-wake-protocol.md
 * says the sleeper records why it sleeps, so the scan of uk_pipeidx +
 * uk_piperw is the authority; pp->rpid is only the fast-path hint and
 * pp->rwait the "is anybody waiting at all" switch.  We keep handing the
 * buffer over until it runs dry or nobody is left waiting.
 * 中文：S574：一条管道允许多个读者阻塞（POSIX 允许，OOM 屏障用例需要 12
 * 个）。按协议 R1，睡下的进程自己记原因，扫描 uk_pipeidx+uk_piperw 才是
 * 权威，pp->rpid 只当快路径提示，pp->rwait 只决定要不要扫。缓冲区还有人
 * 要就继续交接，直到取空或没人等。
 */
void
pipe_wake_reader_locked(struct pipe *pp, int eof)
{
	struct process *p;
	unsigned n, first;
	int guard;

	pipe_wake_pollers_locked(pp, 1);
	for (guard = 0; guard <= NPROC; guard++) {
		/*
		 * S574: check for data *before* taking a waiter.  Taking one
		 * disarms it (uk_piperw = 0, rwait--), so returning after that
		 * point would leave it asleep with no arm and nobody to wake
		 * it - the 12-writer test deadlocked exactly there: the first
		 * write was handed straight to the reader, the loop then took
		 * the second reader, saw count 0 and returned.
		 * 中文：先看有没有数据再摘等待者。摘掉就是撤销武装（uk_piperw=0、
		 * rwait--），此时若因 count==0 返回，那个进程就永远睡着且再也没人
		 * 认得出它——12 写者用例正是死在这里。
		 */
		if (pp->count == 0 && !eof)
			return;
		p = pipe_waiter(pp, 1);
		if (p == 0)
			return;
		pipe_waiter_done(pp, p, 1);
		if (eof) {
			tf_ret(&p->uk_regs) = 0;
			proc_wake(p);
			continue;
		}
		n = pp->count;
		if (n > p->uk_pipelen)
			n = p->uk_pipelen;
		first = PIPESZ - pp->rpos;
		if (first > n)
			first = n;
		pipe_copy(p->uk_pd, p->uk_pipeat, pp->buf + pp->rpos, first, 1);
		if (n > first)
			pipe_copy(p->uk_pd, p->uk_pipeat + first, pp->buf, n - first, 1);
		pp->rpos = (pp->rpos + n) % PIPESZ;
		pp->count -= n;
		tf_ret(&p->uk_regs) = n;
		proc_wake(p);
	}
}


/* 中文：把管道数据在写者上下文拷入阻塞写者缓冲，处理环形回绕并置结果唤醒；epipe 时返回 -EPIPE */
/* EN: Copy pipe data into a blocked writer's buffer in the writer's context handling ring
 * wrap, set result and wake; epipe yields -EPIPE.  Same multi-waiter rule as the reader side.
 */
void
pipe_wake_writer_locked(struct pipe *pp, int epipe)
{
	struct process *p;
	unsigned space, n, first;
	int guard;

	pipe_wake_pollers_locked(pp, 2);
	for (guard = 0; guard <= NPROC; guard++) {
		/* S574: same order as the reader side - space first, then take. */
		/* 中文：与读端同序——先看有没有空间，再摘等待者。 */
		if (pp->count >= PIPESZ && !epipe)
			return;
		p = pipe_waiter(pp, 2);
		if (p == 0)
			return;
		pipe_waiter_done(pp, p, 2);
		if (epipe) {
			tf_ret(&p->uk_regs) = (unsigned)-EPIPE;
			proc_wake(p);
			continue;
		}
		space = PIPESZ - pp->count;
		n = p->uk_pipelen;
		if (n > space)
			n = space;
		first = PIPESZ - pp->wpos;
		if (first > n)
			first = n;
		pipe_copy(p->uk_pd, p->uk_pipeat, pp->buf + pp->wpos, first, 0);
		if (n > first)
			pipe_copy(p->uk_pd, p->uk_pipeat + first, pp->buf, n - first, 0);
		pp->wpos = (pp->wpos + n) % PIPESZ;
		pp->count += n;
		tf_ret(&p->uk_regs) = n;
		proc_wake(p);
	}
}


/*
 * S574: cancel a process' pipe wait.  Called from any path that ends a pipe
 * sleep other than the waker itself (signal EINTR, process exit), so the
 * rwait/wwait switch never drifts up.  Idempotent: a process that is not
 * waiting on a pipe returns immediately.
 * 中文：S574：撤销某进程的管道等待。凡不是唤醒方自己结束这次睡眠的路径
 * （信号 EINTR、进程退出）都要走这里，rwait/wwait 才不会只增不减。幂等。
 */
/*
 * S577: check/arm a poll waiter on pipe `pidx'.
 * rw: 1 = readable, 2 = writable.  block: 0 = non-blocking, 1 = sleep until
 * ready (the waker writes 1 to uk_regs.eax; this function does not return
 * when it sleeps, the process resumes through resume_user()).
 */

static struct sysregs *
pipe_tcb_regs(struct kthread *t)
{
	if (t->t_proc != 0 && t->t_tid == t->t_proc->uk_pid)
		return (&t->t_proc->uk_regs);
	return (&t->t_regs);
}

int
pipe_poll(int pidx, int rw, int block, struct sysregs *r)
{
	struct pipe *pp = &pipes[pidx];
	int ready = 0, had;

	had = smp_bkl_try_drop();
	qspin_lock(&pipe_lock);
	if (rw == 1) {
		if (pp->count > 0 || pp->writers <= 0)
			ready = 1;
		else if (block) {
			*pipe_tcb_regs(cur_thread) = *r;
			cur_thread->t_pipeidx = pidx;
			cur_thread->t_piperw = 3;
			pp->rpid = cur->uk_pid;
			pp->rwait++;
			if (bsd45_dbg_verbose)
				printf("DBG POLLBLK tid=%d pid=%d pidx=%d rw=1\n",
				    cur_thread ? cur_thread->t_tid : -1, cur->uk_pid,
				    pidx);
			kthread_block_tcb(0);
			qspin_unlock(&pipe_lock);
			proc_sched();
			return (1);
		}
	} else {
		if (pp->count < PIPESZ || pp->readers <= 0)
			ready = 1;
		else if (block) {
			*pipe_tcb_regs(cur_thread) = *r;
			cur_thread->t_pipeidx = pidx;
			cur_thread->t_piperw = 4;
			pp->wpid = cur->uk_pid;
			pp->wwait++;
			if (bsd45_dbg_verbose)
				printf("DBG POLLBLK tid=%d pid=%d pidx=%d rw=2\n",
				    cur_thread ? cur_thread->t_tid : -1, cur->uk_pid,
				    pidx);
			kthread_block_tcb(0);
			qspin_unlock(&pipe_lock);
			proc_sched();
			return (1);
		}
	}
	qspin_unlock(&pipe_lock);
	if (had)
		smp_bkl_enter();
	return (ready);
}


/*
 * S582: cancel one TCB's poll wait credit (t_piperw 3/4).  Poll waiters are
 * counted in rwait/wwait but recorded only on the TCB, so neither
 * pipe_wait_cancel() nor thread exit used to give the credit back: a process
 * exiting with a thread parked in fd_poll() leaked the pipe slot forever
 * (used=1 stuck because rwait>0).  Two such slots per runtime_wks run filled
 * all 64 slots after ~31 runs.  Caller must not hold pipe_lock.
 */
void
pipe_tcb_wait_cancel(struct kthread *t)
{
	struct pipe *pp;
	int pidx, rw;

	if (t == 0)
		return;
	qspin_lock(&pipe_lock);
	rw = t->t_piperw;
	pidx = t->t_pipeidx;
	if ((rw == 3 || rw == 4) && pidx >= 0 && pidx < NPIPE) {
		pp = &pipes[pidx];
		if (rw == 3) {
			if (pp->rwait > 0)
				pp->rwait--;
		} else {
			if (pp->wwait > 0)
				pp->wwait--;
		}
		t->t_piperw = 0;
		t->t_pipeidx = -1;
	}
	qspin_unlock(&pipe_lock);
}

void
pipe_wait_cancel(struct process *p)
{
	struct pipe *pp;
	struct kthread *t;
	int i;

	if (p == 0)
		return;
	if (p->uk_piperw != 0 && p->uk_pipeidx >= 0 &&
	    p->uk_pipeidx < NPIPE) {
		pp = &pipes[p->uk_pipeidx];
		qspin_lock(&pipe_lock);
		pipe_waiter_done(pp, p, p->uk_piperw);
		qspin_unlock(&pipe_lock);
	} else if (p->uk_piperw != 0) {
		p->uk_piperw = 0;
	}
	/* S582: give back poll-wait credit held by any of this process' TCBs */
	for (i = 0; i < nkthread; i++) {
		t = &kthreads[i];
		if (t->t_used && t->t_proc == p)
			pipe_tcb_wait_cancel(t);
	}
}
