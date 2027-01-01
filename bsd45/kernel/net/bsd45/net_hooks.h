/*
 * net_hooks.h - minimal declarations for non-network kernel files that need
 * to call into the network integration layer (without pulling in the whole
 * Lite2 compatibility header and its spl macros).
 */
#ifndef _NET_BSD45_HOOKS_H_
#define _NET_BSD45_HOOKS_H_

struct sysregs;
struct process;
struct kthread;

void	net_mem_init(void);
void	net_init(void);
void	net_clock_tick(void);
int	net_syscall_is_net(unsigned nr);
int	net_syscall_dispatch(unsigned nr, struct sysregs *r);
int	net_socket_rw(int fd, void *buf, int len, int is_write);
void	net_socket_addref(int idx);
void	net_socket_close_ref(int idx);
void	net_wait_cancel_proc(struct process *p);
void	net_wait_cancel_tcb(struct kthread *t);
int	net_sock_wait(int fd, unsigned events, int timeout, struct sysregs *r);
int	net_sock_wait_ex(int fd, unsigned events, int timeout,
	    struct sysregs *r, int ready_result);
int	net_sock_wait_multi(unsigned *fe, int n, int timeout,
	    struct sysregs *r);

#endif /* !_NET_BSD45_HOOKS_H_ */
