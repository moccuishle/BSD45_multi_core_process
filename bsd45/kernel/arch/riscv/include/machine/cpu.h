/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * cpu.h - definitions unique to RISC-V CPU support.
 */
#ifndef _MACHINE_CPU_H_
#define _MACHINE_CPU_H_

#include <machine/frame.h>
#include <machine/segments.h>

#include <sys/cpu_generic.h>

#define	cpu_exec(p)			/* nothing */
#define	cpu_setstack(p, ap)		(p)->p_md.md_regs[2] = (int)(ap)
#define	BACKTRACE(p)			/* not implemented */

#define	CPU_RISCV32	0

#ifdef KERNEL
extern int	cpu;
extern int	cpu_feature;
#endif

#endif /* !_MACHINE_CPU_H_ */
