/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * sysregs.h - the saved user context, MIPS32 definition.
 *
 * S512: the i386 copy is gone.  MIPS32 has 32 general registers plus HI/LO and
 * the CP0 Status/EPC pair; there are no segment selectors.  Generic code uses
 * only the tf_* macros below.
 *
 * ABI: v0 carries the syscall number and the return value, a0-a3 carry
 * arguments 1-4, and the o32 fifth argument is kept in arg5.
 * 中文：去掉 i386 拷贝。MIPS32 有 32 个通用寄存器、HI/LO 与 CP0 Status/EPC，
 * 没有段选择子。通用代码只用下面的 tf_* 宏。ABI：v0 传系统调用号与返回值，
 * a0-a3 传第 1-4 个参数，o32 的第五个参数放在 arg5。
 */
#ifndef _MACHINE_SYSREGS_H_
#define _MACHINE_SYSREGS_H_

struct sysregs {
	int	zero, at, v0, v1;
	int	a0, a1, a2, a3;
	int	t0, t1, t2, t3, t4, t5, t6, t7;
	int	s0, s1, s2, s3, s4, s5, s6, s7;
	int	t8, t9, k0, k1, gp, sp, fp, ra;
	int	hi, lo, pc, status, cause, badvaddr;
	int	arg5;		/* o32 fifth syscall argument (stack-passed) */
};

#define	tf_sysno(r)	((r)->v0)
#define	tf_ret(r)	((r)->v0)
#define	tf_arg1(r)	((r)->a0)
#define	tf_arg2(r)	((r)->a1)
#define	tf_arg3(r)	((r)->a2)
#define	tf_arg4(r)	((r)->a3)
#define	tf_arg5(r)	((r)->arg5)
#define	tf_pc(r)	((r)->pc)
#define	tf_sp(r)	((r)->sp)
#define	tf_fp(r)	((r)->fp)	/* frame pointer */

#endif /* !_MACHINE_SYSREGS_H_ */
