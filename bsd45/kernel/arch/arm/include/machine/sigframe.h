/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * sigframe.h - the signal frame handed to a user handler, ARMv7-A definition.
 *
 * S512: replaces the i386 copy.  The frame mirrors the ARM register file the
 * handler is entered with, and the trampoline is the ARM way to re-enter
 * sigreturn (syscall 103): put 103 in r7 and issue SVC.
 * 中文：替换 i386 拷贝。帧对应处理器进入信号处理函数时的 ARM 寄存器组；跳板用
 * ARM 方式重入 sigreturn（系统调用 103）：r7 放 103，执行 SVC。
 */
#ifndef _MACHINE_SIGFRAME_H_
#define _MACHINE_SIGFRAME_H_

struct sigframe {
	unsigned	magic;
	unsigned	sig;
	unsigned	mask;
	unsigned	r0, r1, r2, r3, r4, r5, r6, r7;
	unsigned	r8, r9, r10, r11, r12;
	unsigned	sp, lr, pc, cpsr;
};

#define	SIGFRAME_MAGIC	0x53494746	/* "SIGF" - deliberately port-independent */
#define	SIGFRAME_SIZE	(sizeof(struct sigframe))

/*
 * mov r7, #103 ; svc #0 ; udf #0
 * 0xE3A07067    0xEF000000   0xE7F000F0  (little-endian byte order below)
 */
#define	SIGTRAMP_LEN	12
#define	SIGTRAMP_BYTES	{ 0x67, 0x70, 0xa0, 0xe3,	/* mov r7, #103 */ \
			  0x00, 0x00, 0x00, 0xef,	/* svc #0       */ \
			  0xf0, 0x00, 0xf0, 0xe7 }	/* udf #0       */

/* S533/A4: sigreturn finds the frame past the 4-byte argument slot. */
#define	SIGFRAME_SP_OFFSET	(4 + SIGTRAMP_LEN)

#define	sf_ret(f)	((f)->r0)
#define	sf_arg1(f)	((f)->r0)
#define	sf_arg2(f)	((f)->r1)
#define	sf_arg3(f)	((f)->r2)
#define	sf_arg4(f)	((f)->r3)
#define	sf_arg5(f)	((f)->r4)
#define	sf_pc(f)	((f)->pc)
#define	sf_sp(f)	((f)->sp)

#endif /* !_MACHINE_SIGFRAME_H_ */
