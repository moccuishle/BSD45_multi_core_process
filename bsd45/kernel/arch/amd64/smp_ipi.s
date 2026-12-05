/*
 * smp_ipi.s - AMD64 IPI entry stubs for the local APIC vectors.
 *
 * Same ABI as the i386 twin: save the integer registers, call the C handler
 * with its vector number, and return via iretq.  Symbols carry a leading
 * underscore because the C side is compiled with -fleading-underscore.
 */
	.text

/* Save registers, call the C handler with the vector number, return. */
	.macro IPI_PROLOGUE vec
	pushq	%rsp
	pushq	%r11
	pushq	%rcx
	pushq	%r15
	pushq	%r14
	pushq	%r13
	pushq	%r12
	pushq	%rbp
	pushq	%rbx
	pushq	%r10
	pushq	%r9
	pushq	%r8
	pushq	%rdi
	pushq	%rsi
	pushq	%rdx
	pushq	%rax
	movl	$\vec, %edi
	call	_smp_handle_ipi
	popq	%rax
	popq	%rdx
	popq	%rsi
	popq	%rdi
	popq	%r8
	popq	%r9
	popq	%r10
	popq	%rbx
	popq	%rbp
	popq	%r12
	popq	%r13
	popq	%r14
	popq	%r15
	popq	%rcx
	popq	%r11
	addq	$8, %rsp
	iretq
	.endm

	.globl	_smp_ipi_tlb
	.type	_smp_ipi_tlb,@function
	.align	16
_smp_ipi_tlb:
	IPI_PROLOGUE 0x40
	.size	_smp_ipi_tlb, .-_smp_ipi_tlb

	.globl	_smp_ipi_resched
	.type	_smp_ipi_resched,@function
	.align	16
_smp_ipi_resched:
	IPI_PROLOGUE 0x41
	.size	_smp_ipi_resched, .-_smp_ipi_resched

	.globl	_smp_ipi_stop
	.type	_smp_ipi_stop,@function
	.align	16
_smp_ipi_stop:
	IPI_PROLOGUE 0x42
	.size	_smp_ipi_stop, .-_smp_ipi_stop

	.globl	_smp_ipi_wakeup
	.type	_smp_ipi_wakeup,@function
	.align	16
_smp_ipi_wakeup:
	IPI_PROLOGUE 0x43
	.size	_smp_ipi_wakeup, .-_smp_ipi_wakeup

	.globl	_smp_ipi_cache
	.type	_smp_ipi_cache,@function
	.align	16
_smp_ipi_cache:
	IPI_PROLOGUE 0x44
	.size	_smp_ipi_cache, .-_smp_ipi_cache

/* Interrupt-routing probe vector (plain device interrupt). */
	.macro PROBE_PROLOGUE vec
	pushq	%rsp
	pushq	%r11
	pushq	%rcx
	pushq	%r15
	pushq	%r14
	pushq	%r13
	pushq	%r12
	pushq	%rbp
	pushq	%rbx
	pushq	%r10
	pushq	%r9
	pushq	%r8
	pushq	%rdi
	pushq	%rsi
	pushq	%rdx
	pushq	%rax
	movl	$\vec, %edi
	call	_intr_route_probe
	popq	%rax
	popq	%rdx
	popq	%rsi
	popq	%rdi
	popq	%r8
	popq	%r9
	popq	%r10
	popq	%rbx
	popq	%rbp
	popq	%r12
	popq	%r13
	popq	%r14
	popq	%r15
	popq	%rcx
	popq	%r11
	addq	$8, %rsp
	iretq
	.endm

	.globl	_intr_route_probe_stub
	.type	_intr_route_probe_stub,@function
	.align	16
_intr_route_probe_stub:
	PROBE_PROLOGUE 0x30
	.size	_intr_route_probe_stub, .-_intr_route_probe_stub
	.section	.note.GNU-stack,"",@progbits
