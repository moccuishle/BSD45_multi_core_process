/*
 * vfs_pipe.c - split out of kernel/sys/usermode.c (S534).
 * 由 usermode.c 按 4.5BSD 模块拆分，逻辑与拆分前逐行等价。
 */
#include <sys/um_private.h>

/* static forward declarations (same file only) */
static void pipe_copy(unsigned pd, unsigned va, const void *kbuf, unsigned n, int touser);


struct pipe pipes[NPIPE];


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
 */
void
pipe_wake_reader_locked(struct pipe *pp, int eof)
{
	struct process *p;
	unsigned n, first;

	if (pp->rpid == 0)
		return;
	p = proc_find(pp->rpid);
	pp->rpid = 0;
	if (p == 0 || p->uk_state != P_BLOCKED || p->uk_pipeidx != pp - pipes)
		return;
	if (eof) {
		tf_ret(&p->uk_regs) = 0;
		proc_wake(p);
		return;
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


/* 中文：把管道数据在写者上下文拷入阻塞读者缓冲，处理环形回绕并置结果唤醒；epipe 时返回 -EPIPE */
/* EN: Copy pipe data into a blocked writer's buffer in the writer's context handling ring
 * wrap, set result and wake; epipe yields -EPIPE
 */
void
pipe_wake_writer_locked(struct pipe *pp, int epipe)
{
	struct process *p;
	unsigned space, n, first;

	if (pp->wpid == 0)
		return;
	p = proc_find(pp->wpid);
	pp->wpid = 0;
	if (p == 0 || p->uk_state != P_BLOCKED || p->uk_pipeidx != pp - pipes)
		return;
	if (epipe) {
		tf_ret(&p->uk_regs) = (unsigned)-EPIPE;
		proc_wake(p);
		return;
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
