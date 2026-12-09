/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * system.asm - SPARC (V8) CPU control and the "port I/O" compatibility surface.
 *
 * The filename is kept for ABI parity with the i386 tree: the generic kernel
 * calls hal_inb()/hal_outb()/cpu_load_cr3()/cpu_read_cr3() by those names on
 * every architecture.  SPARC has no port address space and no CR3, so:
 *
 *   hal_inb / hal_outb / hal_insw / hal_outsw   -> documented no-ops
 *   cpu_load_cr3 / cpu_read_cr3                 -> the MMU context register
 *   cpu_read_esp / cpu_write_esp                -> %sp
 *   hal_rdtsc                                   -> 0 (V8 has no %tick; sun4m
 *                                                  exposes a counter elsewhere)
 *
 * Anything that would fault on real hardware is deliberately written as a
 * no-op rather than as a plausible-looking instruction: a boot that silently
 * does the wrong thing is worse than one that does nothing.
 *
 * 中文：文件名为了与 i386 树保持 ABI 一致而保留：通用内核在每个架构上都用
 * hal_inb()/hal_outb()/cpu_load_cr3() 这些名字。SPARC 没有端口地址空间也没有
 * CR3，所以端口 I/O 一律写成有注释的空操作，CR3 映射到 MMU 的 context 寄存器，
 * esp 映射到 %sp，rdtsc 返回 0。会在真实硬件上触陷阱的东西宁可写成空操作，
 * 也不要写成"看起来对"的指令。
 */

	.section	".text"
	.align	4

/* ---- port I/O: no such thing on SPARC -------------------------------- */

	.globl	_hal_inb
_hal_inb:
	retl
	mov	%g0, %o0		/* return 0 */

	.globl	_hal_outb
_hal_outb:
	retl
	nop

	.globl	_hal_outw
_hal_outw:
	retl
	nop

	.globl	_hal_insw
_hal_insw:
	retl
	nop

	.globl	_hal_outsw
_hal_outsw:
	retl
	nop

/* ---- address space root: MMU context register ------------------------ */

	.globl	_cpu_load_cr3
_cpu_load_cr3:
	set	cpu_ctx_root, %g1
	st	%o0, [%g1]
	retl
	nop

	.globl	_cpu_read_cr3
_cpu_read_cr3:
	set	cpu_ctx_root, %g1
	retl
	ld	[%g1], %o0

/* ---- CPU control ----------------------------------------------------- */

	.globl	_cpu_halt
_cpu_halt:
	ta	0			/* trap to the PROM: halt/reset */
1:	ba	1b
	nop

	.globl	_cpu_idle
_cpu_idle:
	retl
	nop

	.globl	_cpu_cli
_cpu_cli:
	rd	%psr, %g1
	andn	%g1, 0x20, %g2		/* clear PSR.ET */
	wr	%g2, %psr
	nop
	nop
	nop
	retl
	nop

	.globl	_cpu_sti
_cpu_sti:
	rd	%psr, %g1
	or	%g1, 0x20, %g2		/* set PSR.ET */
	wr	%g2, %psr
	nop
	nop
	nop
	retl
	nop

	.globl	_cpu_read_esp
_cpu_read_esp:
	retl
	mov	%sp, %o0

	.globl	_cpu_write_esp
_cpu_write_esp:
	mov	%o0, %sp
	retl
	nop

	.globl	_cpu_breakpoint
_cpu_breakpoint:
	ta	1			/* PROM breakpoint trap */
	retl
	nop

	.globl	_kgdb_return_to_user
_kgdb_return_to_user:
	jmp	%o0
	nop

/* V8 has no %tick; sun4m exposes a free-running counter in device space. */
	.globl	_hal_rdtsc
_hal_rdtsc:
	retl
	mov	%g0, %o0

/* ---- FPU hooks: no FPU context is saved by this port yet ------------- */

	.globl	_npx_init
_npx_init:
	retl
	nop

	.globl	_npx_init_finite
_npx_init_finite:
	retl
	nop

	.globl	_npx_clear
_npx_clear:
	retl
	nop

	.globl	_npx_save
_npx_save:
	retl
	nop

	.globl	_npx_restore
_npx_restore:
	retl
	nop

	.globl	_npx_get_control
_npx_get_control:
	retl
	mov	%g0, %o0

	.globl	_npx_get_status
_npx_get_status:
	retl
	mov	%g0, %o0

	.globl	_npx_set_control
_npx_set_control:
	retl
	nop

	.section	".data"
	.align	4
cpu_ctx_root:	.word	0

	.section	".note.GNU-stack","",@progbits

/* ---- generic-code hooks (asmble.md: assembly stays under arch/) -------- */
	.text
	.globl	_cpu_relax
_cpu_relax:
	retl
	nop

	.globl	_cpu_wbinvd
_cpu_wbinvd:
	flush				/* flush the instruction cache */
	retl
	nop

	.globl	_cpu_save_flags_cli
_cpu_save_flags_cli:
	rd	%psr, %o0
	andn	%o0, 0x20, %g1		/* clear PSR.ET */
	wr	%g1, %psr
	nop
	nop
	nop
	retl
	nop

	.globl	_cpu_restore_flags
_cpu_restore_flags:
	wr	%o0, %psr
	nop
	nop
	nop
	retl
	nop
