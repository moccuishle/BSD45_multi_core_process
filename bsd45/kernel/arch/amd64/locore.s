/*
 * locore.s - AMD64 kernel entry point.
 *
 * Provides the `start` symbol required by ENTRY(start) in the linker script.
 * The stage-2 loader has already placed the ELF at KERNBASE and set up a
 * flat 64-bit environment; this stub sets up the kernel data segments and
 * stack, clears BSS, then calls the C main.  Symbols carry a leading
 * underscore because the C side is compiled with -fleading-underscore.
 */
	.section .text
	.globl	start
	.type	start,@function
	.align	16
start:
	/* set up kernel data segments */
	mov	$0x10, %ax
	mov	%ax, %ds
	mov	%ax, %es
	mov	%ax, %ss
	mov	%ax, %fs
	mov	%ax, %gs

	/* clear BSS */
	lea	_bss(%rip), %rdi
	lea	_ebss(%rip), %rcx
	sub	%rdi, %rcx		/* length, not the end address */
	xor	%eax, %eax
	rep stosb

	/*
	 * Kernel stack: the stack grows down, so start at the *top* of the
	 * tmpstk array.  Using the base symbol let every call overwrite .data
	 * (including saved return addresses) which surfaced as a ret to 0 and
	 * a triple fault right after the ATA probe.
	 * 中文：栈向下生长，必须从 tmpstk 的**顶端**开始；用基地址会让每次调用
	 * 覆盖 .data（含返回地址），实测表现为 ATA 探测后 ret 到 0 三重故障。
	 */
	lea	tmpstk+16384(%rip), %rsp
	cld
	/*
	 * S533: install the long-mode GDT and CPU0's TSS before any C code that
	 * might need a ring-0 stack or user selectors.  Stage 2 leaves a valid
	 * flat GDT behind, but only the kernel's own table has the DPL3
	 * descriptors at 0x23/0x2b and the TSS at 0x30.
	 * 中文：在任何可能需要 ring0 栈或用户选择子的 C 代码之前装好长模式 GDT
	 * 与 CPU0 TSS。stage2 留下的平坦 GDT 虽可用，但只有内核自己的表才有
	 * 0x23/0x2b 的 DPL3 描述符与 0x30 的 TSS。
	 */
	call	_amd64_gdt_init
	/*
	 * S533/A2: load the long-mode IDT before any C code runs.  Vectors 0..31
	 * are installed as interrupt gates and 0x80 as the user system-call
	 * gate, so a fault from here on is reported by trap() instead of
	 * escalating to a triple fault.
	 * 中文：在任何 C 代码之前装载长模式 IDT。0..31 号装成中断门、0x80 装成
	 * 用户系统调用门，因此从此刻起的故障由 trap() 报告，不再升级为三重故障。
	 */
	call	_amd64_idt_init
	/*
	 * S529: the shared console path needs cn_tab and PAGE_SIZE before any
	 * printf, exactly as the ARM/MIPS stubs do; without these the mem_plan
	 * banner in main() prints nothing and a boot failure is silent.
	 * 中文：与 ARM/MIPS 一致，在任何 printf 之前先建立控制台与页大小，
	 * 否则 main() 里的内存规划横幅不会输出，启动失败会完全静默。
	 */
	call	_cninit
	call	_vm_set_page_size
	/*
	 * main(firstaddr): SysV passes it in %rdi.  _end is a kernel VA in the
	 * -2 GiB window; subtract KBOFF to get the physical page after the
	 * image (page-rounded), which is where the bump allocator may start.
	 * 中文：SysV 用 %rdi 传参。_end 是 -2GiB 窗口里的内核 VA，减去 KBOFF
	 * 得到镜像之后的物理页（页对齐），bump 分配器从这里开始。
	 */
	lea	_end(%rip), %rdi
	sub	$0xFFFFFFFF80000000, %rdi
	add	$0x7fff, %rdi
	and	$-4096, %rdi
	call	_main
1:	hlt
	jmp	1b
	.size	start, .-start

	.section .bss
	.align	16
	.globl	tmpstk
tmpstk:	.space	16384

	.section .note.GNU-stack,"",@progbits
