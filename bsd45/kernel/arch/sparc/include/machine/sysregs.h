/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * sysregs.h - the saved user context, i386 definition (reference port).
 *
 * S487: this struct used to be written out in the generic <sys/platform.h>,
 * which made the syscall/trap boundary itself an x86 data structure: every
 * port would have had to agree on ds,es,edi,esi,ebp,...,eip,cs,eflags.
 * The definition now lives in the machine layer.  <sys/platform.h> only
 * includes <machine/sysregs.h>, so a port provides its own file and the
 * generic code keeps compiling unchanged.
 *
 * Field order must match the push order in that port's usermode_asm.s exactly;
 * resume_user() pops them in this order.  On i386 the hardware raises the
 * privilege transition, so the last three words (eip, cs, eflags) are the
 * iret frame and uesp/ss follow.
 */
#ifndef _MACHINE_SYSREGS_H_
#define _MACHINE_SYSREGS_H_

/* 作用：保存的系统寄存器集合 */
struct sysregs {
	/* ds/es/edi/esi/ebp/esp/ebx/edx/ecx/eax：数据段寄存器；附加段寄存器；x86 目的变址寄存器
	 * EDI；x86 源变址寄存器 ESI；x86 基址指针寄存器 EBP；x86 栈指针寄存器 ESP；x86 基址寄存器
	 * EBX；x86 数据寄存器 EDX；x86 计数寄存器 ECX；x86 累加器寄存器 EAX
	 */
	unsigned ds, es, edi, esi, ebp, esp, ebx, edx, ecx, eax;
	/* eip/cs/eflags/uesp/ss：x86 指令指针 EIP；代码段寄存器；系统寄存器字段 eflags（类型
	 * unsigned）；系统寄存器字段 uesp（类型 unsigned）；栈段寄存器
	 */
	unsigned eip, cs, eflags, uesp, ss;
};

/*
 * S490: the vocabulary generic code is allowed to use.
 *
 * Nothing outside this port directory should name a register.  Generic code
 * asks for "the syscall number", "argument 2", "the user PC" - what those are
 * physically is the port's business.  On i386 eax carries the syscall number
 * on the way in and the return value on the way out, so tf_sysno() and tf_ret()
 * are two names for the same field; a port where they are different words can
 * implement them differently without touching a single caller.
 *
 * These are lvalues on purpose: `tf_ret(r) = -EBADF;` is how a syscall reports
 * an error, and rewriting that into get/set calls would change 200 call sites
 * for no benefit.
 *
 * Not covered yet (still written directly, see RESUME-TASK §7.17.6):
 * ds, es, cs, ss, eflags, esp, ebp - segment/flag plumbing that only the
 * syscall entry and the context switch of this port touch.
 */
#define	tf_sysno(r)	((r)->eax)	/* read: call number; also the ret slot */
#define	tf_ret(r)	((r)->eax)	/* write: return value */
#define	tf_arg1(r)	((r)->ebx)
#define	tf_arg2(r)	((r)->ecx)
#define	tf_arg3(r)	((r)->edx)
#define	tf_arg4(r)	((r)->esi)
#define	tf_arg5(r)	((r)->edi)
#define	tf_pc(r)	((r)->eip)	/* user return PC */
#define	tf_sp(r)	((r)->uesp)	/* user stack pointer */
#define	tf_fp(r)	((r)->ebp)	/* frame pointer */

#endif /* !_MACHINE_SYSREGS_H_ */
