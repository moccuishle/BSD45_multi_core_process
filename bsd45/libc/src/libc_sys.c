/*
 * libc_sys.c - 4.4BSD userland C library glue for BSD45-ELF-x86.
 *
 * The 4.4BSD i386 libc enters the kernel with `lcall $7,$0`; this port uses
 * `int $0x80` with the arguments in %ebx/%ecx/%edx/%esi/%edi and a negative
 * errno in %eax.  Everything else here is the small set of libc entry
 * points the kernel/userland boundary needs on a machine with no real
 * VFS, no signals and no process table yet.
 */

#include <sys/param.h>
#include <syscall_arch.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <sys/wait.h>
#include <sys/ioctl.h>
#include <sys/mount.h>
#include <sys/mman.h>
#include <sys/uio.h>
#include <sys/utsname.h>
#include <sys/ptrace.h>
#include <dirent.h>
#include <termios.h>
#include <pwd.h>

#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <stdio.h>
#include <ucontext.h>

#define	SYS_exit	1
#define	SYS_fork	2
#define	SYS_read	3
#define	SYS_write	4
#define	SYS_open	5
#define	SYS_close	6
#define	SYS_wait4	7
#define	SYS_link	9
#define	SYS_unlink	10
#define	SYS_chdir	12
#define	SYS_chmod	15
#define	SYS_break	17
#define	SYS_getpid	20
#define	SYS_getuid	24
#define	SYS_geteuid	25
#define	SYS_access	33
#define	SYS_ptrace	26
#define	SYS_kill	37
#define	SYS_rename	128
#define	SYS_getppid	39
#define	SYS_dup		41
#define	SYS_pipe	42
#define	SYS_getegid	43
#define	SYS_sigaction	46
#define	SYS_getgid	47
#define	SYS_sigprocmask	48
#define	SYS_getlogin	49
#define	SYS_sigpending	52
#define	SYS_ioctl	54
#define	SYS_readlink	58
#define	SYS_execve	59
#define	SYS_umask	60
#define	SYS_vfork	66
#define	SYS_sbrk	69
#define	SYS_getpgrp	81
#define	SYS_setpgid	82
#define	SYS_setitimer	83
#define	SYS_getitimer	86
#define	SYS_getdtablesize 89
#define	SYS_dup2	90
#define	SYS_fcntl	92
#define	SYS_gettimeofday 116
#define	SYS_getrusage	117
#define	SYS_fstat	188
#define	SYS_stat	189
#define	SYS_lstat	190
#define	SYS_uname	164
#define	SYS_setitimer2	83
/* S17: memory mapping */
#define	SYS_msync	65
#define	SYS_munmap	73
#define	SYS_mprotect	74
#define	SYS_mmap	197
/* S558: what 4.4BSD ar/ranlib need beyond the shell subset. */
#define	SYS_fchmod	124
#define	SYS_utimes	138
#define	SYS_ftruncate	201

int	errno;
char	**environ;
char	*__progname = "sh";

/*
 * S575-B: set __progname from argv[0].  It used to be a hard-coded "sh", and
 * nothing ever replaced it, so every diagnostic in the guest was prefixed
 * "sh:" -- `ar` reporting a missing member looked like the shell complaining
 * and sent me hunting for a shell bug that did not exist.  crt0 calls this
 * before main().
 * 中文：用 argv[0] 设置 __progname。它原来是硬编码的 "sh" 且从未被覆盖，
 * 于是客机里所有诊断信息都带 "sh:" 前缀——`ar` 报成员缺失看起来像 shell 在
 * 抱怨，白查了半天 shell。现在由 crt0 在 main() 之前调用本函数。
 */
void
__bsd45_setprogname(const char *argv0)
{
	const char *p, *base;

	if (argv0 == 0 || *argv0 == 0)
		return;
	base = argv0;
	for (p = argv0; *p != 0; p++)
		if (*p == '/')
			base = p + 1;
	if (*base != 0)
		__progname = (char *)base;
}

static int
syscall_rv(int r)
{

	if (r < 0) {
		errno = -r;
		return (-1);
	}
	return (r);
}

/*
 * S533/A4: system call arguments are pointer-sized on the wire.  They used
 * to be int, which truncates every user pointer on an LP64 port; long is
 * 32 bits on i386 and 64 bits on amd64, so both keep the old behaviour.
 * 中文：系统调用实参按指针宽度传递。原来的 int 在 LP64 端口会截断用户指针；
 * long 在 i386 仍 32 位、在 amd64 为 64 位，两边行为都正确。
 */
static int
sys3(int n, long a, long b, long c)
{

	return (__syscall3(n, a, b, c));
}

static int
sys4(int n, long a, long b, long c, long d)
{

	return (__syscall4(n, a, b, c, d));
}

/* S17: five register arguments (mmap uses addr/len/prot/flags/fd). */
static int
sys5(int n, long a, long b, long c, long d, long e)
{

	return (__syscall5(n, a, b, c, d, e));
}

static int
sys1(int n, long a)
{

	return (sys3(n, a, 0, 0));
}

void
_exit(int status)
{

	sys1(SYS_exit, status);
	for (;;)
		;
}

ssize_t
read(int fd, void *buf, size_t n)
{
	int r, w, fl;

	for (;;) {
		r = sys3(SYS_read, fd, (long)buf, n);
		if (r != -EWOULDBLOCK && r != -EAGAIN)
			return (syscall_rv(r));
		fl = sys3(SYS_fcntl, fd, 3 /* F_GETFL */, 0);
		if (fl >= 0 && (fl & O_NONBLOCK)) {
			errno = EWOULDBLOCK;
			return (-1);
		}
		w = sys3(483, fd, 1 /* EV_READ */, -1);
		if (w == -EBADF) {
			errno = EWOULDBLOCK;
			return (-1);
		}
		if (w == 0 || w == -EWOULDBLOCK)
			continue;
		errno = -w;
		return (-1);
	}
}

ssize_t
write(int fd, const void *buf, size_t n)
{
	int r, w, fl;

	for (;;) {
		r = sys3(SYS_write, fd, (long)buf, n);
		if (r != -EWOULDBLOCK && r != -EAGAIN)
			return (syscall_rv(r));
		fl = sys3(SYS_fcntl, fd, 3 /* F_GETFL */, 0);
		if (fl >= 0 && (fl & O_NONBLOCK)) {
			errno = EWOULDBLOCK;
			return (-1);
		}
		w = sys3(483, fd, 2 /* EV_WRITE */, -1);
		if (w == -EBADF) {
			errno = EWOULDBLOCK;
			return (-1);
		}
		if (w == 0 || w == -EWOULDBLOCK)
			continue;
		errno = -w;
		return (-1);
	}
}

int
open(const char *path, int flags, ...)
{
	int mode = 0;

	if (flags & O_CREAT)
		mode = 0666;
	return (syscall_rv(sys3(SYS_open, (long)path, flags, mode)));
}

int
close(int fd)
{
	return (syscall_rv(sys1(SYS_close, fd)));
}

off_t
lseek(int fd, off_t off, int whence)
{

	return (syscall_rv(sys3(199, fd, (int)off, whence)));
}

/*
 * S17: mmap/munmap/mprotect/msync.  The kernel ABI takes the first five
 * 4.5BSD arguments in registers; this port only supports file offset 0
 * (mmap(2) in 4.5BSD has a padding argument the port does not transmit).
 */
caddr_t
mmap(caddr_t addr, size_t len, int prot, int flags, int fd, off_t pos)
{
	int r;

	if (pos != 0) {
		errno = EINVAL;
		return ((caddr_t)-1);
	}
	r = sys5(SYS_mmap, (long)addr, (long)len, prot, flags, fd);
	if (r < 0) {
		errno = -r;
		return ((caddr_t)-1);
	}
	return ((caddr_t)r);
}

int
munmap(caddr_t addr, size_t len)
{

	return (syscall_rv(sys3(SYS_munmap, (long)addr, (long)len, 0)));
}

int
mprotect(caddr_t addr, size_t len, int prot)
{

	return (syscall_rv(sys3(SYS_mprotect, (long)addr, (long)len, prot)));
}

int
msync(caddr_t addr, size_t len)
{

	return (syscall_rv(sys3(SYS_msync, (long)addr, (long)len, 0)));
}

int
getdirentries(int fd, char *buf, int nbytes, long *basep)
{

	return (syscall_rv(sys4(196, fd, (long)buf, nbytes, (long)basep)));
}

int
fstat(int fd, struct stat *sb)
{

	return (syscall_rv(sys3(SYS_fstat, fd, (long)sb, 0)));
}

int
stat(const char *path, struct stat *sb)
{

	return (syscall_rv(sys3(SYS_stat, (long)path, (long)sb, 0)));
}

int
lstat(const char *path, struct stat *sb)
{

	return (stat(path, sb));
}

int
access(const char *path, int mode)
{

	return (syscall_rv(sys3(SYS_access, (long)path, mode, 0)));
}

int
mkdir(const char *path, mode_t mode)
{

	return (syscall_rv(sys3(136, (long)path, mode, 0)));
}

int
rmdir(const char *path)
{

	return (syscall_rv(sys1(137, (long)path)));
}

int
unlink(const char *path)
{

	return (syscall_rv(sys1(SYS_unlink, (long)path)));
}

int
chdir(const char *path)
{

	return (syscall_rv(sys1(SYS_chdir, (long)path)));
}

int
chmod(const char *path, mode_t mode)
{

	return (syscall_rv(sys3(SYS_chmod, (long)path, mode, 0)));
}

int
dup(int fd)
{

	return (syscall_rv(sys1(SYS_dup, fd)));
}

int
dup2(int from, int to)
{

	return (syscall_rv(sys3(SYS_dup2, from, to, 0)));
}

int
pipe(int *fds)
{

	return (syscall_rv(sys1(SYS_pipe, (long)fds)));
}

int
fcntl(int fd, int cmd, ...)
{
	va_list ap;
	int arg = 0;

	switch (cmd) {
	case F_GETFD:
	case F_GETFL:
	case F_GETOWN:
		break;
	default:
		va_start(ap, cmd);
		arg = va_arg(ap, int);
		va_end(ap);
		break;
	}
	return (syscall_rv(sys3(SYS_fcntl, fd, cmd, arg)));
}

int
ioctl(int fd, unsigned long request, ...)
{
	va_list ap;
	void *arg;

	va_start(ap, request);
	arg = va_arg(ap, void *);
	va_end(ap);
	return (syscall_rv(sys3(SYS_ioctl, fd, (long)request, (long)arg)));
}

mode_t
umask(mode_t mask)
{

	return (sys1(SYS_umask, mask));
}

pid_t
getpid(void)
{

	return (sys1(SYS_getpid, 0));
}

pid_t
getppid(void)
{

	return (sys1(SYS_getppid, 0));
}

uid_t
getuid(void)
{

	return (sys1(SYS_getuid, 0));
}

uid_t
geteuid(void)
{

	return (sys1(SYS_geteuid, 0));
}

gid_t
getgid(void)
{

	return (sys1(SYS_getgid, 0));
}

gid_t
getegid(void)
{

	return (sys1(SYS_getegid, 0));
}

pid_t
getpgrp(void)
{

	return (sys1(SYS_getpgrp, 0));
}

int
setpgid(pid_t pid, pid_t pgid)
{

	return (syscall_rv(sys3(SYS_setpgid, pid, pgid, 0)));
}

pid_t
tcgetpgrp(int fd)
{

	return (1);
}

int
tcsetpgrp(int fd, pid_t pgrp)
{

	return (0);
}

pid_t
fork(void)
{

	return (syscall_rv(sys1(SYS_fork, 0)));
}

pid_t
vfork(void)
{

	return (syscall_rv(sys1(SYS_vfork, 0)));
}

pid_t
wait4(pid_t pid, int *status, int options, struct rusage *ru)
{

	return (syscall_rv(sys3(SYS_wait4, pid, (long)status, options)));
}

int
execve(const char *path, char *const *argv, char *const *envp)
{

	return (syscall_rv(sys3(SYS_execve, (long)path, (long)argv, (long)envp)));
}

int
kill(pid_t pid, int sig)
{

	return (syscall_rv(sys3(SYS_kill, pid, sig, 0)));
}
/*
 * S10.2: signals.  The kernel takes the 4.5BSD struct sigaction layout
 * (handler, mask, flags) so the pointer can be passed straight through.
 */
int
rename(const char *from, const char *to)
{

	return (syscall_rv(sys3(SYS_rename, (long)from, (long)to, 0)));
}

/* S558: ar/ranlib rewrite an archive in place, so they need the descriptor
 * based truncation; the kernel has had ftruncate (201) all along.
 * 中文：ar/ranlib 原地重写档案，需要按描述符截断；内核本来就有 ftruncate。 */
int
ftruncate(int fd, off_t length)
{

	return (syscall_rv(sys3(SYS_ftruncate, fd, (long)length, 0)));
}

int
fchmod(int fd, mode_t mode)
{

	return (syscall_rv(sys3(SYS_fchmod, fd, (long)mode, 0)));
}

int
utimes(const char *path, const struct timeval *times)
{

	return (syscall_rv(sys3(SYS_utimes, (long)path, (long)times, 0)));
}

/*
 * S558: BSD45's VFS has no advisory locking.  ar() checks the flock() result
 * and only tolerates EOPNOTSUPP, so report exactly that instead of ENOSYS.
 * 中文：BSD45 的 VFS 没有建议锁；ar 只容许 EOPNOTSUPP，所以如实返回它，
 * 而不是 ENOSYS。
 */
int
flock(int fd, int operation)
{

	errno = EOPNOTSUPP;
	return (-1);
}

int
sigaction(int signum, const struct sigaction *nsa, struct sigaction *osa)
{

	return (syscall_rv(sys3(SYS_sigaction, signum, (long)nsa, (long)osa)));
}

int
sigprocmask(int how, const sigset_t *set, sigset_t *oset)
{

	return (syscall_rv(sys3(SYS_sigprocmask, how, (long)set, (long)oset)));
}

sig_t
signal(int signum, sig_t handler)
{
	struct sigaction sa, osa;

	memset(&sa, 0, sizeof(sa));
	sa.sa_handler = handler;
	sa.sa_flags = 0;
	if (sigaction(signum, &sa, &osa) < 0)
		return ((sig_t)-1);
	return (osa.sa_handler);
}

int
raise(int sig)
{

	return (kill(getpid(), sig));
}


int
sigpending(sigset_t *set)
{

	return (syscall_rv(sys1(SYS_sigpending, (long)set)));
}

int
sigsuspend(const sigset_t *set)
{

	errno = EINTR;
	return (-1);
}

int
sigblock(int mask)
{

	return (0);
}

int
sigsetmask(int mask)
{

	return (0);
}

int
sigpause(int mask)
{

	return (0);
}

int
siginterrupt(int sig, int flag)
{

	return (0);
}

int
sigvec(int sig, struct sigvec *vec, struct sigvec *ovec)
{

	return (0);
}

int
getdtablesize(void)
{

	return (sys1(SYS_getdtablesize, 0));
}

char *
brk(const char *addr)
{
	int r;

	r = sys1(SYS_break, (long)addr);
	if (r < 0) {
		errno = -r;
		return ((char *)-1);
	}
	return ((char *)r);
}

char *
sbrk(int incr)
{
	static char *cur;
	unsigned r;
	char *old;

	if (cur == 0)
		cur = (char *)0x09000000;
	old = cur;
	r = (unsigned)sys1(SYS_break, (long)(cur + incr));
	if ((int)r < 0) {
		errno = -r;
		return ((char *)-1);
	}
	cur += incr;
	return ((char *)old);
}

int
getrlimit(int res, struct rlimit *rlp)
{

	rlp->rlim_cur = rlp->rlim_max = 16 * 1024 * 1024;
	return (0);
}

int
setrlimit(int res, const struct rlimit *rlp)
{

	return (0);
}

int
gettimeofday(struct timeval *tp, struct timezone *tzp)
{

	/* S16: the kernel reads the CMOS RTC (whole seconds only). */
	return (syscall_rv(sys3(SYS_gettimeofday, (long)tp, (long)tzp, 0)));
}

time_t
time(time_t *tp)
{
	struct timeval tv;

	gettimeofday(&tv, 0);
	if (tp)
		*tp = tv.tv_sec;
	return (tv.tv_sec);
}

int
getrusage(int who, struct rusage *ru)
{

	memset(ru, 0, sizeof(*ru));
	return (0);
}

unsigned int
alarm(unsigned int sec)
{

	return (0);
}

int
setitimer(int which, const struct itimerval *v, struct itimerval *o)
{

	if (o)
		memset(o, 0, sizeof(*o));
	return (0);
}

int
getitimer(int which, struct itimerval *v)
{

	memset(v, 0, sizeof(*v));
	return (0);
}

char *
getlogin(void)
{
	static char name[16] = "root";

	return (name);
}

int
setlogin(const char *name)
{

	return (0);
}

int
readlink(const char *path, char *buf, int bufsiz)
{

	errno = EINVAL;
	return (-1);
}

int
link(const char *a, const char *b)
{

	errno = EROFS;
	return (-1);
}

int
symlink(const char *a, const char *b)
{

	errno = EROFS;
	return (-1);
}

int
getpagesize(void)
{

	return (4096);
}

/*
 * copysign(3) and timegm(3): 4.4BSD's libm/libc never shipped them (timegm is
 * new in BSD 4.4-Lite2 only on some platforms), but portable code -- SSCLI's
 * PAL cruntime/finite.c and file/filetime.c -- needs both, and PAL's configure
 * probes would have turned them on for a modern libc.  Implemented here rather
 * than patching PAL, so anything else that needs them gets them too.
 * 中文：copysign(3) 与 timegm(3)。4.4BSD 的 libm/libc 都没有提供（timegm 只在
 * 部分平台的 4.4BSD-Lite2 里出现），但可移植代码要用——SSCLI PAL 的
 * cruntime/finite.c 和 file/filetime.c 就是。这里在 libc 里补上，而不是去改
 * PAL 源码，别的东西需要时也能用。
 */
double
copysign(double x, double y)
{
	union {
		double d;
		struct { unsigned lo, hi; } w;
	} ux, uy;

	ux.d = x;
	uy.d = y;
	/* little-endian: hi word holds sign and exponent */
	ux.w.hi = (ux.w.hi & 0x7fffffff) | (uy.w.hi & 0x80000000);
	return (ux.d);
}

/* Days since 1970-01-01 for a proleptic Gregorian date (Howard Hinnant's
 * days_from_civil, integer-only so no floating point rounding is involved). */
static long
days_from_civil(int y, unsigned m, unsigned d)
{
	long era;
	unsigned yoe, doy, doe;
	int yy = y - (m <= 2);

	era = (yy >= 0 ? yy : yy - 399) / 400;
	yoe = (unsigned)(yy - era * 400);
	doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
	doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
	return (era * 146097L + (long)doe - 719468L);
}

time_t
timegm(struct tm *tm)
{
	long days;
	time_t t;

	days = days_from_civil(tm->tm_year + 1900, (unsigned)(tm->tm_mon + 1),
	    (unsigned)tm->tm_mday);
	t = (time_t)days * 86400 + tm->tm_hour * 3600 + tm->tm_min * 60 +
	    tm->tm_sec;
	return (t);
}

/*
 * sysconf(3).  4.4BSD implements it on top of sysctl(); this kernel has no
 * sysctl and the guest libc never shipped sysconf.c, so portable code that
 * asks for the page size or the CPU count (SSCLI's PAL misc/sysinfo.c is one)
 * would not even compile.  Answer only what the kernel really knows; the rest
 * returns -1 with EINVAL, which is what POSIX prescribes for "no such limit".
 * 中文：sysconf(3)。4.4BSD 是用 sysctl() 实现的，本内核没有 sysctl，客机 libc
 * 也一直没编 sysconf.c，于是问页大小/CPU 数的可移植代码（SSCLI PAL 的
 * misc/sysinfo.c 就是）连编译都过不了。这里只回答内核确实知道的项，其余按
 * POSIX 返回 -1 并置 EINVAL（表示"没有这个限制"）。
 */
long
sysconf(int name)
{

	switch (name) {
	case _SC_PAGESIZE:			/* == _SC_PAGE_SIZE alias */
		return (getpagesize());
	case _SC_CLK_TCK:
		return (100);			/* kernel clock: HZ = 100 */
	case _SC_NPROCESSORS_CONF:
	case _SC_NPROCESSORS_ONLN:
		return (1);			/* SMP_ENABLE is 0 in this build */
	case _SC_OPEN_MAX:
		return (64);			/* userland fd slots per process */
	case _SC_ARG_MAX:
		return (4096 - 8 * 64);		/* one argument page */
	case _SC_CHILD_MAX:
		return (64);
	case _SC_IOV_MAX:
		return (16);
	case _SC_ATEXIT_MAX:
		return (32);
	case _SC_JOB_CONTROL:
		return (0);			/* no job control in this sh */
	case _SC_SAVED_IDS:
		return (0);
	case _SC_VERSION:
		return (198808L);		/* POSIX.1-1988 */
	default:
		errno = EINVAL;
		return (-1);
	}
}

void
__main(void)
{
	/* GCC emits a call to __main in main()'s prologue for PE targets. */
}

int
fchdir(int fd)
{

	errno = ENOTTY;
	return (-1);
}

char *
getcwd(char *buf, size_t size)
{
	char *p = buf;

	/* POSIX: a NULL buffer means allocate one of the requested size. */
	if (p == NULL) {
		size_t n = (size >= 2) ? size : 512;
		p = (char *)malloc(n);
		if (p == NULL) {
			errno = ENOMEM;
			return (NULL);
		}
	} else if (size < 2) {
		errno = ERANGE;
		return (NULL);
	}
	p[0] = '/';
	p[1] = 0;
	return (p);
}

int
uname(struct utsname *name)
{

	return (syscall_rv(sys1(SYS_uname, (long)name)));
}

int
tcgetattr(int fd, struct termios *t)
{

	return (ioctl(fd, TIOCGETA, t));
}

int
tcsetattr(int fd, int actions, const struct termios *t)
{

	return (ioctl(fd, TIOCSETA, t));
}

ssize_t
writev(int fd, const struct iovec *iov, int iovcnt)
{
	int i;
	ssize_t n, total = 0;

	for (i = 0; i < iovcnt; i++) {
		if (iov[i].iov_len == 0)
			continue;
		n = write(fd, iov[i].iov_base, iov[i].iov_len);
		if (n < 0)
			return (total ? total : -1);
		total += n;
	}
	return (total);
}

int
isnan(double d)
{

	return (d != d);
}

int
isinf(double d)
{

	if (d != d)
		return (0);
	if (d > 1.7976931348623157e308)
		return (1);
	if (d < -1.7976931348623157e308)
		return (-1);
	return (0);
}


int
killpg(int pgrp, int sig)
{

	return (kill(-pgrp, sig));
}

/*
 * S551: /bin/sh's flex-generated scanner needs a yywrap, but flex itself
 * ships one in scan.c.  A weak definition lets both link against the same
 * libc object set: a real definition wins, otherwise this stub answers.
 * 中文：sh 的扫描器需要 yywrap，而 flex 自己的 scan.c 也有一份。这里用弱符号，
 * 有真定义时用真的，没有才用这个桩——两边共用同一套 libc 目标文件。
 */
__attribute__((weak)) int
yywrap(void)
{

	return (1);
}

double
atof(const char *s)
{
	long double v = 0.0L;
	int neg = 0, nd = 0, exp10 = 0, exp = 0, esign = 0;
	int seen = 0, any = 0;

	while (*s == ' ' || *s == '\t' || *s == '\n' || *s == '\r' ||
	    *s == '\v' || *s == '\f')
		s++;
	if (*s == '-') {
		neg = 1;
		s++;
	} else if (*s == '+')
		s++;
	while (*s >= '0' && *s <= '9') {
		int d = *s - '0';
		any = 1;
		if (!seen && d == 0) {
			/* leading integer zeros */
		} else if (!seen) {
			seen = 1;
			v = (long double)d;
			nd = 1;
		} else if (nd < 19) {
			v = v * 10.0L + (long double)d;
			nd++;
		} else {
			exp10++;
		}
		s++;
	}
	if (*s == '.') {
		s++;
		while (*s >= '0' && *s <= '9') {
			int d = *s - '0';
			any = 1;
			if (!seen && d == 0) {
				exp10--;
			} else if (!seen) {
				seen = 1;
				v = (long double)d;
				nd = 1;
				exp10--;
			} else if (nd < 19) {
				v = v * 10.0L + (long double)d;
				nd++;
				exp10--;
			}
			s++;
		}
	}
	if (*s == 'e' || *s == 'E') {
		const char *p = s + 1;
		int e = 0;
		if (*p == '-') {
			esign = 1;
			p++;
		} else if (*p == '+')
			p++;
		if (*p >= '0' && *p <= '9') {
			while (*p >= '0' && *p <= '9') {
				if (e < 100000)
					e = e * 10 + (*p - '0');
				p++;
			}
			exp = esign ? -e : e;
		}
	}
	if (!any)
		return (0.0);
	exp10 += exp;
	if (exp10 > 400)
		exp10 = 400;
	if (exp10 < -400)
		exp10 = -400;
	if (exp10 > 0) {
		while (exp10-- > 0)
			v *= 10.0L;
	} else if (exp10 < 0) {
		while (exp10++ < 0)
			v /= 10.0L;
	}
	v = (neg ? -v : v);
	return ((double)v);
}

const char *const sys_siglist[32] = {
	"signal 0", "SIGHUP", "SIGINT", "SIGQUIT", "SIGILL", "SIGTRAP",
	"SIGABRT", "SIGEMT", "SIGFPE", "SIGKILL", "SIGBUS", "SIGSEGV",
	"SIGSYS", "SIGPIPE", "SIGALRM", "SIGTERM", "SIGURG", "SIGSTOP",
	"SIGTSTP", "SIGCONT", "SIGCHLD", "SIGTTIN", "SIGTTOU", "SIGIO",
	"SIGXCPU", "SIGXFSZ", "SIGVTALRM", "SIGPROF", "SIGWINCH", "SIGINFO",
	"SIGUSR1", "SIGUSR2"
};

#undef sigaddset
#undef sigdelset
#undef sigemptyset
#undef sigfillset
#undef sigismember

int
sigemptyset(sigset_t *s)
{

	*s = 0;
	return (0);
}

int
sigfillset(sigset_t *s)
{

	*s = ~(sigset_t)0;
	return (0);
}

int
sigaddset(sigset_t *s, int n)
{

	*s |= (sigset_t)(1 << (n - 1));
	return (0);
}

int
sigdelset(sigset_t *s, int n)
{

	*s &= ~(sigset_t)(1 << (n - 1));
	return (0);
}

int
sigismember(const sigset_t *s, int n)
{

	return ((*s & (sigset_t)(1 << (n - 1))) ? 1 : 0);
}

struct passwd *
getpwnam(const char *name)
{

	return (NULL);
}

struct passwd *
getpwuid(uid_t uid)
{

	return (NULL);
}

unsigned int
sleep(unsigned int secs)
{
	unsigned int i, n = secs * 400000u;

	/* no clock syscall yet: burn getpid() calls (~1-2us each) */
	for (i = 0; i < n; i++)
		getpid();
	return (0);
}

/*
 * The 4.4BSD opendir() checks the file system type and sorts directory
 * blocks with mergesort()/alphasort(); the ISO9660 root is never a union
 * mount, so a plain qsort stands in for mergesort.
 */
int
fstatfs(int fd, struct statfs *buf)
{
	char *p = (char *)buf;
	int i;

	for (i = 0; i < (int)sizeof(*buf); i++)
		p[i] = 0;
	strcpy(buf->f_fstypename, "isofs");
	buf->f_bsize = 2048;
	return (0);
}

int
alphasort(const void *a, const void *b)
{

	return (strcmp((*(const struct dirent **)a)->d_name,
	    (*(const struct dirent **)b)->d_name));
}

int
mergesort(void *base, size_t nmemb, size_t size,
    int (*cmp)(const void *, const void *))
{

	qsort(base, nmemb, size, cmp);
	return (0);
}

/*
 * dlfcn stubs.  BSD45 has no shared libraries (HAVE_DYLIBS 0 in the SSCLI
 * config), so a call here means the port took a path it never should have:
 * report it through dlerror() instead of pretending to succeed.
 * ???dlfcn ??BSD45 ??????SSCLI ??? HAVE_DYLIBS ? 0??????
 * ??????????????? dlerror() ????????????
 */
static const char dlerr_nodl[] = "dynamic loading is not supported on BSD45";

void *
dlopen(const char *file, int mode)
{

	(void)file; (void)mode;
	return (0);
}

int
dlclose(void *handle)
{

	(void)handle;
	return (-1);
}

void *
dlsym(void *handle, const char *name)
{

	(void)handle; (void)name;
	return (0);
}

char *
dlerror(void)
{

	return ((char *)dlerr_nodl);
}

/*
 * syslog(3) has no daemon to talk to; write to stderr so a diagnostic is not
 * lost.  openlog()/closelog() only remember the tag.
 * ???syslog(3) ???????????? stderr??????????
 * openlog()/closelog() ??????
 */
static const char *syslog_tag = "bsd45";

void
openlog(const char *ident, int logopt, int facility)
{

	(void)logopt; (void)facility;
	if (ident != 0)
		syslog_tag = ident;
}

void
closelog(void)
{

	syslog_tag = "bsd45";
}

int
setlogmask(int mask)
{

	return (mask);
}

void
syslog(int pri, const char *fmt, ...)
{

	va_list ap;

	(void)pri;
	fprintf(stderr, "%s: ", syslog_tag);
	va_start(ap, fmt);
	vfprintf(stderr, fmt, ap);
	va_end(ap);
	fputc('\n', stderr);
}

/*
 * getcontext() for PAL's arch/i386/context.c (CONTEXT_GetRegisters on the
 * current process).  BSD45 has no kernel context switch primitive to expose;
 * this captures the caller-visible i386 registers into the SysV-style
 * mcontext_t that <ucontext.h> defines (mc_eax..mc_eflags).  setcontext() /
 * swapcontext() remain unimplemented: nothing in the toolchain needs them.
 */
int
getcontext(ucontext_t *uc)
{
	if (uc == 0)
		return (-1);
	memset(uc, 0, sizeof(*uc));
#if defined(__i386__)
	__asm__ __volatile__ (
		"movl %%eax, %0\n\t"
		"movl %%ebx, %1\n\t"
		"movl %%ecx, %2\n\t"
		"movl %%edx, %3\n\t"
		"movl %%esi, %4\n\t"
		"movl %%edi, %5\n\t"
		"movl %%ebp, %6\n\t"
		"movl %%esp, %7\n\t"
		"pushfl\n\t"
		"popl %8\n\t"
		: "=m" (uc->uc_mcontext.mc_eax),
		  "=m" (uc->uc_mcontext.mc_ebx),
		  "=m" (uc->uc_mcontext.mc_ecx),
		  "=m" (uc->uc_mcontext.mc_edx),
		  "=m" (uc->uc_mcontext.mc_esi),
		  "=m" (uc->uc_mcontext.mc_edi),
		  "=m" (uc->uc_mcontext.mc_ebp),
		  "=m" (uc->uc_mcontext.mc_esp),
		  "=m" (uc->uc_mcontext.mc_eflags)
		:
		: "memory");
	uc->uc_mcontext.mc_eip =
	    (int)(unsigned long)__builtin_return_address(0);
#endif
	return (0);
}

/*
 * S577-9/gdb: ptrace(2) wrapper now that the kernel implements it.
 * Read errors come back encoded as 0x7FF00xxx (errno in low 12 bits);
 * any other return value is a data word and is returned verbatim.
 */
int
ptrace(int request, pid_t pid, caddr_t addr, int data)
{
	unsigned r;

	errno = 0;
	r = (unsigned)sys4(SYS_ptrace, request, pid, (long)addr, data);
	if (r >= 0x7FF00000u && r <= 0x7FF00FFFu) {
		errno = (int)(r & 0xFFFu);
		return (-1);
	}
	return ((int)r);
}
