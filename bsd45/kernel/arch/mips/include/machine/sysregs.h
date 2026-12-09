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

/* 作用：保存的系统寄存器集合 */
struct sysregs {
	/* zero/at/v0/v1：系统寄存器字段 zero（类型 int）；系统寄存器字段 at（类型 int）；系统寄存器字段 v0（类型 int）；系统寄存器字段 v1（类型 int） */
	int	zero, at, v0, v1;
	/* a0/a1/a2/a3：系统寄存器字段 a0（类型 int）；系统寄存器字段 a1（类型 int）；系统寄存器字段 a2（类型 int）；系统寄存器字段 a3（类型 int） */
	int	a0, a1, a2, a3;
	/* t0/t1/t2/t3/t4/t5/t6/t7：系统寄存器字段 t0（类型 int）；系统寄存器字段 t1（类型
	 * int）；系统寄存器字段 t2（类型 int）；系统寄存器字段 t3（类型 int）；系统寄存器字段 t4（类型
	 * int）；系统寄存器字段 t5（类型 int）；系统寄存器字段 t6（类型 int）；系统寄存器字段 t7（类型
	 * int）
	 */
	int	t0, t1, t2, t3, t4, t5, t6, t7;
	/* s0/s1/s2/s3/s4/s5/s6/s7：系统寄存器字段 s0（类型 int）；系统寄存器字段 s1（类型
	 * int）；系统寄存器字段 s2（类型 int）；系统寄存器字段 s3（类型 int）；系统寄存器字段 s4（类型
	 * int）；系统寄存器字段 s5（类型 int）；系统寄存器字段 s6（类型 int）；系统寄存器字段 s7（类型
	 * int）
	 */
	int	s0, s1, s2, s3, s4, s5, s6, s7;
	/* t8/t9/k0/k1/gp/sp/fp/ra：系统寄存器字段 t8（类型 int）；系统寄存器字段 t9（类型
	 * int）；系统寄存器字段 k0（类型 int）；系统寄存器字段 k1（类型 int）；系统寄存器字段 gp（类型
	 * int）；栈指针；帧指针/浮点状态；系统寄存器字段 ra（类型 int）
	 */
	int	t8, t9, k0, k1, gp, sp, fp, ra;
	/* hi/lo/pc/status/cause/badvaddr：系统寄存器字段 hi（类型 int）；系统寄存器字段 lo（类型
	 * int）；程序计数器；状态；系统寄存器字段 cause（类型 int）；系统寄存器字段 badvaddr（类型
	 * int）
	 */
	int	hi, lo, pc, status, cause, badvaddr;
	/* arg5：系统寄存器字段 arg5（类型 int） */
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
