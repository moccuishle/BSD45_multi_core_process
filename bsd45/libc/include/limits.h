/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

#ifndef _LIMITS_H_
#define	_LIMITS_H_

#define	_POSIX_ARG_MAX		4096
#define	_POSIX_CHILD_MAX	6
#define	_POSIX_LINK_MAX		8
#define	_POSIX_MAX_CANON	255
#define	_POSIX_MAX_INPUT	255
#define	_POSIX_NAME_MAX		14
#define	_POSIX_NGROUPS_MAX	0
#define	_POSIX_OPEN_MAX		16
#define	_POSIX_PATH_MAX		255
#define	_POSIX_PIPE_BUF		512
#define	_POSIX_SSIZE_MAX	32767
#define	_POSIX_STREAM_MAX	8
#define	_POSIX_TZNAME_MAX	3

#define	_POSIX2_BC_BASE_MAX	99
#define	_POSIX2_BC_DIM_MAX	2048
#define	_POSIX2_BC_SCALE_MAX	99
#define	_POSIX2_BC_STRING_MAX	1000
#define	_POSIX2_EQUIV_CLASS_MAX	2
#define	_POSIX2_EXPR_NEST_MAX	32
#define	_POSIX2_LINE_MAX	2048
#define	_POSIX2_RE_DUP_MAX	255

#include <machine/limits.h>
/* BSD45: <sys/syslimits.h> is 13 chars and cannot survive the ISO9660 level 1
   8.3 rule in tools\stage_guest_headers.ps1, so its non-POSIX names are
   inlined below instead of included. Values match sys/syslimits.h. */
#define	ARG_MAX			20480
#define	CHILD_MAX		   40
#define	LINK_MAX		32767
#define	MAX_CANON		  255
#define	MAX_INPUT		  255
#define	NAME_MAX		  255
#define	NGROUPS_MAX		   16
#define	OPEN_MAX		   64
#define	PATH_MAX		 1024
#define	PIPE_BUF		  512
#define	BC_BASE_MAX		   99
#define	BC_DIM_MAX		 2048
#define	BC_SCALE_MAX		   99
#define	BC_STRING_MAX		 1000
#define	COLL_WEIGHTS_MAX	    0
#define	EXPR_NEST_MAX		   32
#define	LINE_MAX		 2048
#define	RE_DUP_MAX		  255

/* S576/PAL: POSIX <limits.h> constant; PAL's thread.c compares the default
 * pthread stack size against it.  thread_create(2) owns the real stacks. */
#ifndef	PTHREAD_STACK_MIN
#define	PTHREAD_STACK_MIN	4096
#endif

#endif /* !_LIMITS_H_ */
