/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * system.asm - tahoe CPU control and the "port I/O" compatibility surface.
 *
 * The filename is kept for ABI parity with the i386 tree: the generic kernel
 * calls hal_inb()/hal_outb()/cpu_load_cr3()/cpu_read_cr3() by those names on
 * every port.  The VAX family has no port address space and no CR3, so the
 * port-I/O entry points are documented no-ops and the address-space hooks
 * keep the root in a word that locore programs into the MMU registers.
 *
 * 中文：文件名为了与 i386 树保持 ABI 一致而保留：通用内核在每个端口上都用
 * hal_inb()/cpu_load_cr3() 这些名字。VAX 家族没有端口地址空间也没有 CR3，所以
 * 端口 I/O 写成有注释的空操作，地址空间钩子把根存在一个字里，由 locore 装进
 * MMU 寄存器。
 */

	.text

/* ---- port I/O: not present on this architecture ----------------------- */

	.globl	_hal_inb
_hal_inb:
	clrl	%r0			/* return 0 */
	rsb

	.globl	_hal_outb
_hal_outb:
	rsb

	.globl	_hal_outw
_hal_outw:
	rsb

	.globl	_hal_insw
_hal_insw:
	rsb

	.globl	_hal_outsw
_hal_outsw:
	rsb

/* ---- address space root ---------------------------------------------- */

	.globl	_cpu_load_cr3
_cpu_load_cr3:
	movl	%r0, cpu_ctx_root
	rsb

	.globl	_cpu_read_cr3
_cpu_read_cr3:
	movl	cpu_ctx_root, %r0
	rsb

/* ---- CPU control ------------------------------------------------------ */

	.globl	_cpu_halt
_cpu_halt:
	halt
	brb	_cpu_halt

	.globl	_cpu_idle
_cpu_idle:
	nop
	rsb

/*
 * Interrupt enable/disable on the VAX family goes through the processor
 * registers (SIRR), not a status flag; this port has not wired that yet, so
 * both hooks are honest no-ops instead of plausible-looking MTPR sequences.
 */
	.globl	_cpu_cli
_cpu_cli:
	rsb

	.globl	_cpu_sti
_cpu_sti:
	rsb

	.globl	_cpu_read_esp
_cpu_read_esp:
	movl	%sp, %r0
	rsb

	.globl	_cpu_write_esp
_cpu_write_esp:
	movl	%r0, %sp
	rsb

	.globl	_cpu_breakpoint
_cpu_breakpoint:
	rsb

	.globl	_kgdb_return_to_user
_kgdb_return_to_user:
	jmp	(%r0)

/* No cycle counter is exposed by this port yet. */
	.globl	_hal_rdtsc
_hal_rdtsc:
	clrl	%r0
	rsb

/* ---- FPU hooks: no FP context is saved by this port yet -------------- */

	.globl	_npx_init
_npx_init:
	rsb

	.globl	_npx_init_finite
_npx_init_finite:
	rsb

	.globl	_npx_clear
_npx_clear:
	rsb

	.globl	_npx_save
_npx_save:
	rsb

	.globl	_npx_restore
_npx_restore:
	rsb

	.globl	_npx_get_control
_npx_get_control:
	clrl	%r0
	rsb

	.globl	_npx_get_status
_npx_get_status:
	clrl	%r0
	rsb

	.globl	_npx_set_control
_npx_set_control:
	rsb

	.data
	.align	2
cpu_ctx_root:	.long	0

/* ---- generic-code hooks (asmble.md: assembly stays under arch/) -------- */
	.text
	.globl	_cpu_relax
_cpu_relax:
	nop
	rsb

	.globl	_cpu_wbinvd
_cpu_wbinvd:
	rsb

	.globl	_cpu_save_flags_cli
_cpu_save_flags_cli:
	clrl	%r0
	rsb

	.globl	_cpu_restore_flags
_cpu_restore_flags:
	rsb

	.section	.note.GNU-stack,"",@progbits
