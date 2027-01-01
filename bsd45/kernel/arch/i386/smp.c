/*
 * smp.c - i386 SMP support: per-CPU state, spinlocks, Local APIC, MP detection.
 *
 * This is phase 1 of SMP: the data structures and low-level primitives.
 * AP startup (INIT/SIPI trampoline) and per-CPU scheduling follow once this
 * layer is stable.
 */
#include <sys/param.h>
#include <sys/systm.h>

#include <machine/pcb.h>	/* S413: struct i386tss for the per-CPU TSS */

#include "sys/smp.h"
#include "sys/intr.h"		/* S440: per-CPU interrupt context */
#include "sys/ipi.h"		/* S440: request/ack layer */
#include "sys/acpi.h"		/* S440: MADT facts */
#include "sys/intr_route.h"	/* S440: routing layer */
extern const char *clock_source_name(void);
#include "sys/platform.h"
#include "thread/kthread.h"
#include "arch/i386/io.h"

extern void pmap_map(unsigned virt, unsigned start, unsigned end, int prot);
#define	VM_PROT_READ	0x1
#define	VM_PROT_WRITE	0x2
#define	LAPIC_VA	0xFEA00000u	/* free 4KB window: FE8 buf, FE9 pagecache */

/* EN: CPUID helper is used for topology; CMOS guesses were removed (S412). */

struct cpu_info cpus[MAXCPU];
int ncpu = 1;			/* BSP is CPU 0; grows as APs come up */
static int ap_tramp_installed = 0;	/* set once trampoline is copied+patched */

/*
 * S432: cpu_id() moved here from sys/smp.h, where it was a static __inline
 * that executed `str` directly.  asmble.md forbids assembly outside arch/,
 * so the instruction now lives in the i386 tree and the generic header only
 * declares the function.  Callers are unchanged.
 *
 * `str` has a 16-bit destination, so the upper half of the register GCC
 * picks is undefined afterwards.  Mask explicitly: relying on the compiler
 * to zero-extend gave an AP a garbage CPU id now and then (it then wrote the
 * BSP's TSS esp0 and both CPUs shared a kernel stack).
 * S432：cpu_id() 从 sys/smp.h 移到本文件（原先是内联 `str`）。asmble.md 禁止
 * arch/ 之外出现汇编，因此指令归 i386 目录，通用头只留声明，调用点不变。
 * `str` 是 16 位目标，寄存器高 16 位未定义，必须显式掩码；否则偶尔会算出
 * 垃圾 CPU 号（曾导致 AP 改写 BSP 的 TSS esp0，两核共用栈）。
 */
int
cpu_id(void)
{
	unsigned short sel = 0;

	/* S563: STR is r/m16; "=a" on an unsigned short makes gcc emit
	 * "str %ax".  With an int variable it emitted "str %eax" and gas
	 * 1.38 (word-register-only table entry) rejected the operands. */
	__asm __volatile("str %0" : "=a" (sel));
	sel &= 0xffffu;
	sel >>= 3;
	if (sel < CPU_TSS_SEL_BASE || sel >= CPU_TSS_SEL_BASE + MAXCPU)
		return (0);
	return ((int)(sel - CPU_TSS_SEL_BASE));
}

/* S412: IPI gates.  setidt() lives in machdep.c (K&R definition). */
extern void setidt(int idx, void *func, int typ, int dpl);
extern void smp_ipi_tlb(void), smp_ipi_resched(void), smp_ipi_stop(void);
extern void smp_ipi_wakeup(void), smp_ipi_cache(void);
extern void intr_route_probe_stub(void);	/* S440: routed-GSI probe */
static int smp_idt_done;

/*
 * S440: local interrupt masking, the arch half of sys/intr.h.
 *
 * `cli' masks this CPU only.  Everything in the tree that used to be
 * protected by "splhigh()" reasoning has to be re-read as "my core will not
 * be interrupted"; other cores keep running the same code.  Naming the
 * helpers `intr_local_*' is the cheapest way to keep that distinction in
 * front of the reader at every call site.
 * 中文：本核关中断。`cli` 只屏蔽本核，过去靠 splhigh() 推理保护的东西现在只能
 * 读成"我这个核不会被打断"，别的核照跑。用 intr_local_* 命名就是为了让每个
 * 调用点都看见这个区别。
 */
unsigned
intr_local_disable(void)
{
	unsigned flags;

	__asm __volatile("pushfl; popl %0; cli" : "=r" (flags) : : "memory");
	intr_ctx[cpu_id()].ic_cli++;
	return (flags);
}

void
intr_local_restore(unsigned flags)
{

	if (flags & 0x200)
		__asm __volatile("sti" : : : "memory");
}

/* EN: ESP of the caller - the stack an interrupt entry landed on (S440). */
unsigned
intr_local_sp(void)
{
	unsigned sp;

	__asm __volatile("movl %%esp, %0" : "=r" (sp));
	return (sp);
}

static void
smp_idt_init(void)
{

	if (smp_idt_done)
		return;
	setidt(IPI_TLB_SHOOTDOWN, (void *)smp_ipi_tlb, 14, 0);
	setidt(IPI_RESCHEDULE, (void *)smp_ipi_resched, 14, 0);
	setidt(IPI_STOP, (void *)smp_ipi_stop, 14, 0);
	setidt(IPI_WAKEUP, (void *)smp_ipi_wakeup, 14, 0);
	setidt(IPI_CACHE, (void *)smp_ipi_cache, 14, 0);
	/* S440: the vector a routed GSI is delivered on (see intr_route.c). */
	setidt(INTR_PROBE_VECTOR, (void *)intr_route_probe_stub, 14, 0);
	smp_idt_done = 1;
}

/*
 * S412: AP stacks and the embedded raw trampoline.  The trampoline is
 * linked at physical 0x7000 (not at KERNBASE+...), because an AP starts in
 * real mode where absolute addresses are physical.  build_kernel.ps1 emits
 * ap_tramp_bin[]; the data block lives at offset 0x300 in that blob.
 */
#define	AP_TRAMP_DATA_OFF	0x300
#define	AP_TRAMP_GDTR		0x300	/* limit16 + base32 */
#define	AP_TRAMP_PD		0x306
#define	AP_TRAMP_STACK		0x30a
#define	AP_TRAMP_CPUID		0x30e
#define	AP_TRAMP_ENTRY		0x312
#define	AP_TRAMP_WIN		0xFEB00000u	/* writable alias of phys 0x7000 */

extern const unsigned char ap_tramp_bin[];
extern const unsigned int ap_tramp_bin_len;
extern int IdlePTD;
extern void npx_init(void);	/* fninit: reset the x87 unit on this CPU */

/* 8 CPUs x 16 KB, in .bss (VA is valid in every page directory). */
static unsigned char ap_stacks[MAXCPU][16384] __attribute__((aligned(16)));

/*
 * S413: one TSS per CPU.
 *
 * CPU 0's TSS has always lived at the start of proc0's u-area (that is what
 * the GPROC0_SEL descriptor points at, and what init386 fills in), so it is
 * registered here rather than duplicated.  An AP gets its own TSS in this
 * file, installed into GDT slot GPROC0_SEL + id before its first ltr.  The
 * hardware requires every CPU to have a TSS because that is where esp0 for
 * ring-3 -> ring-0 transitions comes from; sharing one TSS between CPUs means
 * an AP's syscall lands on the BSP's kernel stack.
 * S413：每个 CPU 一个 TSS。CPU0 的 TSS 一直在 proc0 u 区的开头（GPROC0_SEL
 * 描述符指向那里，init386 填的就是它），所以这里只登记不复制；AP 用自己的
 * TSS，在第一次 ltr 之前装进 GDT 的 GPROC0_SEL+id 槽。硬件要求每个 CPU 都有
 * TSS——ring3 进 ring0 的 esp0 就来自它；多核共用一个 TSS 会让 AP 的系统调用
 * 落在 BSP 的内核栈上。
 */
static struct i386tss	ap_tss[MAXCPU] __attribute__((aligned(16)));
static struct i386tss	*tss_slot[MAXCPU];

extern struct user *proc0paddr;
extern void smp_gdt_set_tss(int id, struct i386tss *t);

struct i386tss *
cpu_tss(int id)
{

	if (id < 0 || id >= MAXCPU)
		return (0);
	if (tss_slot[id] == 0 && id == 0 && proc0paddr != 0) {
		/*
		 * pcb (and pcb_tss, its first member) starts at offset 0 of
		 * struct user, which is why GPROC0_SEL's descriptor base is
		 * kstack.  Registered lazily so it works no matter whether
		 * SMP was enabled at boot.
		 */
		tss_slot[0] = (struct i386tss *)proc0paddr;
	}
	return (tss_slot[id]);
}

unsigned
cpu_tss_sel(int id)
{

	if (id < 0 || id >= MAXCPU)
		id = 0;
	return (((unsigned)(CPU_TSS_SEL_BASE + id)) << 3);
}

/*
 * EN: Give CPU `id` its own TSS pointing at `stack_top` and make the CPU load
 * it.  Called from ap_start() after the kernel GDT is in place.
 */
int
cpu_tss_install(int id, unsigned stack_top)
{
	struct i386tss *t;
	unsigned sel;

	if (id <= 0 || id >= MAXCPU)
		return (-1);
	t = &ap_tss[id];
	{
		char *p = (char *)t;
		int n = (int)sizeof(*t);

		while (n-- > 0)
			*p++ = 0;
	}
	t->tss_ss0 = 0x10;			/* kernel data selector */
	t->tss_esp0 = (int)stack_top;
	tss_slot[id] = t;

	smp_gdt_set_tss(id, t);
	sel = cpu_tss_sel(id);
	__asm __volatile("ltr %0" : : "r" ((unsigned short)sel));
	return (0);
}

extern unsigned vfs_page_alloc(void);

/* Kernel GDT/IDT pseudo-descriptors, loaded by every AP after paging. */
/* 作用：打包的 GDTR/LDTR 寄存器值，供 lgdt/lidt 指令直接加载 */
struct gdtr_pack {
	/* limit：界限/上限 */
	unsigned short	limit;
	/* base：基址 */
	unsigned	base;
} __attribute__((packed));
extern struct gdtr_pack r_gdt, r_idt;
extern void lgdt(void *), lidt(void *);

/*
 * S412: AP page directory.
 *
 * IdlePTD's low identity map is not usable here: its PTEs are read-only and
 * pmap_pte() cannot reach them, so an AP that enables paging at 0x7000
 * triple-faults.  Build a private AP page directory with a writable
 * 0..4 MB identity map plus copies of the kernel windows, and point the
 * trampoline at it.  All APs share it (they run kernel code only).
 */
#define	AP_PD_WIN	0xFEB01000u
#define	AP_PT_WIN	0xFEB02000u
static unsigned ap_pd_pa;

static void
ap_pd_setup(void)
{
	unsigned *kpd = (unsigned *)((unsigned)KERNBASE + (unsigned)IdlePTD);
	unsigned *pd, *pt, pt_pa;
	int i;

	ap_pd_pa = vfs_page_alloc();
	pt_pa = vfs_page_alloc();
	pmap_map(AP_PD_WIN, ap_pd_pa, ap_pd_pa + 0x1000,
	    VM_PROT_READ | VM_PROT_WRITE);
	pmap_map(AP_PT_WIN, pt_pa, pt_pa + 0x1000,
	    VM_PROT_READ | VM_PROT_WRITE);
	pd = (unsigned *)AP_PD_WIN;
	pt = (unsigned *)AP_PT_WIN;
	for (i = 0; i < 1024; i++) {
		pd[i] = 0;
		pt[i] = ((unsigned)i << 12) | 0x003;	/* V|RW, supervisor */
	}
	pd[0] = pt_pa | 0x003;
	/* Kernel windows: proc table, stacks, image, CD, caches, tables. */
	for (i = 0x3ea; i < 1024; i++)
		pd[i] = kpd[i];
	/* Its own recursive PTmap (PDRPDROFF = 0x3f7), not IdlePTD's. */
	pd[0x3f7] = ap_pd_pa | 0x003;
	printf("smp: AP page dir %x (low PT %x), tramp win %x\n",
	    ap_pd_pa, pt_pa, AP_TRAMP_WIN);
}


/* S412: topology from CPUID, never from CMOS guesses. */
int	cpu_logical = 1;
int	cpu_cores = 1;
int	cpu_smt = 1;
int	cpu_htt = 0;
char	cpu_vendor[13];

/*
 * Execute CPUID with an explicit subleaf.  EBX is a fixed register on i386,
 * so it must be listed as an output; the kernel is built -fno-pic, which
 * makes that legal.
 */
static void
cpuid(unsigned leaf, unsigned sub, unsigned *a, unsigned *b, unsigned *c,
    unsigned *d)
{
	extern void hal_cpuid(unsigned, unsigned, unsigned *, unsigned *,
	    unsigned *, unsigned *);

	/* S563: the instruction itself is in system.asm; see hal_cpuid(). */
	hal_cpuid(leaf, sub, a, b, c, d);
}

/*
 * S412: CPUID topology.
 *
 * Leaf 1 gives the logical processor count (EBX[23:16]) and the HTT feature
 * bit (EDX[28]).  Leaf 0xB (or 0x1F on newer parts) describes the topology
 * levels: subleaf 0 is the SMT level (type 1), subleaf 1 the core level
 * (type 2), and EBX[15:0] is the number of logical processors at that level.
 * If leaf 0xB is absent we fall back to leaf 4's "cores-1" field.
 */
int
cpu_topology_detect(void)
{
	unsigned maxleaf, a, b, c, d, smt, logical, cores;

	cpuid(0, 0, &maxleaf, &b, &c, &d);
	cpu_vendor[0] = (char)(b & 0xff);
	cpu_vendor[1] = (char)((b >> 8) & 0xff);
	cpu_vendor[2] = (char)((b >> 16) & 0xff);
	cpu_vendor[3] = (char)((b >> 24) & 0xff);
	cpu_vendor[4] = (char)(d & 0xff);
	cpu_vendor[5] = (char)((d >> 8) & 0xff);
	cpu_vendor[6] = (char)((d >> 16) & 0xff);
	cpu_vendor[7] = (char)((d >> 24) & 0xff);
	cpu_vendor[8] = (char)(c & 0xff);
	cpu_vendor[9] = (char)((c >> 8) & 0xff);
	cpu_vendor[10] = (char)((c >> 16) & 0xff);
	cpu_vendor[11] = (char)((c >> 24) & 0xff);
	cpu_vendor[12] = 0;

	cpuid(1, 0, &a, &b, &c, &d);
	cpu_htt = (int)((d >> 28) & 1);
	logical = (b >> 16) & 0xff;
	if (logical == 0)
		logical = 1;

	smt = 1;
	cores = logical;
	if (maxleaf >= 0x0b) {
		unsigned a0, b0, c0, d0, a1, b1, c1, d1;

		cpuid(0x0b, 0, &a0, &b0, &c0, &d0);
		cpuid(0x0b, 1, &a1, &b1, &c1, &d1);
		if (((c0 >> 8) & 0xff) == 1 && (b0 & 0xffff) != 0) {
			smt = b0 & 0xffff;
			if (((c1 >> 8) & 0xff) == 2 && (b1 & 0xffff) != 0)
				logical = b1 & 0xffff;
			cores = (smt != 0) ? logical / smt : logical;
		}
	} else if (maxleaf >= 4) {
		/* No topology leaf: leaf 4 EAX[31:26] = cores - 1. */
		cpuid(4, 0, &a, &b, &c, &d);
		cores = ((a >> 26) & 0x3f) + 1;
		if (cores > logical)
			cores = logical;
	}

	if (cores < 1)
		cores = 1;
	if (logical < cores)
		logical = cores;
	smt = logical / cores;
	if (smt < 1)
		smt = 1;
	cpu_logical = (int)logical;
	cpu_cores = (int)cores;
	cpu_smt = (int)smt;
	return (cpu_logical);
}

/*
 * S415: SMT topology helpers.  AP IDs are handed out consecutively, and
 * cpu_smt is the number of logical processors sharing one physical core
 * (from CPUID leaf 0xB/0x1F, detected above).  With that, the physical core
 * number is simply apic_id / cpu_smt and the sibling thread of a CPU is the
 * other slot in the same group.  These are placement hints only: the
 * scheduler still claims a TCB with an atomic op, so two CPUs can never end
 * up running the same thread even if a hint is stale.
 *
 * S415：SMT 拓扑辅助。APIC ID 连续分配，cpu_smt 是共享一个物理核的逻辑
 * 处理器数（由 CPUID leaf 0xB/0x1F 检测）。于是物理核号 = apic_id/cpu_smt，
 * 同核兄弟是同组里的另一个槽位。这些只是放置提示：线程仍用原子操作认领，
 * 所以即使提示过期，也不会有两个核跑同一线程。
 */
int
smt_phys_core(int apic_id)
{

	if (cpu_smt <= 1)
		return (apic_id);	/* no SMT: every logical CPU is its own core */
	return (apic_id / cpu_smt);
}

int
smt_sibling(int apic_id)
{

	if (cpu_smt <= 1)
		return (-1);		/* no sibling without SMT */
	return ((apic_id / cpu_smt) * cpu_smt +
	    ((apic_id + 1) % cpu_smt));
}

void
cpuinfo_print(void)
{
	unsigned a, b, c, d, family, model, step;

	cpu_topology_detect();
	cpuid(1, 0, &a, &b, &c, &d);
	step = a & 0xf;
	model = (a >> 4) & 0xf;
	family = (a >> 8) & 0xf;
	if (family == 0xf)
		family += (a >> 20) & 0xff;
	if (family == 0x6 || family == 0xf)
		model += ((a >> 16) & 0xf) << 4;
	printf("cpu: vendor %s family %d model %d step %d\n",
	    cpu_vendor[0] ? cpu_vendor : "unknown", (int)family, (int)model,
	    (int)step);
	printf("cpu: logical %d, cores %d, smt %d, htt %d\n",
	    cpu_logical, cpu_cores, cpu_smt, cpu_htt);
	printf("cpu: apic id %d, maxcpu %d\n", (int)lapic_id(), MAXCPU);
}


/*
 * S200: SMP master switch.  The kernel is validated as single-CPU by 17 test
 * suites; bringing APs online changes timing and touches shared page tables.
 * Default 0 keeps every existing test byte-for-byte stable.  Set to 1 (via
 * the 'smpon' monitor command, or SMP_ENABLE at build time) to run the full
 * MP startup protocol.  A conservative boot always completes on the BSP.
 */
#ifndef SMP_ENABLE
#define SMP_ENABLE 0
#endif
int smp_enabled = SMP_ENABLE;

/* S200: IPI/TLB-shootdown statistics (observable via the 'smpinfo' command). */
unsigned ipi_tlb_shootdowns;
unsigned ipi_reschedules;
unsigned smp_tlb_flushes;
unsigned ipi_unknown;		/* S440: IPI vectors with no action bound */

/* Local APIC default MMIO physical base; remapped via MSR if needed. */
#define	LAPIC_PA	0xFEE00000u
static unsigned lapic_va = 0;	/* 0 until lapic_init maps it */

/* Local APIC register offsets */
#define	LAPIC_ID	0x20
#define	LAPIC_VER	0x30
#define	LAPIC_TPR	0x80
#define	LAPIC_EOI	0xB0
#define	LAPIC_LDR	0xD0
#define	LAPIC_DFR	0xE0
#define	LAPIC_SPIV	0xF0
#define	LAPIC_ICR_LO	0x300
#define	LAPIC_ICR_HI	0x310
#define	LAPIC_LVT_TIMER	0x320
#define	LAPIC_TIMER_INIT	0x380
#define	LAPIC_TIMER_CUR	0x390
#define	LAPIC_TIMER_DIV	0x3E0

/*
 * S434: LAPIC timer period (INIT count) for one scheduler tick, measured on
 * the BSP against the PIT because the local APIC bus clock is not
 * discoverable.  0 means "not calibrated yet" - the APs then keep their
 * timer masked rather than ticking at an unknown rate.
 */
static unsigned lapic_timer_period;

extern unsigned clock_get_ticks(void);

/* PIT channel 0, used only as a calibration time base (see below). */
#define	PIT_CAL_CH0	0x40
#define	PIT_CAL_CMD	0x43
#define	PIT_CAL_FREQ	1193182

static inline unsigned
lapic_read(unsigned off)
{

	return (lapic_va ? *(volatile unsigned *)(lapic_va + off) : 0);
}

static inline void
lapic_write(unsigned off, unsigned val)
{

	if (lapic_va)
		*(volatile unsigned *)(lapic_va + off) = val;
}

/* EN: Spinlock init. */
void
spin_init(struct spinlock *lk)
{

	if (lk != 0) {
		lk->locked = 0;
		lk->holder = -1;
	}
}

/*
 * S444 (step 6): the lock audit.
 *
 * Step 5 of the interrupt work established that `cli' masks only the calling
 * CPU; the remaining question was whether any lock is taken from an interrupt
 * handler while a thread on the same CPU holds it.  Nothing in the tree
 * enforced that, and reasoning about it by inspection is exactly the kind of
 * guess that §6.2.19 was written to stop (a lock lived through five "obviously
 * safe" reviews and still deadlocked).  So count it instead:
 *
 *   isr-takes  an interrupt handler acquired a lock.  Not a bug by itself -
 *              it is the fact the audit is looking for, and it tells the next
 *              driver author which locks must use the _irqsave form;
 *   isr-self   ... and this CPU already held it, which is a deadlock, not a
 *              statistic.  Printed once; the machine is about to wedge.
 *
 * The check is two loads (per-CPU ic_in, one counter) on a path that already
 * does an atomic exchange, so it stays on in normal builds.
 * 中文：第 6 步的锁审计。中断改造第 5 步已经确认 `cli` 只屏蔽调用核；剩下的
 * 问题是"有没有哪把锁会在中断处理程序里被取，而同核的线程正持有它"。这件事
 * 代码里从来没有约束，靠读代码推理正是 §6.2.19 要求停止的猜测（有一把锁经过
 * 五轮"显然安全"的复查仍然死锁）。所以改成计数：
 *
 *   isr-takes  中断处理程序取了一把锁。它本身不是 bug——这正是审计要找的事实，
 *              并且告诉下一个写驱动的人哪些锁必须用 _irqsave 形式；
 *   isr-self   ……而且本核已经持有它，那就是死锁，不是统计。只打印一次，机器
 *              马上就要卡死。
 *
 * 这个检查是两次读（每核 ic_in 和一个计数器），而这条路径本来就有一次原子
 * 交换，所以常规构建里保持常开。
 */
static volatile int lk_isr_takes;
static volatile int lk_isr_deadlock;
static volatile int lk_isr_reported;

static void
lock_audit_note(const void *addr, int self_held)
{

	if (!intr_in_interrupt())
		return;
	lk_isr_takes++;
	if (self_held) {
		lk_isr_deadlock++;
		if (!lk_isr_reported) {
			lk_isr_reported = 1;
			printf("lock: cpu %d takes %p in an interrupt and "
			    "already holds it - deadlock\n", cpu_id(), addr);
		}
	}
}

void
lock_audit_print(void)
{

	printf("lock: isr-takes %d isr-self %d\n", lk_isr_takes,
	    lk_isr_deadlock);
}

/* EN: Acquire a spinlock with a pause loop. */
void
spin_lock(struct spinlock *lk)
{
	extern void kdbprintf(const char *, ...);
	int prev;
	unsigned spins = 0;
	static volatile int spin_stuck;	/* probe: report a wedged lock once */
	static volatile int spin_self_reported;

	if (lk == 0)
		return;
	lock_audit_note(lk, lk->locked != 0 && lk->holder == cpu_id());
	for (;;) {
		if (lk->locked != 0 && lk->holder == cpu_id() &&
		    !spin_self_reported) {
			spin_self_reported = 1;
			kdbprintf("spin: SELF-DEADLOCK lock %x cpu %d ra %x\n",
			    (unsigned)lk, cpu_id(),
			    (unsigned)__builtin_return_address(0));
		}
		prev = 0;
		__asm __volatile("xchgl %0,%1"
		    : "=r" (prev) : "m" (lk->locked), "0" (1) : "memory");
		if (prev == 0) {
			preempt_disable();	/* hold lock => no preemption */
			lk->holder = cpu_id();
			return;			/* acquired */
		}
		/*
		 * PROBE (temporary): a lock that is never released wedges every
		 * CPU that needs it - with interrupts off, so the machine goes
		 * silent and nothing gets logged.  Say who holds it instead of
		 * spinning forever in the dark.  The counter is per call, so a
		 * normal contended lock never reaches it.
		 * 探针：永不释放的锁会把每个需要它的核卡死（且关中断），整机静默、
		 * 什么日志都没有。这里把持有者打出来，而不是在黑暗里无限自旋。
		 */
		if (++spins == 200000000) {
			/*
			 * Never print twice: if the wedged lock *is* the console
			 * lock, the printf below would recurse into this same
			 * loop, and a second print would recurse again forever.
			 * The flag is set before the call so the inner entry
			 * spins instead of recursing.
			 */
			if (!spin_stuck) {
				spin_stuck = 1;
				printf("spin: lock %p stuck, held by cpu %d, "
				    "cpu %d waiting\n", lk, lk->holder, cpu_id());
			}
			spins = 0;
		}
		__asm __volatile("nop");	/* spin hint: QEMU TCG */
	}
}

/* EN: Release a spinlock. */
void
spin_unlock(struct spinlock *lk)
{

	if (lk != 0) {
		lk->holder = -1;
		lk->locked = 0;
		preempt_enable();	/* released lock => preemption allowed */
	}
}

/*
 * S444: the interrupt-safe pair for a test-and-set lock.  The flags come from
 * intr_local_disable(), so nesting restores correctly: an inner save sees
 * IF=0 and its restore leaves interrupts off, as the outer holder wants.
 * 中文：test-and-set 锁的中断安全成对接口。标志来自 intr_local_disable()，
 * 所以嵌套恢复是正确的：内层保存时 IF 已是 0，它的恢复不会开中断，正是外层
 * 持有者要的。
 */
unsigned
spin_lock_irqsave(struct spinlock *lk)
{
	unsigned f = intr_local_disable();

	spin_lock(lk);
	return (f);
}

void
spin_unlock_irqrestore(struct spinlock *lk, unsigned flags)
{

	spin_unlock(lk);
	intr_local_restore(flags);
}

/* ---------------------------------------------------------- S433: MCS lock */

/*
 * EN: Queued (MCS) spinlock - see sys/smp.h for the rationale and for the
 * three rules a lock must satisfy before it can be converted.
 * 中文：排队锁（MCS）。设计理由与"能换成 MCS 的三条前提"见 sys/smp.h。
 */
#define	QSPIN_MAXNODE	(MAXCPU * QSPIN_NODE_PER_CPU)

/*
 * One node per (CPU, nesting level).  The array is cache-line aligned and
 * every element is exactly one line, so the 8 cores spin on 8 different
 * lines instead of trading one line back and forth.
 * 每个 (核, 嵌套层) 一个节点；数组按缓存行对齐、每个元素正好一行，
 * 于是 8 个核各自在自己的行上自旋，而不是互相抢同一行。
 */
static struct qspin_node qspin_nodes[QSPIN_MAXNODE];
static volatile int qspin_used[MAXCPU];	/* per-CPU bitmask of busy nodes */

static unsigned qs_acquire;	/* qspin_lock() calls            */
static unsigned qs_contended;	/* calls that had to queue       */
static unsigned qs_handoff;	/* unlocks that handed off       */
static unsigned qs_waitsucc;	/* unlock waited for a linker    */
static unsigned qs_spins;	/* total pause iterations        */
static unsigned qs_nofree;	/* node pool exhausted (bug)     */
static unsigned qs_migrated;	/* unlocked on another CPU       */
/* S463 probe: per-lock contention attribution (see qspin_lock). */
static const void *qs_hot_lk[16];
static unsigned qs_hot_n[16];

/* EN: Allocate a node for this CPU; -1 when all nesting slots are busy. */
static int
qspin_node_get(int cpu)
{
	int old, new, i;

	for (;;) {
		old = qspin_used[cpu];
		for (i = 0; i < QSPIN_NODE_PER_CPU; i++)
			if ((old & (1 << i)) == 0)
				break;
		if (i == QSPIN_NODE_PER_CPU)
			return (-1);
		new = old | (1 << i);
		if (atomic_cmpxchg(&qspin_used[cpu], old, new) == old) {
			qspin_nodes[cpu * QSPIN_NODE_PER_CPU + i].qn_cpu = cpu;
			return (cpu * QSPIN_NODE_PER_CPU + i);
		}
	}
}

/* EN: Give the node back to its CPU's pool. */
static void
qspin_node_put(int idx)
{
	int cpu = idx / QSPIN_NODE_PER_CPU;
	int bit = 1 << (idx % QSPIN_NODE_PER_CPU);
	int old;

	for (;;) {
		old = qspin_used[cpu];
		if ((old & bit) == 0)
			return;		/* already free: double unlock */
		if (atomic_cmpxchg(&qspin_used[cpu], old, old & ~bit) == old)
			return;
	}
}

void
qspin_init(struct qspinlock *lk)
{

	if (lk != 0) {
		lk->ql_tail = 0;
		lk->ql_owner = -1;
		lk->ql_node = -1;
		lk->ql_depth = 0;
		lk->ql_flags = 0;
	}
}

/*
 * EN: Reentrant variant.  Opt-in because recursion is usually a bug: a lock
 * that silently lets its owner re-enter can hide a half-updated structure.
 * A lock that genuinely needs it (a helper that may be reached from inside
 * its own critical section) says so here, and the re-entry then costs one
 * depth bump instead of a node and a self-deadlock.
 * 中文：可重入变体。递归通常是 bug，所以做成显式申请：悄悄放行的锁会掩盖
 * "结构只更新了一半"这类错误。确实需要递归的锁在这里声明，重入只加一层
 * 深度，既不占节点也不会自锁。
 */
void
qspin_init_rec(struct qspinlock *lk)
{

	qspin_init(lk);
	if (lk != 0)
		lk->ql_flags = QSPIN_RECURSIVE;
}

void
qspin_lock(struct qspinlock *lk)
{
	struct qspin_node *n;
	unsigned spins = 0;
	int me, idx, prev;
	static volatile int qs_stuck;	/* probe: report a wedged lock once */

	if (lk == 0)
		return;
	me = cpu_id();
	lock_audit_note(lk, (lk->ql_flags & QSPIN_RECURSIVE) != 0 &&
	    lk->ql_owner == me && lk->ql_depth > 0);
	/*
	 * Reentrant lock already owned by this CPU: bump the depth and return.
	 * No node, no preempt_disable() - the matching unlock returns here
	 * too, so the preemption count stays balanced.
	 * 可重入锁且属主就是本核：只加深度返回。不取节点，也不动抢占计数——
	 * 配对的 unlock 同样在此返回，计数保持平衡。
	 */
	if (lk->ql_flags & QSPIN_RECURSIVE) {
		if (lk->ql_owner == me && lk->ql_depth > 0) {
			lk->ql_depth++;
			return;
		}
	}
	/*
	 * Preemption goes off before the node is published.  The node belongs
	 * to this CPU until unlock, so a thread that could be preempted while
	 * queued would hand its own node to the next thread on the same CPU.
	 * Disabling here (and re-enabling only in unlock) also closes the
	 * window between "successor granted" and "successor runs".
	 * 节点一旦发布就属于本核，所以先关抢占：否则被抢占的等待者会把
	 * 自己的节点让给同核的下一个线程。这里关、unlock 里才开，同时也
	 * 合上了"后继拿到锁"到"后继真正执行"之间的窗口。
	 */
	preempt_disable();
	idx = qspin_node_get(me);
	if (idx < 0) {
		/*
		 * Every slot on this CPU is in use: either the nesting is
		 * deeper than QSPIN_NODE_PER_CPU, or the same lock is taken
		 * recursively (which cannot succeed anyway - the plain
		 * spinlock deadlocks on that too).  Say so instead of
		 * silently corrupting the holder's node.
		 * 本核节点全被占用：嵌套超过 QSPIN_NODE_PER_CPU，或同一把锁被
		 * 递归取（朴素锁同样死锁）。说出来，而不是悄悄踩掉持有者的节点。
		 */
		qs_nofree++;
		if (!qs_stuck) {
			qs_stuck = 1;
			printf("qspin: cpu %d has no free node for lock %p "
			    "(recursive or too deep)\n", me, lk);
		}
		for (;;)
			__asm __volatile("nop");
	}
	n = &qspin_nodes[idx];
	/*
	 * Own flag first, then publish: the xchg below is a full barrier, so
	 * a successor that sees this node in the tail already sees
	 * qn_locked == 1 and cannot lose the handoff store.
	 * 先置自己的标志再发布：xchg 自带全屏障，后继看见尾指针时必然也看见
	 * qn_locked == 1，交接的那次写不会被覆盖掉。
	 */
	n->qn_next = -1;
	n->qn_locked = 1;
	prev = atomic_xchg(&lk->ql_tail, idx + 1);
	if (prev == 0) {			/* fast path: uncontended */
		lk->ql_node = idx;
		lk->ql_owner = me;
		lk->ql_depth = 1;
		qs_acquire++;
		return;
	}
	qs_acquire++;
	qs_contended++;
	/*
	 * S463 probe: which lock is the contention actually on?  `contended`
	 * says "some lock fought", not which one, and the fix is completely
	 * different for a per-slot lock than for a global one.  Recording the
	 * address costs a 16-entry linear scan, and only on the contended
	 * path, which is already the slow path - the timing it perturbs is the
	 * timing we are trying to attribute.
	 * S463 探针：争抢到底在哪把锁上？contended 只说"有锁在抢"，不说哪把，
	 * 而"每槽锁"和"全局锁"的修法完全不同。记地址的代价是 16 项线性扫描，
	 * 且只在争抢路径上——那本来就是慢路径，被扰动的正是要归因的那段时间。
	 */
	{
		int q;

		for (q = 0; q < 16; q++) {
			if (qs_hot_lk[q] == (const void *)lk) {
				qs_hot_n[q]++;
				break;
			}
			if (qs_hot_lk[q] == 0) {
				qs_hot_lk[q] = (const void *)lk;
				qs_hot_n[q] = 1;
				break;
			}
		}
	}
	/*
	 * Link behind the predecessor and spin on our own line.  The
	 * predecessor either sees qn_next and hands off directly, or it is
	 * already inside its "no successor" test and will come back for this
	 * store (see qspin_unlock), so the link can never be lost.
	 * 挂到前驱身后，然后只在自己的缓存行上自旋。前驱要么看到 qn_next
	 * 直接交接，要么已经进了"没有后继"的判定、随后回来等这条链（见
	 * qspin_unlock），所以链接不会丢。这里不需要额外屏障：x86 的存储
	 * 缓冲一定会排空，前驱等的是"这条写可见"，不是"我们已经自旋"。
	 */
	qspin_nodes[prev - 1].qn_next = idx;
	while (n->qn_locked) {
		/*
		 * PROBE (temporary): same reason as in spin_lock() - a lock
		 * that is never released turns into 7 silent CPUs.  A normal
		 * contended lock never gets near 20M pauses.
		 * 探针：与 spin_lock() 同理，永不释放的锁会变成 7 个静默的核。
		 */
		if (++spins == 200000000) {
			if (!qs_stuck) {
				struct kthread *ct = cur_proc_kthread();

				qs_stuck = 1;
				printf("qspin: lock %p stuck, owner cpu %d, "
				    "cpu %d queued (node %d tail %d cur %d "
				    "state %d oncpu %d)\n", lk, lk->ql_owner,
				    me, lk->ql_node, lk->ql_tail,
				    ct != 0 ? ct->t_tid : -1,
				    ct != 0 ? ct->t_state : -1,
				    ct != 0 ? ct->t_oncpu : -1);
			}
			spins = 0;
		}
		__asm __volatile("nop");
	}
	qs_spins += spins;
	lk->ql_node = idx;
	lk->ql_owner = me;
	lk->ql_depth = 1;
}

void
qspin_unlock(struct qspinlock *lk)
{
	struct qspin_node *n;
	int idx, next;

	if (lk == 0)
		return;
	/*
	 * Inner unlock of a reentrant lock: drop one level, keep holding.
	 * 可重入锁的内层 unlock：只减一层深度，锁还在手里。
	 */
	if (lk->ql_depth > 1) {
		lk->ql_depth--;
		return;
	}
	idx = lk->ql_node;
	if (idx < 0 || idx >= QSPIN_MAXNODE) {
		struct kthread *ct = cur_proc_kthread();
		struct kthread *ck = curk;

		printf("qspin: unlock of %p with bad node %d (owner %d tail %d "
		    "depth %d cpu %d curk %d cur %d state %d oncpu %d)\n",
		    lk, idx, lk->ql_owner, lk->ql_tail, lk->ql_depth, cpu_id(),
		    ck != 0 ? ck->t_tid : -1, ct != 0 ? ct->t_tid : -1,
		    ct != 0 ? ct->t_state : -1, ct != 0 ? ct->t_oncpu : -1);
		return;
	}
	if (lk->ql_owner != cpu_id())
		qs_migrated++;		/* node stays with its own CPU's pool */
	n = &qspin_nodes[idx];
	next = n->qn_next;
	if (next < 0) {
		/*
		 * No successor linked yet.  Try to leave the tail empty; if
		 * the cmpxchg fails, somebody has already swapped itself into
		 * the tail with xchg and is about to store qn_next, so wait
		 * for that one store instead of dropping the lock.
		 * 还没有后继挂上。尝试把队尾清空；如果 cmpxchg 失败，说明已经
		 * 有人用 xchg 把自己换进了队尾、马上就会写 qn_next，于是等那
		 * 一次写，而不是把锁丢掉。
		 */
		/*
		 * S437: publish "free" *before* releasing the tail.  The old
		 * order cleared ql_owner/ql_node/ql_depth after the cmpxchg,
		 * and a new acquirer could slip into that window: it xchg's
		 * the tail to its own node, sees prev == 0, takes the fast
		 * path and sets owner/node - then the old holder's stores
		 * overwrite them with -1.  The lock now has two owners, and
		 * the second unlock finds `bad node -1` while the tail still
		 * names a waiter that nobody will ever grant (observed as
		 * `owner -1 tail 10 depth 0`, then vfs_lock deadlocked).
		 * 中文：必须先把"空闲"发布出去，再释放队尾。旧顺序在 cmpxchg
		 * 之后才清 owner/node/depth，新持有者可以正好落进这个窗口：它
		 * xchg 队尾、看到 prev==0 走快路径并写好自己的 owner/node，随后
		 * 旧持有者的三次写把它们覆盖成 -1。锁于是有两个主人，第二次
		 * unlock 报 `bad node -1`，而队尾还挂着一个永远等不到交接的核
		 * （现场：`owner -1 tail 10 depth 0`，随后 vfs_lock 死锁）。
		 */
		lk->ql_owner = -1;
		lk->ql_node = -1;
		lk->ql_depth = 0;
		if (atomic_cmpxchg(&lk->ql_tail, idx + 1, 0) == idx + 1) {
			qspin_node_put(idx);
			preempt_enable();
			return;
		}
		qs_waitsucc++;
		while ((next = n->qn_next) < 0)
			__asm __volatile("nop");
	}
	/*
	 * Direct handoff: clear the successor's flag.  It is the only core
	 * that acts on this store, and it acts on its own cache line.
	 * 定向交接：只清后继的标志。只有那一个核会因这次写而行动，而且
	 * 它动的是自己的缓存行。
	 */
	qs_handoff++;
	lk->ql_owner = -1;
	lk->ql_node = -1;
	lk->ql_depth = 0;
	sync_wmb();			/* fields cleared before the grant */
	qspin_nodes[next].qn_locked = 0;
	qspin_node_put(idx);
	preempt_enable();
}

void
qspin_print(void)
{

	printf("qspin: acquire %u contended %u handoff %u waitsucc %u "
	    "spins %u nofree %u migrated %u\n", qs_acquire, qs_contended,
	    qs_handoff, qs_waitsucc, qs_spins, qs_nofree, qs_migrated);
	/* S463 probe: name the locks the contention is actually on. */
	{
		int q;

		for (q = 0; q < 16; q++)
			if (qs_hot_lk[q] != 0)
				printf("qspin: hot %p contended %u\n",
				    qs_hot_lk[q], qs_hot_n[q]);
	}
}

/*
 * S444: the interrupt-safe pair for the queued lock.  Same contract as the
 * test-and-set one above: the lock is held with this CPU deaf, so a handler
 * that also takes it cannot clobber the holder's node (a node belongs to one
 * CPU for the whole acquisition; re-entry from an interrupt would overwrite
 * qn_next of the node the holder is still queued on).
 * 中文：排队锁的中断安全成对接口。契约与上面的 test-and-set 版本相同：持锁
 * 期间本核是聋的，中断里再取同一把锁就不会踩坏持有者的节点（节点在整个获取
 * 期间属于一个核；中断重入会把持有者还挂在队上的 qn_next 覆盖掉）。
 */
unsigned
qspin_lock_irqsave(struct qspinlock *lk)
{
	unsigned f = intr_local_disable();

	qspin_lock(lk);
	return (f);
}

void
qspin_unlock_irqrestore(struct qspinlock *lk, unsigned flags)
{

	qspin_unlock(lk);
	intr_local_restore(flags);
}

/*
 * EN: Single-CPU sanity check of the queued lock: fast path, nesting,
 * FIFO bookkeeping (tail must be empty again), and that a released lock can
 * be reacquired.  Cross-CPU handoff is what soak_p1.sh exercises; this only
 * catches the programming errors that a soak would show up as a hang.
 * 中文：单核自检——快路径、嵌套、尾指针归零、重新获取。真正的跨核交接
 * 由 soak 验证；这里只抓那些在 soak 里会表现为挂死的实现错误。
 */
int
qspin_probe(void)
{
	static struct qspinlock a, b;
	int i, bad = 0;

	qspin_init(&a);
	qspin_init(&b);
	for (i = 0; i < 1000; i++) {
		qspin_lock(&a);
		if (a.ql_depth != 1 || a.ql_owner != cpu_id())
			bad++;
		qspin_unlock(&a);
		if (a.ql_tail != 0 || a.ql_node != -1)
			bad++;
	}
	/* nesting takes a second node from the same CPU's pool */
	qspin_lock(&a);
	qspin_lock(&b);
	if (a.ql_node == b.ql_node)
		bad++;
	qspin_unlock(&b);
	qspin_unlock(&a);
	if (a.ql_tail != 0 || b.ql_tail != 0)
		bad++;
	/*
	 * Reentrant variant: the owner may take it twice, and the second
	 * acquisition must not consume a second node nor release on the inner
	 * unlock.
	 * 可重入变体：属主可以取两次，第二次不能占第二个节点，内层 unlock
	 * 也不能真的放锁。
	 */
	qspin_init_rec(&b);
	qspin_lock(&b);
	qspin_lock(&b);
	if (b.ql_depth != 2 || b.ql_node < 0)
		bad++;
	qspin_unlock(&b);
	/* still held: the tail is ours and the depth is back to 1 */
	if (b.ql_tail == 0 || b.ql_depth != 1)
		bad++;
	qspin_unlock(&b);
	if (b.ql_tail != 0 || b.ql_node != -1 || b.ql_depth != 0)
		bad++;
	return (bad == 0);
}

/* EN: Return the local APIC ID of this CPU. */
unsigned
lapic_id(void)
{

	return (lapic_read(LAPIC_ID) >> 24);
}

/* EN: Map a hardware APIC id back to our CPU index (-1 when not online). */
int
smp_cpu_by_apicid(unsigned apicid)
{
	int i;

	for (i = 0; i < MAXCPU; i++)
		if (cpus[i].ci_active && cpus[i].ci_hw_id == apicid)
			return (i);
	return (-1);
}

/*
 * EN: Send a fixed-delivery IPI to CPU `target` (an index into cpus[], not a
 * hardware APIC id - the two only coincide while the firmware numbers the
 * CPUs 0..n-1, which is the case on QEMU/VMware but is not guaranteed).
 */
void
lapic_send_ipi(int target, int vector)
{
	unsigned apic;

	apic = (target >= 0 && target < MAXCPU) ? cpus[target].ci_hw_id :
	    (unsigned)target;
	lapic_write(LAPIC_ICR_HI, (unsigned)(apic << 24));
	/* Fixed delivery, edge triggered: the low byte is just the vector.
	 * 0x500 is delivery mode 5 (INIT), which would reset the target. */
	lapic_write(LAPIC_ICR_LO, (unsigned)vector);
}

/* EN: Signal end-of-interrupt to the local APIC. */
void
lapic_eoi(void)
{

	lapic_write(LAPIC_EOI, 0);
}

/*
 * S440: is `vec' currently in service in this CPU's LAPIC?
 *
 * The in-service register is 256 bits at 0x100, one bit per vector.  The
 * clock handler uses this to tell a LAPIC-timer tick from a stray 8259 PIT
 * interrupt on the same vector: both arrive as vector 0x20, and only the
 * LAPIC one has its ISR bit set.
 * 中文：vec 是否正在本核 LAPIC 的 in-service 寄存器里。ISR 是 0x100 起的
 * 256 位、每向量一位。时钟处理程序靠它区分"LAPIC 定时器 tick"与"同一向量上
 * 被 spl 重新放开的 8259 PIT 中断"：两者都以 0x20 到达，只有前者 ISR 位被置。
 */
int
lapic_in_service(int vec)
{
	unsigned reg;

	if (lapic_va == 0 || vec < 0 || vec > 255)
		return (0);
	reg = lapic_read(0x100 + (unsigned)(vec / 32) * 0x10);
	return ((reg >> (vec % 32)) & 1);
}

/* EN: Period measured by lapic_timer_calibrate(), 0 when uncalibrated. */
unsigned
lapic_timer_period_get(void)
{

	return (lapic_timer_period);
}

/*
 * S440: the arch half of the IPI abstraction.  The action space is generic
 * (sys/ipi.h); this is where an action becomes a vector, and where a vector
 * becomes an action.  Keeping the two directions next to each other makes it
 * impossible to add a vector and forget one of them.
 * 中文：IPI 抽象的架构半边。动作空间是通用的（sys/ipi.h），这里是"动作变向量"
 * 与"向量变动作"的唯一对应表；两个方向写在一起，就没人能加一个向量却忘了另一
 * 个方向。
 */
static const struct {
	int act;
	int vec;
} ipi_map[] = {
	{ IPI_ACT_RESCHED,	IPI_RESCHEDULE },
	{ IPI_ACT_TLB,		IPI_TLB_SHOOTDOWN },
	{ IPI_ACT_STOP,		IPI_STOP },
	{ IPI_ACT_WAKEUP,	IPI_WAKEUP },
	{ IPI_ACT_CACHE,	IPI_CACHE },
};

int
ipi_vector_of(int act)
{
	unsigned i;

	if (lapic_va == 0)
		return (-1);		/* no controller to deliver through */
	for (i = 0; i < sizeof(ipi_map) / sizeof(ipi_map[0]); i++)
		if (ipi_map[i].act == act)
			return (ipi_map[i].vec);
	return (-1);
}

int
ipi_action_of_vector(int vec)
{
	unsigned i;

	for (i = 0; i < sizeof(ipi_map) / sizeof(ipi_map[0]); i++)
		if (ipi_map[i].vec == vec)
			return (ipi_map[i].act);
	return (-1);
}

void
ipi_notify(int cpu, int act)
{
	int vec = ipi_vector_of(act);

	if (vec < 0)
		return;
	lapic_send_ipi(cpu, vec);
}

/*
 * S440: TSC ticks per millisecond, measured once against the PIT while the
 * LAPIC timer is calibrated.  The IPI timeout needs a time base that works
 * with interrupts disabled (the PIT counter does, the 100 Hz tick does not:
 * the monitor prompt runs with IF=0 and never takes a tick).
 * 中文：每毫秒的 TSC 数，在 LAPIC 定时器校准的同时对照 PIT 测一次。IPI 超时
 * 需要一个关中断也能用的时基：PIT 计数器可以，100Hz tick 不行（监控提示符
 * 下 IF=0，根本不会进 tick）。
 */
static unsigned tsc_per_ms;
unsigned
ipi_tsc_per_ms(void)
{

	return (tsc_per_ms);
}


/* EN: Program the timer for a short delay used between IPIs. */
static void
ap_delay(void)
{
	volatile int i;

	for (i = 0; i < 200000; i++)
		;
}

/* EN: Send INIT IPI to CPU index `target` (translated to its APIC id). */
static void
ap_send_init(int target)
{
	unsigned apic = (target >= 0 && target < MAXCPU) ?
	    cpus[target].ci_hw_id : (unsigned)target;

	lapic_write(LAPIC_ICR_HI, (unsigned)(apic << 24));
	lapic_write(LAPIC_ICR_LO, 0x500);	/* INIT, level-triggered */
	ap_delay();
	lapic_write(LAPIC_ICR_LO, 0);		/* de-assert */
	ap_delay();
}

/* EN: Send STARTUP (SIPI) IPI: vector = trampoline_pa >> 12 (0x7000 -> 0x07). */
static void
ap_send_sipi(int target)
{
	int vec = CPU_TRAMPOLINE_PA >> 12;
	unsigned apic = (target >= 0 && target < MAXCPU) ?
	    cpus[target].ci_hw_id : (unsigned)target;

	lapic_write(LAPIC_ICR_HI, (unsigned)(apic << 24));
	lapic_write(LAPIC_ICR_LO, 0x600 | vec);	/* SIPI */
	ap_delay();
}

/*
 * S200: Map the Local APIC MMIO page into a fixed, reserved kernel VA window.
 *
 * The old implementation left the APIC unmapped because calling pmap_map()
 * advanced virtual_avail and corrupted the page-table layout that user exec
 * depends on.  We avoid pmap entirely here: vtopte(va) gives the PTE for a
 * kernel virtual address through the recursive page-table window, so we can
 * install one uncacheable mapping by hand without touching any allocator
 * state.  LAPIC_VA (0xFE800000) sits in the reserved kernel window above the
 * uring region, so no other code maps it.
 */
/*
 * PTmap is the recursive page-table window: PTmap[(va >> 12)] is the PTE
 * that maps virtual page `va`.  We declare it as raw 32-bit entries so we do
 * not have to pull in the pmap.h/machine headers (which need types like
 * boolean_t / simple_lock_data_t that this translation unit lacks).
 *
 * i386 PTE bits used here:
 *   bit 0    P    present
 *   bit 1    RW   writable
 *   bit 5    PCD  cache disable (mandatory for APIC MMIO)
 *   bits 31:12    physical page frame number
 */
extern unsigned int PTmap[];
#define S200_PTE_P	0x001
#define S200_PTE_RW	0x002
#define S200_PTE_PCD	0x020

static void
lapic_map(void)
{
	volatile unsigned int *pte;

	pte = &PTmap[LAPIC_VA >> PGSHIFT];
	*pte = (((madt.valid && madt.lapic_pa ? madt.lapic_pa : LAPIC_PA)
	    >> PGSHIFT) << 12) |
	    S200_PTE_P | S200_PTE_RW | S200_PTE_PCD;
	/* invalidate the TLB entry for this VA */
	__asm __volatile("invlpg (%0)" : : "r" (LAPIC_VA) : "memory");
	lapic_va = LAPIC_VA;
}

/*
 * EN: Initialize per-CPU state and try to start APs.  If no Local APIC is
 * present (lapic readback invalid), stay single-CPU -- this keeps QEMU with
 * a single CPU and the existing tests working.
 */
void
smp_init(void)
{
	int i, detected;

	for (i = 0; i < MAXCPU; i++) {
		cpus[i].ci_id = i;
		cpus[i].ci_active = (i == 0);
		cpus[i].ci_curthread = 0;
		cpus[i].ci_ticks = 0;
	}
	ncpu = 1;
	ipi_init();
	/* S200: only map/enable the APIC when SMP is explicitly requested.
	 * Default builds stay single-CPU with zero behavioural change. */
	if (!smp_enabled) {
		printf("smp: per-CPU ready, 1 CPU (SMP disabled)\n");
		return;
	}
	acpi_probe();
	lapic_map();
	smp_idt_init();
	detected = mp_detect();
	intr_route_init();
	printf("smp: per-CPU ready, %d CPU(s) detected, lapic %s\n",
	    detected, lapic_va ? "mapped" : "absent");
	if (detected > 1)
		smp_start_aps(detected);
}

/*
 * Copy the raw AP trampoline to 0x7000 and patch the fields that are common
 * to every AP: GDT physical base, kernel page directory, and ap_start().
 * Per-AP stack/cpu-id are patched immediately before each SIPI.
 */
static void
ap_tramp_install(void)
{
	unsigned char *p;
	unsigned i, n = ap_tramp_bin_len;

	/*
	 * The low identity map is read-only and pmap_pte() does not resolve
	 * user-range VAs, so write the blob through a high kernel window that
	 * pmap_map() maps to physical 0x7000.  The AP still executes at low
	 * 0x7000: reading/executing the read-only PTE is fine.
	 */
	pmap_map((unsigned)AP_TRAMP_WIN, (unsigned)CPU_TRAMPOLINE_PA,
	    (unsigned)(CPU_TRAMPOLINE_PA + 0x1000),
	    VM_PROT_READ | VM_PROT_WRITE);
	p = (unsigned char *)AP_TRAMP_WIN;

	if (n > 0x1000)
		n = 0x1000;
	for (i = 0; i < n; i++)
		p[i] = ap_tramp_bin[i];
	ap_pd_setup();
	*(unsigned *)(p + AP_TRAMP_PD) = ap_pd_pa;
	*(unsigned *)(p + AP_TRAMP_ENTRY) = (unsigned)ap_start;
	ap_tramp_installed = 1;
	printf("smp: AP trampoline %d bytes at %x, pd %x\n", (int)n,
	    CPU_TRAMPOLINE_PA, ap_pd_pa);
}

/*
 * EN: Boot application processors 1..count-1 via the MP protocol.  The AP
 * trampoline is a raw 0x7000 blob embedded in the kernel image.
 */
void
smp_start_aps(int count)
{
	int ap, i;

	if (lapic_va == 0 || count <= 1)
		return;
	if (!ap_tramp_installed)
		ap_tramp_install();
	if (!ap_tramp_installed)
		return;
	printf("smp: starting %d AP(s) via INIT/SIPI\n", count - 1);
	for (ap = 1; ap < count && ap < MAXCPU; ap++) {
		/* per-AP stack and cpu id, then INIT-SIPI-SIPI */
		*(unsigned *)(AP_TRAMP_WIN + AP_TRAMP_STACK) =
		    (unsigned)(ap_stacks[ap] + sizeof(ap_stacks[ap]));
		*(unsigned *)(AP_TRAMP_WIN + AP_TRAMP_CPUID) = (unsigned)ap;
		ap_send_init(ap);
		ap_send_sipi(ap);
		ap_send_sipi(ap);
		for (i = 0; i < 20 && !cpus[ap].ci_active; i++)
			ap_delay();
		if (!cpus[ap].ci_active)
			printf("smp: AP %d did not respond\n", ap);
	}
}

/*
 * S200: scan for the MP floating-pointer structure ("_MP_" signature) in
 * the three legal BIOS regions: EBDA (via BDA word at 0x40e), the 0xF0000
 * BIOS segment, and the extended BIOS ROM.  Returns the CPU count encoded
 * in the MP config table header, or 0 if not found / unusable.
 *
 * The floating pointer is 16-byte aligned; its byte 11 is the "MP feature
 * information byte 2" which, when bit 7 is set, means the config table is
 * present.  We read the config table's header byte 8 (entry count) and infer
 * CPU count conservatively from the CMOS value as the authoritative source,
 * using the MP table only to confirm an MP-capable system.
 */
static int
mp_scan_floating(void)
{
	unsigned long base;
	int found = 0;

	/* Physical memory is mapped at KERNBASE (0xFE000000) in this port, so
	 * a physical address pa is readable at (pa + 0xFE000000). */
#define S200_KVA(pa)	((volatile unsigned char *)((unsigned)(pa) + 0xFE000000u))
	/* BDA word at physical 0x40e holds the EBDA segment; <<4 = byte address */
	{
		unsigned short ebda_seg = *(volatile unsigned short *)S200_KVA(0x040e);
		base = ((unsigned long)ebda_seg) << 4;
		if (base == 0 || base > 0x100000u)
			base = 0x9FC00u;	/* typical EBDA fallback */
	}
	/* Candidate regions: EBDA (1K), then 0xF0000 BIOS segment (64K). */
	{
		int region;
		for (region = 0; region < 2 && !found; region++) {
			unsigned long start = region == 0 ? base : 0xF0000u;
			unsigned long span = region == 0 ? 0x400 : 0x10000;
			unsigned long off;

			for (off = 0; off < span; off += 16) {
				volatile unsigned char *q = S200_KVA(start + off);
				if (q[0] == '_' && q[1] == 'M' && q[2] == '_' && q[3] == 'P') {
					found = 1;
					break;
				}
			}
		}
	}
#undef S200_KVA
	return (found);
}

/*
 * EN: Detect the number of schedulable logical CPUs from CPUID.  Returns the
 * count clamped to MAXCPU; cpus[i].ci_hw_id is filled with the expected APIC
 * ID for now (QEMU/VMware number them 0..n-1; ACPI MADT parsing can replace
 * this later without touching the scheduler).
 */
int
mp_detect(void)
{
	int mp, n, i, j, madt_n;

	if (lapic_va == 0)
		return (1);		/* no Local APIC: single CPU */
	if ((lapic_read(LAPIC_VER) & 0xff) == 0)
		return (1);		/* version 0: APIC not usable */
	mp = mp_scan_floating();
	n = cpu_topology_detect();
	printf("smp: MP table %s, CPUID logical %d cores %d smt %d htt %d\n",
	    mp ? "found" : "absent", cpu_logical, cpu_cores, cpu_smt, cpu_htt);
	/*
	 * S576: the firmware's MADT is the authority on how many CPUs the
	 * platform actually exposes.  CPUID leaf 1/0xB can report a smaller
	 * topology than the vCPU count on some hypervisors (seen on VMware 17
	 * with 4 vCPUs on an AMD host: MADT lists 4 enabled CPUs, CPUID says
	 * 2), so trust the enabled MADT entries when they exceed CPUID.
	 * 中文：固件 MADT 才是平台实际暴露 CPU 数的权威。某些虚拟化主机上
	 * CPUID 报的拓扑会小于 vCPU 数（VMware 17 + AMD 宿主 4 vCPU 时 MADT 列
	 * 4 个 enabled、CPUID 只报 2），因此 MADT 的 enabled 数更大时以它为准。
	 */
	madt_n = 0;
	if (madt.valid) {
		for (j = 0; j < madt.n_cpu; j++)
			if (madt.cpu_enabled[j])
				madt_n++;
	}
	if (madt_n > n) {
		printf("smp: MADT lists %d enabled CPU(s), using that\n", madt_n);
		n = madt_n;
	}
	if (n > MAXCPU) {
		printf("smp: logical %d > MAXCPU %d, using first %d\n", n, MAXCPU,
		    MAXCPU);
		n = MAXCPU;
	}
	/*
	 * S440: real APIC ids when the platform states them.  "index == id"
	 * held on QEMU and VMware so far, but it is an assumption, and the
	 * IOAPIC redirection entry names a destination APIC id - a wrong id
	 * there delivers a device interrupt to the wrong core, or to none.
	 * The AP trampoline reports its own id on arrival, so a mismatch
	 * shows up as "AP n did not respond" instead of as silent
	 * mis-delivery.
	 * 中文：平台给出真实 APIC id 时就用真的。"下标即 id"在 QEMU/VMware 上
	 * 一直成立，但那是假设，而 IOAPIC 重定向表项写的就是目标 APIC id——那里
	 * 写错就会把设备中断投到别的核、或投给没人。AP 跳板会报告自己的 id，所以
	 * 不一致会表现为 "AP n did not respond"，而不是悄悄错投。
	 * S576: only enabled MADT entries are handed out, packed into the
	 * first n slots (a disabled entry must not consume an APIC id).
	 */
	j = 0;
	for (i = 0; i < n; i++) {
		if (madt.valid) {
			while (j < madt.n_cpu && !madt.cpu_enabled[j])
				j++;
			if (j < madt.n_cpu) {
				cpus[i].ci_hw_id = madt.apic_id[j++];
				continue;
			}
		}
		cpus[i].ci_hw_id = (unsigned)i;
	}
	return (n > 1 ? n : 1);
}

/*
 * EN: C entry point for an application processor.  Called from ap_tramp.s
 * after the AP has entered protected mode with paging and the shared
 * kernel page directory.  Sets up per-CPU state and enters the idle loop.
 */
void
ap_start(int id)
{
	unsigned stack_top;

	if (id <= 0 || id >= MAXCPU)
		return;
	stack_top = (unsigned)(ap_stacks[id] + sizeof(ap_stacks[id]));
	stack_top &= ~15u;
	cpus[id].ci_active = 1;
	cpus[id].ci_curthread = 0;
	cpus[id].ci_intr_base = lapic_va;
	cpus[id].ci_hw_id = lapic_id();	/* S413: real id, not the index */
	/*
	 * The trampoline used a temporary GDT and the AP still has the
	 * real-mode IDTR, so load the kernel's GDT (for future TSS/ring3)
	 * and IDT (for timer/IPI vectors) before touching the APIC.
	 */
	lgdt(&r_gdt);
	lidt(&r_idt);
	/*
	 * S576: reset this AP's x87 unit before any user thread runs on it.
	 * The BSP works without this because the firmware leaves CPU0's FPU
	 * in the default state; an AP brought up through INIT-SIPI has an
	 * uninitialised/INIT-reset x87 that must get its own FNINIT before
	 * the first x87 instruction (cc1 hangs at the first fmuls in atof
	 * on APs otherwise).
	 */
	npx_init();
	/*
	 * S413: the LDTR is per-CPU as well.  Every user-mode selector we
	 * build (ring-3 code/data) indexes the LDT, so an AP that never loads
	 * it dies on resume_user's `mov %edi,%ds` with vector 9 - the selector
	 * has TI=1 while its LDTR is null.
	 * S413：LDTR 也是每核的。我们构造的所有用户态选择子都指向 LDT，AP 不加载
	 * 它的话，resume_user 里的 `mov %edi,%ds` 会因 TI=1 而 LDTR 为空触发 9 号
	 * 异常。
	 */
	__asm __volatile("lldt %0" : : "r" ((unsigned short)0x18));	/* GLDT_SEL<<3 */
	/*
	 * S413: per-CPU TSS.  This must happen before any ring-3 entry can
	 * happen on this CPU, because the TSS supplies the ring-0 stack.
	 */
	cpu_tss_install(id, stack_top);
	lapic_init();
	lapic_timer_init();
	ncpu++;
	/* S413: give this CPU its own scheduler state and let it dispatch. */
	sched_percpu_init(id, stack_top);
	/*
	 * Do not printf() from an AP: the console has no cross-CPU lock and
	 * interleaved characters corrupt the BSP's monitor output.  The BSP's
	 * "smpon: N CPU(s) online" is the single summary line.
	 * 不从 AP 直接 printf：控制台没有跨核锁，字符会与 BSP 输出交错。
	 */
	__asm __volatile("sti");
	ap_sched();		/* never returns */
	for (;;)
		__asm __volatile("hlt");
}

/* EN: Local APIC init: enable APIC via spurious vector register. */
void
lapic_init(void)
{

	if (lapic_va == 0)
		return;
	lapic_write(LAPIC_DFR, 0xffffffff);	/* flat model */
	/* Flat logical destination: one bit per logical APIC ID in LDR[31:24]. */
	lapic_write(LAPIC_LDR, 1u << (24 + (lapic_id() & 0x7)));
	lapic_write(LAPIC_LVT_TIMER, 0x10000);	/* masked until calibrated */
	lapic_write(LAPIC_SPIV, 0x100 | 0x3f);	/* enable + spurious vec 0x3f */
}

/*
 * S434: calibrate the LAPIC timer against the PIT counter (BSP only).
 *
 * The local APIC timer counts at a bus-clock / divider rate that neither
 * CPUID nor the MP tables report, so a 100 Hz tick can only be obtained by
 * measuring.  The tempting reference - clock_get_ticks() - does NOT work
 * here: the monitor prompt runs with interrupts disabled, so IRQ0 never
 * fires and the counter stands still ("clock: ticks 0").  Instead this reads
 * the PIT channel-0 *counter* directly (latch + two reads), which runs
 * whether or not interrupts are enabled, and waits for one full PIT period.
 */
static unsigned
pit_counter(void)
{
	unsigned lo, hi;

	hal_outb(PIT_CAL_CMD, 0x00);		/* latch channel 0 */
	lo = hal_inb(PIT_CAL_CH0);
	hi = hal_inb(PIT_CAL_CH0);
	return ((hi << 8) | lo);
}

/*
 * Wait for one PIT channel-0 reload edge.
 *
 * Mode 2 counts DOWN from the divisor to 1 and reloads; consecutive reads
 * normally satisfy cur <= prev.  A reload makes cur jump from ~1 to the
 * divisor, so cur > prev is the edge.  The old calibration accumulated
 * (prev - cur) & 0xffff and treated that jump as +53607 counts, which made
 * the "10 ms" loop exit after a random fraction of a PIT period.  The
 * measured LAPIC period then came out up to 46x too small, so the AP LAPIC
 * timer fired thousands of times per second; the tick handler outlasted the
 * period and every iret to ring 3 was interrupted before one instruction
 * completed - user threads froze at whatever instruction they were executing
 * (the visible symptom: cc1 stuck on fldz/fmuls in atof("0")).  Detect the
 * reload edge properly and measure one whole PIT period instead.
 * 中文：等一个 PIT 通道 0 重载沿。模式 2 从除数递减到 1 后重载，相邻读通常 cur<=prev；
 * 重载时 cur 从约 1 跳到除数，即 cur>prev。旧校准把这一跳按 (prev-cur)&0xffff 算成
 * +53607，循环会在一个 PIT 周期的随机一小段后退出，LAPIC 周期被测小到 1/46，
 * 定时器每秒触发数千次；tick 处理时间超过周期后每次 iret 到 ring3 还没执行一条
 * 指令就再次被打断，用户线程冻结在当前指令（现象就是 cc1 卡在 atof("0") 的
 * fldz/fmuls）。这里改为正确检测重载沿，测量完整一个 PIT 周期。
 */
static void
pit_wait_wrap(void)
{
	unsigned prev = pit_counter(), cur;

	for (;;) {
		cur = pit_counter();
		if (cur > prev)
			return;
		prev = cur;
	}
}

unsigned
lapic_timer_calibrate(void)
{
	unsigned c0, c1, t0, t1;

	if (lapic_va == 0)
		return (0);
	lapic_write(LAPIC_TIMER_DIV, 0x3);	/* divide by 16 */
	lapic_write(LAPIC_LVT_TIMER, 0x10000);	/* masked: no interrupt */
	lapic_write(LAPIC_TIMER_INIT, 0xffffffffu);

	/* One full PIT period (10 ms at 100 Hz) between two reload edges. */
	pit_wait_wrap();
	c0 = lapic_read(LAPIC_TIMER_CUR);
	t0 = hal_rdtsc();
	pit_wait_wrap();
	c1 = lapic_read(LAPIC_TIMER_CUR);
	t1 = hal_rdtsc();
	/*
	 * S440: the same 10 ms of PIT time gives the TSC rate the IPI timeout
	 * needs.  Measured here because this is the only place that has a
	 * trusted wall-clock reference and runs with interrupts off.
	 * 中文：同样这 10ms PIT 时间顺带量出 TSC 速率，供 IPI 超时用。
	 */
	tsc_per_ms = (t1 - t0) / 10u;

	lapic_write(LAPIC_LVT_TIMER, 0x10000);
	lapic_write(LAPIC_TIMER_INIT, 0);
	lapic_timer_period = c0 - c1;
	if (lapic_timer_period < 1000)		/* nonsense measurement */
		lapic_timer_period = 0;
	return (lapic_timer_period);
}

/* EN: Start the AP local timer (S434: periodic tick on vector 0x20). */
void
lapic_timer_init(void)
{

	if (lapic_va == 0 || lapic_timer_period == 0)
		return;
	lapic_write(LAPIC_TIMER_DIV, 0x3);	/* divide by 16 */
	/*
	 * S434: periodic mode, same vector as the 8259 PIT.  clock_irq() is
	 * the single handler for both and picks the EOI per CPU.  `| 0x20000`
	 * is the periodic bit (LVT[18:17] = 01); a one-shot would leave an AP
	 * without a clock again after the first tick.
	 */
	lapic_write(LAPIC_LVT_TIMER, 0x20 | 0x20000);
	lapic_write(LAPIC_TIMER_INIT, lapic_timer_period);
}

/* EN: Parallel idle/balance hook: migrate threads from busy to idle CPU. */
void
smp_balance(void)
{

	if (ncpu <= 1)
		return;
	/* per-CPU run queues and IPI-driven migration are wired in once APs
	 * report online; the policy hook is in place. */
}

/* ------------------------------------------------------------------ */
/* S200: inter-processor operations and diagnostics                    */
/* ------------------------------------------------------------------ */

/*
 * S440: TLB invalidation is a *request*, not a register write.
 *
 * The design separates "a mapping changed, everyone must drop it" from "how
 * the other core is told".  smp_tlb_shootdown*() is the request side: it
 * flushes locally, asks the IPI layer to tell the other CPUs, and (when
 * smp_tlb_wait is on) waits for their acknowledgement.  Waiting matters:
 * a COW demotion is only safe once no sibling thread can still write through
 * a stale writable entry - "I sent an IPI" is not that guarantee.
 * 中文：TLB 失效是一个*请求*，不是寄存器写。smp_tlb_shootdown*() 是请求侧：
 * 本地先失效，再让 IPI 层通知其它核；（smp_tlb_wait 打开时）等它们的应答。
 * 等待是必要的：COW 降权只有在"没有兄弟线程还能通过旧的可写表项写"之后才安全，
 * "我把 IPI 发出去了"不构成这个保证。
 */
/*
 * Off by default: the callers (cow_fault, free_address_space, zcomp) hold
 * locks across the shootdown, so blocking for acks turns a lock handoff into
 * a 1-5 ms stall and, under TCG, changes the timing of everything else.  The
 * handshake is implemented and demonstrated by `ipitest`/`ipiwake`; turning
 * it on for the TLB path needs the per-lock hold-time analysis of step 6.
 * 中文：默认关闭。调用方（cow_fault、free_address_space、zcomp）在 shootdown
 * 期间持锁，阻塞等应答会把一次锁交接变成 1-5ms 的停顿，在 TCG 下还会改变全局
 * 时序。握手本身已实现并由 `ipitest`/`ipiwake` 证明；要在 TLB 路径上打开它，
 * 需要先做第六步的"每把锁持有多久"分析。
 */
int smp_tlb_wait = 0;		/* wait for acks (monitor: tlbsync) */
#define	TLB_ACK_TIMEOUT_MS	5

static unsigned
smp_online_mask(void)
{
	unsigned mask = 0;
	int i;

	for (i = 0; i < MAXCPU; i++)
		if (cpus[i].ci_active)
			mask |= 1u << i;
	return (mask);
}

void
smp_tlb_shootdown_all(void)
{
	unsigned mask;
	int me;

	if (ncpu <= 1 || lapic_va == 0)
		return;
	me = cpu_id();
	mask = smp_online_mask() & ~(1u << me);
	if (mask == 0)
		return;
	ipi_tlb_shootdowns++;
	ipi_broadcast(IPI_ACT_TLB, mask);
	if (smp_tlb_wait)
		(void)ipi_wait_ack(IPI_ACT_TLB, mask, TLB_ACK_TIMEOUT_MS);
}

/*
 * Whole-address-space invalidation for the paths that rewrite many PTEs at
 * once (fork's write-protect sweep, zcomp's reclaim pass).  The remote
 * handler reloads CR3, so one broadcast covers every page they touched.
 * 中文：整地址空间失效，用于一次改很多 PTE 的路径（fork 降权扫、zcomp 回收扫）。
 * 对端重载 CR3，一次广播覆盖它们改过的所有页。
 */
void
smp_tlb_shootdown(unsigned va)
{

	__asm __volatile("invlpg (%0)" : : "r" (va) : "memory");
	smp_tlb_flushes++;		/* local flush happened regardless of CPU count */
	if (ncpu <= 1 || lapic_va == 0)
		return;
	smp_tlb_shootdown_all();
}

/* EN: Nudge every other CPU to re-run the scheduler after a wakeup. */
void
smp_reschedule(void)
{
	unsigned mask;
	int me;

	if (ncpu <= 1 || lapic_va == 0)
		return;
	me = cpu_id();
	mask = smp_online_mask() & ~(1u << me);
	if (mask == 0)
		return;
	ipi_reschedules++;
	ipi_broadcast(IPI_ACT_RESCHED, mask);
}

/* EN: Wake one CPU (likely owner of a freshly runnable thread). */
void
smp_resched_cpu(int id)
{

	if (id < 0 || id >= MAXCPU || !cpus[id].ci_active)
		return;
	if (id == cpu_id() || lapic_va == 0)
		return;
	ipi_reschedules++;
	ipi_send(id, IPI_ACT_RESCHED);
}

/* EN: Leave hlt on `id' without asking for a schedule (S440 wakeup action). */
void
smp_wake_cpu(int id)
{

	if (id < 0 || id >= MAXCPU || !cpus[id].ci_active)
		return;
	ipi_send(id, IPI_ACT_WAKEUP);
}

/*
 * smp_handle_ipi - called from the APIC interrupt vector table.  vector is
 * the interrupt number; IPI vectors are 0x40..0x4f.  A full CR3 reload is a
 * safe inclusive TLB flush for the shootdown case.
 */
/*
 * S434: count a clock interrupt on this CPU.  Kept separate from ci_ticks,
 * which counts IPIs - before this the only per-CPU visibility into "is this
 * AP actually taking timer interrupts" was that misleading counter.
 */
void
smp_clock_tick(int cid)
{

	if (cid >= 0 && cid < MAXCPU)
		cpus[cid].ci_clocks++;
}

void
smp_handle_ipi(int vector)
{
	int act;
	int me = smp_cpu_by_apicid(lapic_id());

	if (me < 0)
		me = cpu_id();
	if (me >= 0 && me < MAXCPU)
		cpus[me].ci_ticks++;

	intr_enter(vector, 0);
	act = ipi_action_of_vector(vector);
	if (act >= 0)
		(void)ipi_dispatch(act);
	else
		(void)atomic_fetch_add((volatile int *)&ipi_unknown, 1);
	lapic_eoi();
	intr_exit(vector);
	/*
	 * IPI_ACT_STOP: the request has been acknowledged, now park.  This is
	 * the halt half of the "stop" handshake - the sender knows the CPU is
	 * finished because the ack arrived before this loop was entered.
	 * IPI_ACT_STOP：请求已经应答，现在停机。这就是 stop 握手的"停"那一半——
	 * 发送方之所以知道这个核已经停下，是因为 ack 在进入此循环之前就发出了。
	 */
	if (act >= 0 && ipi_is_stop(act)) {
		if (me > 0) {
			cpus[me].ci_active = 0;
			if (ncpu > 1)
				ncpu--;
		}
		for (;;)
			__asm __volatile("cli; hlt");
	}
}

/*
 * smp_enable - runtime opt-in used by the monitor 'smpon' command.  Maps the
 * APIC, detects CPUs and (if >1) starts the APs.  Returns the CPU count.
 */
int
smp_enable(void)
{
	int detected;
	extern int clock_lapic_start(void);

	if (smp_enabled)
		return (ncpu);
	smp_enabled = 1;
	acpi_probe();
	lapic_map();
	smp_idt_init();
	ipi_init();
	detected = mp_detect();
	intr_route_init();
	printf("smp: enabling, %d CPU(s) detected, lapic %s\n",
	    detected, lapic_va ? "mapped" : "absent");
	/*
	 * S434: measure the LAPIC timer *before* the APs start, so each of them
	 * can program its own periodic tick on vector 0x20 the moment it comes
	 * up.  Without a tick an AP that parks in hlt could only be woken by a
	 * targeted IPI, which made every missed wakeup permanent.
	 */
	{
		unsigned per = lapic_timer_calibrate();

		printf("smp: lapic timer %s (period %u)\n",
		    per ? "calibrated" : "unavailable", per);
		/*
		 * S440 step 4: the BSP joins the APs on the per-core LAPIC
		 * timer.  If calibration failed, everything stays on the PIT
		 * and the APs keep their timers masked - a slow machine, but
		 * a coherent one.
		 * 中文：BSP 与 AP 一样改用每核 LAPIC 定时器。校准失败则全部留在
		 * PIT 上、AP 继续屏蔽定时器——慢，但一致。
		 */
		(void)clock_lapic_start();
	}
	if (detected > 1)
		smp_start_aps(detected);
	return (ncpu);
}

/*
 * smp_print - dump SMP status via the kernel printf (monitor 'smpinfo').
 */
void
smp_print(void)
{
	int i, active = 0;
	unsigned t0, ms = 0;

	/*
	 * S443: start on a fresh line.  The dump is diagnostic text that lands
	 * in the middle of a command's output; if it begins right after the
	 * shell prompt, its first line reads "# smp: enabled=..." and the
	 * prompt stops being a line of its own.  One extra newline costs
	 * nothing and keeps the log parseable.
	 * 中文：从新行开始。这份转储是诊断输出，落在命令输出的中间；若紧接在 shell
	 * 提示符后面开始，第一行会变成 "# smp: enabled=..."，提示符就不成其为一行
	 * 了。多一个换行不花钱，日志可解析性却保住了。
	 */
	if (!console_at_bol())
		printf("\n");
	t0 = clock_get_ticks();
	for (i = 0; i < MAXCPU; i++)
		if (cpus[i].ci_active)
			active++;
	printf("smp: enabled=%d active=%d ncpu=%d maxcpu=%d lapic=%s\n",
	    smp_enabled, active, ncpu, MAXCPU, lapic_va ? "mapped" : "absent");
	printf("smp: ipi_tlb=%u ipi_resched=%u tlb_flushes=%u unknown=%u "
	    "wait=%d\n", ipi_tlb_shootdowns, ipi_reschedules,
	    smp_tlb_flushes, ipi_unknown, smp_tlb_wait);
	for (i = 0; i < MAXCPU; i++)
		if (cpus[i].ci_active)
			printf("smp: cpu%d apic %d ipis %u clocks %u "
			    "timer %s\n", i, (int)cpus[i].ci_hw_id,
			    cpus[i].ci_ticks, cpus[i].ci_clocks,
			    cpus[i].ci_intr_base != 0 ?
			    clock_source_name() : "pit");
	ipi_print();
	/*
	 * S441: how many cores were inside the kernel at the same time.  This
	 * is the number the BKL split has to move; userticks alone only proves
	 * that user code runs in parallel.
	 * 中文：同时在内核里的核数。拆 BKL 要推动的就是这个数字；userticks 只
	 * 证明用户态在并行。
	 */
	kern_concurrency_print();
	/*
	 * S442: kernel-thread-body parallelism (AIO/softirq/reclaim), the
	 * other half of the kernel from kern_concurrency_print().
	 * 中文：S442 内核线程体并行度（AIO/softirq/回收），与
	 * kern_concurrency_print() 的内核进入计数互补。
	 */
	kthread_parallel_print();
	/*
	 * S413: per-CPU scheduling view - switch counts plus the thread each
	 * CPU is running right now.  Different non-negative tids on different
	 * CPUs is the proof that user threads really run in parallel.
	 */
	for (i = 0; i < MAXCPU; i++)
		if (cpus[i].ci_active) {
			struct kthread *ct = (struct kthread *)cpus[i].ci_curthread;

			printf("smp: sched cpu%d switches %u userticks %u syscalls %u running tid %d\n",
			    i, sched_cpu_switches(i), sched_cpu_userticks(i),
			    sched_cpu_syscalls(i),
			    ct != 0 ? ct->t_tid : -1);
			if (i == 0)
				printf("smp: join calls %u spurious %u\n",
				    sched_join_calls(), sched_join_spurious());
		}
	/*
	 * S433: the queued-lock counters belong to the same picture - switch
	 * counts say whether the work really spread out, these say whether
	 * the hot locks were contended while it did.
	 * S433：排队锁的计数和上面是同一张图——switch 计数说明活有没有真
	 * 铺开，这里说明铺开时热锁有没有争抢。
	 */
	qspin_print();
	/*
	 * S443: the console's own numbers, and how long this dump took to
	 * print.  A dump that takes a second is a fact worth having in the log
	 * next time a command seems to stall: the guest may simply have been
	 * printing instead of running.
	 * 中文：控制台自己的数字，以及这份转储打印花了多久。一份要打一秒的转储
	 * 是值得留在日志里的事实：下次某条命令看起来卡住时，机器可能只是在打印。
	 */
	/*
	 * S443: measured on the 100 Hz tick, not the TSC.  hal_rdtsc() is the
	 * low 32 bits of the counter (see system.asm), so a delta longer than one
	 * wrap reads as nonsense - the first version of this line reported
	 * "4393ms" for a dump that took ~90ms, which is worse than no number
	 * at all.  10 ms of resolution is plenty for "did printing itself eat
	 * the command's time".
	 * 中文：用 100Hz 的节拍计时，不用 TSC。hal_rdtsc() 只有计数器的低 32 位
	 * （见 system.asm），超过一次回绕的差值读出来是乱的——这条线的最初版本把一份
	 * 约 90ms 的转储报成 "4393ms"，那比没有数字更糟。10ms 的分辨率足够回答
	 * "是不是打印本身吃掉了这条命令的时间"。
	 */
	ms = (clock_get_ticks() - t0) * (1000 / 100);
	/*
	 * S444 (step 6): two lines that turn "is it really parallel, and is
	 * anything unsafely shared" into numbers on every dump:
	 *
	 *   intr: overlaps total N cross-cpu M
	 *        M > 0 means the same vector was in service on two cores at
	 *        the same time - the scheduler is not merely alternating.
	 *   lock: isr-takes N isr-self M
	 *        An interrupt handler took a lock.  Not a bug by itself, but
	 *        any lock that shows up here must use the _irqsave form on the
	 *        thread side, and isr-self != 0 means a same-CPU deadlock.
	 *
	 * Both are cheap counters, so they stay in the normal build; without
	 * them the step-6 audit would be back to reading code and hoping.
	 * 中文：两行把"到底是不是真并行、有没有不安全的共享"变成每次转储都能看到
	 * 的数：cross-cpu 大于 0 说明同一向量真的在两个核上同时服务；isr-takes
	 * 说明有中断处理程序取了锁（它本身不是 bug，但出现在这里的锁在线程侧必须
	 * 用 _irqsave 形式），isr-self 非 0 则是同核死锁。
	 */
	printf("intr: overlaps total %u cross-cpu %u\n", intr_overlaps_total(),
	    intr_concurrent_events());
	{
		/*
		 * S444: read the values first.  The order of evaluation of
		 * printf arguments is unspecified, and the first run printed
		 * garbage in the cpu field because `mc' was read before the
		 * call that filled it.
		 * 中文：先把值读出来。printf 参数的求值顺序没有规定，第一版
		 * cpu 字段是垃圾，就是因为 `mc` 在被填充之前就被读了。
		 */
		int mc;
		unsigned ms = intr_isr_max_ms(&mc);
		unsigned vec = intr_isr_max_vec();

		printf("intr: longest handler %ums on cpu%d (vec %x)\n",
		    ms, mc, vec);
	}
	lock_audit_print();
	bkl_stats_print();		/* S448: which BKL, how much it slept */
	console_stats_print();
	printf("smp: dump took %ums\n", ms);
}

/*
 * ipi_selftest - exercise the IPI/TLB-shootdown path in a safe way.  With a
 * single active CPU this only performs the local invlpg (no IPI is sent), so
 * it is always safe to run and validates the call path and counters.
 */
int
ipi_selftest(void)
{
	unsigned before = smp_tlb_flushes;

	smp_tlb_shootdown(LAPIC_VA);
	smp_reschedule();
	return (smp_tlb_flushes == before + 1);
}
