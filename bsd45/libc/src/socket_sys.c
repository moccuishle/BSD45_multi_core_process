/*
 * socket_sys.c - BSD45 socket wrappers for the guest libc.
 *
 * The kernel entry points (syscalls 471..485) are non-blocking: they return
 * -EWOULDBLOCK/-EINPROGRESS when an operation cannot complete immediately.
 * These wrappers add the blocking semantics expected by BSD programs by
 * parking on sock_wait (483) and retrying, and they honor O_NONBLOCK and
 * MSG_DONTWAIT.
 */
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/errno.h>
#include <sys/fcntl.h>
#include <sys/time.h>
#include <unistd.h>
#include <poll.h>
#include <syscall_arch.h>

#define	SYS_SOCKET	471
#define	SYS_BIND	472
#define	SYS_LISTEN	473
#define	SYS_ACCEPT	474
#define	SYS_CONNECT	475
#define	SYS_SENDTO	476
#define	SYS_RECVFROM	477
#define	SYS_SHUTDOWN	478
#define	SYS_SETSOCKOPT	479
#define	SYS_GETSOCKOPT	480
#define	SYS_GETSOCKNAME	481
#define	SYS_GETPEERNAME	482
#define	SYS_SOCKWAIT	483
#define	SYS_SEND	484
#define	SYS_RECV	485
#define	SYS_NET_POLLWAIT 486
#define	SYS_FD_POLL	470
#define	SYS_GETTICKS	430
#define	SYS_THREAD_YIELD 444

#define	NET_EV_READ	1
#define	NET_EV_WRITE	2

#ifndef EWOULDBLOCK
#define	EWOULDBLOCK	EAGAIN
#endif

struct bsd45_sa_desc {
	void		*sa;
	unsigned	salen;
};

static int
fd_is_nonblock(int fd)
{
	int fl;

	fl = __syscall3(92, fd, 3 /* F_GETFL */, 0);
	if (fl >= 0 && (fl & O_NONBLOCK))
		return (1);
	return (0);
}

static int
sock_wait_events(int fd, int events)
{
	int r;

	for (;;) {
		r = __syscall3(SYS_SOCKWAIT, fd, events, -1);
		if (r == 0)
			return (0);
		if (r == -EWOULDBLOCK)
			continue;
		return (r);
	}
}

static int
rv(int r)
{

	if (r < 0) {
		errno = -r;
		return (-1);
	}
	return (r);
}

int
socket(int domain, int type, int protocol)
{

	return (rv(__syscall3(SYS_SOCKET, domain, type, protocol)));
}

int
bind(int s, const struct sockaddr *name, int namelen)
{

	return (rv(__syscall3(SYS_BIND, s, (long)name, namelen)));
}

int
listen(int s, int backlog)
{

	return (rv(__syscall3(SYS_LISTEN, s, backlog, 0)));
}

int
accept(int s, struct sockaddr *addr, int *addrlen)
{
	int r, w;

	for (;;) {
		r = __syscall3(SYS_ACCEPT, s, (long)addr, (long)addrlen);
		if (r >= 0)
			return (r);
		if (r != -EWOULDBLOCK && r != -EAGAIN) {
			errno = -r;
			return (-1);
		}
		if (fd_is_nonblock(s)) {
			errno = EWOULDBLOCK;
			return (-1);
		}
		w = sock_wait_events(s, NET_EV_READ);
		if (w < 0 && w != -EWOULDBLOCK) {
			errno = -w;
			return (-1);
		}
	}
}

int
connect(int s, const struct sockaddr *name, int namelen)
{
	int r, w, soerr, olen;

	r = __syscall3(SYS_CONNECT, s, (long)name, namelen);
	if (r == 0)
		return (0);
	if (r != -EINPROGRESS && r != -EALREADY) {
		errno = -r;
		return (-1);
	}
	if (fd_is_nonblock(s)) {
		errno = EINPROGRESS;
		return (-1);
	}
	for (;;) {
		w = sock_wait_events(s, NET_EV_WRITE);
		if (w < 0) {
			errno = -w;
			return (-1);
		}
		soerr = 0;
		olen = (int)sizeof(soerr);
		r = __syscall5(SYS_GETSOCKOPT, s, SOL_SOCKET, SO_ERROR,
		    (long)&soerr, (long)&olen);
		if (r < 0) {
			errno = -r;
			return (-1);
		}
		if (soerr != 0) {
			errno = soerr;
			return (-1);
		}
		return (0);
	}
}

int
shutdown(int s, int how)
{

	return (rv(__syscall3(SYS_SHUTDOWN, s, how, 0)));
}

int
setsockopt(int s, int level, int optname, const void *optval, int optlen)
{

	return (rv(__syscall5(SYS_SETSOCKOPT, s, level, optname,
	    (long)optval, optlen)));
}

int
getsockopt(int s, int level, int optname, void *optval, int *optlen)
{

	return (rv(__syscall5(SYS_GETSOCKOPT, s, level, optname,
	    (long)optval, (long)optlen)));
}

int
getsockname(int s, struct sockaddr *name, int *namelen)
{

	return (rv(__syscall3(SYS_GETSOCKNAME, s, (long)name,
	    (long)namelen)));
}

int
getpeername(int s, struct sockaddr *name, int *namelen)
{

	return (rv(__syscall3(SYS_GETPEERNAME, s, (long)name,
	    (long)namelen)));
}

unsigned short
htons(unsigned short v)
{
	unsigned short r;

	r = (unsigned short)((v << 8) | (v >> 8));
	return (r);
}

unsigned short
ntohs(unsigned short v)
{

	return (htons(v));
}

unsigned long
htonl(unsigned long v)
{

	return (((v & 0xffUL) << 24) | ((v & 0xff00UL) << 8) |
	    ((v & 0xff0000UL) >> 8) | ((v >> 24) & 0xffUL));
}

unsigned long
ntohl(unsigned long v)
{

	return (htonl(v));
}

static ssize_t
sock_send_common(int s, const void *buf, size_t len, int flags,
	struct sockaddr *to, int tolen, int with_addr)
{
	struct bsd45_sa_desc desc;
	const char *p;
	size_t sent;
	int r, w, nb;

	p = (const char *)buf;
	sent = 0;
	desc.sa = to;
	desc.salen = (unsigned)tolen;
	for (;;) {
		if (with_addr)
			r = __syscall5(SYS_SENDTO, s, (long)(p + sent),
			    (long)(len - sent), flags, (long)&desc);
		else
			r = __syscall4(SYS_SEND, s, (long)(p + sent),
			    (long)(len - sent), flags);
		if (r > 0) {
			sent += (size_t)r;
			if (sent >= len)
				return ((ssize_t)sent);
			if ((flags & MSG_DONTWAIT) || fd_is_nonblock(s))
				return ((ssize_t)sent);
			continue;
		}
		if (r == 0 && len == 0)
			return (0);
		if (r == -EWOULDBLOCK || r == -EAGAIN ||
		    (r == 0 && len > sent)) {
			nb = ((flags & MSG_DONTWAIT) != 0) ||
			    fd_is_nonblock(s);
			if (nb) {
				if (sent > 0)
					return ((ssize_t)sent);
				errno = EAGAIN;
				return (-1);
			}
			w = sock_wait_events(s, NET_EV_WRITE);
			if (w < 0 && w != -EWOULDBLOCK) {
				if (sent > 0)
					return ((ssize_t)sent);
				errno = -w;
				return (-1);
			}
			continue;
		}
		if (sent > 0)
			return ((ssize_t)sent);
		errno = -r;
		return (-1);
	}
}

static ssize_t
sock_recv_common(int s, void *buf, size_t len, int flags,
	struct sockaddr *from, int *fromlen, int with_addr)
{
	struct bsd45_sa_desc desc;
	int r, w;

	desc.sa = from;
	desc.salen = 0;
	if (with_addr && from != 0 && fromlen != 0)
		desc.salen = (unsigned)*fromlen;
	for (;;) {
		if (with_addr)
			r = __syscall5(SYS_RECVFROM, s, (long)buf,
			    (long)len, flags, (long)&desc);
		else
			r = __syscall4(SYS_RECV, s, (long)buf, (long)len,
			    flags);
		if (r >= 0) {
			if (with_addr && fromlen != 0)
				*fromlen = (int)desc.salen;
			return ((ssize_t)r);
		}
		if (r == -EWOULDBLOCK || r == -EAGAIN) {
			if ((flags & MSG_DONTWAIT) || fd_is_nonblock(s)) {
				errno = EAGAIN;
				return (-1);
			}
			w = sock_wait_events(s, NET_EV_READ);
			if (w < 0 && w != -EWOULDBLOCK) {
				errno = -w;
				return (-1);
			}
			continue;
		}
		errno = -r;
		return (-1);
	}
}

ssize_t
send(int s, const void *buf, size_t len, int flags)
{

	return (sock_send_common(s, buf, len, flags, 0, 0, 0));
}

ssize_t
sendto(int s, const void *buf, size_t len, int flags,
	const struct sockaddr *to, int tolen)
{

	return (sock_send_common(s, buf, len, flags,
	    (struct sockaddr *)to, tolen, 1));
}

ssize_t
recv(int s, void *buf, size_t len, int flags)
{

	return (sock_recv_common(s, buf, len, flags, 0, 0, 0));
}

ssize_t
recvfrom(int s, void *buf, size_t len, int flags,
	struct sockaddr *from, int *fromlen)
{

	return (sock_recv_common(s, buf, len, flags, from, fromlen, 1));
}

/*
 * S589: select()/poll() in the guest libc.  Readiness is probed through
 * fd_poll (470); multi-fd socket waits park in the kernel via net_poll_wait
 * (486) so select/poll no longer busy-spin, and fall back to a yield loop for
 * pipes/non-socket descriptors or sets larger than the 64-entry kernel array.
 */
static int
sel_isset(unsigned char *p, int fd)
{

	if (p == 0)
		return (0);
	return ((p[fd >> 3] & (1 << (fd & 7))) != 0);
}

static void
sel_clr(unsigned char *p, int fd)
{

	if (p == 0)
		return;
	p[fd >> 3] &= (unsigned char)~(1 << (fd & 7));
}

static int
sel_scan(int nfds, unsigned char *r, unsigned char *w, int clear)
{
	int fd, nready = 0;

	for (fd = 0; fd < nfds; fd++) {
		int rr = sel_isset(r, fd);
		int ww = sel_isset(w, fd);
		int rdy = 0, q;

		if (rr) {
			q = __syscall3(SYS_FD_POLL, fd, 1, 0);
			if (q < 0) {
				errno = -q;
				return (-1);
			}
			if (q > 0)
				rdy = 1;
			else if (clear)
				sel_clr(r, fd);
		}
		if (ww) {
			q = __syscall3(SYS_FD_POLL, fd, 2, 0);
			if (q < 0) {
				errno = -q;
				return (-1);
			}
			if (q > 0)
				rdy = 1;
			else if (clear)
				sel_clr(w, fd);
		}
		if (rdy)
			nready++;
	}
	return (nready);
}

int
select(int nfds, fd_set *r, fd_set *w, fd_set *e, struct timeval *tv)
{
	unsigned char *rp = (unsigned char *)r;
	unsigned char *wp = (unsigned char *)w;
	unsigned int fe[64];
	unsigned int start = 0, now;
	int fd, nbits = 0, only_fd = -1, only_rw = 0, nfe = 0;
	int infinite, ticks = 0, nready, ret;

	(void)e;
	if (nfds < 0) {
		errno = EINVAL;
		return (-1);
	}
	if (nfds > FD_SETSIZE)
		nfds = FD_SETSIZE;
	if (tv == 0) {
		infinite = 1;
	} else {
		if (tv->tv_sec < 0 || tv->tv_usec < 0 ||
		    tv->tv_usec >= 1000000) {
			errno = EINVAL;
			return (-1);
		}
		ticks = (int)(tv->tv_sec * 100 + (tv->tv_usec + 9999) / 10000);
		infinite = 0;
	}
	for (fd = 0; fd < nfds; fd++) {
		if (sel_isset(rp, fd)) {
			nbits++;
			only_fd = fd;
			only_rw = 1;
			if (nfe < 64)
				fe[nfe++] = (unsigned int)fd | (1u << 8);
		}
		if (sel_isset(wp, fd)) {
			nbits++;
			only_fd = fd;
			only_rw = 2;
			if (nfe < 64)
				fe[nfe++] = (unsigned int)fd | (2u << 8);
		}
	}
	if (nbits == 0) {
		if (infinite) {
			for (;;)
				(void)__syscall3(SYS_THREAD_YIELD, 0, 0, 0);
		}
		if (ticks == 0)
			return (0);
		start = (unsigned int)__syscall0(SYS_GETTICKS);
		for (;;) {
			now = (unsigned int)__syscall0(SYS_GETTICKS);
			if ((int)(now - start) >= ticks)
				return (0);
			(void)__syscall3(SYS_THREAD_YIELD, 0, 0, 0);
		}
	}
	nready = sel_scan(nfds, rp, wp, 0);
	if (nready < 0)
		return (-1);
	if (nready > 0)
		return (sel_scan(nfds, rp, wp, 1));
	if (!infinite && ticks == 0) {
		(void)sel_scan(nfds, rp, wp, 1);
		return (0);
	}
	if (infinite && nbits == 1) {
		int q = __syscall3(SYS_FD_POLL, only_fd, only_rw, 1);

		if (q < 0) {
			errno = -q;
			return (-1);
		}
		return (q > 0) ? 1 : 0;
	}
	if (!infinite)
		start = (unsigned int)__syscall0(SYS_GETTICKS);
	if (nbits <= 64 && nfe > 0) {
		for (;;) {
			int wtime = -1;

			if (!infinite) {
				now = (unsigned int)__syscall0(SYS_GETTICKS);
				if ((int)(now - start) >= ticks) {
					(void)sel_scan(nfds, rp, wp, 1);
					return (0);
				}
				wtime = ticks - (int)(now - start);
			}
			ret = __syscall3(SYS_NET_POLLWAIT, (long)fe, nfe,
			    wtime);
			if (ret < 0) {
				errno = -ret;
				return (-1);
			}
			if (ret == 0) {
				nready = sel_scan(nfds, rp, wp, 0);
				if (nready < 0)
					return (-1);
				if (nready > 0)
					return (sel_scan(nfds, rp, wp, 1));
				if (!infinite) {
					now = (unsigned int)__syscall0(SYS_GETTICKS);
					if ((int)(now - start) >= ticks) {
						(void)sel_scan(nfds, rp, wp, 1);
						return (0);
					}
				}
				continue;
			}
			break;	/* ret == 1: non-socket fd, use fallback */
		}
	}
	for (;;) {
		nready = sel_scan(nfds, rp, wp, 0);
		if (nready < 0)
			return (-1);
		if (nready > 0)
			return (sel_scan(nfds, rp, wp, 1));
		if (!infinite) {
			now = (unsigned int)__syscall0(SYS_GETTICKS);
			if ((int)(now - start) >= ticks) {
				(void)sel_scan(nfds, rp, wp, 1);
				return (0);
			}
		}
		(void)__syscall3(SYS_THREAD_YIELD, 0, 0, 0);
	}
}

int
poll(struct pollfd *fds, int nfds, int timeout)
{
	unsigned int fe[64];
	unsigned int start = 0, now;
	int i, nfe = 0, infinite, ticks = 0, ret;

	if (nfds < 0) {
		errno = EINVAL;
		return (-1);
	}
	if (timeout < -1) {
		errno = EINVAL;
		return (-1);
	}
	infinite = (timeout < 0);
	if (!infinite)
		ticks = (timeout + 9) / 10;
	for (i = 0; i < nfds; i++)
		fds[i].revents = 0;
	for (;;) {
		int nready = 0;

		for (i = 0; i < nfds; i++) {
			int fd = fds[i].fd;
			int rw = 0, rdy = 0, q;

			fds[i].revents = 0;
			if (fd < 0)
				continue;
			if (fds[i].events & (POLLIN | POLLPRI))
				rw |= 1;
			if (fds[i].events & POLLOUT)
				rw |= 2;
			if (rw == 0)
				continue;
			if (rw & 1) {
				q = __syscall3(SYS_FD_POLL, fd, 1, 0);
				if (q < 0) {
					if (-q == EBADF) {
						fds[i].revents |= POLLNVAL;
						nready++;
						continue;
					}
					errno = -q;
					return (-1);
				}
				if (q > 0) {
					fds[i].revents |= POLLIN;
					rdy = 1;
				}
			}
			if (rw & 2) {
				q = __syscall3(SYS_FD_POLL, fd, 2, 0);
				if (q < 0) {
					if (-q == EBADF) {
						fds[i].revents |= POLLNVAL;
						nready++;
						continue;
					}
					errno = -q;
					return (-1);
				}
				if (q > 0) {
					fds[i].revents |= POLLOUT;
					rdy = 1;
				}
			}
			if (rdy) {
				nready++;
			} else if (nfe < 64) {
				fe[nfe++] = (unsigned int)fd |
				    ((unsigned int)rw << 8);
			} else {
				nfe = 65;	/* too many for kernel wait */
			}
		}
		if (nready > 0)
			return (nready);
		if (!infinite && ticks == 0)
			return (0);
		if (nfe == 0) {
			/* Only negative fd entries or no events: sleep. */
			if (!infinite) {
				start = (unsigned int)__syscall0(SYS_GETTICKS);
				for (;;) {
					now = (unsigned int)__syscall0(SYS_GETTICKS);
					if ((int)(now - start) >= ticks)
						return (0);
					(void)__syscall3(SYS_THREAD_YIELD, 0, 0, 0);
				}
			}
			(void)__syscall3(SYS_THREAD_YIELD, 0, 0, 0);
			continue;
		}
		if (nfe > 64) {
			nfe = 0;
			(void)__syscall3(SYS_THREAD_YIELD, 0, 0, 0);
			continue;
		}
		if (!infinite && start == 0)
			start = (unsigned int)__syscall0(SYS_GETTICKS);
		for (;;) {
			int wtime = -1;

			if (!infinite) {
				now = (unsigned int)__syscall0(SYS_GETTICKS);
				if ((int)(now - start) >= ticks)
					return (0);
				wtime = ticks - (int)(now - start);
			}
			ret = __syscall3(SYS_NET_POLLWAIT, (long)fe, nfe,
			    wtime);
			if (ret < 0) {
				errno = -ret;
				return (-1);
			}
			if (ret == 0) {
				nfe = 0;
				break;	/* rescan */
			}
			/* ret == 1: non-socket fd; yield-loop rescan */
			if (!infinite) {
				now = (unsigned int)__syscall0(SYS_GETTICKS);
				if ((int)(now - start) >= ticks)
					return (0);
			}
			(void)__syscall3(SYS_THREAD_YIELD, 0, 0, 0);
			nfe = 0;
			break;
		}
	}
}
