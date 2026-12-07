/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * x86.asm - AMD64 port I/O and CPU control for the HAL.
 *
 * The C side declares these functions; no inline assembly is allowed in
 * kernel C sources (asmble.md).  Symbols carry a leading underscore because
 * the C side is compiled with -fleading-underscore (tools-find.sh).
 *
 * On AMD64 the port I/O instructions (inb/outb/insw/outsw) still exist, so
 * these are the natural 64-bit equivalents of the i386 routines.  CR3 is
 * read/written as a 64-bit register; TSC via rdtsc; CPU control via
 * cli/sti/hlt; FPU/SSE state via fxsave/fxrstor.
 */
	.text

/* unsigned char hal_inb(int port) */
	.globl	_hal_inb
	.type	_hal_inb,@function
	.align	16
_hal_inb:
	movl	%edi, %edx
	xorl	%eax, %eax
	inb	%dx, %al
	ret
	.size	_hal_inb,.-_hal_inb

/* void hal_outb(int port, int value) */
	.globl	_hal_outb
	.type	_hal_outb,@function
	.align	16
_hal_outb:
	movl	%edi, %edx
	movl	%esi, %eax
	outb	%al, %dx
	ret
	.size	_hal_outb,.-_hal_outb

/* void hal_outw(int port, unsigned value) */
	.globl	_hal_outw
	.type	_hal_outw,@function
	.align	16
_hal_outw:
	movl	%edi, %edx
	movl	%esi, %eax
	outw	%ax, %dx
	ret
	.size	_hal_outw,.-_hal_outw

/* void hal_insw(int port, void *addr, unsigned count) */
	.globl	_hal_insw
	.type	_hal_insw,@function
	.align	16
_hal_insw:
	movl	%edi, %edx
	movq	%rsi, %rdi
	movl	%edx, %ecx
	cld
	rep
	insw
	ret
	.size	_hal_insw,.-_hal_insw

/* void hal_outsw(int port, const void *addr, unsigned count) */
	.globl	_hal_outsw
	.type	_hal_outsw,@function
	.align	16
_hal_outsw:
	movl	%edi, %edx
	movq	%rsi, %rsi
	movl	%edx, %ecx
	cld
	rep
	outsw
	ret
	.size	_hal_outsw,.-_hal_outsw

/* void cpu_load_cr3(unsigned long pd) */
	.globl	_cpu_load_cr3
	.type	_cpu_load_cr3,@function
	.align	16
_cpu_load_cr3:
	movq	%rdi, %cr3
	ret
	.size	_cpu_load_cr3,.-_cpu_load_cr3

/* unsigned long cpu_read_cr3(void) */
	.globl	_cpu_read_cr3
	.type	_cpu_read_cr3,@function
	.align	16
_cpu_read_cr3:
	movq	%cr3, %rax
	ret
	.size	_cpu_read_cr3,.-_cpu_read_cr3

/* unsigned long cpu_read_cr2(void) - faulting address for #PF */
	.globl	_cpu_read_cr2
	.type	_cpu_read_cr2,@function
	.align	16
_cpu_read_cr2:
	movq	%cr2, %rax
	ret
	.size	_cpu_read_cr2,.-_cpu_read_cr2

/* void cpu_halt(void) */
	.globl	_cpu_halt
	.type	_cpu_halt,@function
	.align	16
_cpu_halt:
	cli
	hlt
	ret
	.size	_cpu_halt,.-_cpu_halt

/* void cpu_cli(void) */
	.globl	_cpu_cli
	.type	_cpu_cli,@function
	.align	16
_cpu_cli:
	cli
	ret
	.size	_cpu_cli,.-_cpu_cli

/* void cpu_sti(void) */
	.globl	_cpu_sti
	.type	_cpu_sti,@function
	.align	16
_cpu_sti:
	sti
	ret
	.size	_cpu_sti,.-_cpu_sti

/* void cpu_idle(void) - sti; hlt as one indivisible routine */
	.globl	_cpu_idle
	.type	_cpu_idle,@function
	.align	16
_cpu_idle:
	sti
	hlt
	ret
	.size	_cpu_idle,.-_cpu_idle

/* unsigned long cpu_read_esp(void) - stack pointer */
	.globl	_cpu_read_esp
	.type	_cpu_read_esp,@function
	.align	16
_cpu_read_esp:
	movq	%rsp, %rax
	ret
	.size	_cpu_read_esp,.-_cpu_read_esp

/* unsigned hal_rdtsc(void) - low 32 bits of the TSC */
	.globl	_hal_rdtsc
	.type	_hal_rdtsc,@function
	.align	16
_hal_rdtsc:
	rdtsc
	ret
	.size	_hal_rdtsc,.-_hal_rdtsc

/* void cpu_write_esp(unsigned long) */
	.globl	_cpu_write_esp
	.type	_cpu_write_esp,@function
	.align	16
_cpu_write_esp:
	movq	%rdi, %rsp
	ret
	.size	_cpu_write_esp,.-_cpu_write_esp

/* void cpu_breakpoint(void) */
	.globl	_cpu_breakpoint
	.type	_cpu_breakpoint,@function
	.align	16
_cpu_breakpoint:
	int3
	ret
	.size	_cpu_breakpoint,.-_cpu_breakpoint

/* void kgdb_return_to_user(void) - restore trap frame and iret */
	.globl	_kgdb_return_to_user
	.type	_kgdb_return_to_user,@function
	.align	16
_kgdb_return_to_user:
	popq	%r11
	popq	%rcx
	addq	$8, %rsp
	iretq
	.size	_kgdb_return_to_user,.-_kgdb_return_to_user

/* floating point helpers (npx.c) - SSE fxsave/fxrstor on AMD64 */
	.globl	_npx_init
	.type	_npx_init,@function
	.align	16
_npx_init:
	fninit
	ret
	.size	_npx_init,.-_npx_init

	.globl	_npx_init_finite
	.type	_npx_init_finite,@function
	.align	16
_npx_init_finite:
	finit
	ret
	.size	_npx_init_finite,.-_npx_init_finite

	.globl	_npx_clear
	.type	_npx_clear,@function
	.align	16
_npx_clear:
	fnclex
	ret
	.size	_npx_clear,.-_npx_clear

/* void npx_save(void *area) */
	.globl	_npx_save
	.type	_npx_save,@function
	.align	16
_npx_save:
	fxsave	(%rdi)
	ret
	.size	_npx_save,.-_npx_save

/* void npx_restore(void *area) */
	.globl	_npx_restore
	.type	_npx_restore,@function
	.align	16
_npx_restore:
	fxrstor	(%rdi)
	ret
	.size	_npx_restore,.-_npx_restore

/* unsigned short npx_get_control(void) */
	.globl	_npx_get_control
	.type	_npx_get_control,@function
	.align	16
_npx_get_control:
	subq	$4, %rsp
	fnstcw	(%rsp)
	movzwl	(%rsp), %eax
	addq	$4, %rsp
	ret
	.size	_npx_get_control,.-_npx_get_control

/* unsigned short npx_get_status(void) */
	.globl	_npx_get_status
	.type	_npx_get_status,@function
	.align	16
_npx_get_status:
	subq	$4, %rsp
	fnstsw	(%rsp)
	movzwl	(%rsp), %eax
	addq	$4, %rsp
	ret
	.size	_npx_get_status,.-_npx_get_status

/* void npx_set_control(unsigned short) */
	.globl	_npx_set_control
	.type	_npx_set_control,@function
	.align	16
_npx_set_control:
	subq	$4, %rsp
	movw	%di, (%rsp)
	fldcw	(%rsp)
	addq	$4, %rsp
	ret
	.size	_npx_set_control,.-_npx_set_control
/* ---- generic-code hooks (asmble.md: assembly stays under arch/) -------- */
	.text
	.globl	_cpu_relax
	.align	4
_cpu_relax:
	pause
	ret

	.globl	_cpu_wbinvd
	.align	4
_cpu_wbinvd:
	wbinvd
	ret

	.globl	_cpu_save_flags_cli
	.align	4
_cpu_save_flags_cli:
	pushfq
	popq	%rax
	cli
	ret

	.globl	_cpu_restore_flags
	.align	4
_cpu_restore_flags:
	pushq	%rdi
	popfq
	ret

	.section	.note.GNU-stack,"",@progbits
