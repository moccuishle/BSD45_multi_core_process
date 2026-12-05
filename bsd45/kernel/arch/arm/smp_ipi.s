/*
 * smp_ipi.s - ARM (AArch32) IPI entry stubs.
 *
 * ARM SMP uses software-generated interrupts (GIC SGI).  These stubs save
 * the caller-saved registers, call the C handler with the vector number and
 * return via the IRQ return sequence.  Symbols carry a leading underscore
 * because the C side is compiled with -fleading-underscore.
 */
	.text
	.align	2

	.macro IPI_PROLOGUE vec
	sub	sp, sp, #40
	stmia	sp, {r0-r12}
	ldr	r4, [sp, #40]
	str	r4, [sp, #36]
	mov	r0, #\vec
	bl	_smp_handle_ipi
	ldmia	sp, {r0-r12}
	ldr	lr, [sp, #36]
	add	sp, sp, #40
	subs	pc, lr, #4
	.endm

	.global	_smp_ipi_tlb
	.type	_smp_ipi_tlb,%function
	.align	2
_smp_ipi_tlb:
	IPI_PROLOGUE 0x40
	.size	_smp_ipi_tlb, .-_smp_ipi_tlb

	.global	_smp_ipi_resched
	.type	_smp_ipi_resched,%function
	.align	2
_smp_ipi_resched:
	IPI_PROLOGUE 0x41
	.size	_smp_ipi_resched, .-_smp_ipi_resched

	.global	_smp_ipi_stop
	.type	_smp_ipi_stop,%function
	.align	2
_smp_ipi_stop:
	IPI_PROLOGUE 0x42
	.size	_smp_ipi_stop, .-_smp_ipi_stop

	.global	_smp_ipi_wakeup
	.type	_smp_ipi_wakeup,%function
	.align	2
_smp_ipi_wakeup:
	IPI_PROLOGUE 0x43
	.size	_smp_ipi_wakeup, .-_smp_ipi_wakeup

	.global	_smp_ipi_cache
	.type	_smp_ipi_cache,%function
	.align	2
_smp_ipi_cache:
	IPI_PROLOGUE 0x44
	.size	_smp_ipi_cache, .-_smp_ipi_cache

	.global	_intr_route_probe_stub
	.type	_intr_route_probe_stub,%function
	.align	2
_intr_route_probe_stub:
	IPI_PROLOGUE 0x30
	.size	_intr_route_probe_stub, .-_intr_route_probe_stub
	.section	.note.GNU-stack,"",%progbits
