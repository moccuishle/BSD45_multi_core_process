/*
 * kern_sig.c - split out of kernel/sys/usermode.c (S534).
 * 由 usermode.c 按 4.5BSD 模块拆分，逻辑与拆分前逐行等价。
 */
#include <net_hooks.h>
#include <sys/um_private.h>
extern int bsd45_dbg_verbose;

/* static forward declarations (same file only) */
static int sig_default(int sig);
static void sig_send_pid(int pid, int sig);
static int sig_setup(struct process *p, struct sysregs *r, int sig);
static void sig_stop(struct process *p, int sig);


void sig_deliver(struct process *, struct sysregs *);


/* 0 = ignore, 1 = terminate, 2 = stop */
/* 中文：返回信号的默认动作：忽略、终止(1)或停止(2)，SIGCHLD/SIGCONT 等忽略，停止类信号返回 2 */
/* EN: Return a signal's default action: ignore, terminate (1) or stop (2); SIGCHLD/SIGCONT are
 * ignored, stop signals return 2
 */
static int
sig_default(int sig)
{

	switch (sig) {
	case SIGCHLD: case SIGCONT: case 16: case 23: case 28: case 29:
		return (0);
	case SIGSTOP: case SIGTSTP: case SIGTTIN: case SIGTTOU:
		return (2);
	default:
		return (1);
	}
}


/* 中文：向进程 p 发送信号：SIGCONT 恢复停止进程，否则置挂起位；阻塞进程被置可运行并收到 -EINTR */
/* EN: Send a signal to process p: SIGCONT resumes a stopped process, else set the pending bit;
 * a blocked process becomes runnable with -EINTR
 */
void
sig_send(struct process *p, int sig)
{

	if (p == 0 || p->uk_state == P_FREE || sig <= 0 || sig >= NSIG)
		return;
	if (sig == SIGCONT) {
		if (p->uk_state == P_STOPPED) {
			p->uk_state = P_RUN;
			p->uk_p_stopsig = 0;
			p->uk_p_cont = 1;
			/* S574/A: resume clears the stop-report marker, so a later
			 * stop of this process can be reported once more. */
			p->uk_p_stopreported = 0;
		}
		return;
	}
	p->uk_p_sig |= SIG_TO_MASK(sig);
	/*
	 * S425: SIGKILL must also reach a stopped process - it never runs, so
	 * it could never execute the default terminate action itself and sat
	 * there forever holding its process slot.
	 */
	if (p->uk_state == P_STOPPED) {
		if (sig == SIGKILL) {
			p->uk_state = P_RUN;
			p->uk_p_stopsig = 0;
			/* S574/A: a killed stopped process drops its stop report;
			 * the marker must not survive into the exit/zombie path. */
			p->uk_p_stopreported = 0;
		}
		return;
	}
	/* a blocked process gets EINTR and is made runnable again */
	if (p->uk_state == P_BLOCKED) {
		/*
		 * S574: an interrupted wait4 leaves the "blocked in wait4"
		 * arm set unless it is cleared here, and the next blocking
		 * call (a pipe read) would then be woken by a child exit and
		 * handed a pid.  The arm only describes a *current* wait4.
		 * 中文：被信号打断的 wait4 若不清标记，下一次阻塞（管道读）就会被
		 * 子进程退出的唤醒打中、拿到一个 pid。标记只描述"当前正在 wait4"。
		 */
		p->uk_wait4 = 0;
		p->uk_wait_pid = 0;
		p->uk_wait_status = 0;
		p->uk_wait_options = 0;
		/*
		 * S574: same closure for a pipe wait.  The interrupted reader
		 * never returns to pipe_wake_reader_locked(), so its rwait
		 * credit has to be given back here, or the counter only ever
		 * drifts up and every later write scans the process table.
		 * 中文：管道等待同样要闭合。被打断的读者不会再走到
		 * pipe_wake_reader_locked()，这里不退计数，rwait 就只增不减。
		 */
		pipe_wait_cancel(p);
		net_wait_cancel_proc(p);
		proc_wake(p);
		tf_ret(&p->uk_regs) = (unsigned)-EINTR;
	}
}


/* 中文：向进程组 pgrp 的所有进程发送信号 */
/* EN: Send a signal to every process in process group pgrp */
void
sig_send_pgrp(int pgrp, int sig)
{
	int i;

	for (i = 0; i < NPROC; i++)
		if (procs[i].uk_state != P_FREE && procs[i].p_pgrp == pgrp)
			sig_send(&procs[i], sig);
}


/* 中文：按 pid 向单个进程发送信号，找不到则忽略 */
/* EN: Send a signal to a single process by pid, ignoring it if not found */
static void
sig_send_pid(int pid, int sig)
{
	struct process *p = proc_find(pid);

	if (p != 0)
		sig_send(p, sig);
}


/* push a sigframe + trampoline on the user stack and point the frame at it */
/* 中文：在用户栈上压入 sigframe 与返回跳板（sigreturn 系统调用），把上下文改为信号处理入口；栈无效返回 -1 */
/* EN: Push a sigframe and sigreturn trampoline on the user stack and redirect context to the
 * handler; returns -1 for a bad stack
 */
static int
sig_setup(struct process *p, struct sysregs *r, int sig)
{
	static const unsigned char tramp[SIGTRAMP_LEN] = SIGTRAMP_BYTES;
	struct sigframe *fp;
	/*
	 * S533/A4: the frame layout depends on the port's stack slot width.
	 * 32-bit ports pass the handler argument on the stack and only need
	 * 4-byte alignment; 64-bit ports pass it in the first argument
	 * register (%rdi) and the SysV entry convention requires the handler
	 * to see rsp % 16 == 8.  The frame itself is 8-byte aligned.
	 * 中文：信号帧布局取决于端口的栈槽宽度。32 位端口把处理函数实参压在栈上、
	 * 只需 4 字节对齐；64 位端口走第一个实参寄存器（%rdi），且 SysV 入口约定
	 * 要求处理函数看到 rsp % 16 == 8。帧本身按 8 字节对齐。
	 */
	unsigned slot = hal_exec_ptr_size();
	unsigned align = (slot >= 8) ? 16u : 4u;
	unsigned sp = tf_sp(r) & ~(align - 1);
	unsigned stub;
	int i;

	if (slot >= 8)
		sp = (sp - SIGFRAME_SIZE) & ~(align - 1);
	else
		sp -= SIGFRAME_SIZE;
	if (sp < 0x08000000 ||
	    !user_ok(sp, SIGFRAME_SIZE + SIGTRAMP + slot))
		return (-1);
	fp = (struct sigframe *)sp;
	fp->magic = SIGFRAME_MAGIC;
	fp->sig = sig;
	fp->mask = p->uk_p_sigmask;
	sf_ret(fp) = tf_sysno(r); sf_arg1(fp) = tf_arg1(r); sf_arg2(fp) = tf_arg2(r); sf_arg3(fp) = tf_arg3(r);
	sf_arg4(fp) = tf_arg4(r); sf_arg5(fp) = tf_arg5(r);
	hal_sigframe_save(fp, r);
	sf_pc(fp) = tf_pc(r);
	sf_sp(fp) = tf_sp(r);

	sp -= SIGTRAMP;
	stub = sp;
	{
		unsigned char *d = (unsigned char *)sp;

		for (i = 0; i < SIGTRAMP; i++)
			d[i] = tramp[i];
	}
	if (slot >= 8) {
		/* return address only; the argument already goes in %rdi */
		sp -= slot;
		*(unsigned long *)sp = stub;
		tf_arg1(r) = (unsigned)sig;
	} else {
		sp -= slot;
		*(unsigned *)sp = (unsigned)sig;	/* handler argument */
		sp -= slot;
		*(unsigned *)sp = stub;			/* return address -> trampoline */
	}

	tf_sp(r) = sp;
	tf_pc(r) = p->uk_p_sighand[sig];
	tf_ret(r) = (unsigned)sig;
	/* the handler runs with the signal blocked (no SA_NODEFER) */
	p->uk_p_sigmask |= SIG_TO_MASK(sig);
	return (0);
}


/* 中文：停止进程：置 P_STOPPED 与停止信号，并唤醒带 WUNTRACED 等待的父进程写入停止状态 */
/* EN: Stop a process: set P_STOPPED and the stop signal, then wake a WUNTRACED-waiting parent
 * with the stop status
 */
static void
sig_stop(struct process *p, int sig)
{
	struct process *pp;

	p->uk_state = P_STOPPED;
	p->uk_p_stopsig = sig;
	/* S574/A: a fresh stop is reportable again; wait4_reap() sets the
	 * marker once the stop status is handed to the parent. */
	p->uk_p_stopreported = 0;
	pp = proc_find(p->uk_ppid);
	/*
	 * S574: same gate as proc_exit() - only a parent blocked in wait4 may
	 * be woken with a stop status.  Waking a pipe reader here would write
	 * four bytes into a stale status pointer.
	 * 中文：与 proc_exit 同一道门——只有阻塞在 wait4 里的父进程才能被停止
	 * 状态唤醒。唤醒一个读管道的进程会把 4 字节写进过期的状态指针。
	 */
	if (pp != 0 && pp->uk_state == P_BLOCKED && pp->uk_wait4 &&
	    pp->uk_wait_status != 0 &&
	    (pp->uk_wait_options & WUNTRACED) &&
	    (pp->uk_wait_pid == 0 || pp->uk_wait_pid == p->uk_pid) &&
	    user_ok(pp->uk_wait_status, 4)) {
		int st = ((sig & 0xff) << 8) | 0x7f;

		/*
		 * S7.8.2: same treatment as the exit path -- write the 4-byte
		 * stop status through the SCRATCH windows, and only fall back
		 * to the CR3 switch for a COW page.
		 */
		/* 中文：S7.8.2：与退出路径同理——停止状态这 4 字节经 SCRATCH 窗口写入，仅 COW 页回退到切 CR3。 */
		if (user_copy_noswitch(pp->uk_pd, pp->uk_wait_status,
		    &st, 4, 1) != 0) {
			hal_address_space_activate(pp->uk_pd);
			*(int *)pp->uk_wait_status = st;
			hal_address_space_activate(cur->uk_pd);
		}
		tf_ret(&pp->uk_regs) = p->uk_pid;
		pp->uk_wait4 = 0;	/* S574: disarmed before the wake */
		proc_wake(pp);
	}
}


/*
 * S577/gdb: stop the current traced process with signal SIG and report the
 * stop to its tracer.  Called from the hardware trap path (breakpoint / step
 * / fault) and from execve() after the new image is installed.  The context
 * saved in uk_regs is what the tracer sees through PT_GETREGS and what
 * resume_user() restores when PT_CONTINUE/PT_STEP wakes the process again.
 * Never returns: the caller's kernel stack is abandoned for proc_sched().
 */
void
ptrace_stop_current(struct sysregs *r, int sig)
{
	struct process *p = cur, *pp;
	struct kthread *st = 0;
	int st_status, already;

	if (p == 0)
		return;
	st = (cur_thread != 0 && cur_thread->t_proc == p) ? cur_thread : 0;
	if (r != 0) {
		/* A debug trap (single step) clears TF before stopping so the
		 * process does not immediately trap again on continue. */
		if (sig == SIGTRAP)
			r->eflags &= ~0x100;
		if (st != 0 && st->t_tid != p->uk_pid) {
			st->t_regs = *r;
			if (p->uk_state != P_STOPPED)
				p->uk_ptrace_tid = st->t_tid;
		} else {
			p->uk_regs = *r;
			if (p->uk_state != P_STOPPED)
				p->uk_ptrace_tid = p->uk_pid;
		}
	}
	already = (p->uk_state == P_STOPPED && p->uk_ptrace_tid != 0);
	if (already) {
		/*
		 * S577/gdb: another thread of a tracee that is already stopped
		 * trapped.  Keep its context in its own slot, park it, and do
		 * not touch the stop that was reported to the tracer or send a
		 * second wait4 status.
		 */
		if (bsd45_dbg_verbose)
			printf("PTSTOP2 pid=%d tid=%d sig=%d keep=%d eip=%x esp=%x ebp=%x eax=%x ebx=%x ecx=%x edx=%x\n",
			    p->uk_pid, st ? st->t_tid : -1, sig, p->uk_ptrace_tid,
			    r ? r->eip : 0, r ? r->esp : 0, r ? r->ebp : 0,
			    r ? r->eax : 0, r ? r->ebx : 0, r ? r->ecx : 0,
			    r ? r->edx : 0);
		if (st != 0) {
			st->t_ptrace_stop = 1;
			sched_unrunnable(st, KT_BLOCK);
			st->t_wchan = 0;
		} else
			kthread_block_tcb(0);
		proc_sched();
		return;
	}
	if (st != 0)
		st->t_ptrace_stop = 1;
	/*
	 * Siblings are not forcibly frozen here: tcb_runnable() refuses to
	 * schedule any thread of a P_STOPPED process, and a sibling already
	 * running parks itself at the next yield/syscall-exit safe point
	 * (see thread_yield()/syscall_dispatch()).  Sending a cross-CPU
	 * reschedule from this context preempted the sibling while it held
	 * kernel/console locks and deadlocked the stop report.
	 */
	p->uk_p_stopsig = sig;
	p->uk_p_stopreported = 0;
	kthread_block_tcb(0);
	/* kthread_block_tcb() set P_BLOCKED for a single-threaded process;
	 * override with P_STOPPED so wait4 reports it as a stop. */
	p->uk_state = P_STOPPED;
	pp = proc_find(p->uk_ptrace_parent != 0 ? p->uk_ptrace_parent : p->uk_ppid);
	if (bsd45_dbg_verbose)
		printf("PTSTOP pid=%d tid=%d sig=%d keep=%d nthreads=%d pp=%d ppst=%d wait4=%d wpid=%d tstate=%d eip=%x esp=%x ebp=%x eax=%x ebx=%x ecx=%x edx=%x\n",
		    p->uk_pid, st ? st->t_tid : -1, sig, p->uk_ptrace_tid,
		    p->uk_p_nthreads, pp ? pp->uk_pid : -1,
		    pp ? pp->uk_state : -1, pp ? pp->uk_wait4 : -1,
		    pp ? pp->uk_wait_pid : -1, st ? st->t_state : -1,
		    r ? r->eip : 0, r ? r->esp : 0, r ? r->ebp : 0,
		    r ? r->eax : 0, r ? r->ebx : 0, r ? r->ecx : 0,
		    r ? r->edx : 0);
	if (pp != 0 && pp->uk_state == P_BLOCKED && pp->uk_wait4 &&
	    pp->uk_wait_status != 0 &&
	    (pp->uk_wait_pid == 0 || pp->uk_wait_pid == p->uk_pid) &&
	    user_ok(pp->uk_wait_status, 4)) {
		st_status = ((sig & 0xff) << 8) | 0x7f;
		if (user_copy_noswitch(pp->uk_pd, pp->uk_wait_status,
		    &st_status, 4, 1) != 0) {
			hal_address_space_activate(pp->uk_pd);
			*(int *)pp->uk_wait_status = st_status;
			hal_address_space_activate(cur->uk_pd);
		}
		p->uk_p_stopreported = 1;
		tf_ret(&pp->uk_regs) = p->uk_pid;
		pp->uk_wait4 = 0;
		proc_wake(pp);
	}
	proc_sched();
}

/*
 * S577/gdb: trap-path entry point.  Always called by the port's trap.c with
 * the frame converted to sysregs; a no-op unless the current process is
 * being traced.
 */
int
ptrace_trap(struct sysregs *r, int sig)
{
	if (cur != 0 && cur->uk_ptrace)
		ptrace_stop_current(r, sig);
	return (0);
}

/*
 * Deliver at most one signal per return to user mode.  The caller must run
 * with the target process's page directory loaded.
 */
/* 中文：返回用户态前投递至多一个信号：处理 SIGCONT/忽略/捕获/默认动作，默认终止则退出或置僵尸；调用前须已加载目标页目录 */
/* EN: Deliver at most one pending signal before returning to user mode: handle
 * SIGCONT/ignore/catch/default, terminating or zombifying as needed; caller must have the
 * target PD loaded
 */
void
sig_deliver(struct process *p, struct sysregs *r)
{
	int sig;
	unsigned pend, mask;
	struct kthread *t = 0;

	if (cur_thread != 0 && cur_thread->t_proc == p)
		t = cur_thread;
	else if (p->uk_p_thread != 0)
		t = p->uk_p_thread;
	mask = (t != 0) ? t->t_sigmask : p->uk_p_sigmask;
	for (;;) {
		pend = (p->uk_p_sig | (t != 0 ? t->t_sig : 0)) & ~mask;
		pend |= (p->uk_p_sig | (t != 0 ? t->t_sig : 0)) &
		    (SIG_TO_MASK(SIGKILL) | SIG_TO_MASK(SIGSTOP));
		if (pend == 0)
			return;
		for (sig = 1; sig < NSIG; sig++)
			if (pend & SIG_TO_MASK(sig))
				break;
		if (sig >= NSIG)
			return;
		p->uk_p_sig &= ~SIG_TO_MASK(sig);
		if (t != 0)
			t->t_sig &= ~SIG_TO_MASK(sig);

		if (sig == SIGCONT) {
			if (p->uk_p_stopsig != 0) {
				p->uk_p_stopsig = 0;
				p->uk_state = P_RUN;
				/* S574/A: resume through the deliver path clears the
				 * stop-report marker alongside the stop state. */
				p->uk_p_stopreported = 0;
			}
			continue;
		}
		if (p->uk_p_sigignore & SIG_TO_MASK(sig))
			continue;
		if ((p->uk_p_sigcatch & SIG_TO_MASK(sig)) && r != 0 &&
		    sig_setup(p, r, sig) == 0)
			return;
		if (sig_default(sig) == 2) {
			sig_stop(p, sig);
			return;
		}
		if (sig_default(sig) == 0)
			continue;
		/* terminate */
		if (p != cur) {
			/*
			 * S425: unreachable today - both callers pass the
			 * process they just loaded (proc_sched and the
			 * syscall-exit path hand in `cur`).  The old code set
			 * P_ZOMBIE here, which is a half exit: no fd close,
			 * no IPC port release, no TCB teardown, no address
			 * space free.  Route the signal back through the
			 * normal pending path so the target exits through
			 * proc_exit() on its own CPU instead.
			 */
			sig_send(p, sig);
			return;
		}
		p->uk_p_termsig = sig;
		proc_exit(sig);		/* never returns */
	}
}
