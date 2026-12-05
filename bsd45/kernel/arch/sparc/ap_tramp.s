/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * ap_tramp.s - SPARC V8 secondary-CPU startup trampoline.
 *
 * On i386 this is a blob copied below 1 MB that an AP executes in real mode
 * after INIT/SIPI.  sun4m has no such protocol: an application processor is
 * started by the PROM (`cpu_start`), which is a firmware call rather than a
 * memory image.  So this file keeps the same entry/end markers the SMP code
 * looks for, but the body is a register-and-return stub rather than a mode
 * transition.
 *
 * 中文：i386 上这是拷到 1MB 以下、AP 在 INIT/SIPI 之后以实模式执行的裸块。
 * sun4m 没有这套协议：应用处理器由 PROM 的 `cpu_start` 启动，是一次固件调用而不是
 * 内存镜像。所以本文件保留 SMP 代码需要的入口/结束标记，但主体是设置寄存器并返回的
 * 桩，而不是模式切换。
 */

	.section	".text"
	.align	4
	.globl	_ap_tramp_start

_ap_tramp_start:
	/* %o0 = per-CPU idle stack, %o1 = CPU id */
	mov	%o0, %sp
	mov	%o1, %g7			/* keep the id across the call */
	call	_ap_entry
	nop

1:	ba	1b
	nop

	.globl	_ap_tramp_end
_ap_tramp_end:
	nop

/*
 * The i386 trampoline publishes a GDT/PD/stack pair that smp.c patches before
 * starting the AP.  Those symbols are x86-only; they are exported here as
 * zero words so the generic SMP code links, and any attempt to actually use
 * them is a no-op instead of a wild write.
 */
	.section	".data"
	.align	4
	.globl	_ap_gdt
_ap_gdt:	.word	0
	.globl	_ap_gdtr
_ap_gdtr:	.word	0
	.globl	_ap_pd
_ap_pd:		.word	0
	.globl	_ap_stack
_ap_stack:	.word	0
	.globl	_ap_cpuid
_ap_cpuid:	.word	0
	.globl	_ap_entry
_ap_entry:	.word	0

	.section	".note.GNU-stack","",@progbits
