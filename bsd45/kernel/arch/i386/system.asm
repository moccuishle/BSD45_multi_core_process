/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * hal_arch.s - i386 port I/O and CPU control for the HAL.
 *
 * The C side (kernel/arch/i386/hal/hal.h) only declares these functions;
 * no inline assembly is allowed in kernel C sources.
 */
	.text

/* unsigned char hal_inb(int port) */
	.globl	_hal_inb
	.align	4
_hal_inb:
	movl	4(%esp), %edx
	xorl	%eax, %eax
	inb	%dx, %al
	ret

/* void hal_outb(int port, int value) */
	.globl	_hal_outb
	.align	4
_hal_outb:
	movl	4(%esp), %edx
	movl	8(%esp), %eax
	outb	%al, %dx
	ret

/* unsigned hal_inl(int port) */
	.globl	_hal_inl
	.align	4
_hal_inl:
	movl	4(%esp), %edx
	xorl	%eax, %eax
	inl	%dx, %eax
	ret

/* void hal_outl(int port, unsigned value) */
	.globl	_hal_outl
	.align	4
_hal_outl:
	movl	4(%esp), %edx
	movl	8(%esp), %eax
	outl	%eax, %dx
	ret

/* void hal_outw(int port, unsigned value) */
	.globl	_hal_outw
	.align	4
_hal_outw:
	movl	4(%esp), %edx
	movl	8(%esp), %eax
	outw	%ax, %dx
	ret

/* void hal_insw(int port, void *addr, unsigned count) */
	.globl	_hal_insw
	.align	4
_hal_insw:
	pushl	%edi
	movl	8(%esp), %edx
	movl	12(%esp), %edi
	movl	16(%esp), %ecx
	cld
	rep
	insw
	popl	%edi
	ret

/* void hal_outsw(int port, const void *addr, unsigned count) */
	.globl	_hal_outsw
	.align	4
_hal_outsw:
	pushl	%esi
	movl	8(%esp), %edx
	movl	12(%esp), %esi
	movl	16(%esp), %ecx
	cld
	rep
	outsw
	popl	%esi
	ret

/* void cpu_load_cr3(unsigned pd) */
	.globl	_cpu_load_cr3
	.align	4
_cpu_load_cr3:
	movl	4(%esp), %eax
	movl	%eax, %cr3
	ret

/* unsigned cpu_read_cr3(void) */
	.globl	_cpu_read_cr3
	.align	4
_cpu_read_cr3:
	movl	%cr3, %eax
	ret

/* void cpu_halt(void) */
	.globl	_cpu_halt
	.align	4
_cpu_halt:
	cli
	hlt
	ret

/* void cpu_cli(void) */
	.globl	_cpu_cli
	.align	4
_cpu_cli:
	cli
	ret

/* void cpu_sti(void) */
	.globl	_cpu_sti
	.align	4
_cpu_sti:
	sti
	ret

/*
 * void cpu_idle(void) - enable interrupts and stop until the next one.
 *
 * S432: the scheduler's idle loop used to spell this out as
 * `__asm __volatile("sti; hlt")` in kernel/sys/usermode.c, which asmble.md
 * forbids.  The pair must stay a single routine: an interrupt arriving
 * between an sti and a hlt would otherwise be serviced and then the CPU
 * would sleep through the following tick.
 * S432??????????? kernel/sys/usermode.c ??? `sti; hlt`?
 * ?? asmble.md??????????????????? sti ? hlt ???
 * ????????????????
 */
	.globl	_cpu_idle
	.align	4
_cpu_idle:
	sti
	hlt
	ret

/* unsigned cpu_read_esp(void) */
	.globl	_cpu_read_esp
	.align	4
_cpu_read_esp:
	movl	%esp, %eax
	ret

/* unsigned hal_rdtsc(void) - low 32 bits of the TSC */
	.globl	_hal_rdtsc
	.align	4
_hal_rdtsc:
	rdtsc
	ret

/* void hal_cpuid(unsigned leaf, unsigned sub, unsigned *a, unsigned *b,
 *		  unsigned *c, unsigned *d)
 *
 * S563: gcc 2.3.3 cannot allocate the four cpuid results plus the two
 * tied inputs ("fixed or forbidden register was spilled"), so the
 * instruction lives here and the C wrapper just calls it.
 * The opcode is written as bytes because gas 1.38 predates cpuid. */
	.globl	_hal_cpuid
	.align	4
_hal_cpuid:
	pushl	%ebx
	pushl	%esi
	movl	12(%esp), %eax
	movl	16(%esp), %ecx
	.byte	0x0f
	.byte	0xa2
	movl	20(%esp), %esi
	movl	%eax, (%esi)
	movl	24(%esp), %esi
	movl	%ebx, (%esi)
	movl	28(%esp), %esi
	movl	%ecx, (%esi)
	movl	32(%esp), %esi
	movl	%edx, (%esi)
	popl	%esi
	popl	%ebx
	ret

/* void cpu_write_esp(unsigned) */
	.globl	_cpu_write_esp
	.align	4
_cpu_write_esp:
	movl	4(%esp), %esp
	ret

/* void cpu_breakpoint(void) */
	.globl	_cpu_breakpoint
	.align	4
_cpu_breakpoint:
	int3
	ret

/* void kgdb_return_to_user(void) - restore the trap frame and iret */
	.globl	_kgdb_return_to_user
	.align	4
_kgdb_return_to_user:
	pop	%es
	pop	%ds
	popal
	nop
	addl	$8, %esp
	iret

/* floating point helpers (npx.c) */
	.globl	_npx_init
	.align	4
_npx_init:
	fninit
	ret

	.globl	_npx_init_finite
	.align	4
_npx_init_finite:
	finit
	ret

	.globl	_npx_clear
	.align	4
_npx_clear:
	fnclex
	ret

/* void npx_save(void *area) */
	.globl	_npx_save
	.align	4
_npx_save:
	movl	4(%esp), %eax
	fnsave	(%eax)
	ret

/* void npx_restore(void *area) */
	.globl	_npx_restore
	.align	4
_npx_restore:
	movl	4(%esp), %eax
	frstor	(%eax)
	ret

/* unsigned short npx_get_control(void) */
	.globl	_npx_get_control
	.align	4
_npx_get_control:
	sub	$4, %esp
	fnstcw	(%esp)
	movzwl	(%esp), %eax
	add	$4, %esp
	ret

/* unsigned short npx_get_status(void) */
	.globl	_npx_get_status
	.align	4
_npx_get_status:
	sub	$4, %esp
	fnstsw	(%esp)
	movzwl	(%esp), %eax
	add	$4, %esp
	ret

/* void npx_set_control(unsigned short) */
	.globl	_npx_set_control
	.align	4
_npx_set_control:
	sub	$4, %esp
	movzwl	8(%esp), %eax
	movw	%ax, (%esp)
	fldcw	(%esp)
	add	$4, %esp
	ret

/* ---- generic-code hooks (asmble.md: assembly stays under arch/) -------- */
	.text
	.globl	_cpu_relax
	.align	4
/*
 * S474: QEMU TCG turns a guest PAUSE into a helper/halt-style exit.
 * Callers such as ipi_wait_tickets() spin with interrupts off, so halting
 * here wedges that vCPU until an event that can never be delivered.
 * Use a plain nop as the spin hint on this port (same change as smp.c).
 */
_cpu_relax:
	nop
	ret

	.globl	_cpu_wbinvd
	.align	4
_cpu_wbinvd:
	wbinvd
	ret

	.globl	_cpu_save_flags_cli
	.align	4
_cpu_save_flags_cli:
	pushfl
	popl	%eax
	cli
	ret

	.globl	_cpu_restore_flags
	.align	4
_cpu_restore_flags:
	movl	4(%esp), %eax
	pushl	%eax
	popfl
	ret
