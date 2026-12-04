/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * smp.h - symmetric multiprocessing support for BSD45 i386.
 *
 * Layout:
 *   - CPU 0 is the BSP (boot processor), started by stage1/stage2.
 *   - APs are started via the MP startup protocol: INIT-SIPI-SIPI to the
 *     Local APIC, with a 4K trampoline page in low physical memory.
 *   - per-CPU data is addressed through the GS segment (flat, base = &cpu0).
 *   - cross-CPU coordination uses IPI + a simple spinlock.
 */
#ifndef _SMP_H_
#define _SMP_H_

/*
 * S413: MAXCPU is the compile-time *ceiling* on CPUs, not the machine size.
 * The online count still comes from CPUID at boot, so a 2-core guest uses 2
 * of these slots and a 16-core machine uses 16.  Raising this number only
 * costs MAXCPU * (TSS + scheduler state + 16 KB AP stack); it does not change
 * the scheduling policy.
 * S413：MAXCPU 是编译期上限，不是机器规模。在线核数仍由启动时的 CPUID 决定，
 * 双核 guest 只用 2 个槽，16 核机器用 16 个。抬高这个数只多花
 * MAXCPU *（TSS + 调度状态 + 16KB AP 栈），不改变调度策略。
 */
#define	MAXCPU		16
#define	CPU_TRAMPOLINE_PA	0x7000	/* low phys page for AP trampoline */

/*
 * S413: per-CPU identity without a memory reference.
 *
 * Every CPU loads its own Task State Segment and keeps it in the task
 * register, so `str` returns a selector that is unique per CPU.  The GDT
 * layout (see machdep.c) puts CPU 0's TSS at selector 6 and CPU n at
 * 6+n, so the selector alone names the CPU.  This replaces the global
 * "current CPU id" variable an SMP kernel cannot have, and it is valid
 * even inside an interrupt handler that another CPU interrupted.
 * S413：用 TSS 选择子标识当前 CPU。每个 CPU 在任务寄存器里放自己的 TSS，
 * `str` 读回的选择子是唯一的；GDT 中 CPU0 占 6 号、CPU n 占 6+n，所以选择子
 * 就是 CPU 号。这替代了 SMP 内核不能存在的"全局当前 CPU 变量"。
 */
#define	CPU_TSS_SEL_BASE	6	/* must match GPROC0_SEL in machdep.c */

#ifndef ASSEMBLER
/*
 * S432: cpu_id() used to be a static __inline here that executed `str`
 * inline.  The instruction now lives in arch/i386/smp.c (see asmble.md:
 * no assembly outside arch/), so this header only carries the prototype.
 * The call is one `call`/`ret`; every caller in the tree is on a path that
 * already touches memory, so the extra indirection does not show up.
 * S432：cpu_id() 原先是本头文件里的 static __inline，直接内联执行 `str`。
 * 该指令现已移入 arch/i386/smp.c（asmble.md：arch/ 之外不得有汇编），
 * 本头文件只保留原型。
 */
int	cpu_id(void);
struct cpu_info {
	int		ci_id;		/* 0 = BSP */
	int		ci_active;	/* AP finished basic init */
	unsigned	ci_apicid;	/* hardware local APIC ID */
	unsigned	ci_lapic;	/* local APIC MMIO base (VA) */
	unsigned	ci_idle_tss;	/* per-CPU TSS selector */
	void		*ci_curthread;	/* currently running TCB on this CPU */
	unsigned	ci_ticks;	/* IPIs taken (was misleadingly called ticks) */
	unsigned	ci_clocks;	/* S434: clock interrupts taken on this CPU */
};

extern struct cpu_info cpus[MAXCPU];
extern int ncpu;			/* number of active CPUs */

/*
 * S412: topology discovered from CPUID (not CMOS guesses).
 *   logical  = schedulable logical processors (includes SMT siblings)
 *   cores    = physical cores
 *   smt      = logical / cores
 */
extern int cpu_logical, cpu_cores, cpu_smt, cpu_htt;
extern char cpu_vendor[13];
int	cpu_topology_detect(void);
void	cpuinfo_print(void);
/* S415: SMT placement hints (APIC-id based). */
int	smt_phys_core(int apic_id);	/* physical core of a logical CPU */
int	smt_sibling(int apic_id);	/* other logical thread, or -1 if no SMT */

/* boot / AP startup */
void	smp_init(void);		/* called by BSP after pmap+GDT ready */
void	ap_start(int id);	/* C entry point for each AP */
void	smp_start_aps(int count); /* BSP: INIT/SIPI the APs */
int	mp_detect(void);	/* parse MP table / ACPI, return #CPUs */

/* AP trampoline symbols (from ap_tramp.s) */
extern char ap_tramp_start[], ap_tramp_end[];
extern unsigned ap_gdtr[], ap_pd[], ap_stack[], ap_cpuid[];

/* local APIC */
void	lapic_init(void);
void	lapic_eoi(void);
void	smp_clock_tick(int cid);	/* S434: per-CPU clock-interrupt counter */
void	lapic_timer_init(void);
unsigned lapic_id(void);
int	lapic_in_service(int vec);	/* S440: ISR bit test */
unsigned lapic_timer_period_get(void);
void	lapic_send_ipi(int target, int vector);
#define	IPI_TLB_SHOOTDOWN	0x40
#define	IPI_RESCHEDULE		0x41
#define	IPI_STOP		0x42
#define	IPI_WAKEUP		0x43	/* S440: wake a parked CPU          */
#define	IPI_CACHE		0x44	/* S440: cache maintenance          */

/* spinlock (test-and-set) */
struct spinlock { volatile int locked; volatile int holder; };
void	spin_init(struct spinlock *lk);
void	spin_lock(struct spinlock *lk);
void	spin_unlock(struct spinlock *lk);

/*
 * S433: queued spinlock (MCS).
 *
 * A test-and-set lock has one word that every waiter writes, so the line
 * bounces between all cores and each unlock restarts the whole race.  An
 * MCS lock gives each waiter a private node on its own cache line: the
 * waiter spins on its own `qn_locked`, and unlock hands the lock straight
 * to the successor (one store) instead of opening the door for everyone
 * to charge again.  That is FIFO, so no starvation and no "just-released
 * lock gets stolen by the newest arrival" jitter.
 *
 * Cost / constraints - read before converting another lock:
 *   - a node lives from acquisition to release and belongs to one CPU, so
 *     the lock may not be taken by an interrupt that can preempt a holder
 *     on the same CPU (a plain spinlock deadlocks there too, but here it
 *     would also clobber the holder's node);
 *   - no reentrancy by default (a plain spinlock deadlocks too).  A lock
 *     with a real recursion requirement asks for it explicitly with
 *     qspin_init_rec(): the owner then re-enters by bumping ql_depth and
 *     never takes a second node.  pmap_lock does not even need that - its
 *     pmap_lock_enter/exit wrapper already absorbs the re-entry at the
 *     owner check, so the recursive path never reaches qspin_lock at all.
 *     默认不可重入（朴素锁同样死锁）。确实需要递归的锁用 qspin_init_rec()
 *     显式申请：属主重入只加 ql_depth，不取第二个节点。pmap_lock 连这个都
 *     不需要——它的 owner/depth 包装在到达 qspin_lock 之前就吸收了重入。
 *   - the critical section must not sleep, for the same node-ownership
 *     reason.  fd_lock satisfies all three: it is taken only on syscall
 *     paths, never recursively, and only scans/copies the fd array.
 *
 * S433：排队锁（MCS）。朴素自旋锁全核写同一个字，缓存行在所有核之间
 * 反复失效，且每次放锁都重开一轮争抢。MCS 让每个等待者在自己的节点上
 * 自旋，放锁时直接把锁交给后继（一次写），因而有 FIFO 公平性。
 * 代价与约束：节点从取锁活到放锁、且属于某一个核，所以不能用在中断会
 * 打断持有者的地方（朴素锁在那里也会死锁，但这里还会踩掉持有者的节点）；
 * 不支持重入；临界区不能睡眠。fd_lock 三条都满足：只在系统调用路径上取、
 * 不递归、只扫描/拷贝 fd 数组。
 */
#define	QSPIN_NODE_PER_CPU	8	/* nesting depth per CPU */
#define	QSPIN_LINE		64	/* cache line / false-sharing unit */

struct qspin_node {
	volatile int	qn_locked;	/* 1 = queued, 0 = granted to me */
	volatile int	qn_next;	/* successor node index, -1 = none */
	int		qn_cpu;		/* owning CPU (diagnostics) */
	int		qn_pad0;
	int		qn_pad[QSPIN_LINE / sizeof(int) - 4];
} __attribute__((aligned(QSPIN_LINE)));

struct qspinlock {
	volatile int	ql_tail;	/* 0 = free, else node index + 1 */
	volatile int	ql_owner;	/* CPU holding it, -1 = free */
	int		ql_node;	/* holder's node index, -1 = free */
	int		ql_depth;	/* reentrancy depth; 0/1 unless recursive */
	int		ql_flags;	/* QSPIN_RECURSIVE opt-in */
	int		ql_pad[QSPIN_LINE / sizeof(int) - 5];
} __attribute__((aligned(QSPIN_LINE)));

#define	QSPIN_RECURSIVE	0x0001		/* owner may re-enter (opt-in) */

void	qspin_init(struct qspinlock *lk);
void	qspin_init_rec(struct qspinlock *lk);	/* reentrant variant */
void	qspin_lock(struct qspinlock *lk);
void	qspin_unlock(struct qspinlock *lk);
/*
 * S444 (step 6): acquire a lock with this CPU's interrupts off and give the
 * caller the old flags back.  `cli' is local (see sys/intr.h), so this says
 * "no interrupt on *me* can take this lock while I hold it" - which is the
 * only thing cli can say.  Cross-core exclusion still comes from the lock.
 *
 * Use it for any lock an interrupt handler can also take.  The plain
 * spin_lock()/qspin_lock() deliberately do *not* disable interrupts (they
 * only stop preemption): a lock held across a long kernel path would
 * otherwise turn the CPU deaf, and the tree relies on kernel mode being
 * non-preemptable, not on interrupts being off.
 * 中文：关本核中断地取锁，并把旧标志还给调用者。`cli` 是本核的（见
 * sys/intr.h），所以这只说明"我持锁期间本核的中断拿不到这把锁"——这正是 cli
 * 唯一能表达的事，跨核互斥仍由锁本身提供。
 *
 * 中断处理程序也可能取的锁必须用它。普通 spin_lock()/qspin_lock() 故意不关
 * 中断（只关抢占）：否则一段长内核路径持锁时会把整个核变聋；本树依赖的是
 * "内核态不可抢占"，不是"中断关着"。
 */
unsigned spin_lock_irqsave(struct spinlock *lk);
void	spin_unlock_irqrestore(struct spinlock *lk, unsigned flags);
unsigned qspin_lock_irqsave(struct qspinlock *lk);
void	qspin_unlock_irqrestore(struct qspinlock *lk, unsigned flags);
void	lock_audit_print(void);		/* step-6 evidence, printed by smp_print() */
void	qspin_print(void);		/* contention statistics */
int	qspin_probe(void);		/* self-test, 0 = pass */
/*
 * S443: console line-column hint and console-lock statistics (sys/glue.c).
 * The hint lets a block of diagnostic output start on a fresh line; the stats
 * say whether a print ever had to wait, and for how long.
 * 中文：控制台行位置提示与锁统计（sys/glue.c）。提示让一段诊断输出从新行开始；
 * 统计说明某次打印是否等待过、等了多久。
 */
int	console_at_bol(void);
void	console_stats_print(void);

/*
 * S413: atomic primitives.
 *
 * The GCC __sync_* builtins expand to libatomic calls on this -march=i386
 * target ("undefined reference to __sync_fetch_and_add_4"), which the kernel
 * does not link, so they are hand-written.  S432 moved those from inline
 * assembly in this header to arch/i386/atomic.c; the instruction sequences
 * (lock cmpxchg/xadd, xchg) are 486+ features this port already relies on
 * elsewhere (CR0.WP, invlpg).
 * S413：GCC 的 __sync_* 在 -march=i386 下会变成 libatomic 调用（链接时
 * "undefined reference to __sync_fetch_and_add_4"），因此手写。S432 把原先
 * 写在本头文件里的内联汇编移到 arch/i386/atomic.c，只留函数声明。
 *
 * Every translation unit that needs atomics pulls them in through this
 * header, so the ARCH gate lives here rather than in each caller.
 * 所有需要原子的编译单元都通过本头文件获得，因此 ARCH 选择放在这里。
 */
#if defined(ARCH_i386)
#include "arch/i386/atomic.h"
#else
#error "smp.h: no atomic.h for this ARCH; add one under kernel/arch/<arch>/"
#endif

/* per-CPU current thread via GS: we store a small header at GS:0 */
struct kthread *curthread_cpu(void);

/* run queue helpers (per-CPU) */
void	smp_balance(void);	/* migrate threads from busy to idle CPU */

/* S413: per-CPU TSS.  CPU 0 reuses proc0's u-area TSS (built by init386);
 * APs get a descriptor at GPROC0_SEL + id pointing at their own TSS. */
struct i386tss;
struct i386tss *cpu_tss(int id);	/* 0 when id is out of range */
unsigned cpu_tss_sel(int id);		/* ready-to-ltr selector */
int	cpu_tss_install(int id, unsigned stack_top);

/* S413: per-CPU scheduling (implemented in kernel/sys/usermode.c) */
void	sched_percpu_init(int id, unsigned stack_top);
void	ap_sched(void);			/* AP idle/scheduler loop, no return */
void	smp_need_resched(void);		/* set this CPU's reschedule flag */
int	smp_resched_pending(void);
void	smp_resched_cpu(int id);	/* IPI one CPU to re-run the scheduler */
void	smp_wake_cpu(int id);		/* S440: leave hlt, no reschedule */
unsigned sched_cpu_switches(int id);	/* diagnostics: switches on CPU id */
unsigned sched_cpu_userticks(int id);	/* S7.9: ticks taken in user mode */
unsigned sched_cpu_syscalls(int id);	/* S463: kernel entries on this CPU */
unsigned sched_join_calls(void);	/* S464: blocking joins entered */
unsigned sched_join_spurious(void);	/* S464: joins woken before the exit */

/*
 * S413: big kernel lock.  User code runs on all CPUs in parallel, but the
 * kernel (proc table, VFS, pipes, address spaces) is not yet fine-grained
 * locked, so syscalls and page faults serialize on one lock - the same
 * contract Linux 2.0 used.  It is dropped whenever the CPU leaves kernel
 * code (blocks or returns to user mode) so a sleeping syscall cannot stall
 * the other CPUs.
 */
void	smp_bkl_enter(void);
void	smp_bkl_exit(void);
void	smp_bkl_drop(void);		/* release before a context switch */
int	smp_bkl_held(void);
void	smp_bkl_init(void);		/* S446: queued lock, call at boot */
/* S448: selectable BKL implementation (0 = naive spin, 1 = sleeping mutex) */
void	bkl_set_type(int t);
int	bkl_get_type(void);
void	bkl_stats_print(void);

/* S200: synchronization + IPI helpers */
extern int smp_enabled;
/*
 * S413: second switch, on top of smp_enabled.  smpon brings the APs up
 * (per-CPU TSS, scheduler state, IPI path) but leaves them idle; this flag
 * lets the APs dispatch user threads too.  It is a separate switch because
 * kernel-thread-side work is still BSP-only and because a crash here is
 * localised to user scheduling.
 */
extern int smp_user_dispatch;
int	smp_enable(void);		/* runtime opt-in: map APIC, start APs */
void	smp_tlb_shootdown(unsigned va);
void	smp_tlb_shootdown_all(void);	/* S7.9.5: whole address space */
void	smp_reschedule(void);
void	smp_handle_ipi(int vector);
void	smp_print(void);
/* S441: kernel-mode parallelism evidence (see sys/usermode.c) */
int	kern_concurrent_now(void);
int	kern_concurrent_peak(void);
void	kern_concurrency_print(void);
/* S441a: mark this CPU as inside/outside a kernel entry (idempotent) */
void	kern_enter(void);
void	kern_leave(void);
int	ipi_selftest(void);
#endif /* !ASSEMBLER */

#endif /* !_SMP_H_ */
