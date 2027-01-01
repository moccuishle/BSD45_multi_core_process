/*
 * net_compat.h - BSD45 integration layer for the 4.4BSD-Lite2 network stack.
 *
 * The Lite2 stack was written for a single-CPU BSD kernel with a global
 * spl-based network critical section, long sleeps inside socket calls, and
 * the legacy VFS `struct file' file table.  BSD45 has none of those: it has
 * a big kernel lock around syscalls, per-CPU user threads and kernel threads,
 * and a small `struct kfd' descriptor table.  This header is the contract
 * between the Lite2 protocol code and the BSD45 adaptation files under
 * kernel/net/bsd45.
 */
#ifndef _NET_BSD45_NET_COMPAT_H_
#define _NET_BSD45_NET_COMPAT_H_

#include <sys/param.h>
#include <sys/types.h>

struct socket;
struct process;
struct sysregs;
struct kthread;
struct qspinlock;

/* Fixed kernel VA window owned by the network memory allocator (4 MB). */
#ifndef KVA_NET
#define	KVA_NET			0xFA800000u
#endif
#define	KVA_NET_SIZE		(4u * 1024 * 1024)

/*
 * Global stack lock.  Every entry into the Lite2 protocol code (socket
 * syscalls, RX/TX processing, protocol timers) holds this lock.  It is a
 * leaf relative to the BKL: the BKL may be held when taking net_lock, never
 * the other way round.  The interrupt/NIC path never takes a blocking lock
 * while holding it.
 */
extern struct qspinlock net_lock;
void	net_lock_enter(void);
void	net_lock_exit(void);

/* The legacy i386 spl calls rewrite the global 8259 mask and are not SMP
 * safe; network code is serialized by net_lock, so spl becomes a marker. */
#define	splimp()	0
#define	splnet()	0
#define	splx(s)		((void)(s))

/* Memory subsystem (net_mem.c). */
void	net_mem_init(void);
int	net_mbuf_pool_init(void);
int	net_mbuf_cluster_avail(void);
unsigned net_mem_used(void);

/* Protocol/timer/wakeup plumbing (net_sched.c, net_wait.c). */
void	net_wake(void);
void	net_clock_tick(void);
void	net_timer_run(void);
void	net_wait_timer(void);
void	net_init(void);
int	net_is_ready(void);
void	net_input_dispatch(void);
void	net_socket_notify(struct socket *so);
void	net_socket_close_notify(struct socket *so);
int	net_wait_init(void);
void	net_time_init(void);
void	net_time_update(void);
void	net_random_seed(u_long seed);

/* Socket descriptor table (net_socket.c). */
int	net_socket_alloc_locked(struct socket *so);
struct socket *net_socket_ptr(int idx);
void	net_socket_addref(int idx);
void	net_socket_put(int idx);
void	net_socket_put_locked(int idx);
void	net_socket_close_ref(int idx);
int	net_fd_acquire(int fd, int *idxp);
int	net_fd_install_socket(int idx, int flags);

/* Wait/blocking (net_wait.c). */
int	net_sock_wait(int fd, unsigned events, int timeout, struct sysregs *r);
int	net_sock_wait_ex(int fd, unsigned events, int timeout, struct sysregs *r,
	    int ready_result);
int	net_sock_wait_multi(unsigned *fe, int n, int timeout,
	    struct sysregs *r);
void	net_wait_cancel_proc(struct process *p);
void	net_wait_cancel_tcb(struct kthread *t);

/* Socket syscall operations (net_syscall.c). */
int	net_socket_send(int fd, void *buf, int len, int flags, void *addr_desc);
int	net_socket_recv(int fd, void *buf, int len, int flags, void *addr_desc);
int	net_socket_rw(int fd, void *buf, int len, int is_write);
int	net_syscall_dispatch(unsigned nr, struct sysregs *r);
int	net_syscall_is_net(unsigned nr);

/* schednetisr hook used by net/netisr.h. */
void	net_netisr_scheduled(void);

/* Driver hooks implemented by driver/e1000.c (weak empty until present). */
void	net_driver_init(void);
void	net_driver_poll(void);
int	net_driver_tx_pending(void);

#endif /* !_NET_BSD45_NET_COMPAT_H_ */
