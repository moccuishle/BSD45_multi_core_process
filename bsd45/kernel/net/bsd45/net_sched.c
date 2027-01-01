/*
 * net_sched.c - network execution engine for BSD45.
 *
 * The 4.4BSD-Lite2 stack expects to run either at splnet() in a syscall or
 * from the software-interrupt dispatcher.  BSD45 has no process-context
 * piggybacking: a dedicated kernel thread (the "net" KLT) owns all protocol
 * timers, input queues and driver polling, and every entry into Lite2 is
 * serialized by net_lock.  Syscalls take net_lock only around stack calls
 * and never sleep while holding it; user blocking is done by net_wait.c.
 */
#include <sys/um_private.h>
#include <sys/kernel.h>
#include <sys/socket.h>
#include <sys/socketvar.h>
#include <sys/mbuf.h>
#include <sys/uio.h>
#include <sys/sockio.h>
#include <sys/errno.h>

#include <net/if.h>
#include <net/route.h>
#include <net/netisr.h>
#include <netinet/in.h>
#include <netinet/in_var.h>
#include <netinet/in_systm.h>
#include <netinet/ip.h>
#include <netinet/if_ether.h>

#include "net_compat.h"

extern int netisr;
extern int softem;
extern struct ifnet loif;
extern void ipintr(void);
extern void arpintr(void);
extern void net_time_init(void);
extern void net_time_update(void);
extern void net_random_seed(u_long seed);
extern unsigned clock_get_ticks(void);

struct qspinlock net_lock;
static int net_lock_inited;
static struct qspinlock net_sched_lock;
static int net_sched_lock_inited;
static volatile int net_sched_pending;
static struct kthread *net_thread;
static volatile int net_inited;
static volatile int net_ready;

static void net_thread_entry(void *arg);

void
net_lock_enter(void)
{
	if (!net_lock_inited) {
		qspin_init(&net_lock);
		net_lock_inited = 1;
	}
	qspin_lock(&net_lock);
}

void
net_lock_exit(void)
{
	qspin_unlock(&net_lock);
}

int
net_is_ready(void)
{
	return (net_ready);
}

void
net_wake(void)
{
	unsigned flags;

	if (!net_sched_lock_inited) {
		qspin_init(&net_sched_lock);
		net_sched_lock_inited = 1;
	}
	flags = qspin_lock_irqsave(&net_sched_lock);
	net_sched_pending = 1;
	if (net_thread != 0 && KT_BASE(net_thread->t_state) == KT_BLOCK)
		kthread_wake(net_thread);
	qspin_unlock_irqrestore(&net_sched_lock, flags);
}

void
net_netisr_scheduled(void)
{
	net_wake();
}

void
net_clock_tick(void)
{
	if (!net_inited)
		return;
	net_wake();
}

/* ---------------------------------------------------------------- timers */

#define	NTIMERS		512
struct net_timer {
	void	(*nt_func)(void *);
	void	*nt_arg;
	unsigned nt_due;
	int	nt_active;
};
static struct net_timer net_timers[NTIMERS];

void
timeout(void (*func)(void *), void *arg, int ticks)
{
	int i, slot = -1;

	if (func == 0)
		return;
	if (ticks <= 0)
		ticks = 1;
	for (i = 0; i < NTIMERS; i++) {
		if (net_timers[i].nt_active &&
		    net_timers[i].nt_func == func &&
		    net_timers[i].nt_arg == arg)
			return;
		if (!net_timers[i].nt_active && slot < 0)
			slot = i;
	}
	if (slot < 0) {
		printf("net_timer: table full\n");
		return;
	}
	net_timers[slot].nt_func = func;
	net_timers[slot].nt_arg = arg;
	net_timers[slot].nt_due = clock_get_ticks() + (unsigned)ticks;
	net_timers[slot].nt_active = 1;
}

void
untimeout(void (*func)(void *), void *arg)
{
	int i;

	for (i = 0; i < NTIMERS; i++) {
		if (net_timers[i].nt_active &&
		    net_timers[i].nt_func == func &&
		    net_timers[i].nt_arg == arg) {
			net_timers[i].nt_active = 0;
			net_timers[i].nt_func = 0;
			net_timers[i].nt_arg = 0;
			return;
		}
	}
}

void
net_timer_run(void)
{
	unsigned now;
	int i, guard;
	void (*fn)(void *);
	void *arg;

	now = clock_get_ticks();
	for (guard = 0; guard < 4; guard++) {
		for (i = 0; i < NTIMERS; i++) {
			if (!net_timers[i].nt_active)
				continue;
			if ((int)(now - net_timers[i].nt_due) < 0)
				continue;
			fn = net_timers[i].nt_func;
			arg = net_timers[i].nt_arg;
			net_timers[i].nt_active = 0;
			net_timers[i].nt_func = 0;
			net_timers[i].nt_arg = 0;
			if (fn != 0)
				fn(arg);
		}
		now = clock_get_ticks();
	}
}

/* ------------------------------------------------------- input dispatch */

void
net_input_dispatch(void)
{
	int bits, loops = 0;

	for (loops = 0; loops < 2048; loops++) {
		bits = netisr;
		if (bits == 0)
			break;
		if (bits & (1 << NETISR_ARP)) {
			netisr &= ~(1 << NETISR_ARP);
			arpintr();
		}
		if (bits & (1 << NETISR_IP)) {
			netisr &= ~(1 << NETISR_IP);
			ipintr();
		}
		/* Clear unsupported/obsolete bits so we cannot spin. */
		if (bits & ~((1 << NETISR_ARP) | (1 << NETISR_IP))) {
			netisr &= ((1 << NETISR_ARP) | (1 << NETISR_IP));
		}
	}
	if (netisr == 0)
		softem = 0;
	else
		net_wake();
}

/* Weak driver hooks; driver/e1000.c overrides these once compiled. */
__attribute__((weak)) void
net_driver_init(void)
{
}

__attribute__((weak)) void
net_driver_poll(void)
{
}

__attribute__((weak)) int
net_driver_tx_pending(void)
{
	return (0);
}

static void
net_thread_entry(void *arg)
{
	unsigned flags;

	(void)arg;
	for (;;) {
		if (!net_sched_lock_inited) {
			qspin_init(&net_sched_lock);
			net_sched_lock_inited = 1;
		}
		flags = qspin_lock_irqsave(&net_sched_lock);
		if (!net_sched_pending) {
			kthread_block_prepare();
			qspin_unlock_irqrestore(&net_sched_lock, flags);
			kthread_block_commit();
			continue;
		}
		net_sched_pending = 0;
		qspin_unlock_irqrestore(&net_sched_lock, flags);

		net_lock_enter();
		net_time_update();
		net_timer_run();
		net_input_dispatch();
		net_driver_poll();
		net_wait_timer();
		net_lock_exit();
	}
}

/* ------------------------------------------------------------- init */

static void
net_config_loopback(void)
{
	struct socket so;
	struct ifreq ifr;
	struct sockaddr_in *sin;
	int error;

	bzero(&so, sizeof(so));
	so.so_state = SS_PRIV;
	bzero(&ifr, sizeof(ifr));
	ifr.ifr_name[0] = 'l';
	ifr.ifr_name[1] = 'o';
	ifr.ifr_name[2] = '0';
	ifr.ifr_name[3] = 0;
	sin = (struct sockaddr_in *)&ifr.ifr_addr;
	sin->sin_len = sizeof(*sin);
	sin->sin_family = AF_INET;
	sin->sin_addr.s_addr = htonl(0x7f000001UL);
	error = in_control(&so, SIOCSIFADDR, (caddr_t)&ifr, &loif);
	if (error)
		printf("net: lo0 address config failed: %d\n", error);
	else
		printf("net: lo0 127.0.0.1/8 up\n");
}

void
net_init(void)
{
	if (net_inited)
		return;
	net_inited = 1;
	if (!net_lock_inited) {
		qspin_init(&net_lock);
		net_lock_inited = 1;
	}
	net_time_init();
	net_random_seed(clock_get_ticks() ^ (u_long)0x5a17c0de);
	net_wait_init();

	net_lock_enter();
	mbinit();
	domaininit();
	route_init();
	loopattach(0);
	ifinit();
	net_config_loopback();
	net_driver_init();
	net_lock_exit();

	net_thread = kthread_spawn("net", net_thread_entry, 0);
	if (net_thread == 0) {
		printf("net: failed to spawn net kernel thread\n");
		return;
	}
	net_ready = 1;
	net_wake();
}
