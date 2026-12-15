/*
 * kern_lock.c - split out of kernel/sys/usermode.c (S534).
 * 由 usermode.c 按 4.5BSD 模块拆分，逻辑与拆分前逐行等价。
 */
#include <sys/um_private.h>

/* static forward declarations (same file only) */
static int kern_others(int self, int *level);
static unsigned hist_putc(char *b, unsigned n, char c);
static unsigned hist_puts(char *b, unsigned n, const char *s);
static unsigned hist_putnum(char *b, unsigned n, unsigned v);
static void smp_bkl_acquire_ticket(int me);
static void smp_bkl_release_ticket(void);


volatile unsigned	kern_depth[KERN_CPU_MAX];

volatile int	kern_peak;

unsigned		kern_nobkl;

static unsigned		kern_entries;

unsigned		kern_overlap;	/* entries that started while another CPU was in */

static unsigned		kern_t0[KERN_CPU_MAX];	/* S476: tick at kernel entry */

static unsigned		kern_stretch_max, kern_stretch_slow;

static unsigned		kern_level_hist[KERN_CPU_MAX];	/* entries per level */


/*
 * How many *other* CPUs are inside the kernel right now.  Only reads other
 * CPUs' slots.  A read of another CPU's half-updated slot can only make the
 * answer smaller, never larger, so the number is a lower bound - which is the
 * safe direction for evidence of parallelism.
 * 中文：有多少"别的"核正在内核里。只读别人的槽；读到对方正在半更新的值只会
 * 让结果偏小、不会偏大，所以这个数是下界——对"并行证据"来说是安全的方向。
 */
static int
kern_others(int self, int *level)
{
	int i, n = 0;

	for (i = 0; i < KERN_CPU_MAX; i++)
		if (i != self && kern_depth[i] != 0)
			n++;
	if (level != 0)
		*level = n + 1;
	return (n);
}


void
kern_enter(void)
{
	int cid = cpu_id();
	int others, level;

	if (cid < 0 || cid >= KERN_CPU_MAX)
		return;
	if (kern_depth[cid]++ != 0)
		return;			/* nested entry: counted once */
	kern_entries++;
	kern_t0[cid] = clock_get_ticks();	/* S476: start of this kernel stretch */
	others = kern_others(cid, &level);
	if (level >= 1 && level <= KERN_CPU_MAX)
		kern_level_hist[level - 1]++;
	if (others > 0) {
		kern_overlap++;
		if (level > kern_peak)
			kern_peak = level;
	}
}


void
kern_leave(void)
{
	int cid = cpu_id();

	if (cid < 0 || cid >= KERN_CPU_MAX)
		return;
	/*
	 * No "leaving twice" counter: leaving is deliberately idempotent, and
	 * it happens twice on the normal path (syscall exit, then the
	 * scheduler loop).  Counting that as an error would be counting the
	 * design.
	 * 中文：不统计"重复离场"：离场本来就是幂等的，正常路径上本来就会发生两次
	 * （系统调用出口 + 调度循环）。把它算成错误等于把设计当成错误。
	 */
	/*
	 * S476: how long a CPU actually stayed inside the kernel.  This is the
	 * yardstick for kernel preemption: without it, "preemption helps" is an
	 * opinion.  A stretch of N ticks means that for N ticks no other thread
	 * of this process (and, with the BKL, no filesystem call anywhere) could
	 * make progress on this CPU.
	 *
	 * Measured only on the real leave: kern_leave() is idempotent and the
	 * normal path calls it twice (syscall exit, then the scheduler loop), so
	 * gating on kern_depth keeps the second call from turning a stale t0 into
	 * a huge fake stretch.
	 * 中文：记录本核真正在内核里待了多久——这是内核抢占的尺子，没有它就只是"感觉有用"。
	 * 只在实际离场时测量：kern_leave() 是幂等的、正常路径会调两次（系统调用出口 + 调度
	 * 循环），用 kern_depth 做门限，避免第二次把过期的 t0 算成一次巨大片段。
	 */
	if (kern_depth[cid] != 0) {
		unsigned d = clock_get_ticks() - kern_t0[cid];

		if (d > kern_stretch_max)
			kern_stretch_max = d;
		if (d >= 2)
			kern_stretch_slow++;
	}
	kern_depth[cid] = 0;
}


int
kern_concurrent_now(void)
{

	return (kern_others(cpu_id(), 0) + 1);
}


int
kern_concurrent_peak(void)
{

	return (kern_peak);
}


/* S443: append to a plain char line buffer; no state, so SMP-safe. */
static unsigned
hist_putc(char *b, unsigned n, char c)
{

	b[n++] = c;
	return (n);
}


static unsigned
hist_puts(char *b, unsigned n, const char *s)
{

	while (*s != 0)
		b[n++] = *s++;
	return (n);
}


static unsigned
hist_putnum(char *b, unsigned n, unsigned v)
{
	char t[12];
	int k = 0;

	if (v == 0)
		t[k++] = '0';
	while (v != 0) {
		t[k++] = '0' + (v % 10);
		v /= 10;
	}
	while (k > 0)
		b[n++] = t[--k];
	return (n);
}


void
kern_concurrency_print(void)
{
	char line[256];
	unsigned n;
	int i;

	printf("kern: entries %u bkl-free %u now %d peak %d overlap %u\n",
	    kern_entries, kern_nobkl, kern_concurrent_now(), kern_peak,
	    kern_overlap);
	/* S476: longest in-kernel stretch, and how many stretched >= 2 ticks. */
	printf("kern: stretch max %u ticks slow %u\n",
	    kern_stretch_max, kern_stretch_slow);
	/*
	 * S443: one printf for the whole histogram line.
	 *
	 * This used to be printf("kern: level histogram") followed by one
	 * printf per level, i.e. the console lock was released between
	 * fragments.  A shell prompt written in one of those windows lands in
	 * the middle of the line, and the soak log has it verbatim:
	 *
	 *	kern: level histogram ... 6:0#  7:0 8:0
	 *	                        ^^ the prompt, after "6:0"
	 *
	 * Every prompt anchor used by the test driver ("\r# ", "\n# ") needs
	 * the prompt at a line start, so that one was invisible: the command
	 * then burned the full 90 s ceiling and qdrive reported `no prompt`
	 * on a machine that had already answered.  Formatting into a local
	 * buffer makes the line indivisible without holding the console lock
	 * any longer than a single printf does - a block-wide hold would also
	 * have worked, but it would keep other CPUs' interrupts off for the
	 * milliseconds a UART line takes, which this kernel's IPI timeouts do
	 * not tolerate.
	 * 中文：整条直方图用一次 printf。原来是先打 "kern: level histogram"、
	 * 再每级一次 printf，也就是片段之间会放开控制台锁。shell 的提示符正好
	 * 落在这种窗口里，就进了行的中间——soak 日志原文：
	 *
	 *	kern: level histogram ... 6:0#  7:0 8:0
	 *	                        ^^ 提示符，在 "6:0" 之后
	 *
	 * 测试驱动的提示符锚点（"\r# "、"\n# "）都要求它在行首，那一个于是等于
	 * 不存在：命令白等满 90 秒上限，qdrive 在一台早就应答过的机器上报
	 * `no prompt`。先在本地缓冲里拼好再打，这一行就不可分割，而且不像"整段
	 * 加锁"那样把别的核的中断关掉串口一行所需的毫秒数——这个内核的 IPI 超时
	 * 承受不了那个。
	 */
	n = 0;
	n = hist_puts(line, n, "kern: level histogram");
	for (i = 0; i < KERN_CPU_MAX; i++) {
		n = hist_putc(line, n, ' ');
		n = hist_putnum(line, n, (unsigned)(i + 1));
		n = hist_putc(line, n, ':');
		n = hist_putnum(line, n, kern_level_hist[i]);
	}
	line[n] = 0;
	printf("%s\n", line);
}


/*
 * Syscalls that touch nothing shared and write only this thread's return
 * register.  Each one is a *claim* that it is safe without the BKL, so the
 * list is deliberately short and each entry is justified:
 *
 *   20 getpid    reads cur->uk_pid          (per-process, this CPU's `cur`)
 *   39 getppid   reads cur->uk_ppid         (same)
 *   24/25/43/47  uid/gid -> constant 0      (no state at all)
 *   81 getpgrp   reads cur->p_pgrp          (per-process)
 *   430 getticks reads a 32-bit counter     (monotonic, no invariant)
 *
 * Deliberately absent: gettimeofday (talks to the CMOS chip through ports -
 * two cores reading the RTC at once can latch a half-updated time), brk
 * (changes the process map), and anything that can sleep.
 * 中文：不碰共享状态、只写本线程返回寄存器的系统调用。每一条都是"无 BKL 也
 * 安全"的**声明**，所以清单刻意很短且逐条给出理由。刻意不在里面的：
 * gettimeofday（走端口读 CMOS，两个核同时读会锁存到半更新的时间）、brk（改
 * 进程映射）、以及任何可能睡眠的调用。
 */
int
syscall_bkl_free(unsigned n)
{

	switch (n) {
	case 20:		/* getpid */
	case 39:		/* getppid */
	case 24: case 25: case 43: case 47:	/* uid/gid */
	case 81:		/* getpgrp */
	case 430:		/* getticks */
	/*
	 * S473: thread_yield(444).  Yielding touches scheduler state only: the
	 * per-CPU run queues under their own lock, plus the TCB it switches to.
	 * It has no filesystem or device state to protect, so taking the BKL
	 * made a *yield* serialize every other core for nothing - measured as
	 * "bkl: sys 444 acquires 20001" in a matrix that otherwise runs 98.98%
	 * BKL-free.  A yield that queues on a machine-wide lock is the opposite
	 * of what the caller asked for.
	 * 中文：thread_yield(444) 只动调度器状态（每核运行队列与它要切的 TCB，
	 * 各有自己的锁），没有任何文件系统/设备状态要保护。取 BKL 等于让"让出
	 * CPU"这个动作把别的核全串起来——实测 "bkl: sys 444 acquires 20001"，
	 * 而同一轮 98.98% 的系统调用本来就不碰 BKL。
	 */
	case 444:		/* thread_yield */
	/*
	 * thread_self(443) reads only this CPU's current pointers
	 * (sc_cur/sc_curthread are CPU-local; t_tid and uk_pid never change
	 * while the thread is running).  libc's stdio calls it twice on every
	 * flockfile/funlockfile, so behind the BKL the compiler's stdio traffic
	 * became a flood of machine-wide lock round-trips: a 4-CPU make -j4 log
	 * showed "bkl: sys 443 acquires 657324" out of ~688k acquisitions,
	 * and CPUs 1-3 sat spinning on smp_bkl_lock.  It is a pure read like
	 * getpid and needs no BKL.
	 */
	case 443:		/* thread_self */
		return (1);
	default:
		return (0);
	}
}


/*
 * S442 "third path": syscalls whose bodies already contain their own
 * BKL-free critical sections, but whose entry still took the BKL.  They may
 * skip it, provided the exit still drains softirq.  The fd is checked here so
 * only the backends that were audited are let through:
 *
 *   read(fd)   regular file vnode (page cache / tmpfs, both have locks)
 *   write(fd)  tmpfs vnode only (JLFS still needs the BKL for ATA/journal)
 *   lseek      pure fd-table + getattr, already BKL-free internally
 *   fstat      same
 *
 * open(2) is deliberately not here yet: O_TRUNC/getattr can reach a disk
 * backend and has not been audited for a BKL-free entry.
 * 中文：第三条通路——系统调用体内部本来就有免 BKL 临界区，但入口仍取了 BKL。
 * 允许跳过入口 BKL，但出口仍要排空 softirq。这里先检查 fd，只放行已审计的
 * 后端：read 普通文件 vnode（页缓存/tmpfs 都有锁）、write 仅 tmpfs vnode
 * （JLFS 仍需 BKL 走 ATA/日志）、lseek/fstat 纯 fd 表 + getattr（内部本就
 * 免 BKL）。S466 起 open/close 也在此列：S452 的 2.6× 回归是在下游锁分片
 * 之前测的，重测见下面 S466 注释。
 */
int
syscall_bkl_free_path(unsigned n, struct sysregs *r)
{
	unsigned fd;
	int ok;

	if (n == 188 || n == 199)	/* fstat / lseek */
		return (1);
	/*
	 * S452 tried open/close here and reverted: at that time six threads
	 * on six cores regressed 5.65 -> 14.8 s because every core ended up
	 * spinning on the next lock in the chain (name cache, page cache).
	 * S463-S465 later sharded the page cache, made read hits lock-free,
	 * and moved fd claims to per-slot locks; S466 corrected the BKL
	 * counter (it used to print `acquires 0` in the default naive mode,
	 * so the old "BKL unused" conclusion was unfounded) and re-ran the
	 * six-core A/B: mode 0 7.67 -> 4.09 s, BKL acquisitions 1 198 025
	 * -> 717, no regression.  The per-process fd table then still showed
	 * 145 519 contentions, so fd_alloc() moved to per-slot claims too:
	 * mode 0 4.09 -> 3.47 s.  The S452 "all cores busy" cliff was caused
	 * by the downstream locks, not by removing the BKL itself.
	 * 中文：S452 曾在此加入 open/close 后撤回（六线程 5.65→14.8 s）。
	 * S463-S465 已把页缓存分片、读命中做成无锁、fd 认领改为逐槽；S466
	 * 修正 BKL 计数（默认朴素锁下原来恒为 0，"BKL 没被用"是假象）并重测：
	 * mode 0 7.67→4.09 s、BKL 获取 1198025→717，无回归；再把 fd 表锁
	 * 改为逐槽后 mode 0 进一步到 3.47 s。当年的满核悬崖来自下游锁，
	 * 不是"拆 BKL"本身。
	 */
	if (n == 5)			/* open: walk is BKL-free only on ISO/tmpfs */
		return (vfs_namei_bklfree());
	if (n == 6)			/* close */
		return (1);
	if (n != 3 && n != 4)		/* read / write */
		return (0);
	if (cur == 0)
		return (0);
	fd = tf_arg1(r);
	if (fd >= NFD)
		return (0);
	qspin_lock(fd_slot_lock(cur, fd));
	ok = cur->uk_fds[fd].used && cur->uk_fds[fd].vp != 0;
	if (ok && n == 4 && !tmpfs_is_vnode(cur->uk_fds[fd].vp))
		ok = 0;
	qspin_unlock(fd_slot_lock(cur, fd));
	return (ok);
}


/* S413: big kernel lock                                              */
/* ------------------------------------------------------------------ */

/*
 * User code runs in parallel on every CPU.  The kernel is not yet split
 * into fine-grained locks (proc table, VFS, pipes, address space and the
 * page allocator all assume they are alone), so kernel entries serialize
 * on one lock.  This is deliberately the Linux 2.0 model: correctness
 * first, user-space parallelism now, kernel parallelism later.
 *
 * Contract:
 *   - smp_bkl_enter() at a kernel entry (syscall, user page fault);
 *   - smp_bkl_exit() when the CPU returns to user mode;
 *   - smp_bkl_drop() right before a context switch, because the CPU may
 *     not return to this code path at all and the other CPUs must not
 *     spin behind a thread that is asleep.
 * The owner is recorded so a nested entry on the same CPU does not
 * self-deadlock, and drop/exit are safe to call when not held.
 */
/*
 * S446: this lock is a NAIVE test-and-set spinlock on purpose, and the
 * S446-rc1 experiment of making it a queued (MCS) lock hung the machine -
 * `fdbench t 8` never completed.  The reason is load-bearing, so it gets a
 * full paragraph:
 *
 * A queued lock's waiter publishes its node and then spins with preemption
 * disabled (the node belongs to this CPU; a preempted waiter would hand the
 * node to the next thread on the same CPU).  A test-and-set waiter spins
 * with preemption ENABLED, so the clock can switch it away.
 *
 * The BKL is held across operations that sleep (page faults in the JLFS
 * path, kmem limits).  When the holder sleeps: with a naive lock the waiters
 * keep getting preempted, and the woken holder eventually gets a CPU and
 * releases; with a queued lock every waiter is pinned spinning, the sleeping
 * holder is runnable-but-never-scheduled (the tick only sets need_resched in
 * kernel context), nobody ever frees the lock, and the machine livelocks
 * with a heartbeat still printing - exactly what the 180 s no-prompt showed.
 *
 * So: naive BKL until nothing sleeps under it.  The faster fix for the
 * contention is the third BKL-free path (more syscalls skipping it), not a
 * fancier lock.
 * 中文：这把锁刻意保持朴素 test-and-set。S446 的第一次实验把它改成排队
 * （MCS）锁后机器直接挂死——`fdbench t 8` 永远不结束。原因必须写全：
 *
 * 排队锁的等待者发布自己的节点后要**关抢占**自旋（节点属于本核，被抢占的
 * 等待者会把节点让给同核的下一个线程）；朴素锁的等待者**抢占开着**，时钟
 * 可以把它切走。
 *
 * 而 BKL 会跨睡眠持有（JLFS 路径的缺页、kmem 上限等待）。持锁者睡眠后：
 * 朴素锁下等待者不断被切走，被唤醒的持有者最终能上 CPU 并放锁；排队锁下
 * 所有等待者都被钉死在自旋里，睡眠的持有者"可运行但永远排不上"（tick 在
 * 内核态只置 need_resched），没人放锁，机器活锁且心跳还在打印——180 秒
 * no prompt 的现场正是如此。
 *
 * 所以：在"BKL 下无人睡眠"之前保持朴素锁。争抢的正解是扩大第三条免 BKL
 * 通路（更多系统调用绕过它），而不是换一把更聪明的锁。
 */
static struct spinlock	smp_bkl_lock;

static volatile int	smp_bkl_owner = -1;

static int		smp_bkl_depth;

static unsigned		smp_bkl_waits;


/*
 * S448: an alternative BKL implementation, selectable at run time:
 * `bkltype 0' = naive test-and-set (default), `bkltype 1' = ticket lock.
 *
 * Why not a sleeping mutex, which is what the design asked for: this port has
 * no tsleep() (kern_synch.c is not built) and, more fundamentally, its
 * scheduler cannot resume a thread *inside* the kernel - a blocked TCB is
 * restarted in user mode (see aio_wait: the waker writes the result into
 * uk_regs and the syscall returns).  So "queue and sleep" is not expressible
 * here without extending the context-switch model, and a lock built on it
 * would link but never resume correctly.
 *
 * What a ticket lock buys over the naive form: FIFO order.  Test-and-set has
 * no queue, so under eight-way contention a thread can lose the race
 * repeatedly while newcomers keep cutting in (starvation), and every unlock
 * restarts the whole race.  A ticket lock hands out numbers and waits for
 * `serving' to reach yours, so every acquirer is bounded by the number of
 * entries ahead of it.
 *
 * What it deliberately does NOT do: disable preemption (that is what made the
 * MCS experiment livelock - a pinned waiter can never be switched away, so a
 * holder that sleeps is never scheduled to release).
 * 中文：BKL 的另一种实现，运行时可选：`bkltype 0' 朴素 test-and-set（默认），
 * `bkltype 1' 票据锁。
 *
 * 为什么不是设计里说的睡眠互斥：本移植没有 tsleep()（kern_synch.c 不在构建
 * 内），更根本的是调度器**无法在内核中途恢复**一个线程——被阻塞的 TCB 是从
 * 用户态重启的（见 aio_wait：唤醒者把结果写进 uk_regs，系统调用返回）。所以
 * "排队并睡眠"在不扩展上下文切换模型的前提下无法表达，基于它的锁能链接但
 * 永远不会正确恢复。
 *
 * 票据锁相对朴素锁的收益是**FIFO**：test-and-set 没有队列，八路争抢下某个
 * 线程可能反复抢输、被新来者不断插队（饿死），而且每次解锁都重开一场混战。
 * 票据锁发票号、等 `serving' 轮到自己，每个获取者的等待上界是前面的人数。
 *
 * 它刻意**不**关抢占——那正是让 MCS 实验活锁的原因：被钉住的等待者永远无法
 * 被切走，睡眠的持有者也就永远排不上来放锁。
 */
static volatile unsigned	bkl_next;	/* ticket dispenser        */

static volatile unsigned	bkl_serving;	/* now serving             */

static int			bkl_type;	/* 0 = naive, 1 = ticket   */

static unsigned			bkl_waits;	/* acquisitions that had to spin */

static unsigned			bkl_acquires;

static unsigned			bkl_by_sys[BKL_SYSNO_MAX];

unsigned			kern_cur_sysno[MAXCPU];


void
bkl_set_type(int t)
{

	bkl_type = (t != 0);
	printf("bkl: type %d (%s)\n", bkl_type,
	    bkl_type ? "ticket lock" : "naive spinlock");
}


int
bkl_get_type(void)
{

	return (bkl_type);
}


void
bkl_stats_print(void)
{

	printf("bkl: type %d acquires %u queued-waits %u next %u serving %u\n",
	    bkl_type, bkl_acquires, bkl_waits, bkl_next, bkl_serving);
	{
		int j, k, best;

		for (k = 0; k < 8; k++) {
			best = -1;
			for (j = 0; j < BKL_SYSNO_MAX; j++)
				if (bkl_by_sys[j] != 0 &&
				    (best < 0 || bkl_by_sys[j] >
				     bkl_by_sys[best]))
					best = j;
			if (best < 0 || bkl_by_sys[best] == 0)
				break;
			printf("bkl: sys %d acquires %u\n", best,
			    bkl_by_sys[best]);
			bkl_by_sys[best] = 0;	/* next slot for the next dump */
		}
	}
}


/*
 * S448: take a ticket and wait for our turn.  The spin leaves preemption
 * alone on purpose (see above), so a waiter is still preemptible the moment
 * it reaches a safe point, and a holder that blocks elsewhere can be woken
 * and release.
 * 中文：领号并等轮到自己。自旋刻意不动抢占（见上），所以等待者一旦到达安全点
 * 仍可被切换，别处阻塞的持有者也就能被唤醒并放锁。
 */
static void
smp_bkl_acquire_ticket(int me)
{
	unsigned my = (unsigned)atomic_fetch_add((atomic_t *)&bkl_next, 1);
	unsigned spins = 0;

	while (bkl_serving != my) {
		cpu_relax();
		if (++spins == 1000) {
			bkl_waits++;
			spins = 0;
		}
	}
	smp_bkl_owner = me;
}


/* EN: Hand the lock to the next ticket.  Only the holder writes serving. */
static void
smp_bkl_release_ticket(void)
{

	smp_bkl_owner = -1;
	sync_wmb();			/* publish "free" before the grant */
	bkl_serving = bkl_serving + 1;
}


void
smp_bkl_enter(void)
{
	int me = cpu_id();

	if (smp_bkl_owner == me) {	/* nested kernel entry on this CPU */
		smp_bkl_depth++;
		return;
	}
	SCHED_WHERE(4);			/* S438: spinning for the BKL */
	/*
	 * S466: count acquisitions in BOTH implementations.  Until now the
	 * counter lived only in smp_bkl_acquire_ticket(), so the default
	 * naive lock always printed `acquires 0` and every "BKL is unused"
	 * conclusion drawn from that line was unfounded.  A naive-lock
	 * waiter is detected by seeing another CPU own it before we spin.
	 */
	bkl_acquires++;
	{
		unsigned sn = kern_cur_sysno[me];

		if (sn < BKL_SYSNO_MAX)
			bkl_by_sys[sn]++;
	}
	if (bkl_type)
		smp_bkl_acquire_ticket(me);
	else {
		if (smp_bkl_owner >= 0 && smp_bkl_owner != me)
			bkl_waits++;
		spin_lock(&smp_bkl_lock);
		smp_bkl_owner = me;
	}
	smp_bkl_depth = 1;
	SCHED_WHERE(2);
}


void
smp_bkl_exit(void)
{
	int me = cpu_id();

	if (smp_bkl_owner != me)
		return;
	if (--smp_bkl_depth > 0)
		return;
	sched_where[me] = 0;		/* S438: back out of the kernel body */
	if (bkl_type)
		smp_bkl_release_ticket();
	else {
		smp_bkl_owner = -1;
		spin_unlock(&smp_bkl_lock);
	}
}


int
smp_bkl_held(void)
{

	return (smp_bkl_owner == cpu_id());
}


/*
 * S446: called from the boot sequence next to smp_init(), before any AP can
 * run a syscall.  A zeroed qspinlock happens to be free, but the documented
 * invariant is owner == -1 - do not rely on BSS luck for the hottest lock in
 * the machine.
 * 中文：在启动序列里紧跟 smp_init() 调用，先于任何 AP 能跑系统调用。全零的
 * qspinlock 恰好等于空闲，但文档约定的不变量是 owner == -1——全机最热的锁
 * 不靠 BSS 运气。
 */
void
smp_bkl_init(void)
{

	spin_init(&smp_bkl_lock);
}


/* S434 probe: who owns the BKL right now (-1 = nobody). */
int
smp_bkl_owner_dbg(void)
{

	return (smp_bkl_owner);
}


/* S438 probe: nesting depth of the BKL (a leaked re-entry shows as depth > 1
 * on a CPU that is not in a syscall). */
int
smp_bkl_depth_dbg(void)
{

	return (smp_bkl_depth);
}


/* EN: Release the BKL before this CPU switches to another thread. */
void
smp_bkl_drop(void)
{

	if (!smp_bkl_held())
		return;
	smp_bkl_depth = 1;		/* collapse nesting: we are leaving */
	smp_bkl_exit();
	kern_cur_sysno[cpu_id()] = 0;
}


/*
 * S442: syscall bodies that used to run only under the BKL now also have a
 * BKL-free entry (the "third path").  Their inner critical sections must drop
 * the BKL only if this CPU actually holds it, otherwise an already-BKL-free
 * entry would acquire it halfway through and never release it on that path.
 * Returns 1 when it dropped, so the caller knows whether to re-enter.
 * 中文：原来只在 BKL 下跑的系统调用现在也有免 BKL 入口（第三条通路）。它们
 * 内部的临界区必须"确实持锁才 drop"，否则本来免 BKL 的入口会在中途反而取锁，
 * 而且这条路径不会释放。返回 1 表示确实 drop 了，调用者据此决定是否重新进入。
 */
int
smp_bkl_try_drop(void)
{

	if (!smp_bkl_held())
		return (0);
	smp_bkl_drop();
	return (1);
}
