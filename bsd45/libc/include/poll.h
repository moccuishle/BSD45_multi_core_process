/*
 * poll.h - poll(2) definitions for BSD45 guest libc.
 */
#ifndef _POLL_H_
#define	_POLL_H_

#define	POLLIN		0x0001
#define	POLLPRI		0x0002
#define	POLLOUT		0x0004
#define	POLLERR		0x0008
#define	POLLHUP		0x0010
#define	POLLNVAL	0x0020

struct pollfd {
	int	fd;
	short	events;
	short	revents;
};

int	poll(struct pollfd *fds, int nfds, int timeout);

#endif /* !_POLL_H_ */
