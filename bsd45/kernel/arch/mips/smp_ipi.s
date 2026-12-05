/*
 * smp_ipi.s - MIPS32 IPI entry stubs.
 *
 * MIPS SMP uses interprocessor interrupts delivered through CP0 Cause.IPI.
 * Each stub saves the register file, calls the C handler with the vector
 * number and returns via ERET.  Symbols carry a leading underscore because
 * the C side is compiled with -fleading-underscore.
 */
	.text
	.align	2

	.macro IPI_PROLOGUE vec
	.set noat
	addiu	$sp, $sp, -72
	sw	$at, 0($sp)
	sw	$v0, 4($sp)
	sw	$v1, 8($sp)
	sw	$a0, 12($sp)
	sw	$a1, 16($sp)
	sw	$a2, 20($sp)
	sw	$a3, 24($sp)
	sw	$t0, 28($sp)
	sw	$t1, 32($sp)
	sw	$t2, 36($sp)
	sw	$t3, 40($sp)
	sw	$t4, 44($sp)
	sw	$t5, 48($sp)
	sw	$t6, 52($sp)
	sw	$t7, 56($sp)
	sw	$t8, 60($sp)
	sw	$t9, 64($sp)
	li	$a0, \vec
	jal	_smp_handle_ipi
	nop
	lw	$at, 0($sp)
	lw	$v0, 4($sp)
	lw	$v1, 8($sp)
	lw	$a0, 12($sp)
	lw	$a1, 16($sp)
	lw	$a2, 20($sp)
	lw	$a3, 24($sp)
	lw	$t0, 28($sp)
	lw	$t1, 32($sp)
	lw	$t2, 36($sp)
	lw	$t3, 40($sp)
	lw	$t4, 44($sp)
	lw	$t5, 48($sp)
	lw	$t6, 52($sp)
	lw	$t7, 56($sp)
	lw	$t8, 60($sp)
	lw	$t9, 64($sp)
	addiu	$sp, $sp, 72
	eret
	.set at
	.endm

	.globl	_smp_ipi_tlb
	.ent	_smp_ipi_tlb
	.align	2
_smp_ipi_tlb:
	IPI_PROLOGUE 0x40
	.end	_smp_ipi_tlb
	.size	_smp_ipi_tlb, .-_smp_ipi_tlb

	.globl	_smp_ipi_resched
	.ent	_smp_ipi_resched
	.align	2
_smp_ipi_resched:
	IPI_PROLOGUE 0x41
	.end	_smp_ipi_resched
	.size	_smp_ipi_resched, .-_smp_ipi_resched

	.globl	_smp_ipi_stop
	.ent	_smp_ipi_stop
	.align	2
_smp_ipi_stop:
	IPI_PROLOGUE 0x42
	.end	_smp_ipi_stop
	.size	_smp_ipi_stop, .-_smp_ipi_stop

	.globl	_smp_ipi_wakeup
	.ent	_smp_ipi_wakeup
	.align	2
_smp_ipi_wakeup:
	IPI_PROLOGUE 0x43
	.end	_smp_ipi_wakeup
	.size	_smp_ipi_wakeup, .-_smp_ipi_wakeup

	.globl	_smp_ipi_cache
	.ent	_smp_ipi_cache
	.align	2
_smp_ipi_cache:
	IPI_PROLOGUE 0x44
	.end	_smp_ipi_cache
	.size	_smp_ipi_cache, .-_smp_ipi_cache

	.globl	_intr_route_probe_stub
	.ent	_intr_route_probe_stub
	.align	2
_intr_route_probe_stub:
	IPI_PROLOGUE 0x30
	.end	_intr_route_probe_stub
	.size	_intr_route_probe_stub, .-_intr_route_probe_stub
