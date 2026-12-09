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
	movl	%edx, %ecx		/* count (3rd arg) before edx is reused */
	movl	%edi, %edx		/* port */
	movq	%rsi, %rdi		/* buffer */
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
	movl	%edx, %ecx		/* count (3rd arg) before edx is reused */
	movl	%edi, %edx		/* port */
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

/* ---- descriptor-table loads (S526) -------------------------------------- */
/* void lgdt(void *desc) / void lidt(void *desc) - the C side passes the 10-byte
 * pseudo-descriptor (limit:16, base:64) in rdi.  These are real instructions,
 * not stubs: smp.c loads the IDT before bringing an AP up.
 * 中文：C 侧把 10 字节伪描述符（limit:16, base:64）放在 rdi；这是真实指令，
 * 不是空桩——smp.c 在拉起 AP 前会加载 IDT。
 */
	.globl	_lgdt
	.align	4
_lgdt:
	lgdt	(%rdi)
	ret

	.globl	_lidt
	.align	4
_lidt:
	lidt	(%rdi)
	ret

/*
 * void amd64_gdt_load(void *gdtr, unsigned long tsssel)
 *
 * S533: install the long-mode GDT, reload every segment register from it and
 * load the TSS.  A far return is the only way to reload CS in 64-bit mode;
 * the data segments must be reloaded after CS because the old cached
 * descriptors belong to the stage-2 GDT.
 * 中文：装载长模式 GDT，从新表重载全部段寄存器并加载 TSS。64 位模式下只有
 * far return 能重载 CS；数据段必须在 CS 之后重载，因为此前缓存的描述符来自
 * stage2 的 GDT。
 */
	.globl	_amd64_gdt_load
	.align	16
_amd64_gdt_load:
	lgdt	(%rdi)
	pushq	$0x08			/* kernel code selector */
	leaq	1f(%rip), %rax
	pushq	%rax
	lretq
1:
	movw	$0x10, %ax		/* kernel data selector */
	movw	%ax, %ds
	movw	%ax, %es
	movw	%ax, %ss
	movw	%ax, %fs
	movw	%ax, %gs
	movl	%esi, %eax
	ltr	%ax
	ret
	.size	_amd64_gdt_load,.-_amd64_gdt_load

/*
 * void smp_gdt_set_tss(int id, struct i386tss *t)
 *
 * The i386 port installs the AP's TSS descriptor into its GDT (machdep.c).
 * S533 built a long-mode GDT, but it only carries CPU0's TSS: the static table
 * has no room for AP slots and AP bring-up is still off on this port, so the
 * call is refused honestly instead of writing past the table.
 * 中文：i386 在 machdep.c 把 AP 的 TSS 描述符装进 GDT；S533 已建立长模式
 * GDT，但静态表只含 CPU0 的 TSS，没有 AP 槽位，且本端口尚未启动 AP，故如实
 * 拒绝，避免写出表外。
 */
	.globl	_smp_gdt_set_tss
	.align	4
_smp_gdt_set_tss:
	ret

/*
 * void setidt(int idx, void *func, int typ, int dpl)
 *
 * i386 installs a gate into its IDT array (machdep.c).  The amd64 port has no
 * IDT array yet - r_idt below is an unloaded pseudo-descriptor - so there is
 * no gate table to write.  Honest no-op; interrupts stay off on this port
 * until the long-mode IDT lands.
 * 中文：i386 把门描述符写进 IDT 数组（machdep.c）；amd64 还没有 IDT 数组
 * （下面的 r_idt 只是未加载的伪描述符），没有可写的门表。如实空实现；
 * 在长模式 IDT 落地前该端口不开中断。
 */
	.globl	_setidt
	.align	4
_setidt:
	ret

/*
 * vm_offset_t pmap_map(va, pa, end, prot)
 *
 * The i386 port maps a kernel window here (arch/i386/isa/pmap.c).  The amd64
 * port has no pmap.c yet; the identity/high-half tables are not built, so a
 * window cannot be opened.  Zero is the honest answer (the callers already
 * tolerate a failed window mapping on MIPS/ARM).
 * 中文：i386 在这里建立内核窗口映射；amd64 还没有 pmap.c，恒等/高半区页表
 * 尚未建立，无法开窗。返回 0 是如实回答（MIPS/ARM 的调用方已能处理失败）。
 */
	.globl	_pmap_map
	.align	4
_pmap_map:
	xorl	%eax, %eax
	ret

/*
 * Data the generic SMP path names.  i386 gets these from locore.s.
 *
 * S533: r_gdt is now built in C (arch/amd64/ctx.c) together with the real
 * descriptors, so it is not defined here.  r_idt is still the not-yet-built
 * IDT pseudo-descriptor: all zero means "no IDT loaded", which is the truth
 * until the long-mode IDT lands.
 * 中文：i386 从 locore.s 取这些数据。S533 起 r_gdt 与真实描述符一起由 C
 * （arch/amd64/ctx.c）构建，不再在这里定义。r_idt 仍是尚未建立的 IDT 伪描述符：
 * 全零表示"未加载 IDT"，在长模式 IDT 落地前这就是事实。
 */
	.data
	.align	8
	.globl	_IdlePTD
_IdlePTD:
	.quad	0
	.globl	_r_idt
_r_idt:
	.quad	0, 0, 0
	.globl	_PTmap
_PTmap:
	.quad	0, 0, 0, 0

	.section	.note.GNU-stack,"",@progbits
