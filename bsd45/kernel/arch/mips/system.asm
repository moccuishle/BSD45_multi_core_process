/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * system.asm - MIPS32 port I/O and CPU control for the HAL.
 *
 * Keeps the exact symbol names of the x86 twin so generic C links unchanged
 * (asmble.md).  MIPS has no x86 port I/O space, so the inb/outb family is
 * implemented as memory-mapped I/O.  CR3 becomes the MMU Context register;
 * TSC becomes the CP0 Count register.  Symbols carry a leading underscore
 * because the C side is compiled with -fleading-underscore.
 */
	.text
	.align	2

/* Translate a legacy x86 port number to the Malta PIIX I/O window.
 * QEMU/Linux map the PIIX I/O space at physical 0x10000000, which is
 * kseg0 0x90000000, so COM1 0x3f8 becomes 0x900003f8.  Ports >= 64K
 * already carry an address and are used as-is.
 * 中文：把 x86 端口号翻译到 Malta PIIX 的 I/O 窗口（物理 0x10000000，
 * kseg0 即 0x90000000），COM1 0x3f8 -> 0x900003f8。 */
	.macro	MIPS_IO_ADDR reg, tmp
	li	\tmp, 0x10000
	bgeu	\reg, \tmp, 9f
	lui	\tmp, 0x9000
	addu	\reg, \reg, \tmp
9:
	.endm

/* unsigned char hal_inb(int port) - MMIO byte load */
	.globl	_hal_inb
	.ent	_hal_inb
_hal_inb:
	MIPS_IO_ADDR $a0, $t0
	lbu	$v0, 0($a0)
	jr	$ra
	nop
	.end	_hal_inb
	.size	_hal_inb, .-_hal_inb

/* void hal_outb(int port, int value) - MMIO byte store */
	.globl	_hal_outb
	.ent	_hal_outb
_hal_outb:
	MIPS_IO_ADDR $a0, $t0
	sb	$a1, 0($a0)
	jr	$ra
	nop
	.end	_hal_outb
	.size	_hal_outb, .-_hal_outb

/* void hal_outw(int port, unsigned value) - MMIO halfword store */
	.globl	_hal_outw
	.ent	_hal_outw
_hal_outw:
	MIPS_IO_ADDR $a0, $t0
	sh	$a1, 0($a0)
	jr	$ra
	nop
	.end	_hal_outw
	.size	_hal_outw, .-_hal_outw

/* void hal_insw(int port, void *addr, unsigned count) - MMIO word loop */
	.globl	_hal_insw
	.ent	_hal_insw
_hal_insw:
	MIPS_IO_ADDR $a0, $t0
1:	lhu	$t0, 0($a0)
	sh	$t0, 0($a1)
	addiu	$a0, $a0, 2
	addiu	$a1, $a1, 2
	addiu	$a2, $a2, -1
	bgtz	$a2, 1b
	nop
	jr	$ra
	nop
	.end	_hal_insw
	.size	_hal_insw, .-_hal_insw

/* void hal_outsw(int port, const void *addr, unsigned count) */
	.globl	_hal_outsw
	.ent	_hal_outsw
_hal_outsw:
	MIPS_IO_ADDR $a0, $t0
1:	lhu	$t0, 0($a1)
	sh	$t0, 0($a0)
	addiu	$a1, $a1, 2
	addiu	$a2, $a2, -1
	bgtz	$a2, 1b
	nop
	jr	$ra
	nop
	.end	_hal_outsw
	.size	_hal_outsw, .-_hal_outsw

/* void cpu_load_cr3(unsigned pd) - load CP0 Context */
	.globl	_cpu_load_cr3
	.ent	_cpu_load_cr3
_cpu_load_cr3:
	mtc0	$a0, $4
	jr	$ra
	nop
	.end	_cpu_load_cr3
	.size	_cpu_load_cr3, .-_cpu_load_cr3

/* unsigned cpu_read_cr3(void) - read CP0 Context */
	.globl	_cpu_read_cr3
	.ent	_cpu_read_cr3
_cpu_read_cr3:
	mfc0	$v0, $4
	jr	$ra
	nop
	.end	_cpu_read_cr3
	.size	_cpu_read_cr3, .-_cpu_read_cr3

/* void cpu_halt(void) */
	.globl	_cpu_halt
	.ent	_cpu_halt
_cpu_halt:
1:	b	1b
	nop
	.end	_cpu_halt
	.size	_cpu_halt, .-_cpu_halt

/* void cpu_cli(void) - disable interrupts (clear CP0 Status IE) */
	.globl	_cpu_cli
	.ent	_cpu_cli
_cpu_cli:
	mfc0	$t0, $12
	li	$t1, 0xfffffffe
	and	$t0, $t0, $t1
	mtc0	$t0, $12
	jr	$ra
	nop
	.end	_cpu_cli
	.size	_cpu_cli, .-_cpu_cli

/* void cpu_sti(void) - enable interrupts */
	.globl	_cpu_sti
	.ent	_cpu_sti
_cpu_sti:
	mfc0	$t0, $12
	li	$t1, 0x00000001
	or	$t0, $t0, $t1
	mtc0	$t0, $12
	jr	$ra
	nop
	.end	_cpu_sti
	.size	_cpu_sti, .-_cpu_sti

/* void cpu_idle(void) - enable interrupts and wait */
	.globl	_cpu_idle
	.ent	_cpu_idle
_cpu_idle:
	mfc0	$t0, $12
	li	$t1, 0x00000001
	or	$t0, $t0, $t1
	mtc0	$t0, $12
	wait
	jr	$ra
	nop
	.end	_cpu_idle
	.size	_cpu_idle, .-_cpu_idle

/* unsigned cpu_read_esp(void) - stack pointer */
	.globl	_cpu_read_esp
	.ent	_cpu_read_esp
_cpu_read_esp:
	move	$v0, $sp
	jr	$ra
	nop
	.end	_cpu_read_esp
	.size	_cpu_read_esp, .-_cpu_read_esp

/* unsigned hal_rdtsc(void) - CP0 Count register */
	.globl	_hal_rdtsc
	.ent	_hal_rdtsc
_hal_rdtsc:
	mfc0	$v0, $9
	jr	$ra
	nop
	.end	_hal_rdtsc
	.size	_hal_rdtsc, .-_hal_rdtsc

/* void cpu_write_esp(unsigned) */
	.globl	_cpu_write_esp
	.ent	_cpu_write_esp
_cpu_write_esp:
	move	$sp, $a0
	jr	$ra
	nop
	.end	_cpu_write_esp
	.size	_cpu_write_esp, .-_cpu_write_esp

/* void cpu_breakpoint(void) */
	.globl	_cpu_breakpoint
	.ent	_cpu_breakpoint
_cpu_breakpoint:
	break	0
	jr	$ra
	nop
	.end	_cpu_breakpoint
	.size	_cpu_breakpoint, .-_cpu_breakpoint

/* void kgdb_return_to_user(void) - restore trap frame and eret */
	.globl	_kgdb_return_to_user
	.ent	_kgdb_return_to_user
_kgdb_return_to_user:
	addiu	$sp, $sp, 8
	eret
	.end	_kgdb_return_to_user
	.size	_kgdb_return_to_user, .-_kgdb_return_to_user

/* floating point helpers (npx.c) - MIPS FPU: no-op stubs */
	.globl	_npx_init
	.ent	_npx_init
_npx_init:
	jr	$ra
	nop
	.end	_npx_init
	.size	_npx_init, .-_npx_init

	.globl	_npx_init_finite
	.ent	_npx_init_finite
_npx_init_finite:
	jr	$ra
	nop
	.end	_npx_init_finite
	.size	_npx_init_finite, .-_npx_init_finite

	.globl	_npx_clear
	.ent	_npx_clear
_npx_clear:
	jr	$ra
	nop
	.end	_npx_clear
	.size	_npx_clear, .-_npx_clear

/* void npx_save(void *area) */
	.globl	_npx_save
	.ent	_npx_save
_npx_save:
	jr	$ra
	nop
	.end	_npx_save
	.size	_npx_save, .-_npx_save

/* void npx_restore(void *area) */
	.globl	_npx_restore
	.ent	_npx_restore
_npx_restore:
	jr	$ra
	nop
	.end	_npx_restore
	.size	_npx_restore, .-_npx_restore

/* unsigned short npx_get_control(void) */
	.globl	_npx_get_control
	.ent	_npx_get_control
_npx_get_control:
	mfc1	$v0, $f0
	jr	$ra
	nop
	.end	_npx_get_control
	.size	_npx_get_control, .-_npx_get_control

/* unsigned short npx_get_status(void) */
	.globl	_npx_get_status
	.ent	_npx_get_status
_npx_get_status:
	mfc1	$v0, $f0
	jr	$ra
	nop
	.end	_npx_get_status
	.size	_npx_get_status, .-_npx_get_status

/* void npx_set_control(unsigned short) */
	.globl	_npx_set_control
	.ent	_npx_set_control
_npx_set_control:
	mtc1	$a0, $f0
	jr	$ra
	nop
	.end	_npx_set_control
	.size	_npx_set_control, .-_npx_set_control

/* ---- generic-code hooks (asmble.md: assembly stays under arch/) -------- */
	.text
	.set	noreorder
	.globl	_cpu_relax
	.ent	_cpu_relax
_cpu_relax:
	jr	$ra
	nop
	.end	_cpu_relax

	.globl	_cpu_wbinvd
	.ent	_cpu_wbinvd
_cpu_wbinvd:
	sync
	jr	$ra
	nop
	.end	_cpu_wbinvd

	.globl	_cpu_save_flags_cli
	.ent	_cpu_save_flags_cli
_cpu_save_flags_cli:
	mfc0	$v0, $12		/* CP0 Status */
	li	$t0, 0xfffffffe
	and	$t0, $v0, $t0		/* clear IE */
	mtc0	$t0, $12
	nop
	jr	$ra
	nop
	.end	_cpu_save_flags_cli

	.globl	_cpu_restore_flags
	.ent	_cpu_restore_flags
_cpu_restore_flags:
	mtc0	$a0, $12
	nop
	jr	$ra
	nop
	.end	_cpu_restore_flags

/*
 * ---- x86-only SMP/IDT/ACPI hooks, unimplemented on MIPS32 ----------------
 *
 * arch/mips/smp.c still carries the i386 AP bring-up shape (IDT/GDT, AP
 * trampoline) and acpi.c carries i386 PTmap references.  This port runs
 * uniprocessor with the TLB off, so the hooks below are honest no-ops
 * instead of pretending to program an x86 IDT.  They exist so the generic
 * kernel links and the single-CPU boot path can run.
 * 中文：arch/mips/smp.c 仍保留 i386 的 AP 启动形状，acpi.c 仍引用 PTmap；
 * 本端口以单 CPU、TLB 关闭运行，这些 x86 钩子如实空实现，保证通用内核能链接
 * 并启动单核路径。
 */
	.text
	.set	noreorder

	.globl	_cpuid
	.ent	_cpuid
_cpuid:
	move	$v0, $zero
	jr	$ra
	nop
	.end	_cpuid

	.globl	_setidt
	.ent	_setidt
_setidt:
	jr	$ra
	nop
	.end	_setidt

	.globl	_lgdt
	.ent	_lgdt
_lgdt:
	jr	$ra
	nop
	.end	_lgdt

	.globl	_lidt
	.ent	_lidt
_lidt:
	jr	$ra
	nop
	.end	_lidt

	.globl	_smp_gdt_set_tss
	.ent	_smp_gdt_set_tss
_smp_gdt_set_tss:
	jr	$ra
	nop
	.end	_smp_gdt_set_tss

	.globl	_rtcin
	.ent	_rtcin
_rtcin:
	move	$v0, $zero
	jr	$ra
	nop
	.end	_rtcin

	.globl	_pmap_map
	.ent	_pmap_map
_pmap_map:
	jr	$ra
	nop
	.end	_pmap_map

/* ---- CP0 Count/Compare clock (arch/mips/timer.c) ------------------------ */
/*
 * void mips_timer_start(unsigned period)
 *   Compare = Count + period; Status.IM7 | Status.IE.
 * 中文：Compare = Count + period，并打开 Status.IM7 与 Status.IE。
 */
	.globl	_mips_timer_start
	.ent	_mips_timer_start
_mips_timer_start:
	mfc0	$t0, $9			/* Count */
	addu	$t0, $t0, $a0
	mtc0	$t0, $11		/* Compare */
	mfc0	$t1, $12		/* Status */
	ori	$t1, $t1, 0x8001	/* IM7 (bit 15) | IE (bit 0) */
	mtc0	$t1, $12
	nop
	jr	$ra
	nop
	.end	_mips_timer_start

/*
 * void mips_timer_next(unsigned period)
 *   Compare += period.  The write also clears Cause.IP7.
 * 中文：Compare += period；这次写入同时清掉 Cause.IP7。
 */
	.globl	_mips_timer_next
	.ent	_mips_timer_next
_mips_timer_next:
	mfc0	$t0, $11
	addu	$t0, $t0, $a0
	mtc0	$t0, $11
	nop
	jr	$ra
	nop
	.end	_mips_timer_next

/* ---- TLB introspection (arch/mips/ctx.c) -------------------------------- */
/*
 * void mips_tlb_read(unsigned idx, unsigned *hi, unsigned *lo0, unsigned *lo1)
 *   Read one TLB entry without disturbing Random.
 * 中文：读取一个 TLB 表项，不影响 Random。
 */
	.globl	_mips_tlb_read
	.ent	_mips_tlb_read
_mips_tlb_read:
	mtc0	$a0, $0			/* Index */
	nop
	tlbr
	nop
	mfc0	$t0, $10		/* EntryHi */
	sw	$t0, 0($a1)
	mfc0	$t0, $2			/* EntryLo0 */
	sw	$t0, 0($a2)
	mfc0	$t0, $3			/* EntryLo1 */
	sw	$t0, 0($a3)
	jr	$ra
	nop
	.end	_mips_tlb_read

/*
 * int mips_tlb_probe(unsigned va)
 *   -1 if the address is not in the TLB, else the frame number of the even
 *   page (EntryLo0.PFN).  ASID is preserved by the caller's EntryHi write.
 * 中文：地址不在 TLB 中返回 -1，否则返回偶页的物理帧号（EntryLo0.PFN）。
 */
	.globl	_mips_tlb_probe
	.ent	_mips_tlb_probe
_mips_tlb_probe:
	mtc0	$a0, $10		/* EntryHi */
	nop
	tlbp
	nop
	mfc0	$t0, $0			/* Index */
	bltz	$t0, 1f
	nop
	tlbr
	nop
	mfc0	$v0, $2			/* EntryLo0 */
	srl	$v0, $v0, 6
	sll	$v0, $v0, 12		/* keep the low 20 PFN bits: andi */
	srl	$v0, $v0, 12		/* only takes a 16-bit immediate */
	jr	$ra
	nop
1:	li	$v0, -1
	jr	$ra
	nop
	.end	_mips_tlb_probe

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

