/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * ipi.h - core-to-core interrupt actions (S440, step 3 of the multi-core
 * interrupt design).
 *
 * The design asks for two things that the old code conflated:
 *
 *   (a) a *request* layer - "this mapping changed, every CPU that could have
 *       cached it must drop it", or "this CPU should look at the run queue";
 *   (b) a *notification* layer - how the request physically reaches the other
 *       core.  On x86 that is a fixed-delivery IPI through the local APIC; on
 *       ARM it is an SGI through the GIC; on MIPS it is a software interrupt
 *       bit.  Only ipi_notify() knows which.
 *
 * Everything above this header asks for (a) and never writes an APIC
 * register, so a port to another interrupt controller changes one function
 * instead of every call site.
 * 中文：设计要的两件事，旧代码混在一起：(a) 请求层——"映射改了，缓存过它的核
 * 必须丢弃"、"这个核该看一眼运行队列"；(b) 通知层——请求怎么物理送达。x86 是
 * LAPIC 固定投递 IPI，ARM 是 GIC SGI，MIPS 是软件中断位。只有 ipi_notify()
 * 知道是哪一种。上层只发请求，不碰任何控制器寄存器。
 *
 * Every action also carries an acknowledgement: the sender can wait for the
 * targets to report "done" with a bounded timeout, and a timeout is counted
 * instead of being silent.  Without that, "I invalidated the TLB everywhere"
 * is only a hope - the peer may still be running with the stale entry.
 * 中文：每个动作都带应答：发送方可以带超时地等目标核报"完成"，超时会计数而不是
 * 无声无息。没有应答，"我已经在所有核上失效了 TLB"只是一句愿望——对端可能
 * 还带着旧表项在跑。
 */
#ifndef _SYS_IPI_H_
#define _SYS_IPI_H_

/* Action numbers.  These are the "software interrupt numbers" of the design. */
enum ipi_action {
	IPI_ACT_RESCHED = 0,	/* look at the run queue again          */
	IPI_ACT_TLB,		/* drop cached translations             */
	IPI_ACT_STOP,		/* park this CPU (halt handshake)       */
	IPI_ACT_WAKEUP,		/* leave hlt / idle                     */
	IPI_ACT_CACHE,		/* cache maintenance (wbinvd)           */
	NIPI_ACT
};

/* 作用：处理器间中断（IPI）统计 */
struct ipi_stat {
	/* is_sent：系统接口定义字段 is_sent（类型 unsigned） */
	unsigned is_sent;	/* requests sent to this CPU        */
	/* is_ack：系统接口定义字段 is_ack（类型 unsigned） */
	unsigned is_ack;	/* requests this CPU completed      */
	/* is_stray：系统接口定义字段 is_stray（类型 unsigned） */
	unsigned is_stray;	/* completion with nothing pending  */
	/* is_timeout：is：超时时间 */
	unsigned is_timeout;	/* sender gave up waiting           */
	/* is_last：is：末项 */
	unsigned is_last;	/* rdtsc of the last completion     */
};

void	ipi_init(void);
const char *ipi_name(int act);

/* Request layer.  `mask' is a bitmask of CPU indices. */
int	ipi_send(int cpu, int act);
int	ipi_broadcast(int act, unsigned mask);
/*
 * Wait until every CPU in `mask' has completed `act' (or the timeout
 * expires).  Returns the number of CPUs still outstanding; a non-zero
 * return also bumps the timeout counter for this action.
 */
int	ipi_wait_ack(int act, unsigned mask, unsigned timeout_ms);

/*
 * S574: send a TLB flush to every other active CPU and wait for those exact
 * requests to finish.  Returns the number of CPUs whose flush could not be
 * confirmed (including delivery failures).  Callers must treat nonzero as
 * "do not free pages whose translations may still be cached".
 */
int	ipi_tlb_sync_all(unsigned timeout_ms);
extern unsigned ipi_fail_next_tlb;

/* Called from the arch ISR: clears the pending bit, runs the action, acks. */
int	ipi_dispatch(int act);
/* 1 when the interrupted CPU must halt after the ack (IPI_ACT_STOP). */
int	ipi_is_stop(int act);

unsigned ipi_pending(int cpu);		/* bitmask of outstanding actions */
void	ipi_print(void);

/* ---- arch half (implemented in the port's smp.c) ---- */
int	ipi_vector_of(int act);		/* action -> interrupt vector */
int	ipi_action_of_vector(int vec);	/* interrupt vector -> action, or -1 */
void	ipi_notify(int cpu, int act);	/* send (a): the only controller-  */
					/* specific step                  */
unsigned ipi_tsc_per_ms(void);		/* calibration for the timeout     */

#endif /* _SYS_IPI_H_ */
