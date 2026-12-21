/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * kthread.h - kernel-only threads (S21).
 *
 * A kernel thread is an execution carrier that never enters user mode.  It
 * has its own kernel stack and runs the scheduler's cooperative context
 * switch.  Softirq processing and page reclaim use these threads, so those
 * jobs no longer run on whatever user thread happened to call into the
 * kernel.
 * 内核线程是永不进入用户态的执行载体：它有自己的内核栈，并走调度器的
 * 协作式上下文切换；软中断与页回收在这些线程上运行，不再借用用户线程的栈。
 */
#ifndef _KTHREAD_H_
#define _KTHREAD_H_

#include "sys/platform.h"
#include "sys/smp.h"		/* MAXCPU + cpu_id() for the per-CPU curk macro */
#include <machine/kva.h>		/* S488: kernel VA windows */

/*
 * KLT pool (S407/S410/S411): the TCB table capacity is now a *runtime*
 * value, nkthread, derived from physmem by mem_plan_init() (one slot per
 * 4 MB of RAM: 32 at 128 MB, 1024 at 4 GB).  NKTHREAD_MAX is only the
 * storage/VA ceiling used for static bitmaps; the pool itself is sized at
 * boot from nkthread.
 *
 * Each slot owns a fixed 16 KB kernel stack (S411: was 8 KB) mapped in the
 * KSTACK_VA window, so the window is nkthread * 16 KB and never more than
 * NKTHREAD_MAX * 16 KB = 16 MB:
 *
 *	0xFC000000 .. 0xFD000000	1024 x 16 KB (four PDEs 0x3f0..0x3f3)
 *
 * The window moved down from 0xFF000000 because 16 MB does not fit before
 * the recursive page-table slot at 0xFFC00000.  0xFC000000 sits below the
 * kernel image at 0xFE000000 and is copied into every user page directory
 * (see user_pd_create).
 * 每个槽位 16KB 内核栈固定在 KSTACK_VA 窗口；1024 槽即 16MB（四个 PDE）。
 * 从 0xFF000000 下移是因为 16MB 塞不进 0xFFC00000 的递归页表槽之前；
 * 0xFC000000 在内核镜像 0xFE000000 之下，且会被拷进每个用户页目录。
 */
#define	NKTHREAD_MAX	1024	/* storage ceiling, not the runtime count */
extern int	nkthread;	/* runtime TCB slots, set by mem_plan_init() */


/*
 * TID namespace partition (pid may reach NPROC now):
 *   main thread    tid == pid                     (1 .. NPROC+1)
 *   extra user tid = TID_USER_BASE + pid*TID_STRIDE + n
 *   kernel thread  tid = TID_KERN_BASE + slot      (high, never a pid)
 * kthread_find()/kthread_user_find() key on tid, so ranges must not overlap.
 */
#define	TID_USER_BASE	1000
#define	TID_STRIDE	16
#define	TID_KERN_BASE	0x40000000

/*
 * TCB states.  S434 split the old single "KT_RUN" into the two facts it was
 * conflating, because every remaining scheduling bug came from a TCB that
 * claimed to be runnable while sitting on no run queue at all:
 *
 *   KT_RUNNABLE  may be scheduled, and is therefore *on exactly one run
 *                queue* (t_onrq for kernel threads, t_runq_cpu >= 0 for user
 *                threads).  Queue membership and this state are two halves
 *                of one fact: a transition that sets it must enqueue, and a
 *                transition that dequeues must leave it.
 *   KT_RUNNING   is on a CPU right now: it holds the CPU claim (t_oncpu ==
 *                that CPU) and is that CPU's cur_thread / curk.  It is on
 *                no run queue.
 *
 * KT_CRITICAL_SECTION is *not* a state of its own: it is a bit OR-ed into
 * t_state on top of KT_RUNNING.  A thread inside a spin-lock critical section
 * is still running (it owns a CPU, it is on no queue) - it just may not be
 * preempted, because the lock it holds is exactly what the next thread would
 * need.  Keeping it as a bit means "running" and "preemptable" stay two
 * independent facts, and a thread that is switched out with the bit set is a
 * bug the state itself can catch.
 *
 * The invariant "KT_RUNNABLE <-> queued" makes a ghost self-describing: a
 * KT_RUNNABLE TCB with t_runq_cpu == -1 (or a KT_BLOCK/ZOMBIE TCB still on a
 * queue) is corrupt on its face, and sched_rq_sweep() can repair it without
 * guessing.  KT_IS_RUN() is the replacement for the old "== KT_RUN" tests
 * that meant "schedulable in either sense".
 */
/* 中文：把旧的 KT_RUN 拆成两个事实：KT_RUNNABLE = 可运行且必在某条运行队列上；
 * KT_RUNNING = 正在某个 CPU 上跑（持有 t_oncpu，是该核 cur_thread/curk）。
 * KT_CRITICAL_SECTION 不是独立状态，而是叠加在 KT_RUNNING 上的一个位：处于自旋锁
 * 临界区的线程仍然是"正在运行"（占着 CPU、不在任何队列上），只是不可被抢占——
 * 它持有的锁正是下一个线程要的东西。做成位之后，"在运行"和"可抢占"是两个独立
 * 事实；带着这个位却被切走，状态本身就能暴露该错误。
 * "可运行 ⟺ 在队列上" 这条不变式让幽灵 TCB 自证其形，sweep 无需猜测即可修。
 */
#define	KT_FREE		0
#define	KT_RUNNABLE	1
#define	KT_BLOCK	2
#define	KT_ZOMBIE	3
#define	KT_RUNNING	4

/* OR-ed into t_state on top of KT_RUNNING: in a spin-lock critical section. */
#define	KT_CRITICAL_SECTION	0x10
#define	KT_STATE_MASK		0x0f	/* the base state, without flags */

/* Base state of a t_state value (strip KT_CRITICAL_SECTION and future bits). */
#define	KT_BASE(s)	((s) & KT_STATE_MASK)

/* Schedulable in either sense: waiting on a queue, or executing on a CPU. */
#define	KT_IS_RUN(s)	(KT_BASE(s) == KT_RUNNABLE || KT_BASE(s) == KT_RUNNING)
/* On a CPU (and therefore off every run queue). */
#define	KT_IS_ONCPU(s)	(KT_BASE(s) == KT_RUNNING)
/* Running inside a spin-lock critical section: not preemptable. */
#define	KT_IN_CS(s)	(((s) & KT_CRITICAL_SECTION) != 0)

/* priority scale: 0 = LOWEST, 19 = HIGHEST (20 levels) */
#define	NPRIO		20
#define	PRI_LOWEST	0
#define	PRI_IDLE	2
#define	PRI_BATCH	5		/* CPU-bound baseline (low) */
#define	PRI_NORMAL	10
#define	PRI_INTERACTIVE	14	/* interactive / I/O-bound baseline */
#define	PRI_HIGH	17
#define	PRI_HIGHEST	19

/* quantum (ticks) -- fixed base; CPU-bound threads get a longer one */
#define	QUANTUM_BASE	4
#define	QUANTUM_CPU	8
#define	QUANTUM_IO	2

/* dynamic priority tuning */
#define	PRI_BOOST_IO	6	/* boost on wake from sleep/I/O */
#define	PRI_BOOST_TICKS	3	/* S424: how long that boost lasts (ticks) */
#define	ESTCPU_MAX_T	255	/* S424: per-thread CPU charge ceiling */
#define	PRI_BOOST_STARVE	8	/* max anti-starvation boost */
#define	STARVE_THRESHOLD	40	/* ticks before anti-starvation kicks in */
#define	CPU_BOUND_THRESHOLD	3	/* consecutive CPU quanta => CPU-bound */

#define	KSTACK_VA	KVA_KSTACK	/* S411: 16 MB, 1024 x 16 KB */
#define	KTHREAD_TABLE_VA KVA_KTHREAD_TABLE	/* S410: TCB pool window */
#define	KSTACK_SIZE	16384

struct process;

/* S439: scheduler transition codes, recorded in t_last_ev by sched_note(). */
#define	SCEV_NONE	0
#define	SCEV_RUNNABLE	1	/* wake: state set to RUNNABLE */
#define	SCEV_PUT	2	/* enqueued on a CPU run queue */
#define	SCEV_PUTDUP	3	/* put skipped: already linked somewhere */
#define	SCEV_REFUSE	4	/* put withdrawn under the queue lock */
#define	SCEV_PICK	5	/* unlinked by a picker */
#define	SCEV_RUNNING	6	/* claimed and KT_RUNNING on a CPU */
#define	SCEV_LEAVE	7	/* switching away: back to RUNNABLE */
#define	SCEV_UNRUN	8	/* blocked / zombie */
#define	SCEV_DEL	9	/* sched_rq_del: taken off a run queue */

/* 作用：内核线程控制块，保存内核执行流的状态、内核栈与入口函数 */
struct kthread {
	/* t_state：t：状态 */
	int		t_state;
	/* t_tid：内核字段 t_tid（类型 int） */
	int		t_tid;
	/* t_name：t：名称字符串 */
	const char	*t_name;
	/* t_entry：函数指针：t：链表条目（内核回调） */
	void		(*t_entry)(void *);	/* kernel threads only */
	/* t_arg：t：参数 */
	void		*t_arg;
	/* t_ksp：内核字段 t_ksp（类型 unsigned） */
	unsigned long	t_ksp;		/* saved kernel esp while switched out */
	/* t_stack_top：内核字段 t_stack_top（类型 unsigned） */
	unsigned long	t_stack_top;
	/* t_stack_va：内核字段 t_stack_va（类型 void） */
	void		*t_stack_va;
	/* t_used：t：已使用标记/数量 */
	int		t_used;
	/* KLT: threads belonging to a process form a list via t_next;
	 * t_proc points back to the owning kernel process object. */
	/* process/t_proc：内核字段 process（类型 struct）；t：进程指针 */
	struct process	*t_proc;
	/* kthread/t_next：内核字段 kthread（类型 struct）；t：指向下一个节点 */
	struct kthread	*t_next;	/* next thread in proc->uk_p_threads list */
	/* kthread/t_rqnext：内核字段 kthread（类型 struct）；内核字段 t_rqnext（类型 struct） */
	struct kthread	*t_rqnext;	/* next TCB in the kernel-thread run queue */
	/* t_onrq：内核字段 t_onrq（类型 int） */
	int		t_onrq;		/* 1 if currently linked on that queue */
	/* S428: per-CPU user run queue link.  A user TCB sits on exactly one
	 * CPU's queue while it is KT_RUNNABLE; t_runq_cpu is that CPU, or -1.
	 * It is separate from t_rqnext above because kernel threads (t_proc==0)
	 * queue globally, and a TCB is only ever one of the two.  KT_RUNNING
	 * implies t_runq_cpu == -1: a running TCB is on a CPU, not a queue. */
	/* kthread/t_runq：内核字段 kthread（类型 struct）；内核字段 t_runq（类型 struct） */
	struct kthread	*t_runq;
	/* t_runq_cpu：t：runq：CPU 编号 */
	int		t_runq_cpu;
	/* Scheduling: the quantum is per-thread, fairness is per-process. */
	/* ---- scheduling: dynamic priority, quantum, workload class ---- */
	/* t_prio：内核字段 t_prio（类型 int） */
	int		t_prio;		/* base priority 0(low)..19(high) */
	/* t_curprio：内核字段 t_curprio（类型 int） */
	int		t_curprio;	/* effective priority (dynamic boosts/decay) */
	/* priority inheritance: a low-prio holder temporarily runs at a
	 * high-prio waiter's level, then restores its original priority. */
	/* t_base_prio：t：基址：prio */
	int		t_base_prio;	/* original priority before inheritance */
	/* t_inherit_prio：内核字段 t_inherit_prio（类型 int） */
	int		t_inherit_prio;	/* donated priority (0 = none) */
	/* t_blocked_on：内核字段 t_blocked_on（类型 int） */
	int		t_blocked_on;	/* tid of thread holding the wanted lock, -1 none */
	/* preemption control: >0 means in a kernel critical section; the
	 * thread cannot be preempted until it returns to zero.  User mode is
	 * always preemptable; preemption happens at safe points only. */
	/* t_preempt_cnt：t：preempt：计数 */
	int		t_preempt_cnt;
	/* t_ticks：t：时钟滴答数 */
	int		t_ticks;	/* ticks consumed in current quantum */
	/* t_quantum：内核字段 t_quantum（类型 int） */
	int		t_quantum;	/* quantum for this slice (workload-tuned) */
	/* t_sleep_ticks：t：sleep：时钟滴答数 */
	int		t_sleep_ticks;	/* ticks slept: I/O-bound detector */
	/* t_starve：内核字段 t_starve（类型 int） */
	int		t_starve;	/* ticks waiting: anti-starvation boost */
	/* S463 probe: kernel entries executed by this TCB.  The per-CPU
	 * counter says *where* the work landed; this says *who* did it, which
	 * is what names the thread that keeps re-entering the kernel instead
	 * of running in user mode. */
	/* t_syscalls：内核字段 t_syscalls（类型 unsigned） */
	unsigned	t_syscalls;
	/* t_cpu_burst：t：CPU 编号：burst */
	int		t_cpu_burst;	/* consecutive CPU ticks: CPU-bound detector */
	/* S424: remaining ticks of the "woken from a real sleep, treat as
	 * interactive" boost.  The old test was t_sleep_ticks > 0, but that
	 * counter is never cleared, so every thread that had ever blocked
	 * kept the boost forever and it stopped discriminating anything.
	 * This one decays per tick so the boost only covers the wakeup. */
	/* t_ioboost：内核字段 t_ioboost（类型 int） */
	int		t_ioboost;
	/* S424: per-thread CPU charge for the BSD interaction penalty.
	 * uk_estcpu is per process, so with it alone an 8-thread process
	 * collected 8x the charge of a single-threaded one and every thread
	 * shared the same penalty; charging the TCB makes the scheduler's
	 * unit (a thread) match its accounting unit.  uk_estcpu keeps being
	 * maintained for /dev/ps compatibility. */
	/* t_estcpu：内核字段 t_estcpu（类型 int） */
	int		t_estcpu;
	/* t_lastcpu：内核字段 t_lastcpu（类型 int） */
	int		t_lastcpu;	/* affinity: last CPU this thread ran on */
	/* S424: where the thread *prefers* to run (affinity hint only).
	 * Ownership (t_oncpu) is a kernel-stack mutex, not affinity - it is
	 * released once the CPU has switched off the stack, so an idle CPU
	 * may pick the thread up. */
	/* t_want_cpu：t：want：CPU 编号 */
	int		t_want_cpu;
	/* S413: the CPU that currently owns this TCB, -1 when unowned.  A TCB
	 * is only ever resumed by its owner, which is what stops two CPUs
	 * from running the same thread (and sharing its kernel stack). */
	/* t_oncpu：内核字段 t_oncpu（类型 int） */
	int		t_oncpu;
	/* S413: slot was released by the thread still running on it.  The
	 * slot may not be handed out again until the CPU leaves that stack. */
	/* t_reap_cpu：t：reap：CPU 编号 */
	int		t_reap_cpu;
	/* t_wchan：内核字段 t_wchan（类型 void） */
	void		*t_wchan;	/* non-NULL => blocked on this channel */
	/* kthread/t_wqnext：内核字段 kthread（类型 struct）；内核字段 t_wqnext（类型 struct） */
	struct kthread	*t_wqnext;	/* S200: next TCB on a sync wait queue */
	/* sysregs/t_regs：内核字段 sysregs（类型 struct）；内核字段 t_regs（类型 struct） */
	struct sysregs	t_regs;
	/* t_wait_pid：t：wait：进程 ID */
	int		t_wait_pid;
	/* t_wait_status：t：wait：状态 */
	unsigned	t_wait_status;
	/* t_wait_options：t：wait：选项标志 */
	int		t_wait_options;
	/* t_pipeidx：内核字段 t_pipeidx（类型 int） */
	int		t_pipeidx;
	/* t_piperw：内核字段 t_piperw（类型 int） */
	int		t_piperw;
	/* t_pipeat：内核字段 t_pipeat（类型 unsigned） */
	unsigned	t_pipeat;
	/* t_pipelen：内核字段 t_pipelen（类型 unsigned） */
	unsigned	t_pipelen;
	/* t_exitcode：内核字段 t_exitcode（类型 int） */
	int		t_exitcode;
	/* t_join_tid：内核字段 t_join_tid（类型 int） */
	int		t_join_tid;	/* thread waiting in thread_join */
	/* t_detached：内核字段 t_detached（类型 int） */
	int		t_detached;
	/* S577/gdb: thread parked because its process is stopped for ptrace;
	 * ptrace_resume() wakes only TCBs with this marker, leaving threads
	 * blocked on real waits (mutexes, pipes) asleep. */
	int		t_ptrace_stop;
	/* t_sigmask：内核字段 t_sigmask（类型 unsigned） */
	unsigned	t_sigmask;	/* thread-directed blocked mask */
	/* t_sig：t：信号编号 */
	unsigned	t_sig;		/* thread-directed pending signals */
	/* os.md mechanism 4: scheduling/IPL properties */
	/* t_base_ipl：t：基址：ipl */
	int		t_base_ipl;	/* preemption sensitivity (0..15) */
	/* t_eff_ipl：内核字段 t_eff_ipl（类型 int） */
	int		t_eff_ipl;	/* base + priority inheritance */
	/* t_preemptable：内核字段 t_preemptable（类型 int） */
	int		t_preemptable;	/* may its resources be taken over? */
	/* t_boosted：内核字段 t_boosted（类型 int） */
	int		t_boosted;	/* inheriting a higher level */
	/*
	 * S439: the last scheduler transition of this TCB.
	 *
	 * The idle-path probe can only say "this TCB is RUNNABLE and on no
	 * queue"; it cannot say *which* transition left it there, and turning
	 * on sched_trace() for a 100-round soak writes millions of lines.
	 * Recording one transition per TCB costs a handful of stores on a
	 * path that already touches the same cache line, and it survives to
	 * the dump - which is what "find it, don't guess" needs.
	 * 中文：这个 TCB 的最后一次调度迁移。空闲探针只能说出"这个 TCB 可运行且不在
	 * 任何队列上"，说不出是哪次迁移留下的；而 100 轮 soak 打开 sched_trace()
	 * 要写几百万行。每个 TCB 只记最后一次迁移，代价是几次写（本来就在同一条
	 * cache line 上），却能一直留到转储那一刻——"定位问题不要靠猜"要的就是这个。
	 */
	/* t_last_ev：t：末项：ev */
	unsigned char	t_last_ev;	/* S439: SCEV_* code */
	/* t_last_cpu：t：末项：CPU 编号 */
	signed char	t_last_cpu;
	/* t_last_st：t：末项：文件状态 */
	signed char	t_last_st;
	/* t_last_oncpu：t：末项：oncpu */
	short		t_last_oncpu;
	/* t_last_rq：t：末项：rq */
	short		t_last_rq;
	/* t_last_pad：t：末项：pad */
	short		t_last_pad;
};

/*
 * S414: "current kernel thread" is per-CPU.  The macro expands to an lvalue
 * (curk_percpu[cpu_id()]) so the existing `curk = t;` assignments keep
 * working, while two CPUs no longer share one pointer.
 * S414：当前内核线程按核分开。宏展开为左值，原有的 `curk = t;` 赋值无需改动，
 * 但两个核不再共用一个指针。
 */
extern struct kthread *curk_percpu[MAXCPU];
#define	curk		(curk_percpu[cpu_id()])
struct kthread *kthread_current(void);
/* TCB pool lives in a VA window, not in .bss (see kthread.c). */
extern struct kthread *kthreads;
void kthread_table_init(void);
void kthread_prime_stacks(void);

void	kthread_init(void);
struct kthread *kthread_spawn(const char *name, void (*entry)(void *),
	    void *arg);
struct kthread *kthread_user_spawn(struct process *p, int tid);
struct kthread *kthread_user_find(int tid);
void	kthread_user_free(struct kthread *t);
/* S413: CPU ownership of a TCB (atomic claim, see kthread.c). */
int	kthread_claim_cpu(struct kthread *t, int id);
void	kthread_release_cpu(struct kthread *t);
int	kthread_owned_by_other(struct kthread *t, int id);
void	kthread_reap(struct kthread *leaving);
int	kstack_overflowed(struct kthread *t);
void	kthread_exit(void);
void	kthread_block(void);
int	kthread_report_invisible(void);
void	kthread_dump_all(const char *why);
void	kthread_block_prepare(void);
void	kthread_block_commit(void);
void	kthread_wake(struct kthread *t);
void	kthread_poll(void);	/* run one runnable kernel thread */
void	kthread_run(void);	/* run until none are runnable */
void	kthread_print(void);
void	kthread_parallel_print(void);
int	kthread_count(void);
int	kthread_runnable(void);
unsigned kthread_selftest(void);
extern unsigned kthread_switches;

/* context switch: save current esp in *old, continue on new stack */
void	kswitch(unsigned long *old, unsigned long new);

/* interaction scoring hook provided by the process layer (usermode.c):
 * returns a penalty 0..N derived from BSD estcpu + p_nice. */
int	sched_interaction_penalty(struct kthread *t);

/* dynamic priority / workload scheduling */
void	sched_prio_init(struct kthread *t, int base);
int	sched_effective_prio(struct kthread *t);
void	sched_on_wake(struct kthread *t);	/* boost on I/O/sleep wake */
void	sched_on_block(struct kthread *t);	/* record sleep for classification */
void	sched_on_tick(struct kthread *t);	/* update cpu/starve counters */
int	sched_is_cpu_bound(struct kthread *t);
/* priority inheritance: waiter donates its priority to the lock holder */
void	prio_inherit(struct kthread *waiter, struct kthread *holder);
void	prio_restore(struct kthread *holder);
int	sched_prio_selftest(void);
/* preemption control: kernel critical sections disable preemption */
void	preempt_disable(void);
void	preempt_enable(void);	/* may schedule when count drops to 0 */
int	preempt_is_disabled(void);
/* current user thread's TCB (provided by usermode.c), or 0 if none */
struct kthread *cur_proc_kthread(void);
/*
 * Take a TCB off whatever run queue it is on (provided by usermode.c).
 * Called from the free path: a slot that is still chained into a run queue
 * gets bzeroed when it is reused, and the bzeroed t_runq pointer truncates
 * the list - every thread behind it becomes unreachable and its CPU goes
 * idle with the queue looking non-empty.
 * 中文：把 TCB 从它所在的运行队列上摘下来（由 usermode.c 提供）。释放路径必须
 * 调用：仍挂在队列上的槽位一旦被复用就会被 bzero，t_runq 清零会把链表截断，
 * 其后的所有线程都取不到，而对应 CPU 会空转。
 */
void	kthread_rq_detach(struct kthread *t);
/*
 * S434: put a *user* TCB back on a run queue (provided by usermode.c).  This
 * is the only correct way for code outside usermode.c to revive a blocked
 * user thread: it flips KT_BLOCK -> KT_RUNNABLE and links the TCB on a
 * per-CPU queue in one step.  Setting t_state by hand leaves the thread
 * runnable but invisible - the picker only walks queues - which used to be
 * repaired by the O(nkthread) sweep on some later idle CPU, i.e. "works, but
 * only after the machine goes idle".
 * 中文：把用户 TCB 放回运行队列（usermode.c 提供）。usermode.c 之外的代码要复活
 * 被阻塞的用户线程只能走这里：一步完成 KT_BLOCK -> KT_RUNNABLE 与挂链。手工改
 * t_state 会留下"可运行但不在任何队列上"的幽灵——取线程只走队列——过去靠之后
 * 某个空闲核做 O(nkthread) 的 sweep 兜底，等于"能用，但得等整机空闲"。
 */
void	sched_make_runnable(struct kthread *t);

/* os.md mechanism 4: per-thread IPL policy + priority inheritance */
void	thread_ipl_set(struct kthread *t, int base_ipl, int preemptable);
int	thread_ipl_effective(struct kthread *t);
int	thread_ipl_boost(struct kthread *t, int ipl);
void	thread_ipl_unboost(struct kthread *t);
struct kthread *kthread_find(int tid);
int	kthread_ipl_selftest(void);
extern unsigned ipl_boosts;
extern unsigned ipl_donations;

/* softirq */
#define	SOFT_RECLAIM	0
#define	SOFT_INPUT	1
#define	SOFT_NET	2
#define	SOFT_TEST	3
#define	NSOFT		4

void	softirq_init(void);
void	softint_schedule(int id);
void	softint_register(int id, void (*fn)(void));
void	softirq_print(void);
unsigned softirq_count(void);
int	softirq_selftest(void);

/* page cache reclaim hook (pagecache.c) */
int	pagecache_reclaim(unsigned n);

#endif
