/*
 * vfs_aio.c - split out of kernel/sys/usermode.c (S534).
 * 由 usermode.c 按 4.5BSD 模块拆分，逻辑与拆分前逐行等价。
 */
#include <sys/um_private.h>

/* static forward declarations (same file only) */
static void aio_soft(void *arg);
static unsigned aio_kbuf_fp(const unsigned char *p, unsigned n);
static int uring_cqe_push(struct uring_ring *rg, unsigned user_data, int result);
static void uring_wake(struct uring_ring *rg);


static struct uring_ring rings[NURING];

static int		uring_inited;


static void uring_wake(struct uring_ring *r);

static int uring_cqe_push(struct uring_ring *r, unsigned user_data, int res);


static struct aio_slot	aios[NAIO];

static int		aio_next_token;

/* PROBE (temporary): completions that found the waiter awake. */
static int		aio_probe;

/*
 * S432: aio_slot handshake lock.
 *
 * The waiter (aio_wait_sys) and the completer (aio_soft) used to race on
 * plain fields: the waiter tested a_done, then blocked, while aio_soft
 * decided "anybody waiting?" from uk_state.  A completion landing between
 * those two steps saw P_RUN, concluded nobody was waiting, and left the
 * waiter asleep on a token that was already complete - a permanent hang
 * with every CPU idle.  Both sides now take aio_lock around
 * {test + block} and {test + wake}, so the decision can no longer straddle
 * the block.
 * S432：aio 槽的握手锁。原先等待方先查 a_done 再阻塞，完成方靠 uk_state
 * 判断"有没有人在等"；完成正好落在两步之间时，完成方看到 P_RUN 就认为无人
 * 等待，等待方随即睡在一个已完成的 token 上——永久挂起且所有 CPU 空转。
 * 现在两侧都在 aio_lock 内做 {检查+阻塞} 与 {检查+唤醒}。
 *
 * Lock order: aio_lock -> sc_rqlock (sched_runnable/sched_unrunnable) and
 * aio_lock -> vfs_lock (vn_put).  No path takes either of those first.
 * 锁序：aio_lock -> sc_rqlock、aio_lock -> vfs_lock，反向路径不存在。
 */
static struct qspinlock	aio_lock;


static void aio_soft(void *arg);


/* 中文：初始化用户态异步 I/O：清零 aio 槽、为每个槽分配并映射内核缓冲页，注册延迟软中断处理 */
/* EN: Initialize userland async I/O: clear aio slots, allocate and map a kernel buffer page
 * per slot, and register the deferred softirq handler
 */
void
aio_user_init(void)
{
	int i;
	unsigned pa;

	bzero(aios, sizeof(aios));
	qspin_init(&aio_lock);
	aio_next_token = 1;
	for (i = 0; i < NAIO; i++) {
		pa = vfs_page_alloc();
		pmap_as_kern_map(AIO_VA + i * PAGE_SIZE, PAGE_SIZE, pa);
		aios[i].a_kbuf = (unsigned char *)(AIO_VA + i * PAGE_SIZE);
	}
	printf("aio: %d submission slots at %x\n", NAIO, AIO_VA);
}


/* 中文：异步 I/O 完成回调：记录结果，读操作把内核缓冲拷回用户，若来自 ring 则压 CQE 并唤醒，否则触发 aio_soft */
/* EN: Async I/O completion callback: record the result, copy kernel buffer back to user for
 * reads, push a CQE and wake if from a ring, else raise aio_soft
 */
void
aio_complete_kiocb(struct kiocb *ki, int r)
{
	struct aio_slot *s = (struct aio_slot *)ki->ki_private;
	struct process *save = cur;
	unsigned savepd = hal_address_space_current();
	int token;

	if (s == 0)
		return;
	token = s->a_token;		/* S7.8.6: re-checked when freeing */
	s->a_result = r;
	s->a_done = 1;
	if (s->a_op == KI_READ && r > 0) {
		struct process *ap = s->a_proc;

		/*
		 * S7.8.6: three separate defects lived in the four lines below,
		 * and together they are "the kernel writes a foreign value into
		 * another process's memory":
		 *
		 *   1. `cur` was overwritten for the whole copy while this CPU
		 *      was really running the aio worker.  `cur` is
		 *      sched_cpu[].sc_cur, i.e. "the process this CPU is
		 *      running"; a timer tick inside that window finds a user
		 *      process there and a kernel thread in cur_thread, and the
		 *      scheduler's "put the caller back" branch then resumes
		 *      the *worker* with a process's address space loaded.
		 *   2. a_proc is a raw struct process * and a_ubuf a raw user
		 *      VA.  If the owner exited while the I/O was in flight,
		 *      proc_alloc() bzeroes the slot and hands it to a
		 *      different process: the copyout then lands in whatever
		 *      that process has at a_ubuf.  a_pd/a_pid are compared so
		 *      a recycled slot is refused, and a_cancel (set by
		 *      aio_proc_exit) refuses the copy even earlier.
		 *   3. the fallback switched CR3 and did a blind bcopy.  It was
		 *      reached on -EFAULT too, i.e. exactly when the page is
		 *      NOT mapped, so it wrote into an unmapped user address
		 *      from kernel mode.  A buffer that is gone is now a failed
		 *      read (-EFAULT), never a write.
		 *
		 * The copy itself stays CR3-free (S7.8.2): the owner's pages are
		 * reached through the SCRATCH window, and `cur` only has to be
		 * true for user_ok_w()'s own faulting, which is why it is
		 * restored immediately and why the whole window is non-preemptable.
		 * 中文：S7.8.6：下面这段原有三个独立缺陷，合起来就是"内核把别人的值写进了
		 * 另一个进程的内存"：
		 *   1. 整个拷贝期间改写了 `cur`，而本核真正跑的是 aio worker。`cur` 就是
		 *      sched_cpu[].sc_cur，意思是"本核正在运行的进程"；窗口里来一次时钟中断，
		 *      调度器就在那里看到一个用户进程、而 cur_thread 是内核线程，
		 *      它的"把调用者放回去"分支会用进程的地址空间去恢复 *worker*。
		 *   2. a_proc 是裸指针、a_ubuf 是裸用户地址。属主在 I/O 在途时退出后，
		 *      proc_alloc() 会把槽位清零交给另一个进程，拷回就落进那个进程在
		 *      a_ubuf 处的内容里。所以比较 a_pd/a_pid 拒绝回收过的槽，更早还有
		 *      aio_proc_exit 设的 a_cancel。
		 *   3. 回退分支切 CR3 后盲写。它连 -EFAULT（页根本没映射）也会走到，
		 *      于是从内核态写进一个未映射的用户地址。缓冲没了现在就是读失败
		 *      （-EFAULT），不再是写。
		 * 拷贝本身仍然不切 CR3（S7.8.2）：属主的页经 SCRATCH 窗口访问，`cur` 只在
		 * user_ok_w() 自己缺页时才需要为真——所以它立刻被还原，整个窗口禁抢占。
		 */
		if (ap == 0 || s->a_cancel != 0 || ap->uk_pd == 0 ||
		    ap->uk_pd != s->a_pd || ap->uk_pid != s->a_pid) {
			s->a_result = -EFAULT;
		} else {
			preempt_disable();
			cur = ap;
			if (!user_ok_w(s->a_ubuf, (unsigned)r) ||
			    user_copy_noswitch(ap->uk_pd, s->a_ubuf, s->a_kbuf,
			    (unsigned)r, 1) != 0)
				s->a_result = -EFAULT;
			cur = save;
			preempt_enable();
			if (hal_address_space_current() != savepd)
				hal_address_space_activate(savepd);
		}
	}
	/*
	 * S7.8.6: the owner gave the request up (proc_exit).  Nothing will
	 * ever claim this token, and the ring (if any) now belongs to nobody,
	 * so drop the reference and the slot here - the completer is the only
	 * party left.  Re-check the token: a poller that saw a_done could
	 * already have freed this slot and a new submit could own it.
	 * 中文：属主已经放弃了这个请求（proc_exit）。再没有谁会认领这个 token，
	 * ring（如果有）也已经不属于任何人，所以由完成方——唯一剩下的当事方——
	 * 放掉 vnode 引用与槽位。复查 token：已经看到 a_done 的轮询方可能已经把槽
	 * 释放掉、并被新的提交占用了。
	 */
	if (s->a_cancel != 0) {
		qspin_lock(&aio_lock);
		if (s->a_used && s->a_token == token) {
			vn_put(s->a_ki.ki_vp);
			s->a_used = 0;
			s->a_woken = 1;
		}
		qspin_unlock(&aio_lock);
		return;
	}
	if (s->a_ring != 0) {
		struct uring_ring *rg = (struct uring_ring *)s->a_ring;
		(void)uring_cqe_push(rg, s->a_user_data, r);
		rg->r_done++;
		uring_wake(rg);
		return;
	}
	/*
	 * Call the completion directly instead of softirq_defer()ing it.
	 *
	 * The callback runs on the aio worker kernel thread (see
	 * aio_worker()), i.e. ordinary process context holding no locks, so
	 * there is nothing to defer *for*.  Deferring went through a 64-entry
	 * ring that a) was touched by several CPUs without a lock and b)
	 * silently dropped callbacks when full - a dropped completion strands
	 * its waiter forever, which is a permanent hang with every CPU idle.
	 * The ring stays for page reclaim, where a lost callback only delays
	 * reclaim.
	 * 直接调用完成回调，不再经 softirq_defer() 转投。回调本来就在 aio
	 * worker 内核线程上执行（普通进程上下文、不持锁），没有任何"延后"的
	 * 必要。而转投要经过一个 64 项环形队列：多核无锁写、满时静默丢弃——
	 * 丢掉的完成会把等待者永久留在睡眠里（整机空转的死挂）。队列保留给
	 * 页回收，那里丢一次只是推迟回收。
	 */
	aio_soft(s);
}


/* 中文：aio 完成软中断：找到等待该 token 的进程，把结果写入其 regs.eax、置为可运行并释放槽位；ring 完成不走此路 */
/* EN: aio completion softirq: find the process waiting on the token, write the result into
 * regs.eax, make it runnable and free the slot; ring completions skip this
 */
static void
aio_soft(void *arg)
{
	struct aio_slot *s = (struct aio_slot *)arg;
	struct process *p = 0;
	int i;

	if (s == 0)
		return;
	/*
	 * S432: the whole test-and-wake is one critical section against
	 * aio_wait_sys().  Without it a completion that arrives while the
	 * waiter is between "a_done is clear" and "P_BLOCKED is set" finds
	 * no waiter and the token is never claimed again.
	 * S432：整个"判断并唤醒"与 aio_wait_sys() 互斥。否则完成落在
	 * "a_done 仍为 0"与"P_BLOCKED 置位"之间时会找不到等待者，token 再也
	 * 没人认领。
	 */
	qspin_lock(&aio_lock);
	if (s->a_woken || s->a_ring != 0) {
		qspin_unlock(&aio_lock);
		return;			/* already claimed / ring woke the caller */
	}
	/*
	 * S7.8.6: match the slot's owner by identity, not only by pid.  A pid
	 * is reused (proc_alloc bzeroes the slot), so the old scan could wake
	 * and feed a result to a process that merely inherited the number.
	 * 中文：按身份而不是只按 pid 匹配属主。pid 会被复用（proc_alloc 会清零
	 * 槽位），只比数字会唤醒一个只是继承了同一个号的进程并把结果喂给它。
	 */
	for (i = 0; i < NPROC; i++)
		if (procs[i].uk_state != P_FREE && procs[i].uk_pid == s->a_pid &&
		    &procs[i] == s->a_proc) {
			p = &procs[i];
			break;
		}
	if (p != 0 && p->uk_state == P_BLOCKED &&
	    p->uk_aio_wait_token == s->a_token) {
		p->uk_aio_wait_token = 0;
		tf_ret(&p->uk_regs) = (unsigned)s->a_result;
		proc_wake(p);
		vn_put(s->a_ki.ki_vp);
		s->a_used = 0;
		s->a_woken = 1;
	} else if (p != 0 && p->uk_aio_wait_token == s->a_token) {
		/*
		 * PROBE (temporary): the waiter still owns the token but is not
		 * P_BLOCKED, so this completion wakes nobody.  Either the
		 * waiter has not reached kthread_block_tcb() yet (the aio_lock
		 * window) or its state was published too late - a permanent
		 * hang either way.
		 * 探针：等待者仍持有该 token 却不是 P_BLOCKED，本次完成不会唤醒
		 * 任何人——要么它还没走到 kthread_block_tcb()，要么状态发布晚了，
		 * 两者都会永久挂起。
		 */
		if (aio_probe++ < 8)
			printf("aio: token %d done but pid %d state %d, not woken\n",
			    s->a_token, s->a_pid, p->uk_state);
	}
	qspin_unlock(&aio_lock);
}


/*
 * S7.8.6: detach the in-flight aio requests of a process that is exiting.
 *
 * A slot holds `struct process *a_proc` and a raw user VA `a_ubuf`; both stop
 * meaning anything the moment the address space is freed, and proc_alloc()
 * will hand the slot to a completely different process.  A completion that
 * arrives afterwards would then copy a stale read into whatever lives at that
 * VA in the new owner - the only mechanism in this kernel that writes into
 * another process's memory from the aio worker.  Mark, don't wait: the I/O is
 * already queued on the worker and the user buffer is going away, so the
 * result is meaningless and the completer frees the slot.
 * 中文：进程退出时摘掉在途的异步请求。槽里存的是 `struct process *a_proc` 和裸
 * 用户地址 `a_ubuf`；地址空间一释放，两者都不再有任何含义，而 proc_alloc() 会把
 * 槽交给一个完全不同的进程。此时到达的完成会把一次过期的读拷进新属主在那个
 * 地址处的内容——这是本内核里唯一一条"aio worker 写进别人内存"的通道。标记而
 * 不是等待：I/O 已经排在 worker 上、用户缓冲也即将消失，结果没有意义，由完成方
 * 释放槽位。
 */
void
aio_proc_exit(struct process *p)
{
	int i;

	qspin_lock(&aio_lock);
	for (i = 0; i < NAIO; i++) {
		struct aio_slot *s = &aios[i];

		if (!s->a_used || s->a_proc != p)
			continue;
		s->a_cancel = 1;
		s->a_proc = 0;
		if (s->a_done) {	/* nobody is left to wait for it */
			vn_put(s->a_ki.ki_vp);
			s->a_used = 0;
			s->a_woken = 1;
		}
	}
	qspin_unlock(&aio_lock);
}


/* 中文：提交一次异步读写：校验 fd、长度与用户缓冲，占用一个 aio 槽，写时拷入用户数据并发起异步 VFS 读写，成功返回 token */
/* EN: Submit one async read/write: validate fd, length and user buffer, reserve an aio slot,
 * copy in user data for writes and start async VFS I/O, returning a token on success
 */

/*
 * S7.8.5 probe (temporary): aiotest occasionally reports "data mismatch"
 * with the read-back all zeros, which means the async write carried zeros
 * even though the submit reported success.  Two probes bisect the chain:
 *
 *   aio_kbuf_fp()    - byte-sum fingerprint of the slot's kernel buffer.
 *   aio_kbuf_probe() - called by the aio worker right before it runs the
 *                      write backend; recomputes the fingerprint and
 *                      complains when the buffer no longer matches what
 *                      submit copied in.  Silent when everything holds.
 *
 * 探针（临时）：aiotest 偶发"data mismatch"且读回全零——异步写明明报成功
 * 却带的是零。两个探针做二分：提交时记录内核缓冲指纹，worker 执行写后端前
 * 重算比对，不一致才喊一声。一切正常时完全静默。
 */
static int	aio_probe_clob;


static unsigned
aio_kbuf_fp(const unsigned char *p, unsigned n)
{
	unsigned fp = 0;
	int j;

	for (j = 0; j < (int)n && j < PAGE_SIZE; j++)
		fp = fp * 31 + p[j];
	return (fp);
}


void
aio_kbuf_probe(struct kiocb *ki)
{
	struct aio_slot *s;
	unsigned fp;

	if (ki == 0 || ki->ki_private == 0)
		return;
	s = (struct aio_slot *)ki->ki_private;
	if (!s->a_used || s->a_kbuf == 0)
		return;
	fp = aio_kbuf_fp(s->a_kbuf, s->a_len);
	if (fp == s->a_probe_fp)
		return;
	if (aio_probe_clob++ < 8)
		printf("aio: kbuf clobbered slot %d fp %x want %x len %u\n",
		    (int)(s - aios), fp, s->a_probe_fp, s->a_len);
}


int
aio_submit_sys(int fd, int op, unsigned ubuf, unsigned len, unsigned off)
{
	struct aio_slot *s = 0;
	struct vnode *vp;
	int i, token, r;

	if (fd < 0 || fd >= NFD || !cur->uk_fds[fd].used ||
	    cur->uk_fds[fd].vp == 0)
		return (-EBADF);
	vp = cur->uk_fds[fd].vp;
	if (len == 0 || len > PAGE_SIZE)
		return (-EINVAL);
	if (op == KI_READ ? !user_ok_w(ubuf, len) : !user_ok(ubuf, len))
		return (-EFAULT);
	/*
	 * S432: claiming a slot and handing out the token are one step.  Two
	 * CPUs submitting at the same time used to scan the table, both see
	 * slot i free, both bzero it and both increment aio_next_token, so
	 * one submission silently overwrote the other (and the two could end
	 * up with the same token).  The slot is fully initialised under
	 * aio_lock; the copy-in and the I/O start happen outside it because
	 * they can fault and block.
	 * S432：认领槽位与发 token 必须是一步。两个核同时提交时会都看到同一个
	 * 空槽，互相覆盖，还可能拿到同一个 token。槽位字段在 aio_lock 内初始化
	 * 完毕；拷入与发起 I/O 放在锁外，因为它们可能缺页、可能阻塞。
	 */
	qspin_lock(&aio_lock);
	for (i = 0; i < NAIO; i++)
		if (!aios[i].a_used) {
			s = &aios[i];
			break;
		}
	if (s == 0) {
		qspin_unlock(&aio_lock);
		return (-EAGAIN);
	}
	{
		unsigned char *kbuf = s->a_kbuf;

		bzero(s, sizeof(*s));
		s->a_kbuf = kbuf;
	}
	s->a_used = 1;
	token = aio_next_token++;
	if (aio_next_token <= 0)
		aio_next_token = 1;
	s->a_token = token;
	s->a_op = op;
	s->a_pid = cur->uk_pid;
	s->a_pd = cur->uk_pd;		/* S7.8.6: a_ubuf is only valid here */
	s->a_cancel = 0;
	s->a_proc = cur;
	s->a_ubuf = ubuf;
	s->a_len = len;
	s->a_off = off;
	qspin_unlock(&aio_lock);
	if (op == KI_WRITE) {
		if (ucopyin((void *)ubuf, s->a_kbuf, len) < 0) {
			s->a_used = 0;
			return (-EFAULT);
		}
		/* S7.8.5 probe (temporary): remember what we copied in so the
		 * worker can verify the buffer survived the queue trip. */
		s->a_probe_fp = aio_kbuf_fp(s->a_kbuf, len);
	} else
		bzero(s->a_kbuf, len);

	s->a_ki.ki_vp = vp;
	s->a_ki.ki_op = op;
	s->a_ki.ki_flags = KI_ASYNC;
	s->a_ki.ki_off = off;
	s->a_ki.ki_buf = s->a_kbuf;
	s->a_ki.ki_len = len;
	s->a_ki.ki_complete = aio_complete_kiocb;
	s->a_ki.ki_private = s;
	vn_ref(vp);
	r = (op == KI_READ) ? vfs_read_async(&s->a_ki) :
	    vfs_write_async(&s->a_ki);
	if (r != EIOCBQUEUED) {
		vn_put(vp);
		s->a_used = 0;
		return (r < 0 ? r : -EIO);
	}
	return (token);
}


/* 中文：等待异步 I/O token：已完成则立即返回结果并释放槽，否则保存上下文、阻塞进程并调度，由 aio_soft 唤醒 */
/* EN: Wait for an async I/O token: return the result and free the slot if done, else save
 * context, block the process and schedule, to be woken by aio_soft
 */
int
aio_wait_sys(int token, struct sysregs *r)
{
	struct aio_slot *s = 0;
	int i, res;

	qspin_lock(&aio_lock);
	for (i = 0; i < NAIO; i++)
		if (aios[i].a_used && aios[i].a_token == token) {
			s = &aios[i];
			break;
		}
	if (s == 0) {
		qspin_unlock(&aio_lock);
		return (-EINVAL);
	}
	/*
	 * S432: from here to kthread_block_tcb() is one critical section
	 * against aio_soft().  Two things it buys us:
	 *   - a completion that already happened is returned without blocking
	 *     (the slot cannot be freed under us between the test and the
	 *     block);
	 *   - a completion that happens after we blocked always sees
	 *     P_BLOCKED and the published token, so it always wakes us.
	 * The spinlock is dropped before proc_sched(): blocking must not
	 * happen with a spinlock held, but the block *state* is already
	 * published by kthread_block_tcb().
	 * S432：从这里到 kthread_block_tcb() 与 aio_soft() 互斥——已完成的
	 * 直接返回不阻塞；阻塞之后再来的完成一定看到 P_BLOCKED 与已发布的
	 * token，因此一定会唤醒。锁在 proc_sched() 之前释放：不能在持自旋锁
	 * 时切换栈，但"已阻塞"这个状态在 kthread_block_tcb() 里已经发布了。
	 */
	if (s->a_done) {
		res = s->a_result;
		vn_put(s->a_ki.ki_vp);
		s->a_used = 0;
		qspin_unlock(&aio_lock);
		return (res);
	}
	/*
	 * Block the calling process; aio_soft() writes the result into
	 * p->uk_regs.eax and makes it runnable again.
	 * 阻塞调用进程；aio_soft() 把结果写进 p->uk_regs.eax 并让它重新可运行。
	 */
	cur->uk_aio_wait_token = token;
	cur->uk_regs = *r;
	kthread_block_tcb(0);
	qspin_unlock(&aio_lock);
	proc_sched();
	return (0);
}


/* 中文：轮询异步 I/O token：完成则返回结果并释放槽，未完成返回 -EAGAIN，token 无效返回 -EINVAL */
/* EN: Poll an async I/O token: return result and free the slot if done, -EAGAIN if still
 * pending, -EINVAL for an invalid token
 */
int
aio_poll_sys(int token)
{
	struct aio_slot *s = 0;
	int i, res;

	/*
	 * S432: same lock as aio_soft() - a poll and a completion softirq
	 * both free the slot (vn_put + a_used = 0), so without it the same
	 * vnode reference could be dropped twice.
	 * S432：与 aio_soft() 用同一把锁——轮询与完成软中断都会释放槽位
	 * （vn_put + a_used=0），不加锁会把同一个 vnode 引用放两次。
	 */
	qspin_lock(&aio_lock);
	for (i = 0; i < NAIO; i++)
		if (aios[i].a_used && aios[i].a_token == token) {
			s = &aios[i];
			break;
		}
	if (s == 0) {
		qspin_unlock(&aio_lock);
		return (-EINVAL);
	}
	if (!s->a_done) {
		qspin_unlock(&aio_lock);
		return (-EAGAIN);
	}
	res = s->a_result;
	vn_put(s->a_ki.ki_vp);
	s->a_used = 0;
	s->a_woken = 1;			/* a later softirq must not re-post it */
	qspin_unlock(&aio_lock);
	return (res);
}


/* 中文：向 io_uring 环的完成队列压入一个 CQE（user_data/result），队列满则增加 overflow 并返回 0 */
/* EN: Push a CQE (user_data/result) onto an io_uring ring's completion queue; on overflow
 * increment the counter and return 0
 */
static int
uring_cqe_push(struct uring_ring *rg, unsigned user_data, int result)
{
	struct uring_cqe *cq;

	if ((rg->r_hdr->cq_tail - rg->r_hdr->cq_head) >= rg->r_entries) {
		rg->r_hdr->cq_overflow++;
		return (0);
	}
	cq = &rg->r_cq[rg->r_hdr->cq_tail % rg->r_entries];
	cq->cq_user_data = user_data;
	cq->cq_result = result;
	cq->cq_flags = 0;
	rg->r_hdr->cq_tail++;
	return (1);
}


/* 中文：唤醒等待 io_uring 的进程：当本批完成数达到期望值时把结果写入其 regs.eax 并置为可运行 */
/* EN: Wake the process waiting on an io_uring ring: when this batch's completions reach the
 * expected count, write the result into regs.eax and make it runnable
 */
static void
uring_wake(struct uring_ring *rg)
{
	struct process *p = 0;
	int i;

	if (rg->r_wait_pid == 0)
		return;
	if (rg->r_done < rg->r_expected)
		return;
	for (i = 0; i < NPROC; i++)
		if (procs[i].uk_state != P_FREE && procs[i].uk_pid == rg->r_wait_pid) {
			p = &procs[i];
			break;
		}
	if (p != 0 && p->uk_state == P_BLOCKED) {
		p->uk_uring_wait = 0;
		tf_ret(&p->uk_regs) = (unsigned)rg->r_wait_result;
		proc_wake(p);
	}
	rg->r_wait_pid = 0;
}


/* 中文：创建 io_uring 环：分配空闲环与一页共享内存，映射内核/用户视图，初始化 SQE/CQ 头并返回用户虚拟地址 */
/* EN: Set up an io_uring ring: allocate a free ring and a shared page, map kernel/user views,
 * initialize SQE/CQ headers and return the user VA
 */
int
uring_setup_sys(unsigned entries)
{
	struct uring_ring *rg = 0;
	struct uring_header *h;
	unsigned pa, kva, uva;
	int i;

	if (!uring_inited) {
		bzero(rings, sizeof(rings));
		uring_inited = 1;
	}
	if (entries == 0 || entries > URING_ENTRIES)
		entries = URING_ENTRIES;
	for (i = 0; i < NURING; i++)
		if (!rings[i].r_used) {
			rg = &rings[i];
			break;
		}
	if (rg == 0)
		return (-ENOMEM);
	pa = vfs_page_alloc();
	page_diag_aio++;
	kva = URING_KVA + (unsigned)i * PAGE_SIZE;
	pmap_as_kern_map(kva, PAGE_SIZE, pa);
	bzero((void *)kva, PAGE_SIZE);
	uva = URING_UVA + (unsigned)i * 0x10000;
	user_map_prot(cur->uk_pd, uva, pa, PROT_READ | PROT_WRITE);
	hal_address_space_activate(cur->uk_pd);

	rg->r_used = 1;
	rg->r_proc = cur;
	rg->r_pd = cur->uk_pd;
	rg->r_uva = uva;
	rg->r_pa = pa;
	rg->r_entries = entries;
	rg->r_wait_pid = 0;
	rg->r_hdr = (struct uring_header *)kva;
	rg->r_sq = (struct uring_sqe *)(kva + URING_OFF_SQ);
	rg->r_cq = (struct uring_cqe *)(kva + URING_OFF_CQ);
	h = rg->r_hdr;
	h->magic = URING_MAGIC;
	h->entries = entries;
	h->sq_head = h->sq_tail = 0;
	h->cq_head = h->cq_tail = 0;
	printf("uring: ring %d entries %d uva %x\n", i, entries, uva);
	return ((int)uva);
}


/* 中文：进入/提交 io_uring：取出提交队列中的 SQE 逐个发起 aio 操作并关联到环，可选阻塞等待本批完成，返回提交数 */
/* EN: Enter/submit an io_uring: take SQEs from the submission queue, start aio operations tied
 * to the ring, optionally block waiting for the batch, returning the submitted count
 */
int
uring_enter_sys(unsigned to_submit, int wait, struct sysregs *r)
{
	struct uring_ring *rg = 0;
	struct uring_header *h;
	unsigned avail, submitted = 0;
	int i;

	for (i = 0; i < NURING; i++)
		if (rings[i].r_used && rings[i].r_proc == cur) {
			rg = &rings[i];
			break;
		}
	if (rg == 0)
		return (-EINVAL);
	h = rg->r_hdr;
	if (h->magic != URING_MAGIC)
		return (-EINVAL);
	avail = h->sq_tail - h->sq_head;
	if (to_submit < avail)
		avail = to_submit;
	rg->r_expected = 0;
	rg->r_done = 0;
	while (avail > 0) {
		struct uring_sqe *sqe;
		int token, j;

		if ((h->cq_tail - h->cq_head) >= rg->r_entries) {
			h->sq_dropped += avail;
			break;
		}
		sqe = &rg->r_sq[h->sq_head % rg->r_entries];
		token = aio_submit_sys((int)sqe->sq_fd, (int)sqe->sq_op,
		    sqe->sq_buf, sqe->sq_len, sqe->sq_off);
		if (token > 0) {
			for (j = 0; j < NAIO; j++)
				if (aios[j].a_used &&
				    aios[j].a_token == token) {
					aios[j].a_ring = rg;
					aios[j].a_user_data =
					    sqe->sq_user_data;
					break;
				}
		} else {
			(void)uring_cqe_push(rg, sqe->sq_user_data, token);
		}
		h->sq_head++;
		submitted++;
		avail--;
	}
	if (wait && rg->r_done < submitted) {
		rg->r_expected = (int)submitted;
		rg->r_wait_pid = cur->uk_pid;
		rg->r_wait_result = (int)submitted;
		cur->uk_uring_wait = 1;
		cur->uk_regs = *r;
		kthread_block_tcb(0);
		proc_sched();
	}
	return ((int)submitted);
}


/* 中文：拆除 io_uring 环：解除用户映射与内核映射、释放物理页并标记环空闲 */
/* EN: Tear down an io_uring ring: unmap user and kernel views, free the physical page and mark
 * the ring unused
 */
int
uring_teardown_sys(void)
{
	struct uring_ring *rg = 0;
	int i;

	for (i = 0; i < NURING; i++)
		if (rings[i].r_used && rings[i].r_proc == cur) {
			rg = &rings[i];
			break;
		}
	if (rg == 0)
		return (-EINVAL);
	user_unmap(cur->uk_pd, rg->r_uva);
	vfs_page_unmap(URING_KVA + (unsigned)i * PAGE_SIZE);
	page_free(rg->r_pa);
	if (page_diag_aio > 0)
		page_diag_aio--;
	rg->r_used = 0;
	hal_address_space_activate(cur->uk_pd);
	return (0);
}
