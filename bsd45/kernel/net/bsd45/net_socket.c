/*
 * net_socket.c - socket object table and descriptor references for BSD45.
 *
 * Lite2 sockets are not file objects; BSD45 keeps them in a fixed table and
 * stores the slot index in struct kfd (type FD_SOCKET).  Each descriptor
 * copy (fork, dup, dup2, fcntl F_DUPFD) takes a reference; the last close
 * runs soclose() and releases the table slot.  Syscalls hold a temporary
 * reference across net_lock to keep close() from freeing the socket while
 * an operation is in flight.
 */
#include <sys/um_private.h>
#include <sys/kernel.h>
#include <sys/socket.h>
#include <sys/socketvar.h>
#include <sys/mbuf.h>
#include <sys/errno.h>

#include "net_compat.h"

extern int soclose(struct socket *so);

#define	NET_NSOCK	256

struct net_sockent {
	int		ns_used;
	int		ns_refs;
	struct socket	*ns_so;
};

static struct net_sockent net_socks[NET_NSOCK];
static int net_socks_inited;

static void
net_sock_table_init(void)
{
	int i;

	if (net_socks_inited)
		return;
	for (i = 0; i < NET_NSOCK; i++) {
		net_socks[i].ns_used = 0;
		net_socks[i].ns_refs = 0;
		net_socks[i].ns_so = 0;
	}
	net_socks_inited = 1;
}

int
net_socket_alloc_locked(struct socket *so)
{
	int i;

	net_sock_table_init();
	if (so == 0)
		return (-1);
	for (i = 0; i < NET_NSOCK; i++) {
		if (!net_socks[i].ns_used) {
			net_socks[i].ns_used = 1;
			net_socks[i].ns_refs = 1;
			net_socks[i].ns_so = so;
			return (i);
		}
	}
	return (-1);
}

struct socket *
net_socket_ptr(int idx)
{
	if (idx < 0 || idx >= NET_NSOCK)
		return (0);
	if (!net_socks[idx].ns_used)
		return (0);
	return (net_socks[idx].ns_so);
}

static int
net_socket_is_used_locked(int idx)
{
	return (idx >= 0 && idx < NET_NSOCK && net_socks[idx].ns_used);
}

void
net_socket_addref(int idx)
{
	net_lock_enter();
	if (net_socket_is_used_locked(idx))
		net_socks[idx].ns_refs++;
	else
		printf("net_socket: addref invalid idx %d\n", idx);
	net_lock_exit();
}

/*
 * Release a temporary reference held by an in-flight operation.  Caller must
 * not hold net_lock.  If this was the last reference the socket is closed
 * here (same final path as the last descriptor close).
 */
void
net_socket_put(int idx)
{
	struct socket *so = 0;

	if (idx < 0 || idx >= NET_NSOCK)
		return;
	net_lock_enter();
	net_sock_table_init();
	if (!net_socks[idx].ns_used) {
		net_lock_exit();
		return;
	}
	if (net_socks[idx].ns_refs > 0)
		net_socks[idx].ns_refs--;
	if (net_socks[idx].ns_refs == 0) {
		so = net_socks[idx].ns_so;
		if (so != 0)
			net_socket_close_notify(so);
		net_socks[idx].ns_used = 0;
		net_socks[idx].ns_so = 0;
		if (so != 0)
			(void) soclose(so);
	}
	net_lock_exit();
}

/*
 * Drop a temporary reference while net_lock is already held.  The fd's own
 * reference guarantees the count cannot reach zero here (close() needs
 * net_lock to release its reference).
 */
void
net_socket_put_locked(int idx)
{
	if (idx < 0 || idx >= NET_NSOCK)
		return;
	if (!net_socks[idx].ns_used)
		return;
	if (net_socks[idx].ns_refs > 0)
		net_socks[idx].ns_refs--;
}

/*
 * Drop one descriptor reference (close/exit/close-on-exec).  Caller must not
 * hold net_lock or a fd slot lock.  The last reference closes the socket.
 */
void
net_socket_close_ref(int idx)
{
	struct socket *so = 0;

	if (idx < 0 || idx >= NET_NSOCK)
		return;
	net_sock_table_init();
	if (!net_is_ready())
		return;
	net_lock_enter();
	if (!net_socks[idx].ns_used) {
		net_lock_exit();
		return;
	}
	if (net_socks[idx].ns_refs > 0)
		net_socks[idx].ns_refs--;
	if (net_socks[idx].ns_refs == 0) {
		so = net_socks[idx].ns_so;
		if (so != 0)
			net_socket_close_notify(so);
		net_socks[idx].ns_used = 0;
		net_socks[idx].ns_so = 0;
		if (so != 0)
			(void) soclose(so);
	}
	net_lock_exit();
}

/*
 * Validate fd and take a temporary socket reference.  Lock order is
 * fd_slot_lock -> net_lock, matching fork/dup reference bumps.
 */
int
net_fd_acquire(int fd, int *idxp)
{
	struct kfd *fp;
	int idx;

	net_sock_table_init();
	if (cur == 0 || cur->uk_fds == 0)
		return (-EBADF);
	if (fd < 0 || fd >= NFD)
		return (-EBADF);
	qspin_lock(fd_slot_lock(cur, fd));
	fp = &cur->uk_fds[fd];
	if (!fp->used || fp->type != FD_SOCKET) {
		qspin_unlock(fd_slot_lock(cur, fd));
		return (-EBADF);
	}
	idx = fp->sockidx;
	if (idx < 0 || idx >= NET_NSOCK) {
		qspin_unlock(fd_slot_lock(cur, fd));
		return (-EBADF);
	}
	if (!net_is_ready()) {
		qspin_unlock(fd_slot_lock(cur, fd));
		return (-EBADF);
	}
	net_lock_enter();
	if (!net_socks[idx].ns_used || net_socks[idx].ns_so == 0) {
		net_lock_exit();
		qspin_unlock(fd_slot_lock(cur, fd));
		return (-EBADF);
	}
	net_socks[idx].ns_refs++;
	net_lock_exit();
	qspin_unlock(fd_slot_lock(cur, fd));
	if (idxp != 0)
		*idxp = idx;
	return (0);
}

/*
 * Install a socket slot into the current process's fd table.  flags carries
 * O_NONBLOCK if the socket should start non-blocking.  Returns fd or -EMFILE.
 */
int
net_fd_install_socket(int idx, int flags)
{
	struct kfd *fp;
	int fd;

	if (cur == 0 || cur->uk_fds == 0)
		return (-EBADF);
	qspin_lock(fd_lock_of(cur));
	for (fd = 3; fd < NFD; fd++) {
		qspin_lock(fd_slot_lock(cur, fd));
		fp = &cur->uk_fds[fd];
		if (!fp->used) {
			bzero(fp, sizeof(*fp));
			fp->used = 1;
			fp->type = FD_SOCKET;
			fp->sockidx = idx;
			fp->flags = O_RDWR | (flags & O_NONBLOCK);
			fp->rw = 3;
			fp->pipeidx = -1;
			fp->node = -1;
			qspin_unlock(fd_slot_lock(cur, fd));
			qspin_unlock(fd_lock_of(cur));
			return (fd);
		}
		qspin_unlock(fd_slot_lock(cur, fd));
	}
	qspin_unlock(fd_lock_of(cur));
	return (-EMFILE);
}
