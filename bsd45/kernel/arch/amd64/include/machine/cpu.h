/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * cpu.h - definitions unique to amd64 CPU support.
 */
#ifndef _MACHINE_CPU_H_
#define _MACHINE_CPU_H_

#include <machine/frame.h>
#include <machine/segments.h>

#include <sys/cpu_generic.h>

#undef	COPY_SIGCODE

#define	cpu_exec(p)			/* nothing */
#define	cpu_setstack(p, ap)		(p)->p_md.md_regs[SP] = (int)(ap)
#define	BACKTRACE(p)			/* not implemented */

/* Processor families */
#define	CPU_386SX	0
#define	CPU_386DX	1
#define	CPU_486		2
#define	CPU_586		3
#define	CPU_686		4
#define	CPU_AMD64	5

#ifdef KERNEL
extern int	cpu;			/* CPU type */
extern int	cpu_feature;		/* feature flags */
#endif

#endif /* !_MACHINE_CPU_H_ */
