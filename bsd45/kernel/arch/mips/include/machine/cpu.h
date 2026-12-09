/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * cpu.h - MIPS32 machine-dependent CPU definitions.
 *
 * S512: real MIPS definitions instead of the i386 copy.  The generic contract
 * names (cpu_setstack, cpu_set_init_frame, BACKTRACE, struct clockframe,
 * CLKF_*) stay; their content is MIPS state (CP0 Status.KSU, EPC) now.
 * 中文：用真实 MIPS 定义取代 i386 拷贝。通用契约名保持不变，内容改为 MIPS 状态
 * （CP0 Status.KSU、EPC）。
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

/* 作用：时钟中断帧，只保存时钟中断处理所需寄存器 */
struct clockframe {
	/* trapframe/cf_tf：中断/陷阱帧字段 trapframe（类型 struct）；cf：陷阱帧 */
	struct trapframe	cf_tf;
};

#define	CLKF_USERMODE(framep)	\
	((((framep)->cf_tf.tf_status) & SR_KSU_MASK) == SR_KSU_U)
#define	CLKF_BASEPRI(framep)	(1)	/* MIPS has no spl/IPL nesting */
#define	CLKF_PC(framep)		((framep)->cf_tf.tf_pc)

#define	profile_tick(p, framep)	{ (p)->p_flag |= P_OWEUPC; aston(); }

#endif /* !_MACHINE_CPU_H_ */
