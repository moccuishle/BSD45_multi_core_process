/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * trap.c - i386 trap/exception entry.
 *
 * This used to live in sys/glue.c, which forced the generic runtime to read an
 * x86 trapframe (tf_cs, tf_eax, ...) and to call rcr2().  The trap boundary is
 * machine-dependent: locore pushes this port's own frame and calls trap().
 * Every port now supplies its own trap.c, so sys/ no longer names a register.
 */
#include <sys/param.h>
#include <sys/systm.h>
#include <sys/signal.h>

#include <machine/frame.h>
#include <machine/trap.h>
#include <sys/kern_sig.h>	/* S577/gdb: ptrace_trap() */
#include <machine/sysregs.h>

#include "sys/smp.h"		/* kern_enter/kern_leave, cpu_id() */

extern unsigned	rcr2(void);
extern void	console_emergency(void);
extern volatile int kdb_in_probe;
extern int	kdb_fault_recover(void);
extern int	kdb_trap(struct trapframe *);
int	user_page_fault(unsigned va, unsigned err);
void	user_fault(int sig, unsigned eip, unsigned va, unsigned usp, unsigned err);

/*
 * Trap entry.  locore pushes a trapframe and calls trap().  Without the
 * VM fault machinery we report and stop rather than corrupt state.
 */
/* 中文：陷阱/异常入口：用户态错误映射为信号交付，内核态错误打印寄存器与调用栈信息后停机 */
/* EN: Trap/exception entry: map user-mode faults to signal delivery; for kernel faults print
 * registers and halt the system
 */
void
trap(struct trapframe *frame)
{
	static const char *trapname[] = {
		"divide", "debug", "nmi", "breakpoint", "overflow", "bounds",
		"invalid opcode", "no coprocessor", "double fault",
		"coprocessor overrun", "invalid tss", "segment not present",
		"stack fault", "general protection", "page fault", "reserved",
	};

	/*
	 * KDB: a fault taken while kdb is probing memory recovers by
	 * longjmp (never returns here).
	 */
	if (kdb_in_probe)
		kdb_fault_recover();

	/*
	 * os.md mechanism 1: a user-mode fault is delivered to the process,
	 * never used to halt the machine.  COW write faults are fixed here
	 * and the faulting instruction simply retries.
	 */
	if ((frame->tf_cs & 3) != 0) {
		unsigned va = rcr2();
		int sig = SIGSEGV;

		/*
		 * S441a: a user fault is a kernel entry on behalf of a user
		 * thread - the second (and only other) place where a CPU can
		 * legitimately be inside the kernel while another CPU is too.
		 * A COW fault on CPU 3 is exactly the kind of kernel work that
		 * must be able to overlap with a syscall on CPU 5.
		 * 中文：用户态异常也是"替用户线程进内核"的一个入口——除了系统调用之外
		 * 唯一能让 CPU 合法地身处内核的路径。cpu3 上的 COW 缺页正是那种
		 * 必须能和 cpu5 上的系统调用重叠的内核工作。
		 */
		kern_enter();
		if (frame->tf_trapno == T_PAGEFLT &&
		    user_page_fault(va, frame->tf_err)) {
			kern_leave();
			return;
		}
		switch (frame->tf_trapno) {
		case T_DIVIDE:
		case T_OFLOW:
		case T_ARITHTRAP:
		case T_FPOPFLT:
			sig = SIGFPE;
			break;
		case T_TRCTRAP:
		case T_BPTFLT:
			sig = SIGTRAP;
			break;
		case T_RESOPFLT:
		case T_PRIVINFLT:
		case T_DNA:
			sig = SIGILL;
			break;
		case T_BOUND:
		case T_SEGFLT:
		case T_PROTFLT:
		case T_STKFLT:
		case T_SEGNPFLT:
		case T_PAGEFLT:
		case T_TABLEFLT:
			sig = SIGSEGV;
			break;
		default:
			sig = SIGSEGV;
			break;
		}
		/* S577/gdb: a traced process stops for its tracer instead of
		 * being killed.  Copy the hardware trap frame into the saved
		 * user context the debugger will read and resume from. */
		{
			struct sysregs r;

			r.ds = frame->tf_ds;
			r.es = frame->tf_es;
			r.edi = frame->tf_edi;
			r.esi = frame->tf_esi;
			r.ebp = frame->tf_ebp;
			r.esp = frame->tf_esp;
			r.ebx = frame->tf_ebx;
			r.edx = frame->tf_edx;
			r.ecx = frame->tf_ecx;
			r.eax = frame->tf_eax;
			r.eip = frame->tf_eip;
			r.cs = frame->tf_cs;
			r.eflags = frame->tf_eflags;
			r.uesp = frame->tf_esp;
			r.ss = frame->tf_ss;
			ptrace_trap(&r, sig);
		}
		user_fault(sig, frame->tf_eip, va, frame->tf_esp, frame->tf_err);
	}
	/*
	 * KDB: breakpoint/trace traps are resumable stops; enter the debugger
	 * before the dump.  A fatal trap prints its dump first and enters the
	 * debugger at the bottom of this function.
	 */
	if (frame->tf_trapno == T_BPTFLT || frame->tf_trapno == T_TRCTRAP) {
		if (kdb_trap(frame))
			return;
	}
	/*
	 * S439: a kernel trap is the other "the machine is going down"
	 * entry, so it takes the console the same way panic() does - a dump
	 * that never appears is worse than an interleaved one.
	 * 中文：内核 trap 是另一个"机器要停了"的入口，所以和 panic() 一样接管
	 * 控制台——永远打不出来的转储比交错的转储更糟。
	 */
	console_emergency();
	printf("\n\n*** kernel TRAP %d (%s) err=%x cpu=%d\n", frame->tf_trapno,
	    frame->tf_trapno < 16 ? trapname[frame->tf_trapno] : "unknown",
	    frame->tf_err, cpu_id());
	printf("eip=%x cs=%x eflags=%x esp=%x ss=%x\n",
	    frame->tf_eip, frame->tf_cs, frame->tf_eflags,
	    frame->tf_esp, frame->tf_ss);
	if ((frame->tf_cs & 3) != 0) {
		const unsigned char *p =
		    (const unsigned char *)(frame->tf_eip - 8);
		int i;

		printf("code:");
		for (i = 0; i < 16; i++)
			printf(" %x", p[i]);
		printf("\n");
	}
	printf("eax=%x ebx=%x ecx=%x edx=%x\n",
	    frame->tf_eax, frame->tf_ebx, frame->tf_ecx, frame->tf_edx);
	printf("esi=%x edi=%x ebp=%x ds=%x es=%x\n",
	    frame->tf_esi, frame->tf_edi, frame->tf_ebp,
	    frame->tf_ds, frame->tf_es);
	printf("cr2=%x\n", rcr2());

	printf("system halted.\n");
	if (kdb_trap(frame))
		return;
	for (;;)
		;
}
