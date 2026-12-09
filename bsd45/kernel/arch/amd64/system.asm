/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * system.asm - AMD64 port I/O and CPU control for the HAL.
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
	/*
	 * EN: hal_address_space_activate() takes an unsigned PD address, and
	 * SysV leaves the upper 32 bits of a 32-bit argument undefined - load
	 * through the 32-bit register so the whole of CR3 is the PD, not PD
	 * plus whatever the caller left in the high half.
	 * 中文：hal_address_space_activate() 的 PD 地址是 unsigned，SysV 对 32 位
	 * 实参的高 32 位不作保证——经 32 位寄存器写入，CR3 才只含 PD，而不是 PD
	 * 再加调用方留下的高半部分。
	 */
	movl	%edi, %eax
	movq	%rax, %cr3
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
 * void amd64_sse_init(void)
 *
 * S533/A4: amd64 user code is compiled with the SSE2 baseline, so the CPU
 * must have OSFXSR/OSXMMEXCPT set or the first movapd/fxsave raises #UD.
 * The i386 build avoided SSE entirely, which is why this never mattered;
 * EM and TS are cleared and MP set so the state is usable in ring 3 too.
 * 中文：amd64 用户代码按 SSE2 基线编译，CR4 必须置 OSFXSR/OSXMMEXCPT，否则
 * 第一条 movapd/fxsave 就 #UD；i386 构建完全避开 SSE，所以以前不需要这一步。
 * CR0 还要清 EM/TS、置 MP，使 ring3 也能使用 FPU/SSE 状态。
 */
	.globl	_amd64_sse_init
	.type	_amd64_sse_init,@function
	.align	16
_amd64_sse_init:
	movq	%cr0, %rax
	andq	$-13, %rax		/* clear EM(2) and TS(3) */
	orq	$0x2, %rax		/* MP */
	movq	%rax, %cr0
	movq	%cr4, %rax
	orq	$0x600, %rax		/* OSFXSR | OSXMMEXCPT */
	movq	%rax, %cr4
	ret
	.size	_amd64_sse_init,.-_amd64_sse_init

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
 * ---- S533/A2: exception entry stubs ------------------------------------
 *
 * One stub per hardware vector 0..31.  The CPU pushes RIP/CS/RFLAGS (plus
 * RSP/SS on a ring change) and, for the ten exceptions that raise one, an
 * error code.  Each stub normalises that into struct trapframe
 * (include/machine/frame.h): a dummy error code where the CPU pushes none,
 * then the vector number, then the general registers in the struct's order.
 * 中文：0..31 每个硬件向量一个入口桩。CPU 已压入 RIP/CS/RFLAGS（跨环时还有
 * RSP/SS），其中十个异常还带错误码。桩把它整理成 struct trapframe：
 * 无错误码的补一个 0，再压向量号，然后按结构顺序压通用寄存器。
 *
 * tf_trapno carries the *hardware vector* on this port (trap.c documents the
 * choice); the i386 T_* constants are not used here.
 * 中文：本端口的 tf_trapno 存硬件向量号（trap.c 有说明），不使用 i386 的 T_*。
 */
#define	AMD64_TRAP(n)		\
	.globl	_amd64_trap##n ;\
	.align	16 ;		\
_amd64_trap##n: ;		\
	pushq	$0 ;		\
	pushq	$n ;		\
	jmp	_amd64_trap_common

#define	AMD64_TRAP_ERR(n)	\
	.globl	_amd64_trap##n ;\
	.align	16 ;		\
_amd64_trap##n: ;		\
	pushq	$n ;		\
	jmp	_amd64_trap_common

	AMD64_TRAP(0)		/* #DE divide error */
	AMD64_TRAP(1)		/* #DB debug */
	AMD64_TRAP(2)		/* NMI */
	AMD64_TRAP(3)		/* #BP breakpoint */
	AMD64_TRAP(4)		/* #OF overflow */
	AMD64_TRAP(5)		/* #BR bound range */
	AMD64_TRAP(6)		/* #UD invalid opcode */
	AMD64_TRAP(7)		/* #NM device not available */
	AMD64_TRAP_ERR(8)	/* #DF double fault */
	AMD64_TRAP(9)		/* coprocessor segment overrun */
	AMD64_TRAP_ERR(10)	/* #TS invalid TSS */
	AMD64_TRAP_ERR(11)	/* #NP segment not present */
	AMD64_TRAP_ERR(12)	/* #SS stack fault */
	AMD64_TRAP_ERR(13)	/* #GP general protection */
	AMD64_TRAP_ERR(14)	/* #PF page fault */
	AMD64_TRAP(15)		/* reserved */
	AMD64_TRAP(16)		/* #MF x87 FP error */
	AMD64_TRAP_ERR(17)	/* #AC alignment check */
	AMD64_TRAP(18)		/* #MC machine check */
	AMD64_TRAP(19)		/* #XM SIMD FP error */
	AMD64_TRAP(20)		/* #VE virtualization */
	AMD64_TRAP_ERR(21)	/* #CP control protection */
	AMD64_TRAP(22)
	AMD64_TRAP(23)
	AMD64_TRAP(24)
	AMD64_TRAP(25)
	AMD64_TRAP(26)
	AMD64_TRAP(27)
	AMD64_TRAP(28)
	AMD64_TRAP_ERR(29)	/* #VC VMM communication */
	AMD64_TRAP_ERR(30)	/* #SX security */
	AMD64_TRAP(31)

/*
 * Common tail: rsp points at [trapno][err][rip]..., i.e. at the trapframe
 * minus the general registers.  Save them, hand the frame to trap(), restore
 * and iretq.  rbx is the frame pointer across the call because the C ABI
 * preserves it - and the interrupted rbx is already safe in the frame.
 * 中文：公共尾部。保存通用寄存器后把帧交给 trap()，返回后恢复并 iretq。
 * 跨调用用 rbx 保存帧指针（C ABI 保证被调用者保存它），被打断的 rbx 已在帧里。
 */
	.globl	_amd64_trap_common
	.align	16
_amd64_trap_common:
	cld
	pushq	%rax
	pushq	%rcx
	pushq	%rdx
	pushq	%rbx
	pushq	%rbp
	pushq	%rsi
	pushq	%rdi
	pushq	%r8
	pushq	%r9
	pushq	%r10
	pushq	%r11
	pushq	%r12
	pushq	%r13
	pushq	%r14
	pushq	%r15
	movq	%rsp, %rbx		/* trapframe */
	andq	$-16, %rsp		/* C ABI: 16-byte aligned at call */
	movq	%rbx, %rdi
	call	_trap
	movq	%rbx, %rsp
	popq	%r15
	popq	%r14
	popq	%r13
	popq	%r12
	popq	%r11
	popq	%r10
	popq	%r9
	popq	%r8
	popq	%rdi
	popq	%rsi
	popq	%rbp
	popq	%rbx
	popq	%rdx
	popq	%rcx
	popq	%rax
	addq	$16, %rsp		/* trapno + error code */
	iretq

/*
 * Gate table: amd64_idt_init() (ctx.c) walks this to fill vectors 0..31.
 * 中文：门表，供 ctx.c 的 amd64_idt_init() 填 0..31 号门。
 */
	.section	.rodata
	.align	8
	.globl	_amd64_trap_table
_amd64_trap_table:
	.quad	_amd64_trap0
	.quad	_amd64_trap1
	.quad	_amd64_trap2
	.quad	_amd64_trap3
	.quad	_amd64_trap4
	.quad	_amd64_trap5
	.quad	_amd64_trap6
	.quad	_amd64_trap7
	.quad	_amd64_trap8
	.quad	_amd64_trap9
	.quad	_amd64_trap10
	.quad	_amd64_trap11
	.quad	_amd64_trap12
	.quad	_amd64_trap13
	.quad	_amd64_trap14
	.quad	_amd64_trap15
	.quad	_amd64_trap16
	.quad	_amd64_trap17
	.quad	_amd64_trap18
	.quad	_amd64_trap19
	.quad	_amd64_trap20
	.quad	_amd64_trap21
	.quad	_amd64_trap22
	.quad	_amd64_trap23
	.quad	_amd64_trap24
	.quad	_amd64_trap25
	.quad	_amd64_trap26
	.quad	_amd64_trap27
	.quad	_amd64_trap28
	.quad	_amd64_trap29
	.quad	_amd64_trap30
	.quad	_amd64_trap31
	.text

/*
 * void amd64_sidt(void *desc)
 *
 * Store the live IDTR (limit:16, base:64).  Used by the boot report so the
 * amd64 port can print what the CPU actually loaded instead of what it meant
 * to load.
 * 中文：读回当前 IDTR（limit:16, base:64）。启动自检用它打印 CPU 真正装载的
 * 表，而不是"打算装载"的表。
 */
	.globl	_amd64_sidt
	.align	4
_amd64_sidt:
	sidt	(%rdi)
	ret

/*
 * setidt() is implemented in ctx.c (C) now that the port owns a real 256-gate
 * IDT; there is no assembly stub to keep.
 * 中文：本端口已有真实的 256 门 IDT，setidt() 改为 ctx.c 的 C 实现，这里不再
 * 保留汇编空桩。
 */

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
 * S533: r_gdt and r_idt are now built in C (arch/amd64/ctx.c) together with
 * the real descriptor tables, so neither is defined here.
 * 中文：i386 从 locore.s 取这些数据。S533 起 r_gdt 与 r_idt 都和真实描述符表
 * 一起由 C（arch/amd64/ctx.c）构建，不再在这里定义。
 */
	.data
	.align	8
	.globl	_IdlePTD
_IdlePTD:
	.quad	0
	.globl	_PTmap
_PTmap:
	.quad	0, 0, 0, 0

	.section	.note.GNU-stack,"",@progbits
