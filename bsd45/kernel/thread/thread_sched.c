/*
 * thread_sched.c - split out of kernel/sys/usermode.c (S534).
 * 由 usermode.c 按 4.5BSD 模块拆分，逻辑与拆分前逐行等价。
 */
#include <sys/um_private.h>
#include <sys/kdebug.h>

/* static forward declarations (same file only) */
static void sched_release_prev(void);
static void sched_wake_idle(void);
static void sched_note(struct kthread *t, int ev, int cpu);
static void sched_trace(const char *what, struct kthread *t, int cpu);
static struct kthread * sched_rq_cycle(struct kthread *head);
static int sched_rq_break_cycle(struct sched_cpu *sc, int cpu);
static void sched_rq_put_home(struct kthread *t, int fallback);
static void sched_dump_queues(void);
static struct kthread * sched_rq_pick(int cpu);
static struct kthread * sched_rq_steal(int cid);
static int sched_local_work(int cid);
static int tcb_in_range(struct kthread *t);
static int estcpu_loadavg(void);
static void estcpu_decay_all(void);
static int tcb_runnable(struct kthread *t);
static int smt_affinity_score(struct kthread *t, int cid);
static struct kthread * fair_pick_next(struct kthread *me);

struct sched_cpu	sched_cpu[MAXCPU];

static struct kthread	per_cpu_idle[MAXCPU];	/* AP carriers, not pooled */

/* S417: caller TCB of each proc_sched(), kept off the (clobberable) stack. */
static struct kthread	*ps_mt[MAXCPU];

/* S413: print one per-CPU summary each time the machine goes idle again. */
static int		idle_reported;

/* PROBE (temporary): idle-loop counter for the invisible-thread scan. */
static unsigned	idle_checks;

static unsigned	idle_tick_start;

static int	idle_dumped;


/*
 * S424: give up the TCB this CPU switched away from.
 *
 * t_oncpu started as "this CPU may still be executing on that TCB's kernel
 * stack", which is what keeps two CPUs out of one stack.  It was never
 * released on a plain context switch, so it silently became a hard affinity:
 * a thread that once ran on CPU 3 could only ever be resumed by CPU 3, and
 * the other CPUs skipped it in fair_pick_next() and went back to hlt even
 * while it sat runnable.  Releasing it here keeps the mutex semantics (we
 * only do it once this CPU is demonstrably on a different stack) and lets an
 * idle CPU pick the thread up.
 */
static void	sched_wake_idle(void);


static void
sched_release_prev(void)
{
	int id = cpu_id();
	struct kthread *prev = sched_cpu[id].sc_prev;

	if (prev == 0)
		return;
	/*
	 * S439d: a freed TCB is not "the stack we are back on" even when
	 * cur_thread still names it - proc_exit() frees cur_thread while this
	 * CPU keeps running on its stack until the next dispatch.  Taking the
	 * short-circuit there left the last claim pinned forever (ghost:
	 * state 0 / pid -1 / oncpu N), and addrspace_quiesce() kept treating
	 * the dead thread as a live occupant.  Only a *live* current thread
	 * may claim to be back on its own stack.
	 */
	if (prev == cur_thread && KT_BASE(prev->t_state) != KT_FREE)
		return;			/* we are back on that very stack */
	sched_cpu[id].sc_prev = 0;
	/*
	 * S434: only drop the claim if it is still ours.  Between the switch
	 * away and this point the TCB sits on a run queue unowned, so another
	 * CPU may have claimed and started it - an unconditional store here
	 * would then erase *that* CPU's claim and let a third CPU resume the
	 * same thread on the same kernel stack (observed as "tid 1 RUN oncpu 2
	 * rq 2" plus CPUs 'running' freed TCBs, then a wedged shell).
	 * S434：只清自己的属主。切走之后该 TCB 无主地停在队列上，别的核完全可能
	 * 已经领走并开始跑它；这里无条件写 -1 会抹掉那个核的属主，第三个核就能
	 * 再次 resume 同一个线程、同一个内核栈——现象正是 "tid 1 RUN oncpu 2
	 * rq 2" 和我们看到的"核在跑已释放的 TCB"。
	 */
	(void)atomic_cmpxchg(&prev->t_oncpu, id, -1);
	/*
	 * S434: no IPI here.  This path runs at every scheduler entry, and
	 * waking a parked CPU from it creates a self-sustaining ping-pong: the
	 * woken CPU enters the scheduler, releases its own previous thread and
	 * wakes the next parked CPU, forever (44M IPIs in a 10-minute soak, all
	 * CPUs stuck in the scheduler loop, pthread wedged).  A release does not
	 * *publish* work - the thread is already on a queue - so an idle CPU
	 * picks it up on its next tick, and a real publication is covered by
	 * sched_rq_put().
	 */
}


/*
 * S424/S434: wake one CPU that is parked in the idle loop, so it can claim a
 * runnable thread instead of waiting up to a full tick.  Only a CPU sitting
 * in hlt actually needs the interrupt: a busy one re-runs its scheduler at
 * every safe point anyway.
 */
static void
sched_wake_idle(void)
{
	int i, id = cpu_id();

	if (!smp_enabled || ncpu <= 1)
		return;
	for (i = 0; i < MAXCPU; i++) {
		if (i == id || !sched_cpu[i].sc_online || !sched_cpu[i].sc_parked)
			continue;
		smp_resched_cpu(i);
		return;
	}
}


/*
 * S434: pick the CPU a *freshly published* thread should start on.
 *
 * §7.8.0 "N CPUs online" never became "N CPUs working" because every new
 * thread (fork/vfork/clone) was enqueued on the CPU that created it: the BSP
 * put the child on its own queue and re-claimed it at the next scheduler
 * entry, so the seven APs stayed in hlt for the whole run (baseline soak:
 * cpu0 switches 400392, cpu1..7 switches 0).
 *
 * Waking an AP cannot fix that by itself: sched_rq_pick() skips a TCB whose
 * owner is another CPU, and waking one AP for *every* enqueue turned into a
 * 40M-IPI ping-pong in which every CPU lived inside the scheduler loop.
 * Placing the new thread on a rotating CPU's queue is deterministic instead -
 * that CPU owns its own queue, so it picks the thread up on its next tick, or
 * immediately if it is parked and we kick it.  No hand-off race involved.
 *
 * OFF by default: with placement on, a 10-round soak still wedges (the shell
 * of a fork lands on an AP, that AP's CPU ends up parked with the TCB on its
 * own queue, and one CPU burns 20k switches on a process that never returns
 * to user mode).  The remaining work is in the TCB lifetime / ownership rules
 * - see §7.8.0 in RESUME-TASK.md - not in the placement decision itself, so
 * the switch stays available (monitor `smpbal`) without putting the
 * validated single-dispatch path at risk.
 *
 * The same switch also marks the BSP online in the scheduler's view.  Doing
 * that alone (without placement) is enough to wedge a 20-round soak: the APs
 * then steal every TCB the BSP releases on its way out of a tick, which is
 * the same lifetime hazard with a different trigger.  So both halves of
 * "spread user threads over the APs" live behind the one flag.
 */
/*
 * S469: on by default.
 *
 * S434 shipped this off because the TCB lifetime rules were not ready.  The
 * evidence that changed: S462 fixed the cow_fault/clone window, S464/S465
 * removed the page-cache and per-CPU-pin convoys, S466 made open/close
 * BKL-free and gave every fd claim its own slot lock, and S467 removed the
 * vfs_lock convoy from namei().  On top of that, two independent 120-round
 * 6-CPU soaks with the *balancing* path on (SOAK_AFFINITY=0x0FFF) finished
 * clean today: pthread PASS == aiotest PASS == 120, TRAP/user fault/triple
 * fault/STACK OVERFLOW/no prompt/serial gaps all 0 on both rounds, and the
 * 6-vCPU smoke showed cpu0..cpu5 each running ~120k syscalls (kern peak 6,
 * overlap 714 600), so the APs really did take the work.
 *
 * What this does NOT claim: that the TCB lifetime hazard is gone for every
 * interleaving.  It says the validated path is now the default and the
 * baseline path is still one monitor command away (`smpbal`), so a suspect
 * boot can be bisected without a rebuild.
 *
 * 中文：S469 起默认打开。S434 关掉它的理由是 TCB 生命周期规则没就绪；改变结论的
 * 证据是 S462 的 cow_fault/clone 窗口、S464/S465 的页缓存与每 CPU 钉引用、
 * S466 的 open/close 免 BKL 与 fd 逐槽锁、S467 的 namei 免池锁，以及今天两轮
 * 独立的 120 轮 6 核 soak（负载均衡路径打开）全绿 + 6 核冒烟每核约 12 万次
 * 系统调用。这不等于"TCB 生命周期隐患在所有交错下都已消失"，而是"已验证的路径
 * 现在是默认值，基线路径仍只需一条 `smpbal` 就能退回，不必重编译"。
 */
int	smp_bal = 1;		/* S469: 1 = round-robin placement + AP dispatch */


static int	sched_place_next;


int
sched_place_cpu(void)
{
	int i, c, me = cpu_id();

	if (!smp_bal || !smp_enabled || ncpu <= 1 || !smp_user_dispatch)
		return (me);
	for (i = 0; i < ncpu && i < MAXCPU; i++) {
		c = (sched_place_next + i) % ncpu;
		if (!sched_cpu[c].sc_online)
			continue;
		sched_place_next = (c + 1) % ncpu;
		return (c);
	}
	return (me);
}


/* S434: interrupt `c` only if it is parked in hlt with nothing to run. */
void
sched_wake_cpu(int c)
{
	if (c < 0 || c >= MAXCPU || c == cpu_id())
		return;
	if (!smp_enabled || !sched_cpu[c].sc_online || !sched_cpu[c].sc_parked)
		return;
	smp_resched_cpu(c);
}


/* ------------------------------------------------------------ S428 queues */
/* Defined further down with the scheduler; the queue code below needs them. */
static int tcb_runnable(struct kthread *t);

static int smt_affinity_score(struct kthread *t, int cid);


/*
 * S434 trace: the TCB state now has an invariant ("on a queue <=> runnable"),
 * so a ghost is a bug in one specific transition.  Printing each transition of
 * a user TCB costs a handful of lines per boot and names the culprit instead
 * of leaving "state 1, rq -1, oncpu -1" to be guessed at.  Only low tids (real
 * processes, not TID_KERN_BASE threads) are traced.
 * S434 轨迹：状态现在有不变式（"在队列上 ⟺ 可运行"），幽灵一定是某一次迁移写
 * 错了。把用户 TCB 的每次迁移打出来，代价是每次启动几行，换来的是直接点名，
 * 而不是对着 "state 1, rq -1, oncpu -1" 猜。只跟踪低 tid（真实进程）。
 */
int sched_trace_on = 0;		/* monitor `schedtrace` turns it on */
int sched_idle_dump = 0;	/* monitor `idledump`: idle-state dump only */


/*
 * S439: remember the last transition of a TCB, always, whether or not the
 * verbose trace is on.  The idle-path probe prints it, so a stuck thread
 * names the transition that left it runnable with no queue instead of
 * leaving "state 1, rq -1, oncpu 0" to be guessed at.  Called *after* the
 * state change so the snapshot is what the transition produced.
 * 中文：永远记住一个 TCB 的最后一次迁移，与是否打开详细轨迹无关。空闲路径的
 * 探针会把它打出来，于是卡住的线程自己说出"是哪次迁移把它留成可运行却不在
 * 队列上"，而不是留一句 "state 1, rq -1, oncpu 0" 让人猜。调用点在状态
 * 改动*之后*，快照即该迁移的结果。
 */
static void
sched_note(struct kthread *t, int ev, int cpu)
{

	if (t == 0)
		return;
	t->t_last_ev = (unsigned char)ev;
	t->t_last_cpu = (signed char)((cpu > 120 || cpu < -120) ? -1 : cpu);
	t->t_last_st = (signed char)KT_BASE(t->t_state);
	t->t_last_oncpu = (short)t->t_oncpu;
	t->t_last_rq = (short)t->t_runq_cpu;
}


/*
 * S439: the trace used to stop at tid 100, which is exactly where user
 * threads live (pthread ids start at TID_USER_BASE = 1024 and each process
 * strides by that much).  Every `tid 1032 is RUN but on no queue` dump had
 * no history behind it - the transitions that produced it were the ones
 * being filtered out.  Trace every tid now; the volume is bounded by
 * sched_trace_on and by the operator turning it on deliberately.
 * 中文：原来的轨迹在 tid 100 就截止，而用户线程正好从这里开始（pthread 的 tid
 * 从 TID_USER_BASE = 1024 起，每个进程按这个步长走）。所有
 * `tid 1032 is RUN but on no queue` 现场都没有历史可查——产生它的那些迁移
 * 正是被过滤掉的那些。现在全量跟踪；量由 sched_trace_on 和"操作者主动打开"
 * 控制。
 */
static void
sched_trace(const char *what, struct kthread *t, int cpu)
{

	if (!sched_trace_on || t == 0)
		return;
	printf("sched: %-9s tid %d cpu %d state %d cs %d rq %d oncpu %d\n",
	    what, t->t_tid, cpu, KT_BASE(t->t_state), t->t_preempt_cnt,
	    t->t_runq_cpu, t->t_oncpu);
}


/*
 * S434: Floyd cycle detection for a per-CPU run queue.
 *
 * The queue is a singly linked list threaded through t_runq, and every
 * traversal in this file is now bounded - but a bound only stops the
 * symptom (the CPU gives up with a half-scanned list); the ring itself is a
 * real corruption and keeps every later traversal incomplete.  This finds
 * it and cuts it.
 *
 * Two pointers one at double speed: if they meet, a ring exists.  Moving one
 * pointer back to the head and advancing both at the same speed lands both
 * on the entry node; the node whose forward link points back to the entry is
 * the ring's predecessor, and cutting *its* link restores a normal list.
 * 环形检测与拆解：队列通过 t_runq 串成单链表，一处写坏就会让所有遍历转不出去。
 * 有界只挡住症状（半截扫描），环本身要拆掉。
 */
static struct kthread *
sched_rq_cycle(struct kthread *head)
{
	struct kthread *slow = head, *fast = head;

	while (fast != 0 && fast->t_runq != 0) {
		slow = slow->t_runq;		/* one step */
		fast = fast->t_runq->t_runq;	/* two steps */
		if (slow == fast) {		/* met: there is a ring */
			struct kthread *p = head;

			while (p != slow) {	/* same speed from head */
				p = p->t_runq;
				slow = slow->t_runq;
			}
			return (p);		/* entry node of the ring */
		}
	}
	return (0);			/* fast reached the end: acyclic */
}


/* Cut the ring at its entry; returns 1 when one was found and broken. */
static int
sched_rq_break_cycle(struct sched_cpu *sc, int cpu)
{
	struct kthread *entry = sched_rq_cycle(sc->sc_rqhead), *p;
	int n;

	if (entry == 0)
		return (0);
	p = entry;
	for (n = 0; p->t_runq != entry && n <= nkthread; n++)
		p = p->t_runq;
	if (p->t_runq != entry)		/* could not locate the predecessor */
		return (0);
	p->t_runq = 0;			/* break the ring */
	sc->sc_rqtail = p;
	printf("sched: cpu%d run queue had a cycle at tid %d, broken "
	    "(nrun %d)\n", cpu, entry->t_tid, sc->sc_nrun);
	return (1);
}


void
sched_rq_put(struct kthread *t, int cpu)
{
	struct sched_cpu *sc;

	if (t == 0 || t->t_proc == 0)	/* kernel threads use rq_head */
		return;
	if (cpu < 0 || cpu >= MAXCPU || !sched_cpu[cpu].sc_online)
		cpu = cpu_id();
	if (cpu < 0 || cpu >= MAXCPU)
		cpu = 0;
	sc = &sched_cpu[cpu];
	/*
	 * S432: claim the single "this TCB is being queued" right with an atomic
	 * exchange on t_runq_cpu instead of testing it under this CPU's queue
	 * lock.  Two CPUs queueing the same TCB hold two *different* locks, so a
	 * plain "if (t_runq_cpu < 0)" let both in: the second one overwrote
	 * t->t_runq - the forward link of the first list - and cut that queue in
	 * half.  Only the CPU that moves t_runq_cpu from -1 to `cpu` links.
	 * S432：入队权用 t_runq_cpu 上的原子交换来抢，而不是在本核队列锁里判。
	 * 两个核给同一个 TCB 入队时拿的是两把不同的锁，原先的 "if (<0)" 会放两
	 * 个都进去，后一个覆盖 t->t_runq（前一条链表的前向指针），把那条队列拦腰
	 * 截断。只有把 t_runq_cpu 从 -1 改成 cpu 的那个核才真正挂链。
	 */
	if (atomic_cmpxchg(&t->t_runq_cpu, -1, cpu) != -1) {
		sched_trace("put-dup", t, cpu);
		sched_note(t, SCEV_PUTDUP, cpu);
		return;			/* already queued somewhere */
	}
	sched_trace("put", t, cpu);
	spin_lock(&sc->sc_rqlock);
	/*
	 * S437: re-check under the queue lock.  A picker takes the same lock,
	 * claims the TCB, sets KT_RUNNING and unlinks it in one critical
	 * section; a wake that raced with that must not re-link the TCB.
	 * Same for an owner on another CPU: that CPU's stack is live, and the
	 * TCB is not ours to publish.
	 * 中文：在队列锁内复核。取线程的人在同一个临界区里 claim、置
	 * KT_RUNNING、摘链；与它竞争的唤醒不能把 TCB 再挂回去。属主在别的核
	 * 上同理：那张栈是活的，轮不到这里发布。
	 */
	if (KT_BASE(t->t_state) != KT_RUNNABLE ||
	    (t->t_oncpu >= 0 && t->t_oncpu != cpu)) {
		t->t_runq_cpu = -1;	/* withdraw the enqueue right */
		spin_unlock(&sc->sc_rqlock);
		sched_trace("put-refuse", t, cpu);
		sched_note(t, SCEV_REFUSE, cpu);
		return;
	}
	/*
	 * S432: a truncated list leaves sc_rqhead == 0 with a stale tail.  New
	 * TCBs would chain onto that unreachable tail forever, so nrun grows
	 * while the head stays empty ("cpu5 nrun 14 head -1").  Forget a tail
	 * that has no head: the entries it names are already lost, and keeping
	 * them would make the loss permanent.
	 * S432：链表被截断后会出现 head 为 0、tail 仍指向旧节点。新 TCB 会一直
	 * 挂在那个不可达的尾巴上，于是 nrun 增长而 head 恒空（"cpu5 nrun 14
	 * head -1"）。没有头的尾巴直接丢掉：它指向的节点已经丢了，留着只会让
	 * 丢失永久化。
	 */
	if (sc->sc_rqhead == 0)
		sc->sc_rqtail = 0;
	t->t_runq = 0;
	if (sc->sc_rqtail != 0)
		sc->sc_rqtail->t_runq = t;
	else
		sc->sc_rqhead = t;
	sc->sc_rqtail = t;
	sc->sc_nrun++;
	sched_note(t, SCEV_PUT, cpu);	/* inside the lock: snapshot == link state */
	spin_unlock(&sc->sc_rqlock);
	/*
	 * S434: publish the work first, then wake a parked CPU - but only if
	 * the TCB is actually *stealable*.  Until now the only wakeups came
	 * from sched_release_prev(), so a fork that made a thread runnable
	 * never left the BSP and 7 APs sat in hlt for the whole run (baseline
	 * soak: cpu0 switches 400392, cpu1..7 switches 0).
	 *
	 * The `t_oncpu < 0` test is what keeps this from becoming an IPI
	 * storm: a TCB that still names a running owner (the preempted `me` in
	 * sched_tick(), a re-queued caller in proc_sched()) can only be resumed
	 * by that owner, so waking an AP for it would just make the AP scan,
	 * find nothing it may take, and park again - once per enqueue.
	 * sched_wake_idle() itself only interrupts CPUs that are parked.
	 *
	 * Gated on smp_bal as well: with balancing off no AP may take a TCB off
	 * the BSP's queue (sched_rq_steal() skips an offline CPU), so the nudge
	 * would be an IPI that cannot lead anywhere.  Default-path behaviour
	 * stays identical to S433.
	 */
	if (smp_bal && t->t_oncpu < 0)
		sched_wake_idle();
}


/*
 * sched_rq_put_home - requeue a TCB on the queue of the CPU that owns it.
 *
 * sched_rq_pick() refuses a TCB owned by another CPU, so a TCB put back on the
 * *caller's* queue after a lost claim is on a queue nobody will ever scan for
 * it: its owner does not have it and every other picker skips it.  Every
 * requeue of a TCB that may already be owned must therefore go home.
 * 中文：sched_rq_pick() 会跳过属主为别核的 TCB，所以"领失败后塞回调用者自己
 * 的队列"等于把它放进一个永远不会被扫描的队列：属主队列里没有它，其他核又
 * 跳过它。凡是将可能已有属主的 TCB 重新入队，都必须放回属主队列。
 */
static void
sched_rq_put_home(struct kthread *t, int fallback)
{
	int cpu = fallback;

	if (t != 0 && t->t_oncpu >= 0 && t->t_oncpu < MAXCPU &&
	    sched_cpu[t->t_oncpu].sc_online)
		cpu = t->t_oncpu;
	sched_rq_put(t, cpu);
}


void
sched_rq_del(struct kthread *t)
{
	struct sched_cpu *sc;
	struct kthread *p, *prev;
	int cpu, tries, n;

	if (t == 0)
		return;
	/*
	 * S432: t_runq_cpu is read before the queue lock is taken, so the
	 * value may be stale by the time we hold the lock: another CPU can
	 * have dequeued the TCB (setting it to -1) or re-queued it on a
	 * different CPU in that window.  Unlinking "by the number we read
	 * earlier" then walks the wrong list, finds nothing, and still
	 * clears t_runq_cpu - the TCB stays chained in the real list while
	 * claiming to be nowhere, or vice versa.  Re-read the owner under
	 * the lock and retry if it moved.
	 * S432：t_runq_cpu 是在拿队列锁之前读的，等真正拿到锁时它可能已经过时——
	 * 另一个核可能刚把它摘掉（置 -1）或改排到别的核。按"旧号码"摘除会走错
	 * 链表、找不到、却仍然把 t_runq_cpu 清零，于是 TCB 实际仍挂在原链表里，
	 * 却对外宣称不在任何队列上。这里在锁内复核归属，变了就重来。
	 */
	for (tries = 0; tries < 8; tries++) {
		cpu = t->t_runq_cpu;
		if (cpu < 0)
			return;
		if (cpu >= MAXCPU)
			cpu = 0;
		sc = &sched_cpu[cpu];
		spin_lock(&sc->sc_rqlock);
		if (t->t_runq_cpu != cpu) {	/* moved: re-read and retry */
			spin_unlock(&sc->sc_rqlock);
			continue;
		}
		/*
		 * S434: bounded walk.  pick() and the dump already cap their
		 * scans; this one did not, so a corrupted forward link (a
		 * ring, or a link into a reclaimed TCB) spun here forever with
		 * the queue lock held - every other CPU then parked silently.
		 * A list longer than nkthread is corrupt by definition: break
		 * the ring and retry.
		 */
		for (p = sc->sc_rqhead, prev = 0, n = 0;
		     p != 0 && n <= nkthread;
		     prev = p, p = p->t_runq, n++) {
			if (p == t)
				break;
		}
		if (p == 0 && n > nkthread) {
			sc->sc_rqtail = prev;
			(void)sched_rq_break_cycle(sc, cpu);
		}
		if (p == 0) {
			/*
			 * Not in the list it claims.  Either a put has already
			 * claimed the slot and is waiting for this very lock
			 * (retry), or the claim is simply wrong.  Never clear
			 * t_runq here: t->t_runq is the forward link of the
			 * list the TCB really is in, and zeroing it cuts that
			 * list in half - every TCB behind it becomes
			 * unreachable while sc_nrun keeps saying non-empty.
			 * S432：它并不在自称的那条链表里。要么某个 put 已经抢到
			 * 入队权、正在等这把锁（重试即可），要么这个归属本身是错的。
			 * 这里绝不能清 t_runq——它正是该 TCB 真正所在链表的前向指针，
			 * 清零就把那条链拦腰截断，其后的 TCB 全部不可达，而 sc_nrun
			 * 仍宣称非空。
			 */
			spin_unlock(&sc->sc_rqlock);
			continue;
		}
		if (prev != 0)
			prev->t_runq = t->t_runq;
		else
			sc->sc_rqhead = t->t_runq;
		if (sc->sc_rqtail == t)
			sc->sc_rqtail = prev;
		if (sc->sc_nrun > 0)
			sc->sc_nrun--;
		t->t_runq = 0;
		t->t_runq_cpu = -1;
		spin_unlock(&sc->sc_rqlock);
		sched_trace("del", t, cpu);
		sched_note(t, SCEV_DEL, cpu);
		return;
	}
}


/* EN: Queue-detach entry point for the TCB free path (see kthread.h). */
void
kthread_rq_detach(struct kthread *t)
{

	sched_rq_del(t);
}


/*
 * PROBE (temporary): print what each CPU's run queue actually contains, and
 * compare it with sc_nrun.  A TCB whose t_runq_cpu names a CPU but which is
 * not reachable from that CPU's head is invisible to the picker even though
 * every state field says "runnable" - this makes that difference visible
 * instead of inferred.
 * 探针：打印每个核运行队列的真实内容，并与 sc_nrun 对照。若某 TCB 的
 * t_runq_cpu 指向某核、却不在该核的链表里，那么所有状态字段都说"可运行"，
 * 调度器却永远取不到它——这里把"以为在队列里"和"真在队列里"的差别打出来。
 */
static void
sched_dump_queues(void)
{
	int c, n;
	struct kthread *p;

	extern int smp_bkl_owner_dbg(void);
	extern int smp_bkl_depth_dbg(void);

	for (c = 0; c < MAXCPU; c++) {
		struct sched_cpu *sc = &sched_cpu[c];

		if (!sc->sc_online)
			continue;
		/* S434: report (and cut) a ring before printing the list. */
		(void)sched_rq_break_cycle(sc, c);
		printf("  cpu%d nrun %d head %d:", c, sc->sc_nrun,
		    sc->sc_rqhead != 0 ? sc->sc_rqhead->t_tid : -1);
		n = 0;
		for (p = sc->sc_rqhead; p != 0 && n < 16; p = p->t_runq, n++)
			printf(" %d", p->t_tid);
		if (p != 0)
			printf(" ...");
		/*
		 * S434 probe: parked/cur/need_resched next to the queue.  A CPU
		 * that holds a claimed TCB but never dispatches it is either
		 * parked (lost wakeup) or spinning inside the kernel (BKL); the
		 * three numbers tell the two apart without another rebuild.
		 */
		printf(" | parked %d cur %d currun %d need %d where %d\n",
		    sc->sc_parked,
		    sc->sc_curthread != 0 ? sc->sc_curthread->t_tid : -1,
		    sc->sc_curthread != 0 ? sc->sc_curthread->t_state : -1,
		    sc->sc_need_resched, sched_where[c]);
	}
	printf("  bkl owner %d depth %d\n", smp_bkl_owner_dbg(),
	    smp_bkl_depth_dbg());
	n = 0;
	for (c = 0; c < MAXCPU; c++)
		if (sched_cpu[c].sc_online)
			n++;
	printf("  online %d smp_user_dispatch %d\n", n, smp_user_dispatch);
	for (c = 0; c < nkthread; c++) {
		p = &kthreads[c];
		if (p->t_used && KT_BASE(p->t_state) == KT_RUNNABLE && p->t_runq_cpu >= 0)
			printf("  runs-on cpu%d claim: tid %d\n",
			    p->t_runq_cpu, p->t_tid);
	}
}


/*
 * Take the best candidate off one CPU's queue.  Scans at most RQ_SCAN entries
 * so the cost stays bounded even when everything sits at the same priority;
 * threads owned by another CPU stay queued (their owner will resume them),
 * and threads whose process may no longer run are left for sched_rq_del().
 */
static struct kthread *
sched_rq_pick(int cpu)
{
	struct sched_cpu *sc = &sched_cpu[cpu];
	struct kthread *p, *best = 0, *bestprev = 0, *prev = 0;
	int n, best_prio = -1, best_aff = -1;

	spin_lock(&sc->sc_rqlock);
	for (p = sc->sc_rqhead, n = 0; p != 0 && n < RQ_SCAN;
	     prev = p, p = p->t_runq, n++) {
		int prio, aff;

		if (!tcb_runnable(p))
			continue;
		if (kthread_owned_by_other(p, cpu))
			continue;
		prio = sched_effective_prio(p);
		aff = smt_affinity_score(p, cpu);
		if (best == 0 || prio > best_prio ||
		    (prio == best_prio && aff > best_aff)) {
			best = p;
			bestprev = prev;
			best_prio = prio;
			best_aff = aff;
		}
	}
	if (best != 0 && !kthread_claim_cpu(best, cpu_id())) {
		/*
		 * S437: somebody else claimed it between the scan and here.
		 * That owner will take it off this queue itself (sched_running
		 * calls sched_rq_del), so leave the link alone and report
		 * nothing this round.  The caller must NOT put it back: it is
		 * no longer ours, and enqueueing a TCB that is already running
		 * on another CPU is what produced "running tid 7 rq 6" and the
		 * vfs_lock/qspin corruption (a lock holder that was also on a
		 * run queue could be resumed twice).
		 * 中文：扫描到这里之间被别的核领走了。属主会自己把它从队列摘掉
		 * （sched_running 会调 sched_rq_del），所以不要动链、本轮返回空。
		 * 调用方也绝不能"放回去"：它已经不属于本核，把正在另一个核上跑的
		 * TCB 重新入队，正是 "running tid 7 rq 6" 和 vfs_lock/qspin 损坏
		 * 的来源（持锁线程同时还在队列上，可能被恢复两次）。
		 */
		best = 0;
	} else if (best != 0) {
		/*
		 * S437: claim and state change happen under the queue lock,
		 * together with the unlink.  A concurrent sched_rq_put() (wake)
		 * takes the same lock and refuses to link anything that is no
		 * longer KT_RUNNABLE, so "on a queue" and "runnable" can no
		 * longer disagree.
		 * 中文：领取与状态变更和摘链一起放在队列锁内。并发的唤醒
		 * sched_rq_put() 拿同一把锁，并拒绝把已不是 KT_RUNNABLE 的 TCB
		 * 挂链，于是"在队列上"与"可运行"不会再各说各话。
		 */
		best->t_state = KT_RUNNING;
		if (bestprev != 0)
			bestprev->t_runq = best->t_runq;
		else
			sc->sc_rqhead = best->t_runq;
		if (sc->sc_rqtail == best)
			sc->sc_rqtail = bestprev;
		if (sc->sc_nrun > 0)
			sc->sc_nrun--;
		best->t_runq = 0;
		best->t_runq_cpu = -1;
		best->t_want_cpu = cpu_id();
	}
	spin_unlock(&sc->sc_rqlock);
	sched_trace("pick", best, cpu);
	sched_note(best, SCEV_PICK, cpu);
	return (best);
}


/* Work stealing: one pass over the other CPUs, stopping at the first hit. */
static struct kthread *
sched_rq_steal(int cid)
{
	struct kthread *t;
	int i;

	for (i = 0; i < MAXCPU; i++) {
		if (i == cid || !sched_cpu[i].sc_online)
			continue;
		/*
		 * S436: with balancing off the BSP is online (so its TCBs are
		 * queued/owned consistently) but its queue is not a stealing
		 * target - that was S434's "BSP online without placement"
		 * wedge, where every TCB the BSP released was grabbed by an
		 * AP.  Default-path distribution must stay BSP-only.
		 * 中文：负载均衡关闭时 BSP 是"在线"的（这样它的 TCB 队列与属主
		 * 一致），但它的队列不是窃取目标——那正是 S434 说过的"只把 BSP
		 * 标在线、不开投放"会卡死的情形：BSP 每次释放的 TCB 都被 AP 抢走。
		 * 默认路径的分布必须仍然只在 BSP 上。
		 */
		if (i == 0 && !smp_bal)
			continue;
		if (sched_cpu[i].sc_nrun <= 0)
			continue;	/* unlocked hint only */
		if ((t = sched_rq_pick(i)) != 0)
			return (t);
	}
	return (0);
}


/*
 * S434: symmetric half of the "publish then wake" handshake, restricted to
 * *this* CPU's own queue.
 *
 * sched_rq_put() wakes a parked CPU after linking the TCB, but the idle CPU
 * has a window between its "nothing to run" decision and setting sc_parked:
 * an enqueue that lands inside it sees sc_parked == 0, sends no IPI, and the
 * CPU then halts with the TCB sitting on its own queue (observed exactly
 * that: "cpu7 nrun 1 head 3 ... | parked 1...").  Re-checking after
 * publishing sc_parked closes the window.
 *
 * Only the local queue is checked on purpose.  A remote queue can be
 * non-empty with nothing this CPU may take (every entry owned by its own
 * CPU), and treating that as "work pending" made all parked APs spin in the
 * scheduler loop instead of halting, which under TCG stretched pthread to
 * 90 s.  The local queue is different: everything on it is either unowned or
 * owned by this very CPU, i.e. takeable.
 */
static int
sched_local_work(int cid)
{
	struct sched_cpu *sc = &sched_cpu[cid];
	struct kthread *p;
	int n, found = 0;

	if (sc->sc_nrun <= 0)
		return (0);
	spin_lock(&sc->sc_rqlock);
	for (p = sc->sc_rqhead, n = 0; p != 0 && n < RQ_SCAN;
	     p = p->t_runq, n++) {
		if (!tcb_runnable(p)) {
			if (smp_bal)
			    printf("s434: cpu%d queued tid %d not runnable "
				    "(state %d used %d oncpu %d pstate %d)\n",
				    cid, p->t_tid, p->t_state, p->t_used,
				    p->t_oncpu, p->t_proc != 0 ?
				    p->t_proc->uk_state : -1);
			continue;
		}
		if (kthread_owned_by_other(p, cid)) {
			if (smp_bal)
			    printf("s434: cpu%d queued tid %d owned by "
				    "cpu%d\n", cid, p->t_tid, p->t_oncpu);
			continue;
		}
		found = 1;
		break;
	}
	spin_unlock(&sc->sc_rqlock);
	return (found);
}


/*
 * Repair pass.  A transition that returned a thread to KT_RUNNABLE without
 * enqueueing it (or one that left it queued after it stopped being runnable)
 * would otherwise make it invisible: the thread would never be picked again.
 * Only the idle path calls this, so the O(nkthread) walk costs nothing.
 */
void
sched_rq_sweep(int cid)
{
	int i;

	for (i = 0; i < nkthread; i++) {
		struct kthread *t = &kthreads[i];

		if (!t->t_used)
			continue;
		/*
		 * S434: the invariant is "on a run queue <=> KT_RUNNABLE".
		 * Anything else still chained into a queue is stale and has to
		 * come off, or a picker will take it and resume a context that
		 * is blocked or dead.  This is the other half of the repair: a
		 * transition that forgot to dequeue can no longer hide.
		 * S434：不变式是"在运行队列上 ⟺ KT_RUNNABLE"。其它状态却仍挂在
		 * 链上，就是过期的——不摘掉的话，取线程的人会把它领走并恢复一个已经
		 * 阻塞或死掉的上下文。这是修复的另一半：忘记摘牌的迁移再也藏不住。
		 */
		if (KT_BASE(t->t_state) != KT_RUNNABLE) {
			if (t->t_runq_cpu >= 0)
				sched_rq_del(t);
			continue;
		}
		if (t->t_proc == 0)	/* kernel thread: global queue, not ours */
			continue;
		{
			/*
			 * S432: a KT_RUNNABLE TCB must sit on the queue of the CPU
			 * that owns it - sched_rq_pick() refuses a TCB owned by
			 * another CPU.  A TCB left on the wrong queue is
			 * therefore invisible to everyone: its owner's queue
			 * does not have it and every other picker skips it.
			 * That is exactly how the aio child wedged: picked from
			 * cpu0's queue, claim lost to cpu4, requeued on cpu0.
			 * Move it home and wake the owner.
			 * S432：KT_RUNNABLE 的 TCB 必须待在属主核的队列上——
			 * sched_rq_pick() 会跳过属主为别核的 TCB。排错队列就等于
			 * 对所有人隐身：属主队列里没有它，其他核又跳过它。aio 子
			 * 进程正是这样卡死的：从 cpu0 队列取走、领给 cpu4 失败、
			 * 又塞回 cpu0。这里把它搬回属主并唤醒属主。
			 */
			if (t->t_runq_cpu >= 0 && t->t_oncpu >= 0 &&
			    t->t_runq_cpu != t->t_oncpu &&
			    t->t_oncpu < MAXCPU &&
			    sched_cpu[t->t_oncpu].sc_online) {
				int own = t->t_oncpu;

				sched_rq_del(t);
				sched_rq_put(t, own);
				if (own != cid)
					smp_resched_cpu(own);
				continue;
			}
			/*
			 * S439e: repair a RUNNABLE TCB that is off every queue,
			 * owned or not.  The old "only unowned" rule protected a
			 * real dispatch window - but that window is KT_RUNNING,
			 * not KT_RUNNABLE: sched_rq_pick()/sched_running() set
			 * KT_RUNNING in the same critical section as the claim and
			 * the unlink.  A TCB that is still KT_RUNNABLE with a claim
			 * is therefore NOT mid-dispatch; it is the ghost this pass
			 * exists to fix ("tid 12120 ... last del ... oncpu 0 rq -1"
			 * while A/B output stops).  It happens when a queue move
			 * (del here, put on the owner) loses the race and put-refuse
			 * drops it, and the owner then never sweeps its own queue.
			 *
			 * Always go *home*: putting it on the scanning CPU's queue
			 * was the original invisibility (owner skips an owned TCB,
			 * scanner never picks it).  A running thread is untouched
			 * because its state is KT_RUNNING and the earlier
			 * "state != RUNNABLE" branch already skipped it.
			 */
			if (t->t_runq_cpu < 0 && tcb_runnable(t)) {
				sched_rq_put_home(t, cid);
			}
		}
	}
}


/* Transition helpers: the only places that flip runnability of a user TCB. */
void
sched_runnable(struct kthread *t, int cpu)
{

	if (t == 0)
		return;
	/*
	 * S437: a TCB owned by another CPU is that CPU's live stack, not a
	 * wake candidate.  Bail out before touching the state, or we would
	 * publish a running thread as runnable.
	 * 中文：属主是别的核，说明那张栈还活着，不是唤醒对象。动状态之前就
	 * 退出，否则会把正在跑的线程标成可运行。
	 */
	if (t->t_oncpu >= 0 && t->t_oncpu != cpu)
		return;
	t->t_state = KT_RUNNABLE;
	sched_note(t, SCEV_RUNNABLE, cpu);
	sched_trace("runnable", t, cpu);
	sched_rq_put(t, cpu);
}


void
sched_unrunnable(struct kthread *t, int state)
{

	if (t == 0)
		return;
	sched_rq_del(t);
	t->t_state = state;
	sched_note(t, SCEV_UNRUN, cpu_id());
	sched_trace("unrunnable", t, cpu_id());
}


/*
 * S434: a TCB that is about to execute on this CPU.  Three facts always
 * change together - the CPU claim, "off every run queue", and KT_RUNNING -
 * which is what makes the state usable as an invariant instead of a label.
 * 中文：一个即将在本核执行的 TCB。取属主、离开所有运行队列、置 KT_RUNNING，
 * 三件事必须一起变；状态能当不变式用，靠的就是这一点。
 */
int
sched_running(struct kthread *t, int cpu)
{

	if (t == 0)
		return (0);
	/*
	 * S437: the claim can fail when the TCB is still owned by the CPU it
	 * was last on.  In that case it must NOT be marked running here -
	 * that CPU's stack is live and resuming it from this one is two CPUs
	 * on one kernel stack.  Report the failure so the caller can leave
	 * the thread queued for its owner instead.
	 * 中文：TCB 仍属于它上一次所在的核时 claim 会失败。此时绝不能在这里
	 * 置 RUNNING——那张栈是活的，从这个核 resume 就是两核同栈。返回失败，
	 * 让调用方把它留给属主核。
	 */
	if (!kthread_claim_cpu(t, cpu))
		return (0);
	sched_rq_del(t);
	t->t_state = KT_RUNNING;
	sched_note(t, SCEV_RUNNING, cpu);
	sched_trace("running", t, cpu);
	return (1);
}


/*
 * S434: this CPU is switching away from t.  If t is still fit to run it must
 * go back on a run queue *before* the CPU leaves its stack - another CPU may
 * pick it up immediately - and it must stop claiming to be KT_RUNNING.
 *
 * Only a KT_RUNNING TCB is eligible: block/zombie transitions already took it
 * off the queue and set their own state, and the idle carrier (t_proc == 0)
 * is never queued at all.
 * 中文：本核正从 t 切走。若它仍可运行，必须在离开它的内核栈之前回到运行队列
 * （别的核可能立刻取走），同时不再自称 KT_RUNNING。只处理 KT_RUNNING：阻塞/
 * 僵尸迁移已经摘牌并设好了自己的状态，idle 载体（t_proc == 0）从不入队。
 */
void
sched_leave(struct kthread *t, int cpu)
{

	if (t == 0 || t->t_proc == 0)
		return;
	if (!KT_IS_ONCPU(t->t_state))
		return;			/* blocked, zombie: not runnable */
	/*
	 * S434: a thread must never leave a CPU while holding a spin lock -
	 * the next thread on this CPU would spin on a lock its holder is not
	 * running to release.  The bit exists so this can be stated instead of
	 * assumed; say it loudly if it ever happens.
	 */
	if (KT_IN_CS(t->t_state))
		printf("sched: cpu%d tid %d switched out in a critical section "
		    "(preempt_cnt %d)\n", cpu, t->t_tid, t->t_preempt_cnt);
	t->t_state = KT_RUNNABLE;
	sched_note(t, SCEV_LEAVE, cpu);
	sched_trace("leave", t, cpu);
	sched_rq_put_home(t, cpu);
}


/*
 * S434: non-static bridge used by the sync primitives (see kthread.h).  A
 * woken kernel thread goes back on the global queue; a woken user thread on a
 * per-CPU one.  Both must be linked, not merely marked.
 */
void
sched_make_runnable(struct kthread *t)
{

	if (t == 0)
		return;
	if (t->t_proc == 0) {
		kthread_wake(t);
		return;
	}
	sched_runnable(t, t->t_oncpu >= 0 ? t->t_oncpu : cpu_id());
}

/* S424: the single thread-selection policy (defined with sched_tick below). */
static struct kthread *fair_pick_next(struct kthread *me);

void proc_sched(void);

void proc_sched(void);


/*
 * S413: per-CPU scheduler bring-up for an AP.
 *
 * The AP owns an "idle" carrier TCB that lives outside the TCB pool, so the
 * scan below can never hand it to another CPU.  Its kernel stack is the
 * stack the AP booted on, which is also what its TSS esp0 points at until
 * the first real thread is dispatched.
 * S413：为 AP 建立每核调度状态。AP 拥有一个池外的 idle 载体 TCB，下面的扫描
 * 永远不会把它交给别的核；它的内核栈就是 AP 启动时用的那段，在被第一次真正
 * 调度前，TSS 的 esp0 也指向这里。
 */
void
sched_percpu_init(int id, unsigned stack_top)
{
	struct kthread *t;

	if (id <= 0 || id >= MAXCPU)
		return;
	t = &per_cpu_idle[id];
	bzero(t, sizeof(*t));
	t->t_runq_cpu = -1;		/* S428: carriers are never queued */
	t->t_state = KT_RUNNING;	/* it *is* this CPU's current TCB */
	t->t_tid = -1;
	t->t_name = "idle";
	t->t_used = 1;			/* valid carrier, but not pooled */
	t->t_proc = 0;
	t->t_stack_top = stack_top & ~15u;
	t->t_oncpu = -1;
	t->t_base_ipl = 0;
	t->t_preemptable = 1;
	sched_cpu[id].sc_idle = t;
	sched_cpu[id].sc_cur = 0;
	sched_cpu[id].sc_curthread = t;
	sched_cpu[id].sc_cur_pd = 0;
	sched_cpu[id].sc_need_resched = 0;
	sched_cpu[id].sc_switches = 0;
	/* S428: this CPU's run queue starts empty */
	sched_cpu[id].sc_rqhead = 0;
	sched_cpu[id].sc_rqtail = 0;
	sched_cpu[id].sc_nrun = 0;
	spin_init(&sched_cpu[id].sc_rqlock);
	sched_cpu[id].sc_online = 1;
	hal_kernel_stack_set(t->t_stack_top);
}


/* EN: AP entry into the shared scheduler loop (never returns). */
void
ap_sched(void)
{

	sched_cpu[cpu_id()].sc_online = 1;
	proc_sched();
}


/*
 * Pick the next runnable process and return to user mode.
 * Never returns.
 */
/* 中文：进程调度器：循环运行内核线程与可运行用户线程（先投递信号再 resume_user），无任务时停机；永不返回 */

/*
 * S456: is this TCB pointer one of ours?  Mirrors the range checks the
 * scheduler and the heartbeat already do, collected in one place so the
 * assertion below cannot drift from them.
 * 中文：这个 TCB 指针是否合法？把调度器与心跳里已有的范围检查收到一处，
 * 使下面的断言不会与它们漂移。
 */
static int
tcb_in_range(struct kthread *t)
{

	if (t >= kthreads && t < kthreads + nkthread)
		return (1);
	if (t >= per_cpu_idle && t < per_cpu_idle + MAXCPU)
		return (1);
	return (0);
}


/* EN: Process scheduler: loop running kernel threads and runnable user threads (deliver
 * signals then resume_user), halting when idle; never returns
 */
void
proc_sched(void)
{
	struct process *me = cur;
	struct kthread *mt;
	int cid = cpu_id();

	/*
	 * S417: keep the "thread that called the scheduler" in a per-CPU
	 * global, NOT in a stack local.  The TRAP 12 at the end of this loop
	 * (mt suddenly reading as a page directory, 0x6c6000, while `me` in
	 * the adjacent slot stayed valid) was a stack-local `mt` being
	 * overwritten somewhere in the deep signal/exit call chain: resume_user()
	 * leaves this frame via iret and a later syscall re-enters the kernel on
	 * a different stack, so the value has to survive outside the frame.
	 * Any probe added inside this function changed the frame layout and
	 * hid the bug - a sure sign of a stack-slot clobber.  A per-CPU slot
	 * is immune to that and is the natural home for scheduler state.
	 */
	if (cid < 0 || cid >= MAXCPU) {
		printf("smp: impossible cpu id %d\n", cid);
		return;
	}
	/*
	 * S434: the BSP has to be online in the scheduler's own view too.
	 *
	 * sched_percpu_init() refuses id 0 (it would have to invent an idle
	 * carrier and a kernel stack for the CPU that is already running), so
	 * sched_cpu[0].sc_online stayed 0 for the whole life of the machine.
	 * Every "is this CPU usable" test therefore excluded cpu0: work
	 * stealing never looked at the BSP's queue, sched_rq_sweep() refused
	 * to move a TCB owned by cpu0 back home, and - worse - sched_rq_put()
	 * treats an offline target by re-queueing locally, so a TCB owned by
	 * cpu0 landed on the *other* CPU's queue, where nobody may pick it
	 * (owned_by_other) and cpu0 never looks.  The baseline never noticed
	 * because everything ran on cpu0 and the redirect happened to be a
	 * no-op; with threads placed on APs it turned into "cpu1 queued tid 1
	 * owned by cpu0" in every run.
	 * S434：BSP 自己也要在调度器眼里"在线"。sched_percpu_init() 拒绝 id 0
	 * （它没法给正在运行的 BSP 编一个 idle 载体和内核栈），于是
	 * sched_cpu[0].sc_online 终身是 0：窃取从不看 BSP 的队列、sweep 不肯把
	 * 属主为 cpu0 的 TCB 搬回家，而 sched_rq_put() 见到"目标核离线"就改排
	 * 本地——属主是 cpu0 的 TCB 于是排到别的核的队列上，别人按属主规则跳过
	 * 它，cpu0 自己又不会去看。基线全在 cpu0 上跑，这个改排恰好是空操作，
	 * 所以一直没暴露。
	 */
	/*
	 * S436: the BSP is a real scheduling target whether or not balancing
	 * is on.  Leaving sc_online[0] == 0 made sched_rq_put() redirect every
	 * enqueue aimed at cpu0 to the *caller's* CPU while t_oncpu still said
	 * cpu0 - a TCB queued on cpu5 but owned by cpu0, invisible to both
	 * (cpu5 skips an owned TCB, cpu0 is "offline").  The 200-round
	 * default-path soak stopped exactly there:
	 * `tid 3 user state 1 oncpu 0 rq 5`, cpu5 parked with nrun 1.
	 * Placement stays behind smp_bal; APs are kept from stealing the
	 * BSP's queue by sched_rq_steal() while smp_bal is off, so the
	 * validated single-dispatch path keeps its distribution.
	 * 中文：无论是否打开负载均衡，BSP 都是真实的调度目标。让
	 * sc_online[0] 恒为 0 会使 sched_rq_put() 把目标 cpu0 的入队改排到
	 * 调用者所在核，而 t_oncpu 仍写着 cpu0——TCB 排在 cpu5、属主是 cpu0，
	 * 两边都不认（cpu5 跳过有主 TCB，cpu0 又"离线"）。200 轮默认路径
	 * soak 正是停在这里：`tid 3 state 1 oncpu 0 rq 5`，cpu5 parked 且
	 * nrun 1。投放仍然只在 smp_bal 后；smp_bal 关闭时 sched_rq_steal()
	 * 禁止 AP 偷 BSP 的队列，保持已验证的单核派发分布。
	 */
	sched_cpu[cid].sc_online = 1;
	mt = cur_thread;
	ps_mt[cid] = mt;
	/*
	 * S414: defence in depth.  sc_curthread must be 0, an AP idle
	 * carrier (per_cpu_idle[]) or a TCB from the pool; a value like a
	 * page-directory address means this CPU's scheduler state was
	 * overwritten (the S413 TRAP 12 was exactly that: mt became
	 * 0x6c6000, a page-directory pointer).  Drop it and keep scheduling
	 * instead of faulting on a wild pointer.
	 */
	if (mt != 0 &&
	    (mt < kthreads || mt >= kthreads + nkthread) &&
	    (mt < per_cpu_idle || mt >= per_cpu_idle + MAXCPU)) {
		printf("smp: cpu%d bad cur_thread %p (cur %p), resetting\n",
		    cid, mt, cur);
		mt = 0;
		ps_mt[cid] = 0;
		cur_thread = 0;
	}

	for (;;) {
		unsigned pd_to_load;

		/*
		 * S417: re-read the caller TCB from the per-CPU slot at the
		 * top of every iteration.  `mt` is a stack local and can be
		 * clobbered by the deep call chain below (that was the TRAP 12);
		 * the per-CPU copy is not on this stack.
		 */
		mt = ps_mt[cid];
		/*
		 * S456: catch a wild pointer where it is used, before it is
		 * dereferenced.  S455's TRAP 12 was `mov (%edi)' with edi equal
		 * to a user stack address - i.e. ps_mt[] (or a copy) had been
		 * overwritten.  Printing here names the CPU and the slot while
		 * the machine can still print.
		 * 中文：在**使用点**抓野指针，而不是解引用之后。S455 的 TRAP 12
		 * 是 `mov (%edi)' 而 edi 等于用户栈地址，即 ps_mt[]（或副本）被
		 * 覆盖。在这里打印能给出核号与槽内容，且机器还能打印。
		 */
		if (mt != 0 && !tcb_in_range(mt)) {
			printf("sched: BAD ps_mt cpu%d=%p where %d caller %p\n",
			    cid, (void *)mt, sched_where[cid],
			    __builtin_return_address(0));
			printf("sched: procs %p..%p threads %p..%p idle %p..%p\n",
			    (void *)procs, (void *)(procs + NPROC),
			    (void *)kthreads, (void *)(kthreads + nkthread),
			    (void *)per_cpu_idle,
			    (void *)(per_cpu_idle + MAXCPU));
			for (;;)
				cpu_halt();
		}
		SCHED_WHERE(3);		/* S438: in the scheduler loop */

		/*
		 * S413: the caller's kernel epoch ends here, on every path -
		 * including the "nothing to run, go idle" one.  Dropping the
		 * BKL only just before resume_user() was not enough: a CPU
		 * that parks in hlt with the lock still held blocks every
		 * other CPU in smp_bkl_enter(), which is exactly how the first
		 * SMP run deadlocked (BSP waiting in wait4, AP spinning on the
		 * BKL with the `ls` child it had just dispatched).
		 * S413：调用者的内核临界区在这里结束，所有路径都一样——包括“没活干
		 * 就去 idle”。只在 resume_user 之前放锁不够：持锁停在 hlt 的核会
		 * 把其它核全卡在 smp_bkl_enter 里，这正是第一版 SMP 的死锁
		 * （BSP 在 wait4 里等，AP 拿着刚派发的 ls 子进程在 BKL 上自旋）。
		 */
		/*
		 * S441a: the caller's "kernel entry" ends at exactly the same
		 * point the BKL epoch does, and for the same reason - from here
		 * on this CPU is no longer executing that thread's kernel code,
		 * it is choosing the next one.  Clearing the mark here is what
		 * makes the kernel-concurrency counter leak-proof: every
		 * blocking syscall ends up in this loop, and none of them ever
		 * returns to the decrement on the syscall exit path.
		 * 中文：调用者的"内核进入"和 BKL 临界区在同一点结束，理由也一样——从此
		 * 这颗核不再执行那个线程的内核代码，而是在挑下一个线程。在这里清标记
		 * 正是内核并发计数不会泄漏的原因：每个阻塞型系统调用都会走到这个循环，
		 * 而它们没有一个会返回到系统调用出口的减计数上。
		 */
		kern_leave();
		smp_bkl_drop();
		/*
		 * S424: drop the ownership of the TCB this CPU left last time
		 * round, so it can migrate to an idle CPU.
		 */
		sched_release_prev();
		/*
		 * S413: publish TCB slots whose owner threads have already left
		 * their stacks (see kthread_reap).  `mt` is the stack this CPU
		 * is on, so its own slot is never recycled under its feet.
		 */
		kthread_reap(mt);
		/*
		 * S21: kernel threads (softirq, page reclaim, IRP workers)
		 * get their own execution carrier first.
		 *
		 * S429: only the BSP does this *before* user dispatch.  An AP
		 * reaches this point with the previous thread's CR3 still
		 * loaded, and a kernel thread that touches a user buffer would
		 * then run in the wrong address space.  APs poll from the idle
		 * path below instead, where CR3 is IdlePTD - the same context
		 * the BSP has always used for them.
		 */
		if (cid == 0)
			kthread_run();
		/*
		 * S25: the scheduler walks threads, not processes.  Each
		 * user thread names its address-space container through
		 * t_proc; run state still lives on the process for now.
		 */
		/*
		 * S424: ONE selection policy for the whole scheduler.  This
		 * loop used to dispatch the first claimable KT_RUNNABLE slot in
		 * table order - i.e. "lowest TCB index wins" - while
		 * sched_tick() used fair_pick_next() (effective priority,
		 * then estcpu, then SMT affinity).  So a CPU-bound thread in
		 * a low slot took the CPU at every voluntary switch point
		 * (block/exit/syscall) and the priority decision only ever
		 * applied on timer ticks.  fair_pick_next() already filters
		 * with tcb_runnable(), which carries the same process-state
		 * rules this loop used to duplicate.
		 *
		 * S413: with AP user dispatch switched off, an AP keeps its
		 * LAPIC/IPI path alive but never runs user threads; `smpuser`
		 * toggles this at runtime.
		 */
		if (cid == 0 || smp_user_dispatch) {
			struct kthread *t = fair_pick_next(mt);
			struct process *p;
			struct sysregs *regs;
			int main_thread;

			/*
			 * S437: fair_pick_next() claimed the TCB and set
			 * KT_RUNNING under the queue lock, so it is already
			 * ours and already off every queue.  Claiming again
			 * here would open exactly the window this closes.
			 * 中文：fair_pick_next() 已在队列锁内 claim 并置
			 * KT_RUNNING，TCB 已经属于本核、且已离开所有队列；这里再 claim
			 * 一次只会重新打开那道窗口。
			 */
			if (t != 0) {
				p = t->t_proc;
				main_thread = (t->t_tid == p->uk_pid);
				regs = main_thread ? &p->uk_regs : &t->t_regs;
				cur = p;
				cur_thread = t;
				cpus[cid].ci_curthread = t;
				t->t_want_cpu = cid;	/* S424: affinity hint */
				/*
				 * S424: a dispatched thread starts a fresh
				 * quantum.  sched_on_tick() only increments
				 * t_ticks and the preemption test is
				 * "t_ticks >= t_quantum", so without this
				 * reset a thread that once exhausted its
				 * quantum stayed "expired" forever and every
				 * tick switched it out - disabling
				 * QUANTUM_IO/QUANTUM_CPU and turning the
				 * scheduler into a fixed 1-tick round robin.
				 */
				t->t_ticks = 0;
				/* KLT: pass 0 to resume_user when staying in
				 * the same address space (it then keeps CR3). */
				pd_to_load = switch_pd_for(p);
				hal_kernel_stack_set(t->t_stack_top);
				sig_deliver(p, regs);
				if (KT_IS_ONCPU(t->t_state)) {
					/* Leaving kernel cooperation: the BKL
					 * must not travel into user mode. */
					if (kstack_overflowed(t))
						printf("smp: STACK OVERFLOW tid %d cpu %d\n",
						    t->t_tid, cid);
					smp_bkl_drop();
					sched_cpu[cid].sc_switches++;
					idle_reported = 0;	/* dispatched */
					idle_tick_start = 0;
					idle_dumped = 0;
					/*
					 * S428: this CPU is leaving the caller
					 * (mt).  It is KT_RUNNING, so it has to be
					 * on somebody's run queue before we switch
					 * away - otherwise it would only come back
					 * through the repair sweep.
					 */
					if (mt != t)
						sched_leave(mt, cid);
					/* S424: release mt on the next entry */
					sched_cpu[cid].sc_prev = mt;
					sched_cpu[cid].sc_parked = 0;
					resume_user(pd_to_load, regs);
				}
				kthread_release_cpu(t);	/* sig_deliver killed it */
			}
		}
		if (me != 0 && mt != 0 && KT_IS_ONCPU(mt->t_state) &&
		    me->uk_state != P_ZOMBIE && me->uk_state != P_EXITING) {
			/*
			 * S438: resume the caller with ITS OWN saved context.
			 *
			 * This branch is "nothing else to run, put the caller
			 * back".  It used to pass &me->uk_regs unconditionally -
			 * the *process's* register block, which only belongs to
			 * the main thread.  For a secondary thread (pthmain's
			 * workers) that is the wrong user context: the worker
			 * came here through thread_yield() (a contended stdio
			 * lock), and got resumed at the main thread's eip/esp
			 * instead of its own.  Both workers then ran on one
			 * stack and the next return went to address 0:
			 *   user fault: pid 2 tid 1033 sig 11 eip 0 va 0
			 *     (cpu 3 state 4 oncpu 3 rq -1)
			 * Only reachable with real parallelism (smpbal on) and
			 * only when the yielding thread has nothing else to run
			 * - the main thread was already a zombie, so the workers
			 * were the whole run queue.
			 * 中文：用*它自己的*保存上下文恢复调用者。这个分支是"没别人可跑，
			 * 把调用者放回去"。原来无条件传 &me->uk_regs——那是*进程*的寄存器
			 * 块，只属于主线程。对次级线程（pthmain 的两个 worker）来说那是
			 * 别人的用户上下文：worker 经 thread_yield（stdio 锁争抢）进来，
			 * 却被按主线程的 eip/esp 恢复，两个 worker 因此跑在同一张用户栈上，
			 * 下一次 ret 就跳到地址 0：
			 *   user fault: pid 2 tid 1033 sig 11 eip 0 va 0
			 *     (cpu 3 state 4 oncpu 3 rq -1)
			 * 该路径只在真并行（smpbal 开）且让出者无别人可跑时出现——主线程
			 * 已是僵尸，可运行队列里只有这两个 worker。
			 */
			struct sysregs *mregs;

			mregs = (mt->t_tid == me->uk_pid) ?
			    &me->uk_regs : &mt->t_regs;
			cur = me;
			cur_thread = mt;
			cpus[cid].ci_curthread = mt;
			pd_to_load = switch_pd_for(me);
			hal_kernel_stack_set(mt->t_stack_top);
			sig_deliver(me, mregs);
			smp_bkl_drop();
			sched_cpu[cid].sc_switches++;
			sched_cpu[cid].sc_prev = mt;	/* S424 */
			sched_cpu[cid].sc_parked = 0;
			resume_user(pd_to_load, mregs);
		}
		/* nothing runnable: let deferred work drain, then halt */
		kthread_run();
		if (kthread_runnable())
			continue;
		/*
		 * S413: with SMP on, an idle CPU must stay in the loop: a
		 * woken thread can be claimed here at any time, and the BSP
		 * itself may have work again.  Interrupts are enabled before
		 * hlt so the next tick/IPI brings us back.
		 * S413：开 SMP 后空闲核要留在循环里——随时可能有被唤醒的线程归它领，
		 * BSP 自己也可能又有活。hlt 前开中断，下一个 tick/IPI 会把它叫回来。
		 */
		/*
		 * BSD45: an idle CPU is also normal in single-core mode when
		 * kernel threads (net/aio/softirq) are alive and waiting for
		 * an interrupt/timer, so keep the machine idling instead of
		 * treating it as a fatal no-runnable deadlock.
		 */
		if (smp_enabled || kthread_count() > 0) {
			/*
			 * S425: park on the kernel directory.  An idle CPU has
			 * no user thread, and leaving a process PD in CR3 both
			 * keeps that address space un-freeable (proc_exit()'s
			 * quiesce waits for exactly this) and leaves its page
			 * tables hot for nothing.  Everyone coming back through
			 * switch_pd_for() compares against the live CR3, so the
			 * reload happens automatically.
			 */
			if (hal_address_space_current() != hal_address_space_idle()) {
				hal_address_space_activate(hal_address_space_idle());
				cur_pd = hal_address_space_idle();
			}
			/*
			 * S424: mark the CPU as parked on the kernel directory.
			 * proc_exit()'s address-space quiesce uses this: a
			 * parked CPU has already loaded IdlePTD, so it is off
			 * every user address space even though t_oncpu still
			 * names it.
			 *
			 * Do NOT release the TCB ownership here.  The slot's
			 * publication is keyed off t_oncpu (kthread_user_free
			 * defers only while an owner exists), and this CPU is
			 * still executing the idle loop on that very 16 KB
			 * stack: publishing it would let another CPU's
			 * kstack_alloc() bzero the stack underneath us, which
			 * showed up as a garbage iret frame inside resume_user
			 * (kernel TRAP 9, esp=0 ss=0, "system halted").
			 */
			sched_cpu[cid].sc_parked = 1;	/* S424 */
			/*
			 * S434: symmetric half of the enqueue-side wake.  The
			 * enqueuer links the TCB and then reads sc_parked; an
			 * enqueue landing between our "nothing to run" decision
			 * and the store above sees 0, sends no IPI, and we halt
			 * with takeable work on our own queue.  Re-check after
			 * publishing: if something is there, stay awake and let
			 * the top of the loop pick it up.
			 */
			if (sched_local_work(cid)) {
				sched_cpu[cid].sc_parked = 0;
				continue;
			}
			/*
			 * S413: one summary per busy->idle transition so the
			 * multi-core work is visible: the per-CPU switch
			 * counts only differ if user threads really ran on
			 * more than one CPU.
			 */
			if (debug_kernel && !idle_reported) {
				idle_reported = 1;
				if (cid == 0)
					smp_print();
			}
			/*
			 * PROBE (temporary): this CPU is about to sleep because it
			 * found nothing to run.  If some thread is nonetheless
			 * KT_RUNNABLE while sitting on no run queue, it is invisible
			 * every CPU and the work it belongs to hangs forever with
			 * the machine looking perfectly healthy.  Say so.
			 * 探针：本核因为找不到可运行者而准备睡眠。此时若仍有 TCB 处于
			 * KT_RUNNABLE 却不在任何队列上，它对所有核都是隐身的，它所属的工作
			 * 会永久挂起，而整机看起来毫无异常。这里把它打出来。
			 */
			if ((++idle_checks & 1023) == 0)
				kthread_report_invisible();
			/*
			 * PROBE (temporary): nothing to run for two seconds while a
			 * process exists means someone is never coming back.  Dump
			 * every TCB once so the stuck one can be named (blocked?
			 * queued on a CPU that never picks it? owner of a stack?).
			 * 探针：还有进程存在却连续两秒无事可做，说明有谁再也回不来。
			 * 打一次全量 TCB，指出卡住的到底是哪个（阻塞？排在没人取的
			 * 队列上？还占着栈？）。
			 */
			if (idle_tick_start == 0)
				idle_tick_start = clock_get_ticks();
			/*
			 * S438: only while `schedtrace` is on.  An idle machine
			 * with a shell waiting at the prompt is *normal*, not a
			 * wedge, and the dump is long enough to land in the
			 * middle of the prompt line - which is exactly what made
			 * qdrive report "no prompt" on a perfectly healthy box
			 * (the log showed `pthmai# kthread dump (idle >2s)`).
			 * The operator turns the trace on when chasing a hang
			 * and gets the dump then; the hard `[no runnable
			 * process]` dump below still fires unconditionally.
			 * 中文：只在 `schedtrace` 打开时打印。空闲机器上 shell 停在
			 * 提示符等输入是*正常*的，不是卡死；而这份转储长到会落在提示符
			 * 那一行中间——正是它让 qdrive 在完全正常的机器上报
			 * "no prompt"（日志里的 `pthmai# kthread dump (idle >2s)`）。
			 * 排查挂死时打开轨迹才需要它；下面 `[no runnable process]`
			 * 的硬停机转储仍然无条件打印。
			 */
			{
				int ci2, allp = 1;

				for (ci2 = 0; ci2 < ncpu; ci2++)
					if (ci2 != cid && !sched_cpu[ci2].sc_parked) {
						allp = 0;
						break;
					}
			if (allp && !idle_dumped &&
			    (sched_trace_on || sched_idle_dump) &&
			    (unsigned)(clock_get_ticks() - idle_tick_start) > 200) {
				int pi;

				idle_dumped = 1;
				kthread_dump_all("idle >2s");
				sched_dump_queues();
				/*
				 * S437 probe: the TCB dump only shows live TCBs
				 * (t_used).  A process that has been marked FREE
				 * while its parent still waits in wait4 is
				 * invisible there, so print the process slots too.
				 * 中文：TCB 转储只显示 t_used 的槽。若进程已被置
				 * FREE、父进程却还在 wait4 里等，它在 TCB 转储里完全
				 * 看不见，因此这里把进程槽也打出来。
				 */
				for (pi = 0; pi < NPROC; pi++) {
					struct process *pp = &procs[pi];

					if (pp->uk_state == P_FREE || pp->uk_pid == 0)
						continue;
					printf("  proc %d state %d nthreads %d "
					    "main %d ppid %d wait %d/%d "
					    "wait4 %d ipcw %d piperw %d pidx %d "
					    "regs eax %u eip %x uesp %x cwd %s\n",
					    pp->uk_pid, pp->uk_state,
					    pp->uk_p_nthreads,
					    pp->uk_p_thread != 0 ?
					    pp->uk_p_thread->t_tid : -1,
					    pp->uk_ppid, pp->uk_wait_pid,
					    pp->uk_wait_status,
					    pp->uk_wait4, pp->uk_ipc_waiting,
					    pp->uk_piperw, pp->uk_pipeidx,
					    tf_sysno(&pp->uk_regs),
					    tf_pc(&pp->uk_regs),
					    tf_sp(&pp->uk_regs),
					    pp->uk_p_cwd);
				}
				for (pi = 0; pi < NPIPE; pi++) {
					struct pipe *pp = &pipes[pi];

					if (!pp->used)
						continue;
					printf("  pipe %d rd %d wr %d cnt %u "
					    "rwait %d wwait %d rpid %d wpid %d "
					    "owner %d/%d\n",
					    pi, pp->readers, pp->writers,
					    pp->count, pp->rwait, pp->wwait,
					    pp->rpid, pp->wpid,
					    pp->owner_pid, pp->owner_tid);
				}
			}
			}
			/*
			 * S432: `sti; hlt` used to be inlined here; it is now
			 * hal_cpu_idle() -> cpu_idle() in the port's system.asm,
			 * because asmble.md allows assembly only under arch/.
			 * The pair must not be split: an interrupt taken
			 * between sti and hlt would be serviced and the CPU
			 * would then sleep through the following tick.
			 * S432：原内联的 `sti; hlt` 改为 hal_cpu_idle()（汇编在
			 * the port's system.asm）。二者不可拆开，否则中断落在中间时
			 * 处理完会一直睡到再下一个时钟。
			 */
			SCHED_WHERE(6);	/* S438: parked in hlt */
			hal_cpu_idle();
			continue;
		}
		printf("\n[no runnable process]\n");
		/*
		 * S434 probe: this branch kills the machine, so it must say what
		 * the scheduler actually saw - every live TCB with its state,
		 * owner and queue, every queue's real contents, and every
		 * process slot.  Without this the only symptom is "the box
		 * stopped", which is exactly the kind of report that invites
		 * guessing.
		 * 探针：这个分支会停机，所以必须把调度器看到的现场打出来——每个存活
		 * TCB 的状态/属主/队列、每条队列的真实内容、每个进程槽。否则唯一的
		 * 现象就是"整机停了"，而这种报告最容易让人靠猜。
		 */
		kthread_dump_all("no runnable");
		sched_dump_queues();
		{
			int pi;

			for (pi = 0; pi < NPROC; pi++) {
				struct process *pp = &procs[pi];

				if (pp->uk_state == P_FREE || pp->uk_pid == 0)
					continue;
				printf("  proc %d state %d nthreads %d "
				    "main %d cwd %s\n", pp->uk_pid,
				    pp->uk_state, pp->uk_p_nthreads,
				    pp->uk_p_thread != 0 ?
				    pp->uk_p_thread->t_tid : -1, pp->uk_p_cwd);
			}
		}
		/*
		 * Idle report: physical pages still held when the last process
		 * exits.  Fork/exit churn is only visible here - a per-spawn leak
		 * (kstack_alloc used to map a fresh 8 KB stack every time and
		 * never release it) shows up as page_ninuse growing with the
		 * number of forks while next_pa stays put.
		 * 停机报告：最后一个进程退出时仍占用的物理页。fork/exit 抖动只在
		 * 这里可见——每次 spawn 都新分配 8KB 内核栈且从不归还时，
		 * page_ninuse 会随 fork 次数增长而 next_pa 不动。
		 */
		mem_report();
		for (;;)
			hal_cpu_halt();
	}
}


/*
 * os.md mechanism 4, rule 1: the clock interrupt preempts a user thread.
 *
 * The interrupt frame on the shared kernel stack describes the interrupted
 * user context.  We store it in that thread's slot, pick the next runnable
 * thread in round-robin order, load its address space, and rewrite the
 * frame; irq0_entry's iret then returns straight into the new thread.
 * Interrupts are off (interrupt gate) for the whole switch, and we never
 * switch while the interrupted context is in kernel mode: kernel-side
 * deferred work is handled at syscall exit via softirq_dispatch().
 */
unsigned sched_switches;


/*
 * S438 probe: per-CPU "where is this CPU inside the kernel" breadcrumb.
 *
 * The idle dump can say that a CPU holds the BKL and never comes back, but
 * not *which loop* it is sitting in - "spinning for the BKL", "polling the
 * keyboard with the lock released", "parked in hlt" and "inside a syscall"
 * look identical from the outside.  Every suspect loop stamps a small
 * number here, and sched_dump_queues() prints it next to the CPU, so the
 * wedge names itself instead of being inferred from a TCB dump.
 * 编号：0 内核外/未知，1 刚进系统调用（准备取 BKL），2 系统调用体内（持 BKL），
 * 3 调度器循环，4 正在自旋等 BKL，5 控制台等键（已放 BKL），6 停放 hlt，
 * 7 正在恢复用户态。
 */
int	sched_where[MAXCPU];


void
sched_heartbeat(void)
{
	int	hb_prev_holder = -1;
	static unsigned	hb_since;
	static unsigned	hb_last_print;
	unsigned t = clock_get_ticks();
	int i, h;

	h = console_holder();
	if (h != hb_prev_holder) {		/* changed hands: restart the clock */
		hb_prev_holder = h;
		hb_since = t;
		return;
	}
	if (h < 0 || (unsigned)(t - hb_since) < 200)
		return;				/* nobody stuck: stay quiet */
	if (hb_last_print != 0 && (unsigned)(t - hb_last_print) < 100)
		return;
	hb_last_print = t;

	con_raw_puts("\n!!HB t=");
	con_raw_num(t, 10);
	con_raw_puts(" console-held-by-cpu ");
	con_raw_num((unsigned)h, 10);
	con_raw_puts(" for ");
	con_raw_num((unsigned)(t - hb_since), 10);
	con_raw_puts(" ticks, bkl owner ");
	con_raw_num((unsigned)smp_bkl_owner_dbg(), 10);
	for (i = 0; i < MAXCPU; i++) {
		struct kthread *ct;

		if (!sched_cpu[i].sc_online)
			continue;
		/*
		 * A dead CPU's sc_curthread can be a wild pointer, so it is
		 * range-checked exactly like the scheduler's own S414 guard.
		 * 死掉的核 sc_curthread 可能是野指针，像 S414 那样做范围校验。
		 */
		ct = sched_cpu[i].sc_curthread;
		if (ct != 0 && (ct < kthreads || ct >= kthreads + nkthread) &&
		    (ct < per_cpu_idle || ct >= per_cpu_idle + MAXCPU))
			ct = 0;
		con_raw_puts(" |c");
		con_raw_num((unsigned)i, 10);
		con_raw_puts(" w");
		con_raw_num((unsigned)sched_where[i], 10);
		con_raw_puts(" t");
		con_raw_num(ct != 0 ? (unsigned)ct->t_tid : 999u, 10);
		con_raw_puts(" s");
		con_raw_num(ct != 0 ? (unsigned)ct->t_state : 999u, 10);
		con_raw_puts(" p");
		con_raw_num(ct != 0 ? (unsigned)ct->t_preempt_cnt : 999u, 10);
	}
	con_raw_puts("\n");
}


/* Forward declaration: declared with the scheduler switches further down. */

/*
 * S413: runtime switch for AP user-thread dispatch (monitor `smpuser`).
 * Default ON.  smpon brings the APs up (per-CPU TSS, scheduler state, IPI);
 * this switch decides whether they also dispatch user threads.  It used to
 * default off because some workloads still tripped over the coarse kernel
 * locking (see os_smp.md section 7); with it off the system behaves exactly
 * like the single-CPU build, only with the APs parked in hlt.
 * S413：AP 运行用户线程的运行时开关（monitor `smpuser`）。默认开：
 * smpon + 这个开关才让用户线程真正跑在多个核上。关掉后 AP 仍在线（IPI 通路
 * 正常），但只有 BSP 做调度——遇到内核锁粒度不足导致的负载时，这是安全退路。
 *
 * S432: 默认改为 ON。原来的 OFF 是"AP 派发用户线程还会踩内核粗粒度锁"时期的
 * 安全退路；§7.1 的 200 轮 8 核 soak（0 TRAP / 0 user fault / 0 挂死）与 26 套
 * 验收之后，默认路径已经是"AP 一起调度"。`smpuser` 保留为应急开关：敲一次即可
 * 退回 BSP-only，不需要重新编译。
 * S432: default flipped to ON.  OFF was the safe retreat while coarse kernel
 * locking still tripped up AP user dispatch; after the 200-round 8-core soak
 * (0 TRAP / 0 user fault / 0 hang) and the 26 acceptance suites the default
 * path is "APs schedule too".  `smpuser` stays as the emergency switch: one
 * command drops back to BSP-only without a rebuild.
 */
int	smp_user_dispatch = 1;


/*
 * S413: need_resched is per-CPU now (see sched_cpu above).  The clock
 * interrupt still has to ask for a reschedule, but timer.c is a separate
 * translation unit and cannot see the macro, so it calls these.
 */
void
smp_need_resched(void)
{

	need_resched = 1;
}


int
smp_resched_pending(void)
{

	return (need_resched);
}


/* EN: S413: per-CPU context-switch counter (monitor 'smpinfo'). */
unsigned
sched_cpu_switches(int id)
{

	return ((id >= 0 && id < MAXCPU) ? sched_cpu[id].sc_switches : 0);
}


/* S7.9: per-CPU count of ticks taken in user mode (parallelism evidence) */
/* 中文：每核在用户态被打断的 tick 数（真并行的证据） */
unsigned
sched_cpu_userticks(int id)
{

	return ((id >= 0 && id < MAXCPU) ? sched_cpu[id].sc_userticks : 0);
}


/* S463: per-CPU kernel entries - the measure of where the work landed. */
/* 中文：S463：每核内核入口数——"工作量落在哪个核"的度量。 */
unsigned
sched_cpu_syscalls(int id)
{

	return ((id >= 0 && id < MAXCPU) ? sched_cpu[id].sc_syscalls : 0);
}


static unsigned estcpu_tick_count;	/* ticks since last 1-second decay */


static int tcb_runnable(struct kthread *t);	/* forward decl */


/* EN: Approximate loadavg as the number of runnable threads (min 1). */
static int
estcpu_loadavg(void)
{
	int i, n = 0;

	for (i = 0; i < nkthread; i++)
		if (tcb_runnable(&kthreads[i]))
			n++;
	return (n < 1 ? 1 : n);
}


/* EN: One-second BSD decay of every process's estcpu. */
static void
estcpu_decay_all(void)
{
	int i, L2 = 2 * estcpu_loadavg();	/* 2 * loadavg */

	for (i = 0; i < NPROC; i++) {
		struct process *p = &procs[i];

		if (p->uk_state == P_FREE)
			continue;
		/* estcpu = estcpu * 2L/(2L+1) + nice */
		p->uk_estcpu = (p->uk_estcpu * L2) / (L2 + 1) +
		    (unsigned)(p->p_nice > 0 ? p->p_nice : 0);
		if (p->uk_estcpu > ESTCPU_MAX)
			p->uk_estcpu = ESTCPU_MAX;
	}
	/*
	 * S424: the scheduling penalty is charged per thread now, so the
	 * per-thread charge has to decay on the same schedule as the
	 * process one - otherwise t_estcpu would only ever grow and every
	 * long-lived thread would sink to the lowest priority.
	 */
	for (i = 0; i < nkthread; i++) {
		struct kthread *t = &kthreads[i];

		if (!t->t_used || t->t_estcpu <= 0)
			continue;
		t->t_estcpu = (t->t_estcpu * L2) / (L2 + 1);
		if (t->t_estcpu > ESTCPU_MAX)
			t->t_estcpu = ESTCPU_MAX;
	}
}


/* EN: Is a TCB currently runnable (TCB state + whole-process block rule)? */
static int
tcb_runnable(struct kthread *t)
{
	struct process *p;

	if (t == 0 || !t->t_used || t->t_proc == 0 ||
	    KT_BASE(t->t_state) != KT_RUNNABLE)
		return (0);
	p = t->t_proc;
	if (p->uk_state == P_FREE || p->uk_state == P_ZOMBIE ||
	    p->uk_state == P_ALLOC || p->uk_state == P_EXITING ||
	    p->uk_state == P_STOPPED)
		return (0);
	if (p->uk_state == P_BLOCKED && p->uk_p_nthreads <= 1)
		return (0);
	return (1);
}


/*
 * EN: BSD-style interaction penalty: a high estcpu (CPU-bound) or a high
 * p_nice (voluntary yield) lowers the thread's effective priority;
 * interactive (low estcpu) tasks stay high.
 *
 * S424: the charge is per THREAD (t_estcpu).  It used to read uk_estcpu,
 * which is charged once per tick to the whole process: an N-thread process
 * therefore collected N times the charge of a single-threaded process at
 * the same nice (getting N times the CPU share), while all its threads
 * shared one penalty.  uk_estcpu is still maintained for /dev/ps.
 */
int
sched_interaction_penalty(struct kthread *t)
{
	struct process *p;
	int penalty;

	if (t == 0 || (p = t->t_proc) == 0)
		return (0);
	/* 4.4BSD: usrpri = PUSER + estcpu/4 + 2*nice.  estcpu (0..255)
	 * contributes 0..63; compress into a few priority levels here. */
	penalty = (int)(t->t_estcpu / 32);	/* estcpu/4 scaled to levels */
	penalty += 2 * (int)(p->p_nice > 0 ? p->p_nice : 0) / 4; /* 2*nice */
	if (penalty > 8)
		penalty = 8;
	return (penalty);
}


/*
 * S415: SMT/cache affinity score for dispatching TCB t on logical CPU cid.
 * This is a tie-breaker only - it never changes a thread's dynamic priority
 * or the preemption decision, so the BSD scheduler semantics stay intact.
 *   +3  thread last ran on this exact CPU       (hot L1/L2, no migration)
 *   +1  last ran on this physical core's SMT sibling (cheap intra-core move)
 *    0  last ran elsewhere / never ran          (cold, normal placement)
 * With no SMT (cpu_smt <= 1) the sibling case cannot occur.
 * S415：分发 TCB 时的 SMT/cache 亲和分。仅作同优先级时的裁决，不改变动态
 * 优先级或抢占语义。上次在本核跑过 +3；上次在同物理核的 SMT 兄弟上 +1；
 * 其余 0。无 SMT 时不存在兄弟情况。
 */
static int
smt_affinity_score(struct kthread *t, int cid)
{
	/*
	 * S424: t_want_cpu is where the thread last actually ran, i.e. where
	 * its L1/L2 lines still are.  Ownership (t_oncpu) is a stack mutex
	 * and is released as soon as the CPU switches away, so it can no
	 * longer stand in for affinity - this is a pure placement hint.
	 */
	int last = (t->t_want_cpu >= 0) ? t->t_want_cpu : t->t_lastcpu;

	if (last < 0 || last >= MAXCPU)
		return (0);
	if (last == cid)
		return (3);
	if (cpu_smt > 1 && smt_phys_core((int)cpus[cid].ci_hw_id) ==
	    smt_phys_core((int)cpus[last].ci_hw_id))
		return (1);
	return (0);
}


/*
 * EN: Pick the best runnable TCB.  Primary key is the DYNAMIC effective
 * priority (HIGHER = better, 0 lowest .. 19 highest).  I/O-woken, starved
 * and priority-inherited threads get boosted; CPU-bound threads stay low.
 * estcpu and SMT affinity break ties so a process with many threads cannot
 * dominate and a thread prefers the CPU (or physical core) it last used.
 *
 * S428: the candidates now come from the per-CPU run queues instead of a walk
 * over the whole TCB table: this CPU's own queue first (O(1) amortised), then
 * one stealing pass over the other queues, and only if both come up empty the
 * repair sweep costs an O(nkthread) walk to make sure nothing was lost.  The
 * normal steady state never touches another CPU's cache lines.
 */
static struct kthread *
fair_pick_next(struct kthread *me)
{
	struct kthread *t;
	int cid = cpu_id();

	(void)me;		/* the caller's TCB is never on a queue */
	if (cid < 0 || cid >= MAXCPU)
		return (0);
	if ((t = sched_rq_pick(cid)) != 0)
		return (t);
	if ((t = sched_rq_steal(cid)) != 0)
		return (t);
	sched_rq_sweep(cid);
	if ((t = sched_rq_pick(cid)) != 0)
		return (t);
	return (0);
}


/* 中文：时钟中断抢占处理：保存被中断用户线程的上下文，按进程公平选中下一线程并改写中断帧，iret 直接进入新线程 */
/* EN: Clock-tick preemption: save context, pick the next thread with process-level fairness
 * and rewrite the frame so iret enters it
 */
void
sched_tick(struct sysregs *r)
{
	struct kthread *me = cur_thread;
	struct process *mp = cur;
	struct kthread *t;
	struct sysregs *regs;
	struct process *p;
	int main_thread;

	if (cur == 0 || me == 0 || r == 0)
		return;
	/* S7.9: proof counter - this CPU was in user mode at this tick */
	if (hal_intr_from_user(r))
		sched_cpu[cpu_id()].sc_userticks++;
	/* S424: the TCB this CPU left on an earlier tick may migrate now */
	sched_release_prev();
	/*
	 * Preemption rule: user mode is always preemptable; kernel mode may
	 * be inside a critical section (t_preempt_cnt > 0) or an opted-out
	 * thread, in which case we only set the flag and defer the switch to
	 * the next safe point (return to user mode).
	 */
	if (!hal_intr_from_user(r)) {
		need_resched = 1;	/* deferred: no switch in kernel context */
		return;
	}
	if (me->t_preempt_cnt > 0 || me->t_base_ipl >= KTHREAD_NO_PREEMPT) {
		need_resched = 1;
		return;
	}

	/* save the interrupted context */
	if (me->t_tid == mp->uk_pid)
		mp->uk_regs = *r;
	else
		me->t_regs = *r;

	/* charge this tick: process CPU accounting + thread quantum/counters */
	if (mp->uk_estcpu < ESTCPU_MAX)
		mp->uk_estcpu++;		/* BSD: running process accumulates */
	sched_on_tick(me);			/* quantum + CPU-bound detection */
	/* BSD: decay once per second (100 PIT ticks), not every tick */
	if (++estcpu_tick_count >= ESTCPU_HZ) {
		estcpu_tick_count = 0;
		estcpu_decay_all();
	}

	/*
	 * Anti-starvation aging + sleep accounting.
	 *
	 * Every waiting-but-runnable thread ages upward (so a CPU-bound
	 * thread cannot sit on the same low priority forever), and every
	 * blocked thread accumulates sleep ticks - that is what makes
	 * "slept long enough to be interactive" measurable; before this,
	 * t_sleep_ticks only ever counted wakeups, not time.
	 *
	 * S424: it walks the whole TCB table and writes into live TCBs, so
	 * it now runs on alternate ticks per CPU.  At 1024 slots x 16 CPUs x
	 * 100 Hz the old version issued ~1.6 M written cache lines per
	 * second at other CPUs' live threads - pure false sharing - and the
	 * aging threshold is a wall-clock heuristic anyway.
	 */
	if ((++sched_cpu[cpu_id()].sc_tick & 1) == 0) {
		int j;

		for (j = 0; j < nkthread; j++) {
			struct kthread *o = &kthreads[j];

			if (!o->t_used || o == me)
				continue;
			if (KT_IS_RUN(o->t_state)) {
				if (o->t_starve < STARVE_THRESHOLD * 2)
					o->t_starve++;
			} else if (KT_BASE(o->t_state) == KT_BLOCK) {
				if (o->t_sleep_ticks < 0x40000000)
					o->t_sleep_ticks++;
			}
		}
	}

	/*
	 * Preemptive decision (priority scheduling): switch immediately if a
	 * strictly higher-priority thread became runnable, OR the current
	 * thread exhausted its quantum.  Need_resched from syscall exit is
	 * still honoured.  A high-priority thread need not wait for the
	 * quantum to expire -- that is the essence of preemption.
	 */
	t = fair_pick_next(me);
	{
		int me_prio = sched_effective_prio(me);
		int next_prio = (t != 0) ? sched_effective_prio(t) : PRI_LOWEST;
		int quantum_expired = (me->t_ticks >= me->t_quantum);

		/* higher-priority next preempts immediately (no wait for quantum) */
		if (t == 0 || (!quantum_expired && !need_resched &&
		               next_prio <= me_prio)) {
			/*
			 * S428/S437: fair_pick_next() returned a *claimed,
			 * KT_RUNNING* TCB (claim and unlink are one critical
			 * section now).  Keeping the current thread means
			 * releasing it through the normal leave path, not
			 * sched_rq_put_home() - the latter would enqueue a TCB
			 * that still says RUNNING and still owns this CPU.
			 * 中文：fair_pick_next() 现在返回的是已 claim、已置
			 * KT_RUNNING 的 TCB（claim 与摘链在同一临界区）。保持当前
			 * 线程时要走正常的 leave 路径；sched_rq_put_home() 会把一个
			 * 仍自称 RUNNING、仍占着本核的 TCB 直接挂回队列。
			 */
			if (t != 0)
				sched_leave(t, cpu_id());
			return;			/* keep running current thread */
		}
	}
	need_resched = 0;
	if (t == 0) {
		/* nobody else runnable: current thread keeps the CPU */
		if (me->t_tid == mp->uk_pid)
			mp->uk_regs = *r;
		else
			me->t_regs = *r;
		return;
	}
	p = t->t_proc;
	main_thread = (t->t_tid == p->uk_pid);
	regs = main_thread ? &p->uk_regs : &t->t_regs;
	/*
	 * S437: fair_pick_next() already claimed this TCB and set KT_RUNNING
	 * while unlinking it, so the scan cannot hand the same thread to a
	 * second CPU.  Nothing to claim here any more.
	 * S437：fair_pick_next() 已经在摘链时 claim 并置了 KT_RUNNING，扫描
	 * 不可能再把同一个线程交给第二个核，这里不再重复 claim。
	 */
	cur = p;
	cur_thread = t;
	cpus[cpu_id()].ci_curthread = t;
	t->t_ticks = 0;		/* S424: fresh quantum, see proc_sched() */
	/* KLT: irq0's iret does not reload CR3, so switch it here —
	 * but only when the selected thread is from another process.
	 * Same-process thread switches keep the current page table. */
	/* S421: compare with the live CR3 - proc_exit() may have switched to
	 * IdlePTD behind cur_pd's back; trusting the cache here would iret to
	 * user mode with the kernel directory still loaded (#SS err=4). */
	if (p->uk_pd != hal_address_space_current()) {
		cur_pd = p->uk_pd;
		hal_address_space_activate(cur_pd);
	} else
		cur_pd = p->uk_pd;
	hal_kernel_stack_set(t->t_stack_top);
	*r = *regs;
	/*
	 * S428: the preempted thread is still runnable (KT_RUNNING until this
	 * switch), so it has to go back on a
	 * run queue before this CPU leaves its stack - another CPU may pick it
	 * up straight away.  (The idle carrier has t_proc == 0, so it is
	 * ignored by the queue code.)
	 */
	sched_leave(me, cpu_id());
	/* S424: this CPU is about to leave me's stack - release it next entry */
	sched_cpu[cpu_id()].sc_prev = me;
	sched_cpu[cpu_id()].sc_parked = 0;
	hal_intr_user_resume(r);
	(void)atomic_fetch_add((volatile int *)&sched_switches, 1);
	sched_cpu[cpu_id()].sc_switches++;
}


/*
 * S464: join probes.  Only two increments per join incident, no printing.
 * 中文：S464：join 探针，每次进出各一次自增，不打印。
 */
unsigned	join_calls;	/* 442 entered with a live target */

unsigned	join_spurious;	/* woken while the target was still alive */


/* EN: S464: how many times a joiner had to re-block after an early wake. */
/* 中文：S464：joiner 被提前唤醒、必须重新阻塞的次数。 */
unsigned
sched_join_calls(void)
{

	return (join_calls);
}


unsigned
sched_join_spurious(void)
{

	return (join_spurious);
}
