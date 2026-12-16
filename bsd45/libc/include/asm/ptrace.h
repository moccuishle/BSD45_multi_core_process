/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * asm/ptrace.h - Linux-named register block expected by portable callers.
 *
 * SSCLI's PAL arch/i386/context.c includes <asm/ptrace.h> when HAVE_PT_REGS
 * is set (read/write another process's registers via ptrace PT_GETREGS /
 * PT_SETREGS).  BSD45's ptrace(2) does not have those requests yet, so this
 * header exists to let the portable code compile; the sys/ptrace.h request
 * numbers are defined as unused machine-specific values and the libc ptrace()
 * stub returns ENOSYS.  The field names are the ones the PAL macros use.
 */
#ifndef _ASM_PTRACE_H_
#define _ASM_PTRACE_H_

struct pt_regs {
	long	ebx;
	long	ecx;
	long	edx;
	long	esi;
	long	edi;
	long	ebp;
	long	eax;
	long	eip;
	long	xcs;
	long	eflags;
	long	esp;
	long	xss;
};

#endif /* _ASM_PTRACE_H_ */
