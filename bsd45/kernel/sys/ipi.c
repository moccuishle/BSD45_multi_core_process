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
/*
 * S574: pending is a level, not a completion record.  Coalesced requests can
 * share one pending bit, and the receiver clears that bit before running the
 * action.  Every send therefore takes a ticket and publishes its completion
 * only after the action has run.  A waiter compares complete >= ticket; an
 * older completion can never acknowledge a newer release request.
 */
static volatile unsigned ipi_ticket[NIPI_ACT][MAXCPU];
static volatile unsigned ipi_complete[NIPI_ACT][MAXCPU];
unsigned ipi_tlb_timeouts, ipi_tlb_delivery_fail;
unsigned ipi_fail_next_tlb;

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
			ipi_ticket[a][i] = 0;
			ipi_complete[a][i] = 0;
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
static unsigned
ipi_send_ticket(int cpu, int act)
{
	unsigned ticket;
	int me;

	if (cpu < 0 || cpu >= MAXCPU || act < 0 || act >= NIPI_ACT)
		return (0);
	me = cpu_id();
	if (cpu != me) {
		if (!cpus[cpu].ci_active)
			return (0);
		if (ipi_vector_of(act) < 0) {
			ipi_no_lapic++;
			return (0);
		}
	}
	ticket = (unsigned)atomic_fetch_add(
	    (atomic_t *)&ipi_ticket[act][cpu], 1) + 1;
	ipi_pend_set(cpu, act);
	if (cpu == me) {
		/*
		 * Local request: publish the bit first so the completion is a
		 * genuine ack rather than a "stray" (an ack for a request
		 * nobody made).  The distinction matters when the counters are
		 * used to prove the handshake works.
		 * 中文：本核请求也先把位置起来，这样完成计的是真正的 ack，而不是
		 * "没人发过的应答"。用计数器证明握手有效时，这个区别很重要。
		 */
		(void)ipi_dispatch(act);
		return (ticket);
	}
	ipi_stat[act][cpu].is_sent++;
	ipi_notify(cpu, act);
	return (ticket);
}

int
ipi_send(int cpu, int act)
{

	return (ipi_send_ticket(cpu, act) != 0 ? 0 : -1);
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

/*
 * Wait for exact tickets.  Sending all requests before waiting lets the
 * receiver coalesce several same-vector interrupts; ticket comparison still
 * makes the completion evidence exact for this caller.
 */
static int
ipi_wait_tickets(const unsigned *tickets, unsigned mask, unsigned timeout_ms)
{
	unsigned long long deadline = 0, per_ms = ipi_tsc_per_ms();
	unsigned spins = timeout_ms * 100000u;
	unsigned outstanding = mask;
	int i, unsafe = 0;

	if (per_ms != 0)
		deadline = (unsigned long long)hal_rdtsc() +
		    (unsigned long long)per_ms * timeout_ms;
	for (i = 0; i < MAXCPU; i++)
		if (tickets[i] == 0)
			outstanding &= ~(1u << i);
	while (outstanding != 0) {
		unsigned progressed = 0;

		for (i = 0; i < MAXCPU; i++) {
			if ((outstanding & (1u << i)) == 0)
				continue;
			if (ipi_complete[IPI_ACT_TLB][i] >= tickets[i]) {
				outstanding &= ~(1u << i);
				progressed = 1;
			}
		}
		if (outstanding == 0)
			break;
		if (per_ms == 0) {
			if (spins-- == 0)
				break;
		} else if ((unsigned long long)hal_rdtsc() >= deadline) {
			break;
		}
		if (!progressed)
			cpu_relax();
	}
	for (i = 0; i < MAXCPU; i++) {
		if ((outstanding & (1u << i)) == 0)
			continue;
		unsafe++;
		ipi_stat[IPI_ACT_TLB][cpu_id()].is_timeout++;
		ipi_tlb_timeouts++;
	}
	if (unsafe)
		sync_rmb();
	return (unsafe);
}

static unsigned
ipi_tlb_send_all(unsigned *tickets, unsigned *maskp)
{
	unsigned mask = 0;
	int me = cpu_id(), i;
	unsigned failed = 0;

	for (i = 0; i < MAXCPU; i++) {
		tickets[i] = 0;
		if (i == me || !cpus[i].ci_active)
			continue;
		tickets[i] = ipi_send_ticket(i, IPI_ACT_TLB);
		if (tickets[i] == 0) {
			failed++;
			ipi_tlb_delivery_fail++;
		} else {
			mask |= 1u << i;
		}
	}
	*maskp = mask;
	return (failed);
}

int
ipi_tlb_sync_all(unsigned timeout_ms)
{
	unsigned tickets[MAXCPU], mask;
	int unsafe;

	if (ipi_fail_next_tlb != 0) {
		ipi_fail_next_tlb--;
		ipi_tlb_timeouts++;
		return (1);
	}
	unsafe = (int)ipi_tlb_send_all(tickets, &mask);
	unsafe += ipi_wait_tickets(tickets, mask, timeout_ms);
	return (unsafe);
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
	int dispatched = 0;

	if (act < 0 || act >= NIPI_ACT)
		return (0);
	bit = 1u << act;
	for (;;) {
		unsigned ticket, old, new;

		/*
		 * Only a set pending bit may produce a completion.  In
		 * particular, do not sample a new ticket when old == new:
		 * a sender can increment the ticket between those two reads
		 * and the resulting empty dispatch would ack work it never
		 * executed.
		 */
		for (;;) {
			old = ipi_pend[me];
			if ((old & bit) == 0) {
				if (!dispatched)
					ipi_stat[act][me].is_stray++;
				return (dispatched);
			}
			new = old & ~bit;
			if (atomic_cmpxchg((atomic_t *)&ipi_pend[me],
			    (int)old, (int)new) == (int)old)
				break;
		}
		/*
		 * Snapshot after clearing.  A request whose send completed
		 * before this read is covered by the action below; one that
		 * arrives afterwards leaves the pending bit set and gets
		 * another pass before we return.
		 */
		ticket = ipi_ticket[act][me];

		switch (act) {
		case IPI_ACT_RESCHED:
			smp_need_resched();
			break;
		case IPI_ACT_WAKEUP:
			/* Taking the interrupt already left hlt. */
			break;
		case IPI_ACT_STOP:
			/* The arch caller parks after the ack. */
			break;
		case IPI_ACT_CACHE:
			cpu_wbinvd();
			break;
		case IPI_ACT_TLB:
			hal_address_space_activate(hal_address_space_current());
			break;
		default:
			break;
		}
		/* Publish completion only AFTER the action and its barrier. */
		sync_wmb();
		ipi_complete[act][me] = ticket;
		ipi_stat[act][me].is_ack++;
		ipi_stat[act][me].is_last = (unsigned)hal_rdtsc();
		dispatched = 1;
		if ((ipi_pend[me] & bit) == 0)
			return (1);
	}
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
