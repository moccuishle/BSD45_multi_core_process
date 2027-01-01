/*
 * net_wait.c - readiness waiters for BSD45 sockets.
 *
 * A socket syscall never sleeps inside the Lite2 stack.  read/recv/accept/
 * connect wrappers in guest libc retry the non-blocking syscall and call
 * sock_wait(fd, events, timeout) between retries.  sock_wait checks readiness
 * under net_lock and either returns immediately or parks the calling TCB with
 * a waiter record; protocol wakeups (sowakeup -> net_socket_notify) and the
 * per-tick timeout scan wake exactly that TCB and write the result into its
 * saved user context, mirroring the pipe wait protocol.
 */
#include <sys/um_private.h>
#include <sys/kernel.h>
#include <sys/socket.h>
#include <sys/protosw.h>
#include <sys/socketvar.h>
#include <sys/mbuf.h>
#include <sys/errno.h>

#include "net_compat.h"

extern unsigned clock_get_ticks(void);
extern void kthread_block_tcb(void *wchan);
extern void proc_sched(void);
extern int smp_bkl_try_drop(void);

#define	NET_EV_READ	0x1
#define	NET_EV_WRITE	0x2

#define	NET_NWAITERS	512

struct net_waiter {
	int		nw_used;
	struct socket	*nw_so;
	unsigned	nw_events;
	struct process	*nw_p;
	struct kthread	*nw_t;
	struct sysregs	*nw_regs;
	unsigned	nw_deadline;
	int		nw_ready_result;
};

static struct net_waiter net_waiters[NET_NWAITERS];

static struct sysregs *
net_tcb_regs(struct kthread *t)
{
	if (t->t_proc != 0 && t->t_tid == t->t_proc->uk_pid)
		return (&t->t_proc->uk_regs);
	return (&t->t_regs);
}

static int
net_so_ready(struct socket *so, unsigned events)
{
	if (so == 0)
		return (0);
	if ((events & NET_EV_READ) && soreadable(so))
		return (1);
	if ((events & NET_EV_WRITE) && sowriteable(so))
		return (1);
	return (0);
}

int
net_wait_init(void)
{
	int i;

	for (i = 0; i < NET_NWAITERS; i++) {
		net_waiters[i].nw_used = 0;
		net_waiters[i].nw_so = 0;
		net_waiters[i].nw_p = 0;
		net_waiters[i].nw_t = 0;
		net_waiters[i].nw_regs = 0;
		net_waiters[i].nw_deadline = 0;
		net_waiters[i].nw_ready_result = 0;
	}
	return (0);
}

static void
net_wait_clear_slot(struct net_waiter *w)
{
	w->nw_used = 0;
	w->nw_so = 0;
	w->nw_events = 0;
	w->nw_p = 0;
	w->nw_t = 0;
	w->nw_regs = 0;
	w->nw_deadline = 0;
	w->nw_ready_result = 0;
}

/*
 * Wake one waiter record.  Caller holds net_lock.  The waiter slot (and any
 * other slots registered by the same TCB for a multi-fd wait) is cleared
 * before touching the process so close/exit/cancel cannot see a stale waiter
 * once the TCB is runnable.
 */
static void
net_wait_wake_slot(struct net_waiter *w, int result)
{
	struct process *p;
	struct kthread *t;
	struct sysregs *regs;
	int ready_result, i;

	if (!w->nw_used)
		return;
	p = w->nw_p;
	t = w->nw_t;
	regs = w->nw_regs;
	ready_result = w->nw_ready_result;
	net_wait_clear_slot(w);
	if (t != 0) {
		for (i = 0; i < NET_NWAITERS; i++) {
			if (net_waiters[i].nw_used &&
			    net_waiters[i].nw_t == t)
				net_wait_clear_slot(&net_waiters[i]);
		}
	}

	if (result == 0)
		result = (ready_result >= 0) ? ready_result : 0;
	else if (result == -ETIMEDOUT && ready_result < 0)
		result = 0;
	if (p == 0 || t == 0 || regs == 0)
		return;
	if (!t->t_used || KT_BASE(t->t_state) != KT_BLOCK)
		return;
	if (p->uk_state == P_STOPPED || p->uk_state == P_FREE ||
	    p->uk_state == P_EXITING || p->uk_state == P_ZOMBIE)
		return;
	tf_ret(regs) = (unsigned)result;
	if (p->uk_state == P_BLOCKED)
		p->uk_state = P_RUN;
	t->t_sleep_ticks++;
	sched_on_wake(t);
	sched_runnable(t, t->t_oncpu >= 0 ? t->t_oncpu : cpu_id());
	t->t_wchan = 0;
	if (t->t_oncpu >= 0)
		smp_resched_cpu(t->t_oncpu);
}

static int
net_wait_any(struct socket *so, unsigned events)
{
	int i, ready = 0;

	for (i = 0; i < NET_NWAITERS; i++) {
		if (net_waiters[i].nw_used && net_waiters[i].nw_so == so &&
		    (net_waiters[i].nw_events & events))
			ready = 1;
	}
	return (ready);
}

void
net_socket_notify(struct socket *so)
{
	int i;

	if (so == 0)
		return;
	if (!net_wait_any(so, NET_EV_READ | NET_EV_WRITE))
		return;
	for (i = 0; i < NET_NWAITERS; i++) {
		if (net_waiters[i].nw_used && net_waiters[i].nw_so == so)
			net_wait_wake_slot(&net_waiters[i], 0);
	}
}

void
net_socket_close_notify(struct socket *so)
{
	net_socket_notify(so);
}

void
net_wait_timer(void)
{
	unsigned now = clock_get_ticks();
	int i;

	for (i = 0; i < NET_NWAITERS; i++) {
		if (!net_waiters[i].nw_used || net_waiters[i].nw_deadline == 0)
			continue;
		if ((int)(now - net_waiters[i].nw_deadline) >= 0)
			net_wait_wake_slot(&net_waiters[i], -ETIMEDOUT);
	}
}

void
net_wait_cancel_proc(struct process *p)
{
	int i;

	if (p == 0)
		return;
	net_lock_enter();
	for (i = 0; i < NET_NWAITERS; i++) {
		if (net_waiters[i].nw_used && net_waiters[i].nw_p == p) {
			net_waiters[i].nw_used = 0;
			net_waiters[i].nw_so = 0;
			net_waiters[i].nw_p = 0;
			net_waiters[i].nw_t = 0;
			net_waiters[i].nw_regs = 0;
			net_waiters[i].nw_deadline = 0;
			net_waiters[i].nw_ready_result = 0;
		}
	}
	net_lock_exit();
}

void
net_wait_cancel_tcb(struct kthread *t)
{
	int i;

	if (t == 0)
		return;
	net_lock_enter();
	for (i = 0; i < NET_NWAITERS; i++) {
		if (net_waiters[i].nw_used && net_waiters[i].nw_t == t)
			net_wait_wake_slot(&net_waiters[i], -EINTR);
	}
	net_lock_exit();
}

/*
 * Wait for readiness.  Called from the sock_wait syscall with the BKL held.
 * timeout is in 100 Hz ticks: <0 infinite, 0 immediate poll, >0 deadline.
 * Returns 0 ready, -EWOULDBLOCK for timeout==0 not ready, -ETIMEDOUT,
 * -EBADF for a bad descriptor, or -ENOMEM if the waiter table is full.
 * Does not return when it parks the TCB (proc_sched resumes user directly).
 */
int
net_sock_wait_ex(int fd, unsigned events, int timeout, struct sysregs *r,
    int ready_result)
{
	struct process *p = cur;
	struct kthread *t = cur_thread;
	int idx, i, slot = -1, had;
	struct socket *so;
	struct net_waiter *w;
	struct sysregs *saved;

	if (p == 0 || t == 0)
		return (-EINVAL);
	if (events == 0 || (events & ~(NET_EV_READ | NET_EV_WRITE)) != 0)
		return (-EINVAL);
	if (net_fd_acquire(fd, &idx) != 0)
		return (-EBADF);

	net_lock_enter();
	so = net_socket_ptr(idx);
	if (so == 0) {
		net_lock_exit();
		net_socket_put(idx);
		return (-EBADF);
	}
	if (net_so_ready(so, events)) {
		net_lock_exit();
		net_socket_put(idx);
		return (0);
	}
	if (timeout == 0) {
		net_lock_exit();
		net_socket_put(idx);
		return (-EWOULDBLOCK);
	}
	for (i = 0; i < NET_NWAITERS; i++) {
		if (!net_waiters[i].nw_used) {
			slot = i;
			break;
		}
	}
	if (slot < 0) {
		net_lock_exit();
		net_socket_put(idx);
		return (-ENOMEM);
	}
	w = &net_waiters[slot];
	w->nw_used = 1;
	w->nw_so = so;
	w->nw_events = events;
	w->nw_p = p;
	w->nw_t = t;
	w->nw_ready_result = ready_result;
	saved = net_tcb_regs(t);
	w->nw_regs = saved;
	*saved = *r;
	if (timeout > 0)
		w->nw_deadline = clock_get_ticks() + (unsigned)timeout;
	else
		w->nw_deadline = 0;

	/*
	 * Drop our temporary socket reference while net_lock is held.  The
	 * fd's own reference cannot be removed yet because close() must take
	 * net_lock to release it, so refcnt stays >= 1 here.
	 */
	net_socket_put_locked(idx);

	/*
	 * Drop the BKL before parking.  Publishing the waiter and marking the
	 * TCB blocked while net_lock is held closes the lost-wakeup window:
	 * a waker on another CPU cannot acquire net_lock until we unlock,
	 * and by then t_state is KT_BLOCK.
	 */
	had = smp_bkl_try_drop();
	kthread_block_tcb(0);
	net_lock_exit();
	proc_sched();
	/* NOTREACHED */
	(void)had;
	return (0);
}

int
net_sock_wait(int fd, unsigned events, int timeout, struct sysregs *r)
{
	return (net_sock_wait_ex(fd, events, timeout, r, 0));
}

#define	NET_POLL_MAX	64

/*
 * Multi-fd readiness wait for select/poll.  fe[i] packs fd in bits 0..7 and
 * NET_EV_READ/NET_EV_WRITE in bits 8..15.  Returns 0 after parking/waking or
 * when a socket is already ready, 1 when the set contains a non-socket/bad fd
 * (caller falls back to fd_poll), or a negative errno.
 */
int
net_sock_wait_multi(unsigned *fe, int n, int timeout, struct sysregs *r)
{
	struct process *p = cur;
	struct kthread *t = cur_thread;
	struct socket *sos[NET_POLL_MAX];
	unsigned evs[NET_POLL_MAX];
	int idxs[NET_POLL_MAX], slots[NET_POLL_MAX];
	int i, j, idx, nwait = 0, slot, had, ready = 0;
	struct sysregs *saved;
	struct net_waiter *w;

	if (p == 0 || t == 0)
		return (-EINVAL);
	if (n <= 0 || n > NET_POLL_MAX)
		return (-EINVAL);
	if (timeout < -1)
		return (-EINVAL);

	/*
	 * Acquire socket references before taking net_lock: net_fd_acquire
	 * itself takes fd_slot_lock then net_lock.
	 */
	for (i = 0; i < n; i++) {
		int fd = (int)(fe[i] & 0xffu);
		unsigned ev = (fe[i] >> 8) & (NET_EV_READ | NET_EV_WRITE);

		if (ev == 0)
			continue;
		if (net_fd_acquire(fd, &idx) != 0) {
			for (j = 0; j < nwait; j++)
				net_socket_put(idxs[j]);
			return (1);
		}
		evs[nwait] = ev;
		idxs[nwait] = idx;
		nwait++;
	}
	if (nwait == 0)
		return (0);

	net_lock_enter();
	for (i = 0; i < nwait; i++) {
		sos[i] = net_socket_ptr(idxs[i]);
		if (sos[i] == 0) {
			for (j = 0; j < nwait; j++)
				net_socket_put_locked(idxs[j]);
			net_lock_exit();
			return (1);
		}
		if (net_so_ready(sos[i], evs[i]))
			ready = 1;
	}
	if (ready || timeout == 0) {
		for (j = 0; j < nwait; j++)
			net_socket_put_locked(idxs[j]);
		net_lock_exit();
		return (0);
	}
	for (i = 0; i < nwait; i++) {
		slot = -1;
		for (j = 0; j < NET_NWAITERS; j++) {
			if (!net_waiters[j].nw_used) {
				slot = j;
				break;
			}
		}
		if (slot < 0) {
			for (j = 0; j < i; j++)
				net_wait_clear_slot(&net_waiters[slots[j]]);
			for (j = 0; j < nwait; j++)
				net_socket_put_locked(idxs[j]);
			net_lock_exit();
			return (-ENOMEM);
		}
		slots[i] = slot;
		net_waiters[slot].nw_used = 2;	/* reserved */
	}
	saved = net_tcb_regs(t);
	*saved = *r;
	for (i = 0; i < nwait; i++) {
		w = &net_waiters[slots[i]];
		w->nw_used = 1;
		w->nw_so = sos[i];
		w->nw_events = evs[i];
		w->nw_p = p;
		w->nw_t = t;
		w->nw_regs = saved;
		w->nw_ready_result = -1;	/* multi wait: wake and timeout both return 0 */
		if (timeout > 0)
			w->nw_deadline = clock_get_ticks() + (unsigned)timeout;
		else
			w->nw_deadline = 0;
		net_socket_put_locked(idxs[i]);
	}
	had = smp_bkl_try_drop();
	kthread_block_tcb(0);
	net_lock_exit();
	proc_sched();
	/* NOTREACHED */
	(void)had;
	return (0);
}
