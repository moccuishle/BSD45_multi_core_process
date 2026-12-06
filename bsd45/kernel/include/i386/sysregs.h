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

struct sysregs {
	unsigned ds, es, edi, esi, ebp, esp, ebx, edx, ecx, eax;
	unsigned eip, cs, eflags, uesp, ss;
};

#endif /* !_MACHINE_SYSREGS_H_ */
