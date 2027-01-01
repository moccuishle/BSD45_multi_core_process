/*
 * net_compat.c - BSD45 services required by the 4.4BSD-Lite2 network stack:
 * clock variables, microtime, random, privilege/signal/select stubs, and
 * uiomove() over BSD45's user-copy primitives.
 */
#include <sys/um_private.h>
#include <sys/kernel.h>
#include <sys/uio.h>
#include <sys/malloc.h>
#include <sys/ucred.h>
#include <sys/sysctl.h>
#include "net_compat.h"

#ifndef EWOULDBLOCK
#define	EWOULDBLOCK	EAGAIN
#endif

int	hz = 100;
int	tick = 10000;
int	stathz = 100;
int	profhz = 100;
int	securelevel = 0;

volatile struct timeval time;
volatile struct timeval mono_time;
struct timeval boottime;
struct timeval runtime;
struct timezone tz;

int	selwait;

extern unsigned clock_get_ticks(void);
extern long rtc_epoch(void);
extern int ucopyin(void *udaddr, void *kaddr, unsigned len);
extern int ucopyout(void *kaddr, void *udaddr, unsigned len);
extern int user_ok(unsigned p, unsigned len);
extern int user_ok_w(unsigned p, unsigned len);

static unsigned net_boot_ticks;
static int net_time_ready;

void
net_time_init(void)
{
	long epoch;

	net_boot_ticks = clock_get_ticks();
	epoch = rtc_epoch();
	if (epoch == 0)
		epoch = 0x60000000L;
	boottime.tv_sec = epoch;
	boottime.tv_usec = 0;
	mono_time.tv_sec = 0;
	mono_time.tv_usec = 0;
	runtime = boottime;
	time = boottime;
	tz.tz_minuteswest = 0;
	tz.tz_dsttime = 0;
	net_time_ready = 1;
}

void
net_time_update(void)
{
	unsigned ticks, secs, usecs;

	if (!net_time_ready)
		return;
	ticks = clock_get_ticks() - net_boot_ticks;
	secs = ticks / (unsigned)hz;
	usecs = (ticks % (unsigned)hz) * (unsigned)tick;
	time.tv_sec = boottime.tv_sec + secs;
	time.tv_usec = usecs;
	mono_time.tv_sec = secs;
	mono_time.tv_usec = usecs;
	runtime.tv_sec = time.tv_sec;
	runtime.tv_usec = usecs;
}

void
microtime(struct timeval *tv)
{
	if (tv == 0)
		return;
	if (!net_time_ready) {
		tv->tv_sec = 0;
		tv->tv_usec = 0;
		return;
	}
	net_time_update();
	tv->tv_sec = time.tv_sec;
	tv->tv_usec = time.tv_usec;
}

int
hzto(struct timeval *tv)
{
	int t;

	t = tv->tv_sec * hz + (tv->tv_usec + tick - 1) / tick;
	if (t <= 0)
		t = 1;
	return (t);
}

static u_long net_random_state = 0x12345678u;

void
net_random_seed(u_long seed)
{
	net_random_state = seed ? seed : 0x12345678u;
}

u_long
random(void)
{
	net_random_state = net_random_state * 1103515245u + 12345u;
	return ((net_random_state >> 1) & 0x7fffffffUL);
}

void
log(int level, const char *fmt, ...)
{
	if (level >= 0) {
		printf("net: ");
		printf("%s", fmt);
	}
}

void
addlog(const char *fmt, ...)
{
	(void)fmt;
}

int
suser(struct ucred *cred, u_short *acflag)
{
	(void)cred;
	(void)acflag;
	return (0);
}

struct process *
pfind(int pid)
{
	(void)pid;
	return (0);
}

void
psignal(struct process *p, int signum)
{
	(void)p;
	(void)signum;
}

void
gsignal(int pid, int signum)
{
	(void)pid;
	(void)signum;
}

void
selwakeup(struct selinfo *sip)
{
	(void)sip;
}

void
selrecord(struct process *selector, struct selinfo *sip)
{
	(void)selector;
	(void)sip;
}

int
tsleep(void *chan, int pri, char *wmesg, int timo)
{
	(void)chan;
	(void)pri;
	(void)wmesg;
	(void)timo;
	return (EWOULDBLOCK);
}

int
uiomove(caddr_t cp, int n, struct uio *uio)
{
	struct iovec *iov;
	u_int cnt;
	void *base;

	if (uio == 0)
		return (EINVAL);
	while (n > 0 && uio->uio_resid > 0) {
		if (uio->uio_iovcnt <= 0)
			break;
		iov = uio->uio_iov;
		cnt = iov->iov_len;
		if (cnt == 0) {
			uio->uio_iov++;
			uio->uio_iovcnt--;
			continue;
		}
		if (cnt > (u_int)n)
			cnt = (u_int)n;
		if (cnt > (u_int)uio->uio_resid)
			cnt = (u_int)uio->uio_resid;
		base = iov->iov_base;
		if (uio->uio_segflg == UIO_SYSSPACE) {
			if (uio->uio_rw == UIO_READ)
				bcopy(cp, base, cnt);
			else
				bcopy(base, cp, cnt);
		} else {
			if (uio->uio_rw == UIO_READ) {
				if (ucopyout(cp, base, cnt) != 0)
					return (EFAULT);
			} else {
				if (ucopyin(base, cp, cnt) != 0)
					return (EFAULT);
			}
		}
		iov->iov_base += cnt;
		iov->iov_len -= cnt;
		uio->uio_resid -= cnt;
		uio->uio_offset += cnt;
		cp += cnt;
		n -= cnt;
	}
	return (0);
}

int
sysctl_int(void *oldp, size_t *oldlenp, void *newp, size_t newlen, int *val)
{
	if (newp != 0) {
		if (newlen != sizeof(int))
			return (EINVAL);
		if (copyin(newp, val, sizeof(int)) != 0)
			return (EFAULT);
	}
	if (oldp != 0) {
		if (*oldlenp < sizeof(int))
			return (ENOMEM);
		if (copyout(val, oldp, sizeof(int)) != 0)
			return (EFAULT);
		*oldlenp = sizeof(int);
	}
	return (0);
}

void
rt_missmsg(int type, struct rt_addrinfo *info, int flags, int error)
{
	(void)type;
	(void)info;
	(void)flags;
	(void)error;
}

void
rt_newaddrmsg(int cmd, struct ifaddr *ifa, int error, struct rtentry *rt)
{
	(void)cmd;
	(void)ifa;
	(void)error;
	(void)rt;
}

void
tcp_trace(int action, int ostate, void *tp, void *ip, int req)
{
	(void)action;
	(void)ostate;
	(void)tp;
	(void)ip;
	(void)req;
}
