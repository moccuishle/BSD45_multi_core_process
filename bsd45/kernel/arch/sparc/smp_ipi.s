/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * smp_ipi.s - SPARC V8 inter-processor interrupt entry stubs.
 *
 * The generic SMP code sends an IPI by vector number and expects the target
 * CPU to end up in _smp_handle_ipi(vector).  On SPARC the delivery mechanism
 * is a cross-trap (`ta` with the CPU id in the trap type) routed through the
 * trap table; these stubs are the tail ends of that path and keep the same
 * vector numbering the rest of the kernel uses.
 *
 * 中文：通用 SMP 代码按向量号发 IPI，并期望目标 CPU 最终进入
 * _smp_handle_ipi(vector)。SPARC 上投递靠 cross-trap（`ta`，CPU 号在 trap type
 * 里）经陷阱表路由；这些桩是那条路径的末端，向量编号与内核其余部分一致。
 */

	.section	".text"
	.align	4

	.macro	IPI_STUB name, vec
	.globl	\name
\name:
	mov	\vec, %o0
	call	_smp_handle_ipi
	nop
	retl
	nop
	.endm

	IPI_STUB _smp_ipi_tlb,      0x40
	IPI_STUB _smp_ipi_resched,  0x41
	IPI_STUB _smp_ipi_stop,     0x42
	IPI_STUB _smp_ipi_wakeup,   0x43
	IPI_STUB _smp_ipi_cache,    0x44

/*
 * Route probe: the SMP bring-up sends one IPI to every candidate CPU and
 * waits for an ack.  With no ack path implemented yet this is a no-op that
 * reports "not delivered" (0) rather than pretending to have sent something.
 * 路由探测：SMP 初始化时向每个候选 CPU 发一个 IPI 并等应答。目前没有应答路径，
 * 这里如实返回 0（未投递），不假装发过。
 */
	.globl	_intr_route_probe_stub
_intr_route_probe_stub:
	retl
	mov	%g0, %o0

	.section	".note.GNU-stack","",@progbits
