/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * sigframe.h - amd64 signal frame.
 *
 * Same logical words as the i386 frame, widened to 64 bits; the trampoline
 * uses the amd64 syscall instruction rather than `int $0x80`.
 * 中文：与 i386 帧相同的逻辑字，宽度改为 64 位；trampoline 用 amd64 的 syscall
 * 指令，而不是 `int $0x80`。
 */
#ifndef _MACHINE_SIGFRAME_H_
#define _MACHINE_SIGFRAME_H_

struct sigframe {
	unsigned long	magic;
	unsigned long	sig;
	unsigned long	mask;
	unsigned long	rax, rbx, rcx, rdx, rsi, rdi, rbp;
	unsigned long	r8, r9, r10, r11, r12, r13, r14, r15;
	unsigned long	rip, cs, rflags, rsp, ss;
};

#define	SIGFRAME_MAGIC	0x53494746
#define	SIGFRAME_SIZE	(sizeof(struct sigframe))

/* syscall 103, then hlt if sigreturn ever returns. */
#define	SIGTRAMP_LEN	12
#define	SIGTRAMP_BYTES	{ 0x48, 0xc7, 0xc0, 0x67, 0x00, 0x00, 0x00, \
			  0x0f, 0x05, 0xf4, 0x90, 0x90 }

#define	sf_ret(f)	((f)->rax)
#define	sf_arg1(f)	((f)->rdi)
#define	sf_arg2(f)	((f)->rsi)
#define	sf_arg3(f)	((f)->rdx)
#define	sf_arg4(f)	((f)->rcx)
#define	sf_arg5(f)	((f)->r8)
#define	sf_pc(f)	((f)->rip)
#define	sf_sp(f)	((f)->rsp)

#endif /* !_MACHINE_SIGFRAME_H_ */
