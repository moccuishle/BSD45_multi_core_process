/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

#include <machine/pcb.h>
#ifndef KERNEL
/* stuff that *used* to be included by user.h, or is now needed */
#include <errno.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <sys/ucred.h>
#include <sys/uio.h>
#endif
#include <sys/resourcevar.h>
#include <sys/signalvar.h>
#include <vm/vm.h>		/* XXX */
#include <sys/sysctl.h>


/*
 * Per process structure containing data that isn't needed in core
 * when the process isn't running (esp. when swapped out).
 * This structure may or may not be at the same kernel address
 * in all processes.
 */
 
/* 作用：用户态进程的用户区上下文，包含PCB副本、信号动作与统计信息 */
struct	user {
	/* pcb/u_pcb：进程控制块；u：进程控制块 */
	struct	pcb u_pcb;

	/* sigacts/u_sigacts：系统接口定义字段 sigacts（类型 struct）；系统接口定义字段 u_sigacts（类型 struct） */
	struct	sigacts u_sigacts;	/* p_sigacts points here (use it!) */
	/* pstats/u_stats：系统接口定义字段 pstats（类型 struct）；u：统计信息 */
	struct	pstats u_stats;		/* p_stats points here (use it!) */

	/*
	 * Remaining fields only for core dump and/or ptrace--
	 * not valid at other times!
	 */
	/* kinfo_proc/u_kproc：kinfo：进程指针；系统接口定义字段 u_kproc（类型 struct） */
	struct	kinfo_proc u_kproc;	/* proc + eproc */
	/* md_coredump/u_md：系统接口定义字段 md_coredump（类型 struct）；系统接口定义字段 u_md（类型 struct） */
	struct	md_coredump u_md;	/* machine dependent glop */
};

/*
 * Redefinitions to make the debuggers happy for now...  This subterfuge
 * brought to you by coredump() and trace_req().  These fields are *only*
 * valid at those times!
 */
#define	U_ar0	u_kproc.kp_proc.p_md.md_regs /* copy of curproc->p_md.md_regs */
#define	U_tsize	u_kproc.kp_eproc.e_vm.vm_tsize
#define	U_dsize	u_kproc.kp_eproc.e_vm.vm_dsize
#define	U_ssize	u_kproc.kp_eproc.e_vm.vm_ssize
#define	U_sig	u_sigacts.ps_sig
#define	U_code	u_sigacts.ps_code

#ifndef KERNEL
#define	u_ar0	U_ar0
#define	u_tsize	U_tsize
#define	u_dsize	U_dsize
#define	u_ssize	U_ssize
#define	u_sig	U_sig
#define	u_code	U_code
#endif /* KERNEL */
