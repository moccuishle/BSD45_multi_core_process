/*
 * smp_ipi.s - RISC-V (RV32) IPI entry stubs.
 *
 * RISC-V SMP uses software interrupts (SIP.SSIP) driven by the CLINT.  Each
 * stub saves the caller-saved registers, calls the C handler with the vector
 * number and returns via sret.  Symbols carry a leading underscore because
 * the C side is compiled with -fleading-underscore.
 */
	.text
	.align	2

	.macro IPI_PROLOGUE vec
	addi	sp, sp, -56
	sw	ra, 0(sp)
	sw	t0, 4(sp)
	sw	t1, 8(sp)
	sw	t2, 12(sp)
	sw	a0, 16(sp)
	sw	a1, 20(sp)
	sw	a2, 24(sp)
	sw	a3, 28(sp)
	sw	a4, 32(sp)
	sw	a5, 36(sp)
	sw	a6, 40(sp)
	sw	a7, 44(sp)
	sw	t3, 48(sp)
	sw	t4, 52(sp)
	li	a0, \vec
	call	_smp_handle_ipi
	lw	ra, 0(sp)
	lw	t0, 4(sp)
	lw	t1, 8(sp)
	lw	t2, 12(sp)
	lw	a0, 16(sp)
	lw	a1, 20(sp)
	lw	a2, 24(sp)
	lw	a3, 28(sp)
	lw	a4, 32(sp)
	lw	a5, 36(sp)
	lw	a6, 40(sp)
	lw	a7, 44(sp)
	lw	t3, 48(sp)
	lw	t4, 52(sp)
	addi	sp, sp, 56
	sret
	.endm

	.globl	_smp_ipi_tlb
	.type	_smp_ipi_tlb,@function
	.align	2
_smp_ipi_tlb:
	IPI_PROLOGUE 0x40
	.size	_smp_ipi_tlb, .-_smp_ipi_tlb

	.globl	_smp_ipi_resched
	.type	_smp_ipi_resched,@function
	.align	2
_smp_ipi_resched:
	IPI_PROLOGUE 0x41
	.size	_smp_ipi_resched, .-_smp_ipi_resched

	.globl	_smp_ipi_stop
	.type	_smp_ipi_stop,@function
	.align	2
_smp_ipi_stop:
	IPI_PROLOGUE 0x42
	.size	_smp_ipi_stop, .-_smp_ipi_stop

	.globl	_smp_ipi_wakeup
	.type	_smp_ipi_wakeup,@function
	.align	2
_smp_ipi_wakeup:
	IPI_PROLOGUE 0x43
	.size	_smp_ipi_wakeup, .-_smp_ipi_wakeup

	.globl	_smp_ipi_cache
	.type	_smp_ipi_cache,@function
	.align	2
_smp_ipi_cache:
	IPI_PROLOGUE 0x44
	.size	_smp_ipi_cache, .-_smp_ipi_cache

	.globl	_intr_route_probe_stub
	.type	_intr_route_probe_stub,@function
	.align	2
_intr_route_probe_stub:
	IPI_PROLOGUE 0x30
	.size	_intr_route_probe_stub, .-_intr_route_probe_stub
	.section	.note.GNU-stack,"",@progbits
