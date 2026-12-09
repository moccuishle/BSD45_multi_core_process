/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * system.asm - RISC-V (RV32) port I/O and CPU control for the HAL.
 *
 * Keeps the exact symbol names of the x86 twin so generic C links unchanged
 * (asmble.md).  RISC-V has no x86 port I/O space, so the inb/outb family is
 * implemented as memory-mapped I/O.  CR3 becomes SATP; TSC becomes the
 * machine-mode cycle counter (CSR cycle).  Symbols carry a leading underscore
 * because the C side is compiled with -fleading-underscore.
 */
	.text
	.align	2

/* unsigned char hal_inb(int port) - MMIO byte load */
	.globl	_hal_inb
	.type	_hal_inb,@function
_hal_inb:
	lbu	a0, 0(a0)
	ret
	.size	_hal_inb, .-_hal_inb

/* void hal_outb(int port, int value) - MMIO byte store */
	.globl	_hal_outb
	.type	_hal_outb,@function
_hal_outb:
	sb	a1, 0(a0)
	ret
	.size	_hal_outb, .-_hal_outb

/* void hal_outw(int port, unsigned value) - MMIO halfword store */
	.globl	_hal_outw
	.type	_hal_outw,@function
_hal_outw:
	sh	a1, 0(a0)
	ret
	.size	_hal_outw, .-_hal_outw

/* void hal_insw(int port, void *addr, unsigned count) - MMIO word loop */
	.globl	_hal_insw
	.type	_hal_insw,@function
_hal_insw:
1:	lw	t0, 0(a0)
	sw	t0, 0(a1)
	addi	a0, a0, 4
	addi	a1, a1, 4
	addi	a2, a2, -1
	bnez	a2, 1b
	ret
	.size	_hal_insw, .-_hal_insw

/* void hal_outsw(int port, const void *addr, unsigned count) */
	.globl	_hal_outsw
	.type	_hal_outsw,@function
_hal_outsw:
1:	lw	t0, 0(a1)
	sw	t0, 0(a0)
	addi	a1, a1, 4
	addi	a2, a2, -1
	bnez	a2, 1b
	ret
	.size	_hal_outsw, .-_hal_outsw

/* void cpu_load_cr3(unsigned pd) - load SATP, then flush stale translations */
	.globl	_cpu_load_cr3
	.type	_cpu_load_cr3,@function
_cpu_load_cr3:
	csrw	satp, a0
	sfence.vma zero, zero
	ret
	.size	_cpu_load_cr3, .-_cpu_load_cr3

/* unsigned cpu_read_cr3(void) - read SATP */
	.globl	_cpu_read_cr3
	.type	_cpu_read_cr3,@function
_cpu_read_cr3:
	csrr	a0, satp
	ret
	.size	_cpu_read_cr3, .-_cpu_read_cr3

/* void cpu_halt(void) */
	.globl	_cpu_halt
	.type	_cpu_halt,@function
_cpu_halt:
1:	wfi
	j	1b
	ret
	.size	_cpu_halt, .-_cpu_halt

/* void cpu_cli(void) - disable supervisor interrupts (SIE) */
	.globl	_cpu_cli
	.type	_cpu_cli,@function
_cpu_cli:
	csrc	sstatus, 0x00000002		/* SIE */
	ret
	.size	_cpu_cli, .-_cpu_cli

/* void cpu_sti(void) - enable supervisor interrupts */
	.globl	_cpu_sti
	.type	_cpu_sti,@function
_cpu_sti:
	csrs	sstatus, 0x00000002		/* SIE */
	ret
	.size	_cpu_sti, .-_cpu_sti

/* void cpu_idle(void) - enable interrupts and wait */
	.globl	_cpu_idle
	.type	_cpu_idle,@function
_cpu_idle:
	csrs	sstatus, 0x00000002		/* SIE */
	wfi
	ret
	.size	_cpu_idle, .-_cpu_idle

/* unsigned cpu_read_esp(void) - stack pointer */
	.globl	_cpu_read_esp
	.type	_cpu_read_esp,@function
_cpu_read_esp:
	mv	a0, sp
	ret
	.size	_cpu_read_esp, .-_cpu_read_esp

/* unsigned hal_rdtsc(void) - cycle counter (low 32 bits) */
	.globl	_hal_rdtsc
	.type	_hal_rdtsc,@function
_hal_rdtsc:
	csrr	a0, cycle
	ret
	.size	_hal_rdtsc, .-_hal_rdtsc

/* void cpu_write_esp(unsigned) */
	.globl	_cpu_write_esp
	.type	_cpu_write_esp,@function
_cpu_write_esp:
	mv	sp, a0
	ret
	.size	_cpu_write_esp, .-_cpu_write_esp

/* void cpu_breakpoint(void) */
	.globl	_cpu_breakpoint
	.type	_cpu_breakpoint,@function
_cpu_breakpoint:
	ebreak
	ret
	.size	_cpu_breakpoint, .-_cpu_breakpoint

/* void kgdb_return_to_user(void) - restore trap frame and sret */
	.globl	_kgdb_return_to_user
	.type	_kgdb_return_to_user,@function
_kgdb_return_to_user:
	addi	sp, sp, 8
	sret
	.size	_kgdb_return_to_user, .-_kgdb_return_to_user

/* floating point helpers (npx.c) - RISC-V FPU stubs */
	.globl	_npx_init
	.type	_npx_init,@function
_npx_init:
	ret
	.size	_npx_init, .-_npx_init

	.globl	_npx_init_finite
	.type	_npx_init_finite,@function
_npx_init_finite:
	ret
	.size	_npx_init_finite, .-_npx_init_finite

	.globl	_npx_clear
	.type	_npx_clear,@function
_npx_clear:
	ret
	.size	_npx_clear, .-_npx_clear

/* void npx_save(void *area) */
	.globl	_npx_save
	.type	_npx_save,@function
_npx_save:
	ret
	.size	_npx_save, .-_npx_save

/* void npx_restore(void *area) */
	.globl	_npx_restore
	.type	_npx_restore,@function
_npx_restore:
	ret
	.size	_npx_restore, .-_npx_restore

/* unsigned short npx_get_control(void) */
	.globl	_npx_get_control
	.type	_npx_get_control,@function
_npx_get_control:
	csrr	a0, 0x003
	ret
	.size	_npx_get_control, .-_npx_get_control

/* unsigned short npx_get_status(void) */
	.globl	_npx_get_status
	.type	_npx_get_status,@function
_npx_get_status:
	csrr	a0, 0x003
	ret
	.size	_npx_get_status, .-_npx_get_status

/* void npx_set_control(unsigned short) */
	.globl	_npx_set_control
	.type	_npx_set_control,@function
_npx_set_control:
	csrw	0x003, a0
	ret
	.size	_npx_set_control, .-_npx_set_control
/* ---- generic-code hooks (asmble.md: assembly stays under arch/) -------- */
	.text
	.globl	_cpu_relax
	.align	2
_cpu_relax:
	nop
	ret

	.globl	_cpu_wbinvd
	.align	2
_cpu_wbinvd:
	fence.i
	ret

	.globl	_cpu_save_flags_cli
	.align	2
_cpu_save_flags_cli:
	csrrci	a0, sstatus, 2		/* old sstatus in a0, clear SIE */
	ret

	.globl	_cpu_restore_flags
	.align	2
_cpu_restore_flags:
	csrw	sstatus, a0
	ret

	.section	.note.GNU-stack,"",@progbits
