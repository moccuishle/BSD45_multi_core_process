/*
 * syslog.h - minimal syslog interface for BSD45.
 *
 * There is no syslogd and no /dev/log in this system; the PAL's misc/msgbox.c
 * includes <syslog.h> unconditionally and uses syslog() only for its
 * MessageBox() fallback, which nothing in the port calls.  The declarations
 * exist so the file compiles; the implementation in libc_sys.c writes the
 * message to stderr, which is strictly more useful here than dropping it.
 * 中文：BSD45 的最小 syslog 接口。本系统没有 syslogd，也没有 /dev/log；PAL 的
 * misc/msgbox.c 无条件 include <syslog.h>，而 syslog() 只用在移植里没人调用的
 * MessageBox() 兜底路径上。声明在这里是为了让该文件编过；libc_sys.c 里的实现
 * 把消息写到 stderr，在这个环境里比丢掉有用。
 */
#ifndef _SYSLOG_H_
#define	_SYSLOG_H_

#include <sys/cdefs.h>

/* priorities */
#define	LOG_EMERG	0
#define	LOG_ALERT	1
#define	LOG_CRIT	2
#define	LOG_ERR		3
#define	LOG_WARNING	4
#define	LOG_NOTICE	5
#define	LOG_INFO	6
#define	LOG_DEBUG	7

/* facilities */
#define	LOG_KERN	(0 << 3)
#define	LOG_USER	(1 << 3)
#define	LOG_MAIL	(2 << 3)
#define	LOG_DAEMON	(3 << 3)
#define	LOG_AUTH	(4 << 3)
#define	LOG_SYSLOG	(5 << 3)
#define	LOG_LPR		(6 << 3)
#define	LOG_LOCAL0	(16 << 3)
#define	LOG_LOCAL7	(23 << 3)

#define	LOG_PID		0x01
#define	LOG_CONS	0x02
#define	LOG_NDELAY	0x08
#define	LOG_NOWAIT	0x10

__BEGIN_DECLS
void	 openlog(const char *, int, int);
void	 closelog(void);
void	 syslog(int, const char *, ...);
int	 setlogmask(int);
__END_DECLS

#endif /* !_SYSLOG_H_ */