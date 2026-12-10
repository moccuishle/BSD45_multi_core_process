/* Minimal sys/resource.h stub for the MSYS2 host build of gcc-2.3.3.
   toplev.c only needs struct rusage + getrusage for its timing report;
   RLIMIT_STACK is intentionally left undefined to skip the rlimit block. */
#ifndef _SYS_RESOURCE_H_
#define _SYS_RESOURCE_H_

#include <sys/time.h>

struct rusage {
	struct timeval ru_utime;
	struct timeval ru_stime;
};

static int
getrusage(int who, struct rusage *ru)
{
	(void)who;
	if (ru) {
		ru->ru_utime.tv_sec = 0;
		ru->ru_utime.tv_usec = 0;
		ru->ru_stime.tv_sec = 0;
		ru->ru_stime.tv_usec = 0;
	}
	return 0;
}

#endif
