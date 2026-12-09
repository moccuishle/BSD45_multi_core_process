/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * system.asm - ARM (AArch32) port I/O and CPU control for the HAL.
 *
 * This file keeps the exact symbol names of the x86 twin so the generic C
 * code links unchanged (asmble.md: all assembly lives under arch/).  ARM has
 * no x86 port I/O space, so the byte/halfword port accessors live in uart.c
 * (which bridges COM1 onto the PL011); hal_insw/hal_outsw remain here as
 * memory-mapped loops at the port address.  CR3 becomes TTBR0; TSC becomes
 * the 32-bit cycle counter (PMCCNTR); FPU state uses vfp save/restore.
 *
 * 中文：S528 起 hal_inb/hal_outb/hal_outw 移到 uart.c（把 COM1 桥接到 PL011），
 * 本文件保留 MMIO 方式的 hal_insw/hal_outsw。
 *
 * Symbols carry a leading underscore because the C side is compiled with
 * -fleading-underscore (tools-find.sh).
 */
	.syntax unified
	.fpu vfpv3
	.text
	.align	2

/* void hal_insw(int port, void *addr, unsigned count) - MMIO word loop */
	.global	_hal_insw
	.type	_hal_insw,%function
_hal_insw:
1:	ldr	r3, [r0]
	str	r3, [r1], #4
	subs	r2, r2, #1
	bne	1b
	bx	lr
	.size	_hal_insw, .-_hal_insw

/* void hal_outsw(int port, const void *addr, unsigned count) */
	.global	_hal_outsw
	.type	_hal_outsw,%function
_hal_outsw:
1:	ldr	r3, [r1], #4
	str	r3, [r0]
	subs	r2, r2, #1
	bne	1b
	bx	lr
	.size	_hal_outsw, .-_hal_outsw

/* void cpu_load_cr3(unsigned pd) - load TTBR0 */
	.global	_cpu_load_cr3
	.type	_cpu_load_cr3,%function
_cpu_load_cr3:
	mcr	p15, 0, r0, c2, c0, 0
	isb
	bx	lr
	.size	_cpu_load_cr3, .-_cpu_load_cr3

/* unsigned cpu_read_cr3(void) - read TTBR0 */
	.global	_cpu_read_cr3
	.type	_cpu_read_cr3,%function
_cpu_read_cr3:
	mrc	p15, 0, r0, c2, c0, 0
	bx	lr
	.size	_cpu_read_cr3, .-_cpu_read_cr3

/* void cpu_halt(void) */
	.global	_cpu_halt
	.type	_cpu_halt,%function
_cpu_halt:
	cpsid	i
1:	wfi
	b	1b
	.size	_cpu_halt, .-_cpu_halt

/* void cpu_cli(void) - disable IRQ */
	.global	_cpu_cli
	.type	_cpu_cli,%function
_cpu_cli:
	cpsid	i
	bx	lr
	.size	_cpu_cli, .-_cpu_cli

/* void cpu_sti(void) - enable IRQ */
	.global	_cpu_sti
	.type	_cpu_sti,%function
_cpu_sti:
	cpsie	i
	bx	lr
	.size	_cpu_sti, .-_cpu_sti

/* void cpu_idle(void) - enable IRQ and wait */
	.global	_cpu_idle
	.type	_cpu_idle,%function
_cpu_idle:
	cpsie	i
	wfi
	bx	lr
	.size	_cpu_idle, .-_cpu_idle

/* unsigned cpu_read_esp(void) - stack pointer */
	.global	_cpu_read_esp
	.type	_cpu_read_esp,%function
_cpu_read_esp:
	mov	r0, sp
	bx	lr
	.size	_cpu_read_esp, .-_cpu_read_esp

/* unsigned hal_rdtsc(void) - 32-bit cycle counter PMCCNTR */
	.global	_hal_rdtsc
	.type	_hal_rdtsc,%function
_hal_rdtsc:
	mrc	p15, 0, r0, c9, c13, 0
	bx	lr
	.size	_hal_rdtsc, .-_hal_rdtsc

/* void cpu_write_esp(unsigned) - set stack pointer */
	.global	_cpu_write_esp
	.type	_cpu_write_esp,%function
_cpu_write_esp:
	mov	sp, r0
	bx	lr
	.size	_cpu_write_esp, .-_cpu_write_esp

/* void cpu_breakpoint(void) - no-op: there is no debugger stub on this port.
 * A real BKPT would take the undefined vector (none installed yet) and wedge
 * the CPU, so just return.
 * 中文：本端口没有调试桩，真发 BKPT 会进未安装的异常向量而死机，故直接返回。
 */
	.global	_cpu_breakpoint
	.type	_cpu_breakpoint,%function
_cpu_breakpoint:
	bx	lr
	.size	_cpu_breakpoint, .-_cpu_breakpoint

/* void kgdb_return_to_user(void) - restore trap frame and return */
	.global	_kgdb_return_to_user
	.type	_kgdb_return_to_user,%function
_kgdb_return_to_user:
	add	sp, sp, #8
	movs	pc, lr
	.size	_kgdb_return_to_user, .-_kgdb_return_to_user

/* floating point helpers (npx.c) - ARM VFP */
	.global	_npx_init
	.type	_npx_init,%function
_npx_init:
	/* enable VFP: set CPACR cp10/cp11 full access */
	mrc	p15, 0, r0, c1, c0, 2
	orr	r0, r0, #(0xf << 20)
	mcr	p15, 0, r0, c1, c0, 2
	isb
	mov	r0, #0x40000000		/* FPEXC.EN */
	fmxr	fpexc, r0
	bx	lr
	.size	_npx_init, .-_npx_init

	.global	_npx_init_finite
	.type	_npx_init_finite,%function
_npx_init_finite:
	bx	lr
	.size	_npx_init_finite, .-_npx_init_finite

	.global	_npx_clear
	.type	_npx_clear,%function
_npx_clear:
	bx	lr
	.size	_npx_clear, .-_npx_clear

/* void npx_save(void *area) */
	.global	_npx_save
	.type	_npx_save,%function
_npx_save:
	fstmiax	r0!, {d0-d15}
	bx	lr
	.size	_npx_save, .-_npx_save

/* void npx_restore(void *area) */
	.global	_npx_restore
	.type	_npx_restore,%function
_npx_restore:
	fldmiax	r0!, {d0-d15}
	bx	lr
	.size	_npx_restore, .-_npx_restore

/* unsigned short npx_get_control(void) */
	.global	_npx_get_control
	.type	_npx_get_control,%function
_npx_get_control:
	fmrx	r0, fpscr
	bx	lr
	.size	_npx_get_control, .-_npx_get_control

/* unsigned short npx_get_status(void) */
	.global	_npx_get_status
	.type	_npx_get_status,%function
_npx_get_status:
	fmrx	r0, fpscr
	bx	lr
	.size	_npx_get_status, .-_npx_get_status

/* void npx_set_control(unsigned short) */
	.global	_npx_set_control
	.type	_npx_set_control,%function
_npx_set_control:
	fmxr	fpscr, r0
	bx	lr
	.size	_npx_set_control, .-_npx_set_control
/* ---- generic-code hooks (asmble.md: assembly stays under arch/) -------- */
	.text
	.globl	_cpu_relax
	.align	2
_cpu_relax:
	yield
	bx	lr

	.globl	_cpu_wbinvd
	.align	2
_cpu_wbinvd:
	mov	r0, #0
	mcr	p15, 0, r0, c7, c14, 0	/* D cache clean + invalidate */
	dsb
	bx	lr

	.globl	_cpu_save_flags_cli
	.align	2
_cpu_save_flags_cli:
	mrs	r0, cpsr
	orr	r1, r0, #0xc0		/* mask IRQ | FIQ */
	msr	cpsr_c, r1
	bx	lr

	.globl	_cpu_restore_flags
	.align	2
_cpu_restore_flags:
	msr	cpsr_c, r0
	bx	lr

/* ---- generic timer + GIC accessors (arch/arm/timer.c) ------------------ */
/*
 * CNTFRQ / CNTP accessors.  Keeping the CP15 accesses here leaves timer.c
 * free of inline assembly (asmble.md).
 * 中文：CNTFRQ / CNTP 访问器。把 CP15 操作留在这里，timer.c 里不写内联汇编。
 */
	.global	_arm_cntfrq
	.type	_arm_cntfrq,%function
_arm_cntfrq:
	mrc	p15, 0, r0, c14, c0, 0		/* CNTFRQ */
	bx	lr
	.size	_arm_cntfrq, .-_arm_cntfrq

/* void arm_timer_start(unsigned tval) - CNTP_TVAL = tval, CNTP_CTL = enable */
	.global	_arm_timer_start
	.type	_arm_timer_start,%function
_arm_timer_start:
	mcr	p15, 0, r0, c14, c2, 0		/* CNTP_TVAL */
	mov	r0, #1
	mcr	p15, 0, r0, c14, c2, 1		/* CNTP_CTL: ENABLE, no IMASK */
	isb
	bx	lr
	.size	_arm_timer_start, .-_arm_timer_start

/* void arm_timer_next(unsigned tval) - reload CNTP_TVAL (clears the IRQ) */	.global	_arm_timer_next
	.type	_arm_timer_next,%function
_arm_timer_next:
	mcr	p15, 0, r0, c14, c2, 0		/* CNTP_TVAL */
	isb
	bx	lr
	.size	_arm_timer_next, .-_arm_timer_next

/* void arm_gic_eoi(unsigned intid) - write GICC_EOIR (0x08010010) */
	.global	_arm_gic_eoi
	.type	_arm_gic_eoi,%function
_arm_gic_eoi:
	ldr	r1, =0x08010010
	str	r0, [r1]
	bx	lr
	.size	_arm_gic_eoi, .-_arm_gic_eoi

/* ---- x86-only symbol stubs (S526) -------------------------------------- */
/*
 * Generic code still names a handful of i386 port hooks (timer.c calls
 * setidt(), SMP code names lgdt/lidt, cpuid probes, ACPI names rtcin, the
 * VM bootstrap names pmap_map).  ARM has no IDT/GDT/CPUID/ISA RTC; keep the
 * exact symbol names (leading underscore like the rest of this file) and
 * answer honestly: no-op, or zero.
 * 中文：通用代码还引用少量 i386 端口钩子（timer.c 调 setidt，SMP 引用 lgdt/lidt，
 * cpuid 探测、ACPI 的 rtcin、VM 引导的 pmap_map）。ARM 没有 IDT/GDT/CPUID/ISA
 * RTC，保留同名符号（与本文件其余部分一样带下划线），如实返回空或 0。
 */
	.globl	_setidt
	.align	2
_setidt:
	bx	lr

	.globl	_lgdt
	.align	2
_lgdt:
	bx	lr

	.globl	_lidt
	.align	2
_lidt:
	bx	lr

	.globl	_smp_gdt_set_tss
	.align	2
_smp_gdt_set_tss:
	bx	lr

	.globl	_pmap_map
	.align	2
_pmap_map:
	bx	lr

	.globl	_cpuid
	.align	2
_cpuid:
	mov	r0, #0
	bx	lr

	.globl	_rtcin
	.align	2
_rtcin:
	mov	r0, #0
	bx	lr

	.data
	.align	4
	.globl	_IdlePTD
_IdlePTD:
	.word	0
	.globl	_r_gdt
_r_gdt:
	.word	0, 0, 0
	.globl	_r_idt
_r_idt:
	.word	0, 0, 0
	.globl	_PTmap
_PTmap:
	.word	0, 0, 0, 0

	.section	.note.GNU-stack,"",%progbits
