/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * sched.h - POSIX scheduling interface for the PAL build.
 *
 * BSD45 has no POSIX scheduler policies: sched_yield() is pthread_yield()
 * (the kernel thread_yield syscall), and the priority range is a single
 * value.  PAL includes <sched.h> unconditionally in shmemory.c and calls
 * sched_yield(); the rest exists so portable callers compile.
 */
#ifndef _SCHED_H_
#define _SCHED_H_

#include <sys/types.h>

struct sched_param {
	int	sched_priority;
};

#define	SCHED_FIFO	1
#define	SCHED_RR	2
#define	SCHED_OTHER	3

#ifdef __cplusplus
extern "C" {
#endif

int	sched_yield(void);
int	sched_get_priority_max(int policy);
int	sched_get_priority_min(int policy);
int	sched_setscheduler(pid_t pid, int policy,
	    const struct sched_param *param);
int	sched_getscheduler(pid_t pid);
int	sched_setparam(pid_t pid, const struct sched_param *param);
int	sched_getparam(pid_t pid, struct sched_param *param);

#ifdef __cplusplus
}
#endif

#endif /* _SCHED_H_ */
