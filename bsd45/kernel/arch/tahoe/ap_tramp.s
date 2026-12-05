/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * ap_tramp.s - tahoe secondary-CPU startup markers.
 *
 * On i386 this is a blob copied below 1 MB that an AP executes in real mode
 * after INIT/SIPI.  This architecture has no such protocol, so the file keeps
 * the entry/end markers the SMP code looks for and nothing else: the AP path
 * is a firmware/console action here, not a memory image.
 *
 * 中文：i386 上这是拷到 1MB 以下、AP 在 INIT/SIPI 之后以实模式执行的裸块。
 * 本架构没有这套协议，所以本文件只保留 SMP 代码需要的入口/结束标记：这里的 AP
 * 启动是一次固件/控制台动作，而不是一段内存镜像。
 */

	.text
	.globl	_ap_tramp_start

_ap_tramp_start:
	jsb	_ap_entry
1:
	halt
	brb	1b

	.globl	_ap_tramp_end
_ap_tramp_end:
	nop

/*
 * The i386 trampoline publishes a GDT/PD/stack set that smp.c patches.  Those
 * are x86-only concepts, so they are exported here as zero words: the generic
 * code links, and an accidental use is a no-op rather than a wild write.
 */
	.data
	.align	2
	.globl	_ap_gdt
_ap_gdt:	.long	0
	.globl	_ap_gdtr
_ap_gdtr:	.long	0
	.globl	_ap_pd
_ap_pd:		.long	0
	.globl	_ap_stack
_ap_stack:	.long	0
	.globl	_ap_cpuid
_ap_cpuid:	.long	0
	.globl	_ap_entry
_ap_entry:	.long	0

	.section	.note.GNU-stack,"",@progbits
