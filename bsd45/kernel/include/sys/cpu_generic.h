/*
 * cpu_generic.h - CPU requirements that every port shares (S501).
 *
 * These used to live in include/i386/cpu.h even though no part of them is
 * machine-specific: a no-op swapin hook, a no-op resettodr, and the legacy
 * "want a reschedule / want an AST" flags.  Keeping them in the i386 header
 * forced generic files (kern_sig.c, kern_synch.c, kern_time.c, vm_glue.c,
 * stubs.c) to include <machine/cpu.h>, which is supposed to shrink, not grow.
 *
 * include/i386/cpu.h still includes this header, so i386 keeps compiling
 * unchanged and an eventual port only has to provide its real machine header.
 * 中文：这些定义原本住在 include/i386/cpu.h，但没有任何一处是机器相关的：
 * 空的 swapin 钩子、空的 resettodr、"要重调度/要 AST"的遗留标志。放在 i386
 * 头里会逼着通用文件（kern_sig.c、kern_synch.c、kern_time.c、vm_glue.c、
 * stubs.c）去包含 <machine/cpu.h>，而这个头的触角应当只减不增。i386 的 cpu.h
 * 仍然包含本头，所以 i386 编译不变；将来新端口只需提供自己的机器头。
 */
#ifndef _SYS_CPU_GENERIC_H_
#define _SYS_CPU_GENERIC_H_

#define	cpu_swapin(p)			/* nothing */

#define	resettodr()			/* no todr to set */

/*
 * Preempt the current process if in interrupt from user mode,
 * or after the current trap/syscall if in system mode.
 */
#define	need_resched()	{ want_resched++; aston(); }

/*
 * Notify the current process (p) that it has a signal pending,
 * process as soon as possible.
 */
#define	signotify(p)	aston()

#define aston() (astpending++)

int	astpending;		/* need to trap before returning to user mode */
int	want_resched;		/* resched() was called */

#endif /* _SYS_CPU_GENERIC_H_ */
