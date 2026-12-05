/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * smp_ipi.s - tahoe inter-processor interrupt entry stubs.
 *
 * The generic SMP code sends an IPI by vector number and expects the target
 * CPU to end up in _smp_handle_ipi(vector).  On this architecture the
 * delivery path is a processor-register write (IPIR) handled by the receiving
 * CPU's interrupt dispatcher; these stubs are the tail ends of that path and
 * keep the vector numbering the rest of the kernel uses.
 *
 * 中文：通用 SMP 代码按向量号发 IPI，期望目标 CPU 最终进入
 * _smp_handle_ipi(vector)。本架构的投递路径是写处理器寄存器（IPIR），由接收端
 * 的中断分派处理；这些桩是那条路径的末端，向量编号与内核其余部分一致。
 */

	.text

	.macro	IPI_STUB name, vec
	.globl	\name
\name:
	movl	$\vec, %r0
	jsb	_smp_handle_ipi
	rsb
	.endm

	IPI_STUB _smp_ipi_tlb,      0x40
	IPI_STUB _smp_ipi_resched,  0x41
	IPI_STUB _smp_ipi_stop,     0x42
	IPI_STUB _smp_ipi_wakeup,   0x43
	IPI_STUB _smp_ipi_cache,    0x44

/*
 * Route probe: with no ack path implemented yet this reports "not delivered"
 * (0) rather than pretending to have sent something.
 * 路由探测：目前还没有应答路径，这里如实返回 0（未投递）。
 */
	.globl	_intr_route_probe_stub
_intr_route_probe_stub:
	clrl	%r0
	rsb

	.section	.note.GNU-stack,"",@progbits
