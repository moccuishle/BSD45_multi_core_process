/*
 * stage2.s - 64-bit ELF64 loader for BSD45-ELF-amd64, linked at 0x90000.
 *
 * Stage 1 has already left us in IA-32e long mode with a flat GDT, a 4-level
 * page table that identity-maps the low 1 GiB and aliases it at
 * 0xFFFFFFFF80000000, and the ELF64 kernel staged at 0x10000.  This half
 * parses that image, copies every PT_LOAD segment to its physical address,
 * zeroes the tail of each segment (bss), and jumps to e_entry - which is the
 * kernel's linked virtual address, reachable through the high-half alias.
 *
 * Position independence: this file is assembled once and loaded at 0x90000
 * (ISO path) or 0x8000 (MBR path), so every reference to its own data uses
 * RIP-relative addressing.  Only the fixed addresses below are absolute.
 * 中文：stage1 已把 CPU 置于 IA-32e 长模式，页表恒等映射低 1GiB 并在
 * 0xFFFFFFFF80000000 处别名，ELF64 内核暂存在 0x10000。本段解析镜像、
 * 按 p_paddr 拷贝每个 PT_LOAD 段、清零 bss 尾部，然后跳到 e_entry。
 * 本文件只汇编一次，却在 ISO 路径装到 0x90000、MBR 路径装到 0x8000，
 * 所以访问自身数据一律用 RIP 相对寻址。
 */

	.code64
	.text
	.globl	_start64

#define	KERNEL_STAGE	0x10000		/* staged copy from stage 1 */
#define	SNAP		0x600000	/* ELF header snapshot (above 1 MiB) */
#define	KBOFF		0xFFFFFFFF80000000	/* kernel vaddr - phys */

_start64:
	cli
	movw	$0x10, %ax
	movw	%ax, %ds
	movw	%ax, %es
	movw	%ax, %ss
	movw	%ax, %fs
	movw	%ax, %gs
	movl	$0x9F000, %esp

	movb	$0x34, %al
	outb	%al, $0xE9

	/* early COM1 init: VMware has no 0xE9 debugcon, only a 16550 */
	movw	$0x3F9, %dx
	xorl	%eax, %eax
	outb	%al, %dx		/* IER = 0 */
	movw	$0x3FB, %dx
	movb	$0x80, %al
	outb	%al, %dx		/* LCR = DLAB */
	movw	$0x3F8, %dx
	movb	$0x01, %al
	outb	%al, %dx		/* divisor low = 1 (115200) */
	movw	$0x3F9, %dx
	xorl	%eax, %eax
	outb	%al, %dx
	movw	$0x3FB, %dx
	movb	$0x03, %al
	outb	%al, %dx		/* 8N1, DLAB off */
	movw	$0x3FA, %dx
	movb	$0xC7, %al
	outb	%al, %dx		/* FIFO on, clear */
	movw	$0x3FC, %dx
	movb	$0x03, %al
	outb	%al, %dx		/* DTR | RTS */

	lea	s2msg(%rip), %rsi
	call	sputs

	/*
	 * Snapshot the ELF header before copying: the staged copy at 0x10000
	 * is overwritten while segments are relocated, and the program header
	 * table usually sits inside the first PT_LOAD.
	 */
	movl	$KERNEL_STAGE, %esi
	movl	$SNAP, %edi
	movl	$1024, %ecx
	cld
	rep	movsb

	movb	$0x61, %al
	outb	%al, $0xE9

	movl	$SNAP, %ebx
	cmpl	$0x464C457F, (%rbx)	/* \x7f E L F */
	jne	bad
	cmpb	$2, 4(%rbx)		/* EI_CLASS = ELFCLASS64 */
	jne	bad

	movq	0x20(%rbx), %rax	/* e_phoff */
	addq	%rbx, %rax
	movq	%rax, %r12		/* phdr cursor */
	movzwl	0x38(%rbx), %r13d	/* e_phnum */
	movq	0x18(%rbx), %r14	/* e_entry (linked vaddr) */

ph_loop:
	testq	%r13, %r13
	jz	ph_done
	cmpl	$1, 0(%r12)		/* PT_LOAD */
	jne	ph_next

	/* source = staged image + p_offset */
	movq	0x08(%r12), %rsi
	addq	$KERNEL_STAGE, %rsi

	/* destination = p_paddr, or p_vaddr - KBOFF when p_paddr is unset */
	movq	0x18(%r12), %rdi
	testq	%rdi, %rdi
	jnz	1f
	movq	0x10(%r12), %rdi
	movabsq	$KBOFF, %rax
	subq	%rax, %rdi
1:
	movq	%rdi, %r15		/* bss starts at dest + filesz */

	movq	0x20(%r12), %rcx	/* p_filesz */
	cld
	rep	movsb

	movq	0x28(%r12), %rcx	/* p_memsz */
	subq	0x20(%r12), %rcx	/* - p_filesz = bss length */
	jbe	ph_next
	movq	%r15, %rdi
	addq	0x20(%r12), %rdi
	xorl	%eax, %eax
	cld
	rep	stosb

ph_next:
	addq	$56, %r12		/* sizeof(Elf64_Phdr) */
	decq	%r13
	jmp	ph_loop
ph_done:

	movb	$0x35, %al
	outb	%al, $0xE9
	lea	s2done(%rip), %rsi
	call	sputs

	/* "ELF kernel loaded" on the VGA text buffer, same as the i386 chain */
	movl	$0xB8000, %edi
	movl	$0x07420742, %eax
	movl	%eax, (%rdi)

	movl	$0x9F000, %esp
	jmp	*%r14

bad:
	movb	$0x45, %al
	outb	%al, $0xE9
	lea	s2bad(%rip), %rsi
	call	sputs
	movl	$0xB8000, %edi
	movl	$0x0C420C42, %eax
	movl	%eax, (%rdi)
	cli
1:	hlt
	jmp	1b

/*
 * sputs - polled COM1 output of the NUL-terminated string at %rsi.
 * Clobbers %rax, %rdx and %rsi only.
 */
sputs:
	movw	$0x3F8, %dx
1:	movb	(%rsi), %al
	testb	%al, %al
	jz	2f
	outb	%al, %dx
	incq	%rsi
	jmp	1b
2:	ret

	/* all strings live in .text: the build keeps only that section */
s2msg:	.asciz	"S2: long mode, ELF64 staged\r\n"
s2done:	.asciz	"S2: ELF64 loaded, jumping to kernel\r\n"
s2bad:	.asciz	"S2: bad ELF64 magic/class, halted\r\n"
