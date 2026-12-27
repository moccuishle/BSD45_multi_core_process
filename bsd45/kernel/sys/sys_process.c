/*
 * sys_process.c - S577/gdb: native ptrace(2) for BSD45.
 *
 * Replaces the 4.4BSD-Lite2 stub (all bodies deleted, returns ENOSYS).
 * Implemented on top of BSD45's own process model: the stopped tracee's
 * user context lives in process.uk_regs, the address space is process.uk_pd,
 * and stops use the existing P_STOPPED/wait4 machinery.
 *
 * Enough of the BSD ptrace interface for gdb-4.7's i386 native target:
 *   PT_TRACE_ME, PT_READ_I/D, PT_WRITE_I/D, PT_CONTINUE, PT_STEP, PT_KILL,
 *   PT_DETACH, PT_GETREGS, PT_SETREGS.
 */
#include <sys/param.h>
#include <sys/um_private.h>
#include <sys/ptrace.h>
extern int bsd45_dbg_verbose;
#include <sys/pmap_as.h>
#include "thread/thread_sched.h"

static struct kthread *
ptrace_thread(struct process *p)
{
	int tid = p->uk_ptrace_tid ? p->uk_ptrace_tid : p->uk_pid;
	struct kthread *t = kthread_user_find(tid);

	return (t != 0 && t->t_proc == p) ? t : 0;
}

static struct sysregs *
ptrace_regs(struct process *p)
{
	struct kthread *t;

	if (p->uk_ptrace_tid != 0 && p->uk_ptrace_tid != p->uk_pid) {
		t = ptrace_thread(p);
		if (t != 0)
			return (&t->t_regs);
	}
	return (&p->uk_regs);
}

static void
ptrace_resume(struct process *p)
{
	struct kthread *t;
	int i;

	p->uk_state = P_RUN;
	for (i = 0; i < nkthread; i++) {
		t = &kthreads[i];
		if (!t->t_used || t->t_proc != p || !t->t_ptrace_stop)
			continue;
		t->t_ptrace_stop = 0;
		if (KT_BASE(t->t_state) != KT_BLOCK)
			continue;
		t->t_sleep_ticks++;
		sched_on_wake(t);
		sched_runnable(t, t->t_oncpu >= 0 ? t->t_oncpu : cpu_id());
		t->t_wchan = 0;
		if (t->t_oncpu >= 0)
			smp_resched_cpu(t->t_oncpu);
	}
}

static struct process *
ptrace_find(struct process *tr, int pid)
{
	struct process *p;

	if (pid <= 0)
		return (0);
	p = proc_find(pid);
	if (p == 0)
		return (0);
	if (!p->uk_ptrace || p->uk_ptrace_parent != tr->uk_pid)
		return (0);
	return (p);
}

/* Read or write one 32-bit little-endian word in the tracee's address space.
 * BSD ptrace addresses need not be word aligned: the word starts at the exact
 * address and may cross a page boundary. */
static int
ptrace_rw(struct process *p, unsigned addr, unsigned *word, int write)
{
	unsigned va = addr, a;
	struct pmap_pte pte;
	unsigned char *kw = (unsigned char *)word;
	int i;

	if (va >= PMAP_AS_USER_LIMIT)
		return (-EFAULT);
	if (user_copy_noswitch(p->uk_pd, va, word, 4, write) == 0)
		return (0);
	/* Not directly accessible via the SCRATCH path (e.g. COW page):
	 * fall back to the physical frames, byte by byte. */
	for (i = 0; i < 4; i++) {
		char *kp;

		a = va + i;
		if (a >= PMAP_AS_USER_LIMIT ||
		    !pmap_as_lookup(p->uk_pd, a, &pte) || !pte.present ||
		    pte.zcomp)
			return (-EIO);
		if (write && pte.cow)
			return (-EIO);
		kp = (char *)pmap_as_kmap(pte.pa) + (a & (PAGE_SIZE - 1));
		if (write)
			kp[0] = (char)kw[i];
		else
			kw[i] = (unsigned char)kp[0];
	}
	return (0);
}

int
ptrace_call(int req, int pid, caddr_t addr, int data)
{
	struct process *tr = cur, *p;
	unsigned regs[16];
	unsigned word;
	int rv;

	if (tr == 0)
		return (-ESRCH);
	if (req == PT_TRACE_ME) {
		tr->uk_ptrace = 1;
		tr->uk_ptrace_parent = tr->uk_ppid;
		tr->uk_ptrace_tid = tr->uk_pid;
		tr->p_flag |= P_TRACED;
		return (0);
	}
	p = ptrace_find(tr, pid);
	if (p == 0) {
		if (bsd45_dbg_verbose)
			printf("PTRACE req=%d pid=%d: not found (tr %d)\n", req, pid, tr->uk_pid);
		return (-ESRCH);
	}
	if (bsd45_dbg_verbose)
		printf("PTRACE req=%d pid=%d state=%d parent=%d tr=%d nthreads=%d\n",
		    req, pid, p->uk_state, p->uk_ptrace_parent, tr->uk_pid,
		    p->uk_p_nthreads);
	/* Everything except TRACE_ME works on a stopped tracee. */
	if (req != PT_KILL && req != PT_ATTACH && p->uk_state != P_STOPPED) {
		if (bsd45_dbg_verbose)
			printf("PTRACE req=%d pid=%d EBUSY state=%d\n", req, pid, p->uk_state);
		return (-EBUSY);
	}

	switch (req) {
	case PT_READ_I:
	case PT_READ_D:
		rv = ptrace_rw(p, (unsigned)addr, &word, 0);
		/* S577-9: a successful read can return any 32-bit word (stack
		 * pointers, -1, etc).  Encode read errors in the unused
		 * 0x7FF00xxx sentinel range so the libc wrapper can tell them
		 * apart from data words. */
		if (rv != 0)
			return ((int)(0x7FF00000u | (unsigned)(-rv)));
		return ((int)word);
	case PT_WRITE_I:
	case PT_WRITE_D:
		word = (unsigned)data;
		return (ptrace_rw(p, (unsigned)addr, &word, 1));
	case PT_CONTINUE:
	case PT_STEP: {
		struct sysregs *sr = ptrace_regs(p);

		if (req == PT_STEP)
			sr->eflags |= 0x100;	/* TF */
		if (addr != 0 && addr != (caddr_t)1)
			sr->eip = (unsigned)addr;
		if (data > 0 && data < NSIG)
			p->uk_p_sig |= SIG_TO_MASK(data);
		p->uk_p_stopsig = 0;
		p->uk_p_stopreported = 0;
		ptrace_resume(p);
		return (0);
	}
	case PT_KILL:
		p->uk_ptrace = 0;
		p->p_flag &= ~P_TRACED;
		p->uk_p_stopsig = 0;
		p->uk_p_stopreported = 0;
		p->uk_p_sig |= SIG_TO_MASK(SIGKILL);
		ptrace_resume(p);
		return (0);
	case PT_DETACH: {
		struct sysregs *sr = ptrace_regs(p);

		p->uk_ptrace = 0;
		p->p_flag &= ~P_TRACED;
		if (addr != 0 && addr != (caddr_t)1)
			sr->eip = (unsigned)addr;
		if (data > 0 && data < NSIG)
			p->uk_p_sig |= SIG_TO_MASK(data);
		p->uk_p_stopsig = 0;
		p->uk_p_stopreported = 0;
		ptrace_resume(p);
		return (0);
	}
	case PT_GETREGS: {
		struct sysregs *sr = ptrace_regs(p);

		regs[0] = sr->eax;
		regs[1] = sr->ecx;
		regs[2] = sr->edx;
		regs[3] = sr->ebx;
		regs[4] = sr->uesp;
		regs[5] = sr->ebp;
		regs[6] = sr->esi;
		regs[7] = sr->edi;
		regs[8] = sr->eip;
		regs[9] = sr->eflags;
		regs[10] = sr->cs;
		regs[11] = sr->ss;
		regs[12] = sr->ds;
		regs[13] = sr->es;
		regs[14] = 0;	/* fs/gs are not part of BSD45's user context */
		regs[15] = 0;
		if (ucopyout(regs, (void *)addr, sizeof(regs)) < 0)
			return (-EFAULT);
		return (0);
	}
	case PT_SETREGS: {
		struct sysregs *sr = ptrace_regs(p);

		if (ucopyin((void *)addr, regs, sizeof(regs)) < 0)
			return (-EFAULT);
		sr->eax = regs[0];
		sr->ecx = regs[1];
		sr->edx = regs[2];
		sr->ebx = regs[3];
		sr->esp = regs[4];
		sr->uesp = regs[4];
		sr->ebp = regs[5];
		sr->esi = regs[6];
		sr->edi = regs[7];
		sr->eip = regs[8];
		sr->eflags = regs[9];
		sr->cs = regs[10];
		sr->ss = regs[11];
		sr->ds = regs[12];
		sr->es = regs[13];
		return (0);
	}
	default:
		return (-EINVAL);
	}
}
