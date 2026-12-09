/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * cpu.h - ARMv7-A machine-dependent CPU definitions.
 *
 * S512: real ARM definitions instead of the i386 copy.  The names below are
 * the contract generic code already uses (cpu_setstack, cpu_set_init_frame,
 * BACKTRACE, struct clockframe, CLKF_*); what changes is that they are now
 * expressed with ARM state (SPSR mode field, r13) rather than x86 selectors
 * and EFLAGS.
 * 中文：用真实 ARM 定义取代 i386 拷贝。函数/宏名仍是通用代码已使用的契约
 * （cpu_setstack、cpu_set_init_frame、BACKTRACE、struct clockframe、CLKF_*），
 * 但用 ARM 状态（SPSR 模式位、r13）表达，而不是 x86 段选择子与 EFLAGS。
 */
#ifndef _MACHINE_CPU_H_
#define _MACHINE_CPU_H_

#include <machine/frame.h>
#include <machine/psl.h>
#include <machine/reg.h>

/* S501: port-neutral CPU hooks (cpu_swapin/resettodr/need_resched/...) */
#include <sys/cpu_generic.h>

#undef	COPY_SIGCODE	/* don't copy sigcode above user stack in exec */

#define	cpu_exec(p)			/* nothing */
#define cpu_setstack(p, ap)	((p)->p_md.md_regs[rSP] = (int)(ap))
#define cpu_set_init_frame(p, fp) ((p)->p_md.md_regs = (int *)(fp))
#define	BACKTRACE(p)			/* not implemented */

/*
 * hardclock/softclock see the exception frame as an opaque clockframe.  On
 * ARMv7-A "was the interrupted context user mode" is the SPSR mode field, and
 * there is no IPL nesting, so the clock is always at base priority.
 */
/* 作用：时钟中断帧，只保存时钟中断处理所需寄存器 */
struct clockframe {
	/* trapframe/cf_tf：中断/陷阱帧字段 trapframe（类型 struct）；cf：陷阱帧 */
	struct trapframe	cf_tf;
};

#define	CLKF_USERMODE(framep)	\
	((((framep)->cf_tf.tf_spsr) & PSR_MODE_MASK) == PSR_MODE_USR)
#define	CLKF_BASEPRI(framep)	(1)	/* ARM has no spl/IPL nesting */
#define	CLKF_PC(framep)		((framep)->cf_tf.tf_pc)

#define	profile_tick(p, framep)	{ (p)->p_flag |= P_OWEUPC; aston(); }

#endif /* !_MACHINE_CPU_H_ */
