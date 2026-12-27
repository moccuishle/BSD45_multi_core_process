/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

#ifndef _SYS_PROC_H_
#define	_SYS_PROC_H_

#include <machine/kprocess.h>		/* Machine-dependent proc substruct. */
#include <sys/select.h>			/* For struct selinfo. */
#include <sys/queue.h>
#include <sys/kproc.h>			/* Kernel-mode process runtime state + KLT list */

/*
 * One structure allocated per session.
 */
/* 作用：会话，管理控制终端与其中的进程组 */
struct	session {
	/* s_count：套接字/文件描述符参数：计数 */
	int	s_count;		/* Ref cnt; pgrps in session. */
	/* process/s_leader：进程机器相关状态字段 process（类型 struct）；套接字/文件描述符参数：leader */
	struct	process *s_leader;		/* Session leader. */
	/* vnode/s_ttyvp：进程机器相关状态字段 vnode（类型 struct）；套接字/文件描述符参数：ttyvp */
	struct	vnode *s_ttyvp;		/* Vnode of controlling terminal. */
	/* tty/s_ttyp：控制终端；套接字/文件描述符参数：ttyp */
	struct	tty *s_ttyp;		/* Controlling terminal. */
	/* s_login/MAXLOGNAME：套接字/文件描述符参数：login；进程机器相关状态字段 MAXLOGNAME（类型 char） */
	char	s_login[MAXLOGNAME];	/* Setlogin() name. */
};

/*
 * One structure allocated per process group.
 */
/* 作用：进程组，管理同组进程及所属会话关系 */
struct	pgrp {
	/* LIST_ENTRY/pgrp/pg_hash：进程机器相关状态字段 LIST_ENTRY（类型
	 * LIST_ENTRY(pgrp)）；进程机器相关状态字段 pgrp（类型 LIST_ENTRY(pgrp)）；进程机器相关状态字段
	 * pg_hash（类型 LIST_ENTRY(pgrp)）
	 */
	LIST_ENTRY(pgrp) pg_hash;	/* Hash chain. */
	/* LIST_HEAD/proc/pg_members：进程机器相关状态字段 LIST_HEAD（类型
	 * LIST_HEAD(,）；进程指针；进程机器相关状态字段 pg_members（类型 LIST_HEAD(,）
	 */
	LIST_HEAD(, proc) pg_members;	/* Pointer to pgrp members. */
	/* session/pg_session：进程机器相关状态字段 session（类型 struct）；进程机器相关状态字段 pg_session（类型 struct） */
	struct	session *pg_session;	/* Pointer to session. */
	/* pid_t/pg_id：进程 ID：t；pg：标识符 */
	pid_t	pg_id;			/* Pgrp id. */
	/* pg_jobc：进程机器相关状态字段 pg_jobc（类型 int） */
	int	pg_jobc;	/* # procs qualifying pgrp for job control */
};

/*
 * Description of a process.
 *
 * This structure contains the information needed to manage a thread of
 * control, known in UN*X as a process; it has references to substructures
 * containing descriptions of things that the process uses, but may share
 * with related processes.  The process structure and the substructures
 * are always addressible except for those marked "(PROC ONLY)" below,
 * which might be addressible only on a processor on which the process
 * is running.
 */
/* 作用：进程控制块（PCB），记录进程状态、调度、内存、文件与凭证等全部运行上下文 */
struct	process {
	/* process/p_forw：进程机器相关状态字段 process（类型 struct）；指针：forw */
	struct	process *p_forw;		/* Doubly-linked run/sleep queue. */
	/* process/p_back：进程机器相关状态字段 process（类型 struct）；指针：back */
	struct	process *p_back;
	/* LIST_ENTRY/proc/p_list：进程机器相关状态字段 LIST_ENTRY（类型 LIST_ENTRY(proc)）；进程指针；指针：链表 */
	LIST_ENTRY(proc) p_list;	/* List of all processes. */

	/* substructures: */
	/* pcred/p_cred：进程机器相关状态字段 pcred（类型 struct）；指针：cred */
	struct	pcred *p_cred;		/* Process owner's identity. */
	/* filedesc/p_fd：进程机器相关状态字段 filedesc（类型 struct）；指针：文件描述符 */
	struct	filedesc *p_fd;		/* Ptr to open files structure. */
	/* pstats/p_stats：进程机器相关状态字段 pstats（类型 struct）；指针：统计信息 */
	struct	pstats *p_stats;	/* Accounting/statistics (PROC ONLY). */
	/* plimit/p_limit：进程机器相关状态字段 plimit（类型 struct）；指针：界限/上限 */
	struct	plimit *p_limit;	/* Process limits. */
	/* vmspace/p_vmspace：进程机器相关状态字段 vmspace（类型 struct）；指针：vmspace */
	struct	vmspace *p_vmspace;	/* Address space. */
	/* sigacts/p_sigacts：进程机器相关状态字段 sigacts（类型 struct）；指针：sigacts */
	struct	sigacts *p_sigacts;	/* Signal actions, state (PROC ONLY). */

#define	p_ucred		p_cred->pc_ucred
#define	p_rlimit	p_limit->pl_rlimit

	int	p_flag;			/* P_* flags. */
	/* p_stat：指针：stat */
	char	p_stat;			/* S* process status. */
	/* p_pad1：指针：pad1 */
	char	p_pad1[3];

	/* pid_t/p_pid：进程 ID：t；指针：进程 ID */
	pid_t	p_pid;			/* Process identifier. */
	/* LIST_ENTRY/proc/p_pglist：进程机器相关状态字段 LIST_ENTRY（类型 LIST_ENTRY(proc)）；进程指针；指针：pglist */
	LIST_ENTRY(proc) p_pglist;	/* List of processes in pgrp. */
	/* process/p_pptr：进程机器相关状态字段 process（类型 struct）；指针：pptr */
	struct	process *p_pptr;	 	/* Pointer to parent process. */
	/* LIST_ENTRY/proc/p_sibling：进程机器相关状态字段 LIST_ENTRY（类型 LIST_ENTRY(proc)）；进程指针；指针：sibling */
	LIST_ENTRY(proc) p_sibling;	/* List of sibling processes. */
	/* LIST_HEAD/proc/p_children：进程机器相关状态字段 LIST_HEAD（类型 LIST_HEAD(,）；进程指针；指针：子节点链表 */
	LIST_HEAD(, proc) p_children;	/* Pointer to list of children. */

/* The following fields are all zeroed upon creation in fork. */
#define	p_startzero	p_oppid

	pid_t	p_oppid;	 /* Save parent pid during ptrace. XXX */
	/* p_dupfd：指针：dupfd */
	int	p_dupfd;	 /* Sideways return value from fdopen. XXX */

	/* scheduling */
	/* p_estcpu：进程机器相关状态字段 u_int（类型 u_int）；指针：estcpu */
	u_int	p_estcpu;	 /* Time averaged value of p_cpticks. */
	/* p_cpticks：指针：cpticks */
	int	p_cpticks;	 /* Ticks of cpu time. */
	/* fixpt_t/p_pctcpu：进程机器相关状态字段 fixpt_t（类型 fixpt_t）；指针：pctcpu */
	fixpt_t	p_pctcpu;	 /* %cpu for this process during p_swtime */
	/* p_wchan：指针：wchan */
	void	*p_wchan;	 /* Sleep address. */
	/* p_wmesg：指针：wmesg */
	char	*p_wmesg;	 /* Reason for sleep. */
	/* p_swtime：进程机器相关状态字段 u_int（类型 u_int）；指针：swtime */
	u_int	p_swtime;	 /* Time swapped in or out. */
	/* p_slptime：进程机器相关状态字段 u_int（类型 u_int）；指针：slptime */
	u_int	p_slptime;	 /* Time since last blocked. */

	/* itimerval/p_realtimer：进程机器相关状态字段 itimerval（类型 struct）；指针：realtimer */
	struct	itimerval p_realtimer;	/* Alarm timer. */
	/* timeval/p_rtime：进程机器相关状态字段 timeval（类型 struct）；指针：rtime */
	struct	timeval p_rtime;	/* Real time. */
	/* u_quad_t/p_uticks：进程机器相关状态字段 u_quad_t（类型 u_quad_t）；指针：uticks */
	u_quad_t p_uticks;		/* Statclock hits in user mode. */
	/* u_quad_t/p_sticks：进程机器相关状态字段 u_quad_t（类型 u_quad_t）；指针：sticks */
	u_quad_t p_sticks;		/* Statclock hits in system mode. */
	/* u_quad_t/p_iticks：进程机器相关状态字段 u_quad_t（类型 u_quad_t）；指针：iticks */
	u_quad_t p_iticks;		/* Statclock hits processing intr. */

	/* p_traceflag：指针：traceflag */
	int	p_traceflag;		/* Kernel trace points. */
	/* vnode/p_tracep：进程机器相关状态字段 vnode（类型 struct）；指针：tracep */
	struct	vnode *p_tracep;	/* Trace to vnode. */

	/* p_siglist：指针：siglist */
	int	p_siglist;		/* Signals arrived but not delivered. */

	/* vnode/p_textvp：进程机器相关状态字段 vnode（类型 struct）；指针：textvp */
	struct	vnode *p_textvp;	/* Vnode of executable. */

	/* p_locks：指针：locks */
	short	p_locks;		/* DEBUG: lockmgr count of held locks */
	/* p_simple_locks：指针：simple：locks */
	short	p_simple_locks;		/* DEBUG: count of held simple locks */
	/* p_spare：指针：spare */
	long	p_spare[2];		/* pad to 256, avoid shifting eproc. */

/* End area that is zeroed on creation. */
#define	p_endzero	p_hash.le_next

	/*
	 * Not copied, not zero'ed.
	 * Belongs after p_pid, but here to avoid shifting proc elements.
	 */
	LIST_ENTRY(proc) p_hash;	/* Hash chain. */

/* The following fields are all copied upon creation in fork. */
#define	p_startcopy	p_sigmask

	sigset_t p_sigmask;	/* Current signal mask. */
	/* sigset_t/p_sigignore：进程机器相关状态字段 sigset_t（类型 sigset_t）；指针：sigignore */
	sigset_t p_sigignore;	/* Signals being ignored. */
	/* sigset_t/p_sigcatch：进程机器相关状态字段 sigset_t（类型 sigset_t）；指针：sigcatch */
	sigset_t p_sigcatch;	/* Signals being caught by user. */

	/* p_priority：进程机器相关状态字段 u_char（类型 u_char）；指针：优先级 */
	u_char	p_priority;	/* Process priority. */
	/* p_usrpri：进程机器相关状态字段 u_char（类型 u_char）；指针：usrpri */
	u_char	p_usrpri;	/* User-priority based on p_cpu and p_nice. */
	/* p_nice：指针：nice 值 */
	char	p_nice;		/* Process "nice" value. */
	/* p_comm/MAXCOMLEN：指针：comm；进程机器相关状态字段 MAXCOMLEN（类型 char） */
	char	p_comm[MAXCOMLEN+1];

	/* pgrp/p_pgrp：进程机器相关状态字段 pgrp（类型 struct）；指针：pgrp */
	struct 	pgrp *p_pgrp;	/* Pointer to process group. */

/* End area that is copied on creation. */
#define	p_endcopy	p_thread

	void	*p_thread;	/* Id for this "thread"; Mach glue. XXX */
	/* user/p_addr：进程机器相关状态字段 user（类型 struct）；指针：地址 */
	struct	user *p_addr;	/* Kernel virtual addr of u-area (PROC ONLY). */
	/* mdproc/p_md：进程机器相关状态字段 mdproc（类型 struct）；指针：md */
	struct	mdproc p_md;	/* Any machine-dependent fields. */

	/* p_xstat：进程机器相关状态字段 u_short（类型 u_short）；指针：xstat */
	u_short	p_xstat;	/* Exit status for wait; also stop signal. */
	/* p_acflag：进程机器相关状态字段 u_short（类型 u_short）；指针：acflag */
	u_short	p_acflag;	/* Accounting flags. */
	/* rusage/p_ru：进程机器相关状态字段 rusage（类型 struct）；指针：ru */
	struct	rusage *p_ru;	/* Exit information. XXX */

	/*
	 * BSD45-port process runtime state, appended at the tail so legacy
	 * offsets used by genassym.c/machdep.c stay valid.  struct process is the
	 * authoritative kernel process object: it owns the address space (uk_pd),
	 * resources and a KLT list (uk_threads).  The uk_ prefix avoids colliding
	 * with legacy BSD p_* fields.
	 */
	/* uk_state：uk：状态 */
	int		uk_state;
	/*
	 * S574/A: the P_STOPPED status of this child has already been handed to
	 * its waiting parent through wait4(WUNTRACED), so it must not be
	 * reported a second time.  Without this marker the wait scan kept
	 * re-reporting the same stopped pid on every wait4: a parent blocked
	 * with WUNTRACED got the pid back immediately instead of blocking, and
	 * ash's nonblocking `showjobs()` reap loop (`while (dowait(0) > 0)`)
	 * spun forever on one stopped background job.
	 *
	 * Lifetime: set by wait4_reap() when the stop status is reported;
	 * cleared on SIGCONT resume, on SIGKILL against a stopped process, and
	 * in sig_deliver()'s resume path; sig_stop() clears it on every fresh
	 * stop so a later stop of the same process can be reported once more.
	 * 中文：S574/A：本进程的停止状态已经 wait4(WUNTRACED) 报给父进程，不得重复
	 * 报告。缺此标记时每次 wait4 扫描都会重报同一个停止 pid，父进程拿不到阻塞
	 * 语义，ash 的非阻塞回收空转。报告后置位；恢复(SIGCONT)/强杀/投递路径清位；
	 * 每次重新 stop 清位，下一次停止才可再报一次。
	 */
	int		uk_p_stopreported;
	/* uk_pipeidx：进程机器相关状态字段 uk_pipeidx（类型 int） */
	int		uk_pipeidx;
	/* uk_piperw：进程机器相关状态字段 uk_piperw（类型 int） */
	int		uk_piperw;
	/* uk_pipeat：进程机器相关状态字段 uk_pipeat（类型 unsigned） */
	unsigned	uk_pipeat;
	/* uk_pipelen：进程机器相关状态字段 uk_pipelen（类型 unsigned） */
	unsigned	uk_pipelen;
	/* uk_pid：uk：进程 ID */
	int		uk_pid;
	/* uk_ppid：uk：父进程 ID */
	int		uk_ppid;
	/* uk_pd：进程机器相关状态字段 uk_pd（类型 unsigned） */
	unsigned	uk_pd;			/* page directory = address space */
	/* uk_brk_mapped：进程机器相关状态字段 uk_brk_mapped（类型 unsigned） */
	unsigned	uk_brk_mapped;
	/* kfd/uk_fds：S577 per-process fd table pointer into fd_table[]
	 * (slot i -> &fd_table[i * NFD]); kept out of struct process so NFD
	 * can grow without inflating the 1024-slot process table.
	 * 中文：S577 每进程 fd 表改为指向 fd_table[]（槽 i -> &fd_table[i*NFD]）；
	 * 移出 struct process 后 NFD 可扩大而不再撑大 1024 槽进程表。 */
	struct kfd	*uk_fds;
	/* sysregs/uk_regs：进程机器相关状态字段 sysregs（类型 struct）；进程机器相关状态字段 uk_regs（类型 struct） */
	struct sysregs	uk_regs;	/* main thread's resume context */
	/* uk_exitcode：进程机器相关状态字段 uk_exitcode（类型 int） */
	int		uk_exitcode;
	/* uk_wait_pid：uk：wait：进程 ID */
	int		uk_wait_pid;
	/* uk_wait_status：uk：wait：状态 */
	unsigned	uk_wait_status;
	/* uk_vfork_wait：进程机器相关状态字段 uk_vfork_wait（类型 int） */
	int		uk_vfork_wait;
	/* uk_vfork_child：uk：vfork：子节点 */
	int		uk_vfork_child;
	/* uk_p_sig：uk：指针：信号编号 */
	unsigned	uk_p_sig;
	/* uk_p_sigmask：uk：指针：sigmask */
	unsigned	uk_p_sigmask;
	/* uk_p_sigignore：uk：指针：sigignore */
	unsigned	uk_p_sigignore;
	/* uk_p_sigcatch：uk：指针：sigcatch */
	unsigned	uk_p_sigcatch;
	/* uk_p_sighand/KPROC_NSIG：uk：指针：sighand；进程机器相关状态字段 KPROC_NSIG（类型 unsigned） */
	unsigned	uk_p_sighand[KPROC_NSIG];
	/* uk_p_pgrp：uk：指针：pgrp */
	int		uk_p_pgrp;
	/* uk_p_cwd/KPROC_CWDLEN：uk：指针：cwd；进程机器相关状态字段 KPROC_CWDLEN（类型 char） */
	char		uk_p_cwd[KPROC_CWDLEN];
	/* uk_p_comm/KPROC_MAXCOMMLEN：uk：指针：comm；进程机器相关状态字段 KPROC_MAXCOMMLEN（类型 char） */
	char		uk_p_comm[KPROC_MAXCOMMLEN];
	/* uk_p_stopsig：uk：指针：stopsig */
	int		uk_p_stopsig;
	/* uk_p_termsig：uk：指针：termsig */
	int		uk_p_termsig;
	/* uk_p_cont：uk：指针：cont */
	int		uk_p_cont;
	/* uk_wait_options：uk：wait：选项标志 */
	unsigned	uk_wait_options;
	/*
	 * uk_wait4：S574 本进程正阻塞在 wait4 里。
	 * 进程只有一种“阻塞”状态（P_BLOCKED），却有很多种阻塞原因（wait4、
	 * 管道读、管道写、aio……）。proc_exit() 过去只看 P_BLOCKED，于是子进程
	 * 一退出就会把退出码写进一个正在读管道的父进程的 uk_regs，并把它唤醒，
	 * 让 read() 返回一个 pid。这个标记是唯一允许 proc_exit()/sig_stop()
	 * 唤醒的门；do_wait4() 在真正阻塞前置位，任何返回路径和唤醒方都清掉它。
	 */
	int		uk_wait4;
	/* uk_p_mmap_base：uk：指针：内存映射：基址 */
	unsigned	uk_p_mmap_base;
	/* kvma/uk_p_vma/KPROC_NMAP：进程机器相关状态字段 kvma（类型
	 * struct）；uk：指针：vma；进程机器相关状态字段 KPROC_NMAP（类型 struct）
	 */
	struct kvma	uk_p_vma[KPROC_NMAP];
	/* kthread/uk_p_thread：进程机器相关状态字段 kthread（类型 struct）；uk：指针：线程指针 */
	struct kthread	*uk_p_thread;	/* running thread of this process */
	/* kthread/uk_p_threads：进程机器相关状态字段 kthread（类型 struct）；uk：指针：threads */
	struct kthread	*uk_p_threads;	/* head of this process's KLT list */
	/* uk_p_nthreads：uk：指针：nthreads */
	int		uk_p_nthreads;
	/* S425: proc_exit() could not quiesce a CPU that still had this
	 * address space loaded, so the page directory was deliberately not
	 * returned to the allocator (leaked, with a warning) instead of
	 * handing a live CPU a freed page table. */
	/* uk_pd_pinned：进程机器相关状态字段 uk_pd_pinned（类型 int） */
	int		uk_pd_pinned;
	/* S425: the main thread exited before its siblings; uk_exitcode
	 * already holds the status the process must finally report. */
	/* uk_p_maingone：uk：指针：maingone */
	int		uk_p_maingone;
	/* uk_p_next_tid：uk：指针：指向下一个节点：tid */
	int		uk_p_next_tid;
	/* uk_aio_wait_token：进程机器相关状态字段 uk_aio_wait_token（类型 int） */
	int		uk_aio_wait_token;
	/* uk_uring_wait：进程机器相关状态字段 uk_uring_wait（类型 int） */
	int		uk_uring_wait;
	/* Process-level fairness (BSD estcpu style): decayed CPU usage is
	 * charged here so a process with 100 threads does not get 100x CPU. */
	/* uk_estcpu：进程机器相关状态字段 uk_estcpu（类型 unsigned） */
	unsigned	uk_estcpu;	/* decayed per-process CPU usage */
	/* uk_rq_threads：进程机器相关状态字段 uk_rq_threads（类型 int） */
	int		uk_rq_threads;	/* runnable threads this process has on the RQ */
	/* S400: IPC rendezvous resume state.  When a user thread blocks in
	 * ipc_recv(), we save its port + message user address here and stash the
	 * full syscall context in uk_regs.  The sender / port-release path writes
	 * the result into uk_regs.eax and copies the message back, then wakes the
	 * process via proc_wake(); on resume the syscall appears to have returned.
	 * S400: IPC 会合续传状态。用户线程在 ipc_recv 阻塞时，把端口与消息用户
	 * 地址存这里，完整 syscall 上下文存 uk_regs。发送方/端口释放路径把结果
	 * 写进 uk_regs.eax 并拷回消息，再经 proc_wake 唤醒；恢复时 syscall 像正常返回。
	 */
	/* uk_ipc_waiting：进程机器相关状态字段 uk_ipc_waiting（类型 int） */
	int		uk_ipc_waiting;		/* nonzero: blocked in ipc_recv / nonzero:阻塞在 ipc_recv */
	/* uk_ipc_port：uk：ipc：端口号 */
	unsigned	uk_ipc_port;		/* port being waited on / 等待的端口 */
	/* uk_ipc_msguser：进程机器相关状态字段 uk_ipc_msguser（类型 unsigned） */
	unsigned	uk_ipc_msguser;		/* user address of msg buffer / msg 缓冲用户地址 */
	/* S577/gdb: ptrace state.  uk_ptrace is nonzero while a debugger
	 * traces this process; uk_ptrace_parent is the tracer's pid (saved at
	 * PT_TRACE_ME so an orphaned tracee still knows whom to notify). */
	int		uk_ptrace;
	int		uk_ptrace_parent;
	/* S577/gdb: tid of the thread whose context is held at the stop
	 * (equals uk_pid for the main thread). */
	int		uk_ptrace_tid;
};

#define	p_session	p_pgrp->pg_session
#define	p_pgid		p_pgrp->pg_id

/* Status values. */
#define	SIDL	1		/* Process being created by fork. */
#define	SRUN	2		/* Currently runnable. */
#define	SSLEEP	3		/* Sleeping on an address. */
#define	SSTOP	4		/* Process debugging or suspension. */
#define	SZOMB	5		/* Awaiting collection by parent. */

/* These flags are kept in p_flags. */
#define	P_ADVLOCK	0x00001	/* Process may hold a POSIX advisory lock. */
#define	P_CONTROLT	0x00002	/* Has a controlling terminal. */
#define	P_INMEM		0x00004	/* Loaded into memory. */
#define	P_NOCLDSTOP	0x00008	/* No SIGCHLD when children stop. */
#define	P_PPWAIT	0x00010	/* Parent is waiting for child to exec/exit. */
#define	P_PROFIL	0x00020	/* Has started profiling. */
#define	P_SELECT	0x00040	/* Selecting; wakeup/waiting danger. */
#define	P_SINTR		0x00080	/* Sleep is interruptible. */
#define	P_SUGID		0x00100	/* Had set id privileges since last exec. */
#define	P_SYSTEM	0x00200	/* System proc: no sigs, stats or swapping. */
#define	P_TIMEOUT	0x00400	/* Timing out during sleep. */
#define	P_TRACED	0x00800	/* Debugged process being traced. */
#define	P_WAITED	0x01000	/* Debugging process has waited for child. */
#define	P_WEXIT		0x02000	/* Working on exiting. */
#define	P_EXEC		0x04000	/* Process called exec. */

/* Should probably be changed into a hold count. */
#define	P_NOSWAP	0x08000	/* Another flag to prevent swap out. */
#define	P_PHYSIO	0x10000	/* Doing physical I/O. */

/* Should be moved to machine-dependent areas. */
#define	P_OWEUPC	0x20000	/* Owe process an addupc() call at next ast. */

/*
 * MOVE TO ucred.h?
 *
 * Shareable process credentials (always resident).  This includes a reference
 * to the current user credentials as well as real and saved ids that may be
 * used to change ids.
 */
/* 作用：进程凭证，保存真实/有效 uid、gid 等身份信息 */
struct	pcred {
	/* ucred/pc_ucred：进程机器相关状态字段 ucred（类型 struct）；程序计数器：ucred */
	struct	ucred *pc_ucred;	/* Current credentials. */
	/* p_ruid：用户 ID：t；指针：ruid */
	uid_t	p_ruid;			/* Real user id. */
	/* p_svuid：用户 ID：t；指针：svuid */
	uid_t	p_svuid;		/* Saved effective user id. */
	/* p_rgid：组 ID：t；指针：rgid */
	gid_t	p_rgid;			/* Real group id. */
	/* p_svgid：组 ID：t；指针：svgid */
	gid_t	p_svgid;		/* Saved effective group id. */
	/* p_refcnt：指针：引用计数 */
	int	p_refcnt;		/* Number of references. */
};

#ifdef KERNEL
/*
 * We use process IDs <= PID_MAX; PID_MAX + 1 must also fit in a pid_t,
 * as it is used to represent "no process group".
 */
#define	PID_MAX		30000
#define	NO_PID		30001

#define SESS_LEADER(p)	((p)->p_session->s_leader == (p))
#define	SESSHOLD(s)	((s)->s_count++)
#define	SESSRELE(s) {							\
	if (--(s)->s_count == 0)					\
		FREE(s, M_SESSION);					\
}

#define	PIDHASH(pid)	(&pidhashtbl[(pid) & pidhash])
extern LIST_HEAD(pidhashhead, proc) *pidhashtbl;
extern u_long pidhash;

#define	PGRPHASH(pgid)	(&pgrphashtbl[(pgid) & pgrphash])
extern LIST_HEAD(pgrphashhead, pgrp) *pgrphashtbl;
extern u_long pgrphash;

extern struct process *curproc;		/* Current running proc. */
extern struct process proc0;		/* Process slot for swapper. */
extern int nprocs, maxproc;		/* Current and max number of procs. */

LIST_HEAD(proclist, proc);
extern struct proclist allproc;		/* List of all processes. */
extern struct proclist zombproc;	/* List of zombie processes. */
struct process *initproc, *pageproc;	/* Process slots for init, pager. */

#define	NQS	32			/* 32 run queues. */
int	whichqs;			/* Bit mask summary of non-empty Q's. */
/* 作用：进程机器相关状态中使用的 prochd 结构，字段含义见各成员注释 */
struct	prochd {
	/* process/ph_link：进程机器相关状态字段 process（类型 struct）；ph：任务链接字段 */
	struct	process *ph_link;		/* Linked list of running processes. */
	/* process/ph_rlink：进程机器相关状态字段 process（类型 struct）；进程机器相关状态字段 ph_rlink（类型 struct） */
	struct	process *ph_rlink;
} qs[NQS];

struct process *pfind __P((pid_t));	/* Find process by id. */
struct pgrp *pgfind __P((pid_t));	/* Find process group by id. */

int	chgproccnt __P((uid_t uid, int diff));
int	enterpgrp __P((struct process *p, pid_t pgid, int mksess));
void	fixjobc __P((struct process *p, struct pgrp *pgrp, int entering));
int	inferior __P((struct process *p));
int	leavepgrp __P((struct process *p));
void	mi_switch __P((void));
void	pgdelete __P((struct pgrp *pgrp));
void	procinit __P((void));
void	resetpriority __P((struct process *));
void	setrunnable __P((struct process *));
void	setrunqueue __P((struct process *));
void	sleep __P((void *chan, int pri));
int	tsleep __P((void *chan, int pri, char *wmesg, int timo));
void	unsleep __P((struct process *));
void	wakeup __P((void *chan));
#endif	/* KERNEL */
#endif	/* !_SYS_PROC_H_ */
