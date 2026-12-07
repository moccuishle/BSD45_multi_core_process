/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * sysregs.h - amd64 saved user context.
 *
 * The generic layer names logical slots through the tf_* macros; the layout
 * is the push order used by arch/amd64/usermode_asm.s (resume_user reads
 * eip at byte 96 and ss at byte 128, so every field is one 64-bit word).
 * 中文：通用层只通过 tf_* 宏引用逻辑槽位；布局是 usermode_asm.s 的压栈顺序
 * （resume_user 从偏移 96 读 eip、偏移 128 读 ss，所以每个字段都是一个 64 位字）。
 */
#ifndef _MACHINE_SYSREGS_H_
#define _MACHINE_SYSREGS_H_

struct sysregs {
	unsigned long	ds, es, fs, gs;
	unsigned long	edi, esi, ebp, esp;
	unsigned long	ebx, edx, ecx, eax;
	unsigned long	eip, cs, eflags, uesp, ss;
};

#define	tf_sysno(r)	((r)->eax)	/* syscall number */
#define	tf_ret(r)	((r)->eax)	/* return value */
#define	tf_arg1(r)	((r)->edi)
#define	tf_arg2(r)	((r)->esi)
#define	tf_arg3(r)	((r)->edx)
#define	tf_arg4(r)	((r)->ecx)
#define	tf_arg5(r)	((r)->ebx)	/* legacy fifth slot */
#define	tf_pc(r)	((r)->eip)
#define	tf_sp(r)	((r)->uesp)
#define	tf_fp(r)	((r)->ebp)

#endif /* !_MACHINE_SYSREGS_H_ */
