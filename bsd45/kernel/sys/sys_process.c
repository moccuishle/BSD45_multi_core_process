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
#include <sys/pmap_as.h>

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
		tr->p_flag |= P_TRACED;
		return (0);
	}
	p = ptrace_find(tr, pid);
	if (p == 0)
		return (-ESRCH);
	/* Everything except TRACE_ME works on a stopped tracee. */
	if (req != PT_KILL && req != PT_ATTACH && p->uk_state != P_STOPPED)
		return (-EBUSY);

	switch (req) {
	case PT_READ_I:
	case PT_READ_D:
		rv = ptrace_rw(p, (unsigned)addr, &word, 0);
		return (rv != 0 ? rv : (int)word);
	case PT_WRITE_I:
	case PT_WRITE_D:
		word = (unsigned)data;
		return (ptrace_rw(p, (unsigned)addr, &word, 1));
	case PT_CONTINUE:
	case PT_STEP:
		if (req == PT_STEP)
			p->uk_regs.eflags |= 0x100;	/* TF */
		if (addr != 0 && addr != (caddr_t)1)
			p->uk_regs.eip = (unsigned)addr;
		if (data > 0 && data < NSIG)
			p->uk_p_sig |= SIG_TO_MASK(data);
		p->uk_p_stopsig = 0;
		p->uk_p_stopreported = 0;
		p->uk_state = P_RUN;
		proc_wake(p);
		return (0);
	case PT_KILL:
		p->uk_ptrace = 0;
		p->p_flag &= ~P_TRACED;
		p->uk_p_stopsig = 0;
		p->uk_p_stopreported = 0;
		p->uk_p_sig |= SIG_TO_MASK(SIGKILL);
		proc_wake(p);
		return (0);
	case PT_DETACH:
		p->uk_ptrace = 0;
		p->p_flag &= ~P_TRACED;
		if (addr != 0 && addr != (caddr_t)1)
			p->uk_regs.eip = (unsigned)addr;
		if (data > 0 && data < NSIG)
			p->uk_p_sig |= SIG_TO_MASK(data);
		p->uk_p_stopsig = 0;
		p->uk_p_stopreported = 0;
		p->uk_state = P_RUN;
		proc_wake(p);
		return (0);
	case PT_GETREGS:
		regs[0] = p->uk_regs.eax;
		regs[1] = p->uk_regs.ecx;
		regs[2] = p->uk_regs.edx;
		regs[3] = p->uk_regs.ebx;
		regs[4] = p->uk_regs.uesp;
		regs[5] = p->uk_regs.ebp;
		regs[6] = p->uk_regs.esi;
		regs[7] = p->uk_regs.edi;
		regs[8] = p->uk_regs.eip;
		regs[9] = p->uk_regs.eflags;
		regs[10] = p->uk_regs.cs;
		regs[11] = p->uk_regs.ss;
		regs[12] = p->uk_regs.ds;
		regs[13] = p->uk_regs.es;
		regs[14] = 0;	/* fs/gs are not part of BSD45's user context */
		regs[15] = 0;
		if (ucopyout(regs, (void *)addr, sizeof(regs)) < 0)
			return (-EFAULT);
		return (0);
	case PT_SETREGS:
		if (ucopyin((void *)addr, regs, sizeof(regs)) < 0)
			return (-EFAULT);
		p->uk_regs.eax = regs[0];
		p->uk_regs.ecx = regs[1];
		p->uk_regs.edx = regs[2];
		p->uk_regs.ebx = regs[3];
		p->uk_regs.esp = regs[4];
		p->uk_regs.uesp = regs[4];
		p->uk_regs.ebp = regs[5];
		p->uk_regs.esi = regs[6];
		p->uk_regs.edi = regs[7];
		p->uk_regs.eip = regs[8];
		p->uk_regs.eflags = regs[9];
		p->uk_regs.cs = regs[10];
		p->uk_regs.ss = regs[11];
		p->uk_regs.ds = regs[12];
		p->uk_regs.es = regs[13];
		return (0);
	default:
		return (-EINVAL);
	}
}
