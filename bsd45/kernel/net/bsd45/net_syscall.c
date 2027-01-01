/*
 * net_syscall.c - BSD45 socket syscalls (numbers 471..485).
 *
 * Thin, non-blocking entry points into Lite2 socket operations.  Guest libc
 * supplies blocking semantics by retrying after sock_wait(483); keeping the
 * kernel path non-blocking means the Lite2 stack never sleeps inside a
 * syscall and can be serialized by net_lock.
 */
#include <sys/um_private.h>
#include <sys/kernel.h>
#include <sys/socket.h>
#include <sys/protosw.h>
#include <sys/socketvar.h>
#include <sys/mbuf.h>
#include <sys/uio.h>
#include <sys/errno.h>

#include <net/if.h>
#include <netinet/in.h>
#include <netinet/in_systm.h>
#include <netinet/ip.h>
#include <netinet/ip_var.h>

#include "net_compat.h"

extern int ucopyin(void *udaddr, void *kaddr, unsigned len);
extern int ucopyout(void *kaddr, void *udaddr, unsigned len);
extern int user_ok(unsigned p, unsigned len);
extern int user_ok_w(unsigned p, unsigned len);
extern int socreate(int dom, struct socket **aso, int type, int proto);
extern int sobind(struct socket *so, struct mbuf *nam);
extern int solisten(struct socket *so, int backlog);
extern int soaccept(struct socket *so, struct mbuf *nam);
extern int soconnect(struct socket *so, struct mbuf *nam);
extern int sosend(struct socket *so, struct mbuf *addr, struct uio *uio,
	    struct mbuf *top, struct mbuf *control, int flags);
extern int soreceive(struct socket *so, struct mbuf **paddr, struct uio *uio,
	    struct mbuf **mp0, struct mbuf **controlp, int *flagsp);
extern int soshutdown(struct socket *so, int how);
extern int sosetopt(struct socket *so, int level, int optname, struct mbuf *m0);
extern int sogetopt(struct socket *so, int level, int optname, struct mbuf **mp);
extern void soqinsque(struct socket *head, struct socket *so, int q);
extern int soqremque(struct socket *so, int q);
extern int soclose(struct socket *so);
extern void fd_close_common(int fd, int bklfree);

#define	NET_SYS_SOCKET		471
#define	NET_SYS_BIND		472
#define	NET_SYS_LISTEN		473
#define	NET_SYS_ACCEPT		474
#define	NET_SYS_CONNECT		475
#define	NET_SYS_SENDTO		476
#define	NET_SYS_RECVFROM	477
#define	NET_SYS_SHUTDOWN	478
#define	NET_SYS_SETSOCKOPT	479
#define	NET_SYS_GETSOCKOPT	480
#define	NET_SYS_GETSOCKNAME	481
#define	NET_SYS_GETPEERNAME	482
#define	NET_SYS_SOCKWAIT	483
#define	NET_SYS_SEND		484
#define	NET_SYS_RECV		485

#define	NET_OPTMAX	512

struct net_sa_desc {
	void		*sa;
	unsigned	salen;
};

int
net_syscall_is_net(unsigned nr)
{
	return (nr >= NET_SYS_SOCKET && nr <= NET_SYS_RECV);
}

static int
net_copyin_sa(void *usa, unsigned ulen, struct sockaddr_in *sin)
{
	int e;

	if (usa == 0 || ulen < sizeof(struct sockaddr_in))
		return (EINVAL);
	e = ucopyin(usa, sin, sizeof(*sin));
	if (e != 0)
		return (EFAULT);
	if (sin->sin_family != AF_INET)
		return (EAFNOSUPPORT);
	return (0);
}

static struct mbuf *
net_sa_to_mbuf(struct sockaddr_in *sin)
{
	struct mbuf *m;

	m = m_get(M_WAIT, MT_SONAME);
	if (m == 0)
		return (0);
	m->m_len = sizeof(*sin);
	bcopy(sin, mtod(m, caddr_t), sizeof(*sin));
	return (m);
}

static int
net_copyout_sa(struct sockaddr_in *sin, void *usa, int *ulenp)
{
	int ulen, n, e;

	if (ulenp == 0)
		return (0);
	e = ucopyin(ulenp, &ulen, sizeof(ulen));
	if (e != 0)
		return (EFAULT);
	if (ulen < 0)
		return (EINVAL);
	if (usa != 0 && ulen > 0) {
		n = ulen;
		if (n > (int)sizeof(*sin))
			n = (int)sizeof(*sin);
		e = ucopyout(sin, usa, (unsigned)n);
		if (e != 0)
			return (EFAULT);
	}
	n = (int)sizeof(*sin);
	if (ucopyout(&n, ulenp, sizeof(n)) != 0)
		return (EFAULT);
	return (0);
}

static void
net_uio_init(struct uio *auio, struct iovec *iov, void *buf, int len, int rw)
{
	bzero(auio, sizeof(*auio));
	iov->iov_base = (char *)buf;
	iov->iov_len = (size_t)len;
	auio->uio_iov = iov;
	auio->uio_iovcnt = 1;
	auio->uio_offset = 0;
	auio->uio_resid = len;
	auio->uio_segflg = UIO_USERSPACE;
	auio->uio_rw = (enum uio_rw)rw;
	auio->uio_procp = cur;
}

/*
 * Shared send path.  flags always includes MSG_DONTWAIT; returns bytes sent
 * or negative errno.  addr_desc is packed struct net_sa_desc for sendto, or
 * NULL for send()/write().
 */
int
net_socket_send(int fd, void *buf, int len, int flags, void *addr_desc)
{
	struct sockaddr_in sin;
	struct net_sa_desc desc;
	struct mbuf *addr = 0;
	struct uio auio;
	struct iovec iov;
	struct socket *so;
	int idx, error, sent;

	if (len < 0)
		return (-EINVAL);
	if (len > 0 && !user_ok((unsigned)buf, (unsigned)len))
		return (-EFAULT);
	if (addr_desc != 0) {
		if (ucopyin(addr_desc, &desc, sizeof(desc)) != 0)
			return (-EFAULT);
		if (desc.sa != 0 && desc.salen != 0) {
			error = net_copyin_sa(desc.sa, desc.salen, &sin);
			if (error)
				return (-error);
			addr = net_sa_to_mbuf(&sin);
			if (addr == 0)
				return (-ENOBUFS);
		}
	}
	if (net_fd_acquire(fd, &idx) != 0) {
		if (addr)
			m_freem(addr);
		return (-EBADF);
	}
	net_lock_enter();
	so = net_socket_ptr(idx);
	if (so == 0) {
		net_lock_exit();
		net_socket_put(idx);
		if (addr)
			m_freem(addr);
		return (-EBADF);
	}
	so->so_state |= SS_NBIO;
	net_uio_init(&auio, &iov, buf, len, UIO_WRITE);
	error = sosend(so, addr, &auio, (struct mbuf *)0, (struct mbuf *)0,
	    flags | MSG_DONTWAIT);
	sent = len - auio.uio_resid;
	net_lock_exit();
	net_socket_put(idx);
	if (addr)
		m_freem(addr);
	if (error != 0) {
		if ((error == EWOULDBLOCK || error == EAGAIN) && sent > 0)
			return (sent);
		return (-error);
	}
	return (sent);
}

/*
 * Shared receive path.  Returns bytes received (0 = EOF) or negative errno.
 */
int
net_socket_recv(int fd, void *buf, int len, int flags, void *addr_desc)
{
	struct sockaddr_in from;
	struct sockaddr_in *sinptr;
	struct net_sa_desc desc;
	struct mbuf *paddr = 0;
	struct uio auio;
	struct iovec iov;
	struct socket *so;
	int idx, error, got, have_from = 0, fflags;
	unsigned salen_cap = 0;

	if (len < 0)
		return (-EINVAL);
	if (len > 0 && !user_ok_w((unsigned)buf, (unsigned)len))
		return (-EFAULT);
	bzero(&desc, sizeof(desc));
	if (addr_desc != 0) {
		if (ucopyin(addr_desc, &desc, sizeof(desc)) != 0)
			return (-EFAULT);
		if (desc.sa != 0 && desc.salen > 0) {
			if (!user_ok_w((unsigned)desc.sa, desc.salen))
				return (-EFAULT);
			salen_cap = desc.salen;
		}
	}
	if (net_fd_acquire(fd, &idx) != 0)
		return (-EBADF);
	net_lock_enter();
	so = net_socket_ptr(idx);
	if (so == 0) {
		net_lock_exit();
		net_socket_put(idx);
		return (-EBADF);
	}
	so->so_state |= SS_NBIO;
	net_uio_init(&auio, &iov, buf, len, UIO_READ);
	fflags = flags | MSG_DONTWAIT;
	error = soreceive(so, &paddr, &auio, (struct mbuf **)0,
	    (struct mbuf **)0, &fflags);
	got = len - auio.uio_resid;
	if (paddr != 0) {
		sinptr = mtod(paddr, struct sockaddr_in *);
		if (sinptr->sin_family == AF_INET && salen_cap > 0 &&
		    paddr->m_len >= (int)sizeof(struct sockaddr_in)) {
			bcopy(sinptr, &from, sizeof(from));
			have_from = 1;
		}
	}
	net_lock_exit();
	net_socket_put(idx);
	if (paddr)
		m_freem(paddr);

	if (addr_desc != 0) {
		if (have_from) {
			unsigned n = salen_cap;
			if (n > sizeof(from))
				n = sizeof(from);
			if (desc.sa != 0 && n > 0)
				(void) ucopyout(&from, desc.sa, n);
			desc.salen = sizeof(from);
		}
		(void) ucopyout(&desc, addr_desc, sizeof(desc));
	}
	if (error != 0) {
		if (got > 0)
			return (got);
		return (-error);
	}
	return (got);
}

int
net_socket_rw(int fd, void *buf, int len, int is_write)
{
	if (is_write)
		return (net_socket_send(fd, buf, len, 0, 0));
	return (net_socket_recv(fd, buf, len, 0, 0));
}

int
net_syscall_dispatch(unsigned nr, struct sysregs *r)
{
	unsigned u1, u2, u3, u4, u5;
	int arg1, arg2, arg3, arg4, arg5;
	int fd, idx, error, ret = 0;
	struct socket *so, *nso;
	struct mbuf *nam, *m;
	struct sockaddr_in sin, peer;
	struct net_sa_desc desc;
	struct iovec iov;
	struct uio auio;
	int have_peer = 0;

	if (!net_syscall_is_net(nr))
		return (0);
	if (!net_is_ready()) {
		tf_ret(r) = (unsigned)-ENETDOWN;
		return (1);
	}
	u1 = tf_arg1(r); u2 = tf_arg2(r); u3 = tf_arg3(r);
	u4 = tf_arg4(r); u5 = tf_arg5(r);
	arg1 = (int)u1; arg2 = (int)u2; arg3 = (int)u3;
	arg4 = (int)u4; arg5 = (int)u5;
	(void)arg4; (void)arg5; (void)desc; (void)iov; (void)auio;

	switch (nr) {
	case NET_SYS_SOCKET: {
		struct socket *so2 = 0;

		net_lock_enter();
		error = socreate(arg1, &so2, arg2, arg3);
		if (error != 0) {
			net_lock_exit();
			tf_ret(r) = (unsigned)-error;
			break;
		}
		so2->so_state |= SS_NBIO | SS_PRIV;
		idx = net_socket_alloc_locked(so2);
		if (idx < 0) {
			(void) soclose(so2);
			net_lock_exit();
			tf_ret(r) = (unsigned)-EMFILE;
			break;
		}
		net_lock_exit();
		fd = net_fd_install_socket(idx, 0);
		if (fd < 0) {
			net_socket_close_ref(idx);
			tf_ret(r) = (unsigned)fd;
			break;
		}
		tf_ret(r) = (unsigned)fd;
		break;
	}
	case NET_SYS_BIND: {
		error = net_copyin_sa((void *)u2, u3, &sin);
		if (error != 0) {
			tf_ret(r) = (unsigned)-error;
			break;
		}
		nam = net_sa_to_mbuf(&sin);
		if (nam == 0) {
			tf_ret(r) = (unsigned)-ENOBUFS;
			break;
		}
		if (net_fd_acquire(arg1, &idx) != 0) {
			m_freem(nam);
			tf_ret(r) = (unsigned)-EBADF;
			break;
		}
		net_lock_enter();
		so = net_socket_ptr(idx);
		error = (so != 0) ? sobind(so, nam) : EBADF;
		net_lock_exit();
		net_socket_put(idx);
		m_freem(nam);
		tf_ret(r) = (unsigned)(error ? -error : 0);
		break;
	}
	case NET_SYS_LISTEN: {
		if (net_fd_acquire(arg1, &idx) != 0) {
			tf_ret(r) = (unsigned)-EBADF;
			break;
		}
		net_lock_enter();
		so = net_socket_ptr(idx);
		error = (so != 0) ? solisten(so, arg2) : EBADF;
		net_lock_exit();
		net_socket_put(idx);
		tf_ret(r) = (unsigned)(error ? -error : 0);
		break;
	}
	case NET_SYS_CONNECT: {
		error = net_copyin_sa((void *)u2, u3, &sin);
		if (error != 0) {
			tf_ret(r) = (unsigned)-error;
			break;
		}
		nam = net_sa_to_mbuf(&sin);
		if (nam == 0) {
			tf_ret(r) = (unsigned)-ENOBUFS;
			break;
		}
		if (net_fd_acquire(arg1, &idx) != 0) {
			m_freem(nam);
			tf_ret(r) = (unsigned)-EBADF;
			break;
		}
		net_lock_enter();
		so = net_socket_ptr(idx);
		if (so == 0) {
			error = EBADF;
		} else {
			error = soconnect(so, nam);
			if (error == 0 && (so->so_state & SS_ISCONNECTING) &&
			    !(so->so_state & SS_ISCONNECTED))
				error = EINPROGRESS;
		}
		net_lock_exit();
		net_socket_put(idx);
		m_freem(nam);
		tf_ret(r) = (unsigned)(error ? -error : 0);
		break;
	}
	case NET_SYS_ACCEPT: {
		void *usa = (void *)u2;
		int *ulenp = (int *)u3;
		int ulen = 0, lidx = -1, aidx = -1;

		if (ulenp != 0 && ucopyin(ulenp, &ulen, sizeof(ulen)) != 0) {
			tf_ret(r) = (unsigned)-EFAULT;
			break;
		}
		if (usa != 0 && ulen > 0 &&
		    !user_ok_w((unsigned)usa, (unsigned)ulen)) {
			tf_ret(r) = (unsigned)-EFAULT;
			break;
		}
		if (net_fd_acquire(arg1, &lidx) != 0) {
			tf_ret(r) = (unsigned)-EBADF;
			break;
		}
		bzero(&peer, sizeof(peer));
		have_peer = 0;
		net_lock_enter();
		so = net_socket_ptr(lidx);
		if (so == 0) {
			error = EBADF;
		} else if ((so->so_options & SO_ACCEPTCONN) == 0) {
			error = EINVAL;
		} else if (so->so_q == 0) {
			error = EWOULDBLOCK;
		} else {
			nso = so->so_q;
			if (!soqremque(nso, 1)) {
				error = EWOULDBLOCK;
			} else {
				nam = m_get(M_WAIT, MT_SONAME);
				if (nam == 0) {
					soqinsque(so, nso, 1);
					error = ENOBUFS;
				} else {
					error = soaccept(nso, nam);
					if (error == 0 &&
					    nam->m_len == (int)sizeof(peer)) {
						bcopy(mtod(nam, caddr_t), &peer,
						    sizeof(peer));
						have_peer = 1;
					}
					m_freem(nam);
					if (error == 0) {
						nso->so_state |= SS_NBIO;
						aidx = net_socket_alloc_locked(nso);
						if (aidx < 0) {
							(void) soclose(nso);
							error = EMFILE;
						}
					} else {
						(void) soclose(nso);
					}
				}
			}
		}
		net_lock_exit();
		net_socket_put(lidx);
		if (error != 0) {
			tf_ret(r) = (unsigned)-error;
			break;
		}
		fd = net_fd_install_socket(aidx, 0);
		if (fd < 0) {
			net_socket_close_ref(aidx);
			tf_ret(r) = (unsigned)fd;
			break;
		}
		if ((usa != 0 || ulenp != 0) && have_peer) {
			error = net_copyout_sa(&peer, usa, ulenp);
			if (error != 0) {
				fd_close_common(fd, 0);
				tf_ret(r) = (unsigned)-error;
				break;
			}
		} else if (ulenp != 0) {
			int z = (int)sizeof(peer);
			(void) ucopyout(&z, ulenp, sizeof(z));
		}
		tf_ret(r) = (unsigned)fd;
		break;
	}
	case NET_SYS_SENDTO:
		tf_ret(r) = (unsigned)net_socket_send(arg1, (void *)u2, arg3,
		    arg4, (void *)u5);
		break;
	case NET_SYS_SEND:
		tf_ret(r) = (unsigned)net_socket_send(arg1, (void *)u2, arg3,
		    arg4, 0);
		break;
	case NET_SYS_RECVFROM:
		tf_ret(r) = (unsigned)net_socket_recv(arg1, (void *)u2, arg3,
		    arg4, (void *)u5);
		break;
	case NET_SYS_RECV:
		tf_ret(r) = (unsigned)net_socket_recv(arg1, (void *)u2, arg3,
		    arg4, 0);
		break;
	case NET_SYS_SHUTDOWN: {
		if (net_fd_acquire(arg1, &idx) != 0) {
			tf_ret(r) = (unsigned)-EBADF;
			break;
		}
		net_lock_enter();
		so = net_socket_ptr(idx);
		error = (so != 0) ? soshutdown(so, arg2) : EBADF;
		net_lock_exit();
		net_socket_put(idx);
		tf_ret(r) = (unsigned)(error ? -error : 0);
		break;
	}
	case NET_SYS_SETSOCKOPT: {
		int optlen = arg5;
		void *optval = (void *)u4;

		if (optlen < 0 || optlen > NET_OPTMAX) {
			tf_ret(r) = (unsigned)-EINVAL;
			break;
		}
		if (optlen > 0 && (optval == 0 ||
		    !user_ok((unsigned)optval, (unsigned)optlen))) {
			tf_ret(r) = (unsigned)-EFAULT;
			break;
		}
		m = m_get(M_WAIT, MT_SOOPTS);
		if (m == 0) {
			tf_ret(r) = (unsigned)-ENOBUFS;
			break;
		}
		m->m_len = optlen;
		if (optlen > 0 &&
		    ucopyin(optval, mtod(m, caddr_t), (unsigned)optlen) != 0) {
			m_freem(m);
			tf_ret(r) = (unsigned)-EFAULT;
			break;
		}
		if (net_fd_acquire(arg1, &idx) != 0) {
			m_freem(m);
			tf_ret(r) = (unsigned)-EBADF;
			break;
		}
		net_lock_enter();
		so = net_socket_ptr(idx);
		if (so == 0) {
			m_freem(m);
			error = EBADF;
		} else if (arg2 != SOL_SOCKET &&
		    (so->so_proto == 0 || so->so_proto->pr_ctloutput == 0)) {
			m_freem(m);
			error = ENOPROTOOPT;
		} else {
			error = sosetopt(so, arg2, arg3, m);
		}
		net_lock_exit();
		net_socket_put(idx);
		tf_ret(r) = (unsigned)(error ? -error : 0);
		break;
	}
	case NET_SYS_GETSOCKOPT: {
		void *optval = (void *)u4;
		int *optlenp = (int *)u5;
		int optlen = 0, mlen, copy;

		if (optlenp == 0 ||
		    ucopyin(optlenp, &optlen, sizeof(optlen)) != 0) {
			tf_ret(r) = (unsigned)-EFAULT;
			break;
		}
		if (optlen < 0) {
			tf_ret(r) = (unsigned)-EINVAL;
			break;
		}
		if (optval != 0 && optlen > 0 &&
		    !user_ok_w((unsigned)optval, (unsigned)optlen)) {
			tf_ret(r) = (unsigned)-EFAULT;
			break;
		}
		if (net_fd_acquire(arg1, &idx) != 0) {
			tf_ret(r) = (unsigned)-EBADF;
			break;
		}
		m = 0;
		net_lock_enter();
		so = net_socket_ptr(idx);
		if (so == 0) {
			error = EBADF;
		} else if (arg2 != SOL_SOCKET &&
		    (so->so_proto == 0 || so->so_proto->pr_ctloutput == 0)) {
			error = ENOPROTOOPT;
		} else {
			error = sogetopt(so, arg2, arg3, &m);
		}
		net_lock_exit();
		net_socket_put(idx);
		if (error != 0) {
			if (m)
				m_freem(m);
			tf_ret(r) = (unsigned)-error;
			break;
		}
		mlen = (m != 0) ? m->m_len : 0;
		copy = (optlen < mlen) ? optlen : mlen;
		if (copy > 0 && optval != 0) {
			if (ucopyout(mtod(m, caddr_t), optval,
			    (unsigned)copy) != 0) {
				if (m)
					m_freem(m);
				tf_ret(r) = (unsigned)-EFAULT;
				break;
			}
		}
		if (m)
			m_freem(m);
		if (ucopyout(&mlen, optlenp, sizeof(mlen)) != 0) {
			tf_ret(r) = (unsigned)-EFAULT;
			break;
		}
		tf_ret(r) = 0;
		break;
	}
	case NET_SYS_GETSOCKNAME:
	case NET_SYS_GETPEERNAME: {
		void *usa = (void *)u2;
		int *ulenp = (int *)u3;
		int ulen = 0, req;

		if (ulenp != 0 && ucopyin(ulenp, &ulen, sizeof(ulen)) != 0) {
			tf_ret(r) = (unsigned)-EFAULT;
			break;
		}
		if (usa != 0 && ulen > 0 &&
		    !user_ok_w((unsigned)usa, (unsigned)ulen)) {
			tf_ret(r) = (unsigned)-EFAULT;
			break;
		}
		if (net_fd_acquire(arg1, &idx) != 0) {
			tf_ret(r) = (unsigned)-EBADF;
			break;
		}
		bzero(&peer, sizeof(peer));
		have_peer = 0;
		net_lock_enter();
		so = net_socket_ptr(idx);
		if (so == 0) {
			error = EBADF;
		} else {
			nam = m_get(M_WAIT, MT_SONAME);
			if (nam == 0) {
				error = ENOBUFS;
			} else {
				req = (nr == NET_SYS_GETSOCKNAME) ?
				    PRU_SOCKADDR : PRU_PEERADDR;
				error = (*so->so_proto->pr_usrreq)(so,
				    req, (struct mbuf *)0, nam,
				    (struct mbuf *)0);
				if (error == 0 &&
				    nam->m_len == (int)sizeof(peer)) {
					bcopy(mtod(nam, caddr_t), &peer,
					    sizeof(peer));
					have_peer = 1;
				}
				m_freem(nam);
			}
		}
		net_lock_exit();
		net_socket_put(idx);
		if (error != 0) {
			tf_ret(r) = (unsigned)-error;
			break;
		}
		if (have_peer) {
			error = net_copyout_sa(&peer, usa, ulenp);
			tf_ret(r) = (unsigned)(error ? -error : 0);
		} else {
			tf_ret(r) = 0;
		}
		break;
	}
	case NET_SYS_SOCKWAIT:
		ret = net_sock_wait(arg1, u2, arg3, r);
		tf_ret(r) = (unsigned)ret;
		break;
	default:
		tf_ret(r) = (unsigned)-ENOSYS;
		break;
	}
	return (1);
}
