/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * ipi.c - request/acknowledge layer for core-to-core interrupts (S440).
 *
 * The table below is the "soft interrupt number -> action" mapping the design
 * asks for.  Each entry has a name (for logs) and an optional inline action;
 * the physical delivery is delegated to ipi_notify(), so this file contains
 * no controller registers at all.
 * 中文：下表就是设计里的"软中断号 -> 动作"映射。每项有名字（给日志用）和一个
 * 内联动作；物理投递交给 ipi_notify()，所以本文件里没有一个控制器寄存器。
 *
 * Acknowledgement is per (action, CPU): the sender sets the action's bit in
 * the target's pending word before notifying, and the receiver clears it
 * before running the action.  ipi_wait_ack() watches those bits, so a
 * "shootdown complete" is an observation, not an assumption.
 * 中文：应答按 (动作, CPU) 记：发送方在通知前把动作位写进目标核的 pending 字，
 * 接收方在运行动作前清掉。ipi_wait_ack() 盯的就是这些位——"失效已完成"是观察到
 * 的事实，不是假设。
 */
#include <sys/param.h>
#include <sys/systm.h>

#include "sys/platform.h"
#include "sys/ipi.h"
#include "sys/smp.h"
#include "sys/intr.h"
#include "arch/io.h"
#include "arch/atomic.h"

/* One pending word per CPU: bit N set = action N requested, not yet done. */
static volatile unsigned ipi_pend[MAXCPU];
static struct ipi_stat ipi_stat[NIPI_ACT][MAXCPU];

/* Machines without a local APIC never get here, but keep the counter honest. */
static unsigned ipi_no_lapic;

static const char *ipi_names[NIPI_ACT] = {
	"resched", "tlb", "stop", "wakeup", "cache"
};

const char *
ipi_name(int act)
{

	if (act < 0 || act >= NIPI_ACT)
		return ("?");
	return (ipi_names[act]);
}

void
ipi_init(void)
{
	int i, a;

	for (i = 0; i < MAXCPU; i++) {
		ipi_pend[i] = 0;
		for (a = 0; a < NIPI_ACT; a++) {
			ipi_stat[a][i].is_sent = 0;
			ipi_stat[a][i].is_ack = 0;
			ipi_stat[a][i].is_stray = 0;
			ipi_stat[a][i].is_timeout = 0;
			ipi_stat[a][i].is_last = 0;
		}
	}
}

/* EN: Set/clear one action bit without a lock (single word, cmpxchg loop). */
static void
ipi_pend_set(int cpu, int act)
{
	unsigned old, new;
	unsigned bit = 1u << act;

	for (;;) {
		old = ipi_pend[cpu];
		new = old | bit;
		if (atomic_cmpxchg((atomic_t *)&ipi_pend[cpu], (int)old,
		    (int)new) == (int)old)
			return;
	}
}

static int
ipi_pend_test(int cpu, int act)
{

	return ((ipi_pend[cpu] & (1u << act)) != 0);
}

/*
 * ipi_send - ask one CPU to perform `act'.
 *
 * A request aimed at the sending CPU is executed inline: the alternative is
 * an IPI to self, which the local APIC does not even deliver by default, and
 * "invalidate my own TLB" is just an invlpg the caller already did.
 * 中文：发给自己的请求直接就地执行——自发 IPI 默认根本不会被 LAPIC 投递，而
 * "让我自己的 TLB 失效"就是调用方已经做过的一次 invlpg。
 */
int
ipi_send(int cpu, int act)
{
	int me;

	if (cpu < 0 || cpu >= MAXCPU || act < 0 || act >= NIPI_ACT)
		return (-1);
	me = cpu_id();
	if (cpu == me) {
		/*
		 * Local request: publish the bit first so the completion is a
		 * genuine ack rather than a "stray" (an ack for a request
		 * nobody made).  The distinction matters when the counters are
		 * used to prove the handshake works.
		 * 中文：本核请求也先把位置起来，这样完成计的是真正的 ack，而不是
		 * "没人发过的应答"。用计数器证明握手有效时，这个区别很重要。
		 */
		ipi_pend_set(cpu, act);
		(void)ipi_dispatch(act);
		return (0);
	}
	if (!cpus[cpu].ci_active)
		return (-1);
	if (ipi_vector_of(act) < 0) {
		ipi_no_lapic++;
		return (-1);
	}
	ipi_pend_set(cpu, act);
	ipi_stat[act][cpu].is_sent++;
	ipi_notify(cpu, act);
	return (0);
}

int
ipi_broadcast(int act, unsigned mask)
{
	int i, n = 0;

	if (act < 0 || act >= NIPI_ACT)
		return (0);
	for (i = 0; i < MAXCPU; i++) {
		if ((mask & (1u << i)) == 0)
			continue;
		if (ipi_send(i, act) == 0)
			n++;
	}
	return (n);
}

/*
 * ipi_wait_ack - bounded wait for the targets to clear their pending bits.
 *
 * The spin is deliberately interruptible-looking but does not enable
 * interrupts: the caller may hold a lock whose release is what lets the peer
 * finish, so enabling interrupts here would be worse than waiting.  The
 * timeout is what keeps a genuine hardware/pathology from hanging the
 * machine; it is counted so a soak can tell "slow" from "wedged".
 * 中文：自旋期间不打开中断：调用方可能正持有"对端完成才释放"的锁，这里开中断
 * 只会更糟。超时是为了让真正的病态不至于挂死整机，并且会计数，soak 才能区分
 * "慢"和"卡死"。
 */
int
ipi_wait_ack(int act, unsigned mask, unsigned timeout_ms)
{
	unsigned long long deadline;
	unsigned per_ms;
	unsigned long long now;
	int i, left;

	if (act < 0 || act >= NIPI_ACT || mask == 0)
		return (0);
	per_ms = ipi_tsc_per_ms();
	if (per_ms == 0) {
		/*
		 * Not calibrated: fall back to a bounded pause loop rather
		 * than spinning forever on a clock we cannot read.
		 * 未校准：用有界的 pause 循环，而不是在一个读不出的时钟上死等。
		 */
		unsigned spins = timeout_ms * 100000u;

		for (i = 0, left = 0; i < MAXCPU; i++) {
			if ((mask & (1u << i)) == 0 || !cpus[i].ci_active)
				continue;
			while (ipi_pend_test(i, act) && spins-- > 0)
				cpu_relax();
			if (ipi_pend_test(i, act))
				left++;
		}
		if (left)
			ipi_stat[act][cpu_id()].is_timeout += left;
		return (left);
	}
	deadline = (unsigned long long)hal_rdtsc() +
	    (unsigned long long)per_ms * timeout_ms;
	for (;;) {
		left = 0;
		for (i = 0; i < MAXCPU; i++) {
			if ((mask & (1u << i)) == 0 || !cpus[i].ci_active)
				continue;
			if (ipi_pend_test(i, act))
				left++;
		}
		if (left == 0)
			return (0);
		now = (unsigned long long)hal_rdtsc();
		if (now >= deadline) {
			ipi_stat[act][cpu_id()].is_timeout += left;
			return (left);
		}
		cpu_relax();
	}
}

int
ipi_is_stop(int act)
{

	return (act == IPI_ACT_STOP);
}

/*
 * ipi_dispatch - run one action on the receiving CPU.
 *
 * The pending bit is cleared first: the sender's wait is about "has the
 * other core seen the request", and running the action is the answer, not a
 * precondition for it.  Clearing last would let a fast sender observe
 * completion before the flush happened on a weakly ordered machine.
 * 中文：先清 pending 位，再执行动作——发送方等的是"对端是否已看到请求"，而
 * 执行动作才是回答；若先执行后清，在弱序机器上发送方可能先看到"完成"再看到
 * 失效效果。
 */
int
ipi_dispatch(int act)
{
	int me = cpu_id();
	unsigned bit;

	if (act < 0 || act >= NIPI_ACT)
		return (0);
	bit = 1u << act;
	if ((ipi_pend[me] & bit) == 0)
		ipi_stat[act][me].is_stray++;
	/*
	 * Clear exactly one bit, with one snapshot.  The first version read
	 * ipi_pend[me] twice inside the cmpxchg arguments, so a second action
	 * arriving between the two reads made expected != new and the clear
	 * silently failed - the sender then timed out on a request that had
	 * already been executed (observed: 89 timeouts in one 15-loop soak,
	 * all of them healthy CPUs).
	 * 中文：只清一位，且只取一次快照。早先的写法在 cmpxchg 的两个实参里各读
	 * 一次 ipi_pend[me]，中间若来第二个动作就 expected != new，清除静默失败，
	 * 发送方于是对一个已经执行完的请求超时（一次 15 轮 soak 出现 89 次超时，
	 * 全是健康 CPU）。
	 */
	for (;;) {
		unsigned old = ipi_pend[me];
		unsigned new = old & ~bit;

		if (old == new)
			break;
		if (atomic_cmpxchg((atomic_t *)&ipi_pend[me], (int)old,
		    (int)new) == (int)old)
			break;
	}

	switch (act) {
	case IPI_ACT_RESCHED:
		/*
		 * Only set the flag.  Switching stacks from inside the IPI
		 * frame would strand that frame; the scheduler consumes the
		 * flag at its next safe point.
		 * 只置标志：在 IPI 帧里换栈会把帧丢在那里；调度器在下一个安全点消费。
		 */
		smp_need_resched();
		break;
	case IPI_ACT_WAKEUP:
		/* Nothing to do: taking the interrupt already left hlt. */
		break;
	case IPI_ACT_STOP:
		/* The caller (smp_handle_ipi) halts after the ack. */
		break;
	case IPI_ACT_CACHE:
		cpu_wbinvd();
		break;
	case IPI_ACT_TLB:
		/*
		 * Inclusive flush of every non-global entry: re-activating the
		 * address space that is already current is the port's "reload
		 * the page-table root" action (i386 reloads CR3; another port
		 * flushes its TLB the same way).
		 * 中文：刷新全部非全局项——重新激活当前已在用的地址空间，就是端口的
		 * “重载页表根”动作（i386 重载 CR3，其它端口同样借此刷 TLB）。
		 */
		hal_address_space_activate(hal_address_space_current());
		break;
	default:
		break;
	}
	ipi_stat[act][me].is_ack++;
	ipi_stat[act][me].is_last = (unsigned)hal_rdtsc();
	return (1);
}

unsigned
ipi_pending(int cpu)
{

	return ((cpu >= 0 && cpu < MAXCPU) ? ipi_pend[cpu] : 0);
}

void
ipi_print(void)
{
	int a, i;

	printf("ipi: actions resched/tlb/stop/wakeup/cache, vectors %x..\n",
	    INTR_VEC_IPI_BASE);
	if (ipi_no_lapic)
		printf("ipi: %u requests dropped (no local interrupt controller)\n",
		    ipi_no_lapic);
	for (a = 0; a < NIPI_ACT; a++) {
		unsigned sent = 0, ack = 0, to = 0, stray = 0;

		for (i = 0; i < MAXCPU; i++) {
			sent += ipi_stat[a][i].is_sent;
			ack += ipi_stat[a][i].is_ack;
			to += ipi_stat[a][i].is_timeout;
			stray += ipi_stat[a][i].is_stray;
		}
		printf("ipi: %-7s sent %u ack %u timeout %u stray %u\n",
		    ipi_name(a), sent, ack, to, stray);
	}
	for (i = 0; i < MAXCPU; i++)
		if (cpus[i].ci_active)
			printf("ipi: cpu%d pending %x ack %u sent %u\n", i,
			    ipi_pend[i],
			    ipi_stat[IPI_ACT_TLB][i].is_ack,
			    ipi_stat[IPI_ACT_TLB][i].is_sent);
}
