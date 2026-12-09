/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

#ifndef	_UTIME_H_
#define	_UTIME_H_

struct utimbuf {
	time_t actime;		/* Access time */
	time_t modtime;		/* Modification time */
};

#include <sys/cdefs.h>

__BEGIN_DECLS
int utime __P((const char *, const struct utimbuf *));
__END_DECLS

#endif /* !_UTIME_H_ */
