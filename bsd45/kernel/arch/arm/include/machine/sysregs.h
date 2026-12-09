/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * sysregs.h - the saved user context, ARMv7-A (AArch32) definition.
 *
 * S512: the i386 copy is gone.  ARMv7-A has r0-r15 plus CPSR; there are no
 * ds/es/eflags.  The generic layer only names the logical slots through the
 * tf_* macros below, so it keeps compiling unchanged.
 *
 * ABI: r7 carries the syscall number (EABI), r0 carries the return value, and
 * r0-r4 carry arguments 1-5.  Field order is the order resume_user restores.
 * 中文：去掉 i386 拷贝。ARMv7-A 只有 r0-r15 与 CPSR，没有 ds/es/eflags。通用层
 * 只通过下面的 tf_* 宏引用逻辑槽位，因此无需改动。ABI：r7 传系统调用号（EABI），
 * r0 传返回值，r0-r4 传第 1-5 个参数。
 */
#ifndef _MACHINE_SYSREGS_H_
#define _MACHINE_SYSREGS_H_

/* 作用：保存的系统寄存器集合 */
struct sysregs {
	/* r0/r1/r2/r3/r4/r5/r6/r7：系统寄存器字段 r0（类型 int）；系统寄存器字段 r1（类型
	 * int）；系统寄存器字段 r2（类型 int）；系统寄存器字段 r3（类型 int）；系统寄存器字段 r4（类型
	 * int）；系统寄存器字段 r5（类型 int）；系统寄存器字段 r6（类型 int）；系统寄存器字段 r7（类型
	 * int）
	 */
	int	r0, r1, r2, r3, r4, r5, r6, r7;
	/* r8/r9/r10/r11/r12：系统寄存器字段 r8（类型 int）；系统寄存器字段 r9（类型
	 * int）；系统寄存器字段 r10（类型 int）；系统寄存器字段 r11（类型 int）；系统寄存器字段
	 * r12（类型 int）
	 */
	int	r8, r9, r10, r11, r12;
	/* sp：栈指针 */
	int	sp;		/* r13 */
	/* lr：链接寄存器 */
	int	lr;		/* r14 */
	/* pc：程序计数器 */
	int	pc;		/* r15 */
	/* cpsr：当前程序状态寄存器 */
	int	cpsr;
};

#define	tf_sysno(r)	((r)->r7)	/* EABI syscall number */
#define	tf_ret(r)	((r)->r0)	/* return value */
#define	tf_arg1(r)	((r)->r0)
#define	tf_arg2(r)	((r)->r1)
#define	tf_arg3(r)	((r)->r2)
#define	tf_arg4(r)	((r)->r3)
#define	tf_arg5(r)	((r)->r4)
#define	tf_pc(r)	((r)->pc)	/* user return PC */
#define	tf_sp(r)	((r)->sp)	/* user stack pointer */
#define	tf_fp(r)	((r)->r11)	/* frame pointer (AAPCS) */

#endif /* !_MACHINE_SYSREGS_H_ */
