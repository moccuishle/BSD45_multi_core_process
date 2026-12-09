/*
 * locore.s - ARM (AArch32) kernel entry point for QEMU virt (32-bit).
 *
 * S528: the loader starts the CPU with the MMU off and PC set to the
 * physical entry address (0x40100000, see boot/arm/kernel.ld).  This stub
 * therefore
 *   1. works out the VA-PA delta with PC-relative instructions,
 *   2. clears BSS through its physical addresses,
 *   3. builds a 1MB-granularity L1 table for the 32MB kernel window at
 *      0xC0000000 and identity-maps the PL011 at 0x09000000,
 *   4. enables the MMU and jumps to the virtual address of `1f',
 *   5. sets up the stack and calls the C main.
 *
 * 中文：S528 起，装载器在 MMU 关闭时把 PC 设到物理入口（0x40100000）。本段
 * 用 PC 相对指令算出 VA-PA 差值，按物理地址清 BSS，建立 0xC0000000 处 32MB
 * 内核窗口的 1MB 段表和 PL011 的恒等映射，打开 MMU 后跳到虚拟地址，再建栈
 * 调用 C 语言 main。符号带下划线是因为 C 侧用 -fleading-underscore 编译。
 */
#define PL011_PHYS	0x09000000

	.text
	.align	2

	.globl	start
	.type	start,%function
start:
	/* mask interrupts, stay in SVC mode */
	cpsid	iaf

	/* r9 = VA(start) - PA(start) */
	adr	r8, start
	ldr	r9, =start
	sub	r9, r9, r8

	/* clear BSS using physical addresses */
	ldr	r0, =__bss_start
	sub	r0, r0, r9
	ldr	r1, =__bss_end
	sub	r1, r1, r9
	mov	r2, #0
1:	cmp	r0, r1
	strlo	r2, [r0], #4
	blo	1b

	/* r10 = physical address of the L1 table */
	ldr	r10, =_l1table
	sub	r10, r10, r9

	/* map 32MB at 0xC0000000 -> PA 0x40000000, sections, AP=11, write-back */
	ldr	r4, =0x40000000
	ldr	r3, =0x0C0E
	orr	r4, r4, r3
	mov	r5, #0xC00			/* 0xC0000000 >> 20 */
2:	str	r4, [r10, r5, lsl #2]
	add	r4, r4, #0x00100000
	add	r5, r5, #1
	cmp	r5, #0xC20			/* 32MB */
	bne	2b

	/* identity-map the kernel's physical 32MB as well: the CPU keeps fetching
	 * at the physical PC for a few instructions after the MMU is switched on,
	 * and those fetches must translate until we branch to the virtual address.
	 * 中文：同时恒等映射内核的物理 32MB。打开 MMU 后的头几条指令仍在物理 PC
	 * 上取指，必须能翻译成功，直到跳转到虚拟地址为止。
	 */
	ldr	r4, =0x40000000
	ldr	r3, =0x0C0E
	orr	r4, r4, r3
	mov	r5, #0x400			/* 0x40000000 >> 20 */
5:	str	r4, [r10, r5, lsl #2]
	add	r4, r4, #0x00100000
	add	r5, r5, #1
	cmp	r5, #0x420			/* 32MB */
	bne	5b

	/* identity-map the PL011 (device memory) */
	ldr	r4, =PL011_PHYS
	ldr	r3, =0x0C06
	orr	r4, r4, r3
	mov	r5, #0x090
	str	r4, [r10, r5, lsl #2]

	/* identity-map the GIC (distributor 0x08000000, CPU interface
	 * 0x08010000): one 1MB device section covers both.
	 * 中文：恒等映射 GIC（分发器 0x08000000、CPU 接口 0x08010000），
	 * 一个 1MB 设备段即可覆盖两者。
	 */
	ldr	r4, =0x08000000
	ldr	r3, =0x0C06
	orr	r4, r4, r3
	mov	r5, #0x080
	str	r4, [r10, r5, lsl #2]

	/* drop stale TLB and I-cache lines left by the boot loader */
	mov	r0, #0
	mcr	p15, 0, r0, c8, c7, 0		/* TLBIALL */
	mcr	p15, 0, r0, c7, c5, 0		/* ICIALLU */
	dsb
	isb

	/* TTBR0 = table, TTBCR = 0, DACR = client for all domains */
	mcr	p15, 0, r10, c2, c0, 0
	mov	r0, #0
	mcr	p15, 0, r0, c2, c0, 2
	ldr	r0, =0x55555555
	mcr	p15, 0, r0, c3, c0, 0

	/* enable MMU */
	mrc	p15, 0, r0, c1, c0, 0
	orr	r0, r0, #0x1
	mcr	p15, 0, r0, c1, c0, 0
	isb

	/* continue at the virtual address */
	ldr	r0, =3f
	bx	r0
3:
	/* install the exception vector table; VBAR takes a virtual address and
	 * the MMU is already on by now.
	 * 中文：安装异常向量表。VBAR 需要虚拟地址，此时 MMU 已经打开。
	 */
	ldr	r0, =_arm_vectors
	mcr	p15, 0, r0, c12, c0, 0		/* VBAR = &_arm_vectors */
	isb
	/* kernel stack (8-byte aligned for AAPCS); the stack grows down, so
	 * start at the *top* of tmpstk - using the base symbol would run the
	 * stack straight through the L1 table and BSS below it.
	 * 中文：栈向下生长，必须从 tmpstk 的**顶端**开始；用基地址会让栈直接
	 * 穿过下面的 L1 页表和 BSS。
	 */
	ldr	sp, =tmpstk_top
	bic	sp, sp, #7
	/* console + page size before main(), as the MIPS port does; without
	 * cninit() the early printf has no cn_tab and prints nothing.
	 * 中文：与 MIPS 端口一致，先建立控制台与页大小，否则早期 printf 没有
	 * cn_tab，什么都不会输出。
	 */
	bl	_cninit
	bl	_vm_set_page_size
	/* main(firstaddr): page-rounded _end plus 7 bootstrap pages, physical.
	 * Do not use r9 here: the C calls above are free to clobber it (r9 is
	 * caller-saved), and a garbage delta made firstaddr wrap, so the bump
	 * allocator started past mem_phys_limit and panicked on its first page.
	 * 这里不能用 r9：上面的 C 调用可以自由破坏调用者保存寄存器；差值变成
	 * 垃圾会让 firstaddr 回绕，bump 分配器起点越过 mem_phys_limit，取第一页
	 * 就 panic。
	 */
	ldr	r0, =_end
	ldr	r1, =0x80000000
	sub	r0, r0, r1
	ldr	r1, =0x7fff
	add	r0, r0, r1
	ldr	r1, =0xfffff000
	and	r0, r0, r1
	bl	_main
4:	b	4b
	.size	start, .-start

	.bss
	.align	14
	.globl	_l1table
_l1table:
	.space	16384

	.align	3
	.globl	tmpstk
tmpstk:	.space	16384
tmpstk_top:
	.section	.note.GNU-stack,"",%progbits
