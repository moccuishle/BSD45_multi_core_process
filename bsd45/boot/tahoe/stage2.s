/*
 * stage2.s - ELF32 loader for BSD45-ELF-tahoe, linked at 0x9000.
 *
 * Stage 1 hands over with %r0 = address of the staged ELF32 kernel
 * (0x10000), %r1 = kernel byte count.
 *
 * Tahoe is little-endian, exactly like the VAX it derives from, so the ELF32
 * little-endian program header fields load with plain `movl`/`movzwl` - no
 * byte swapping.  The loader walks the program headers, copies each PT_LOAD
 * segment to p_paddr (or p_vaddr - KBOFF when p_paddr is unset), zeroes the
 * bss tail and jumps to e_entry.
 *
 * Operand order in this file follows the GNU assembler for VAX, which is
 * (source, destination) - the reverse of the DEC assembler listings the
 * 4.4BSD sources were written for.
 *
 * 中文：stage1 以 %r0=暂存内核地址、%r1=字节数交接。Tahoe 与其前身 VAX 一样是
 * 小端，所以 ELF32 小端程序头字段直接 movl/movzwl 读，无需换字节序。本文件操作数
 * 顺序遵循 GNU VAX 汇编器的 (源, 目的) 约定，与 4.4BSD 源码里的 DEC 汇编列表相反。
 */

	.text
	.globl	_start

#define	KBOFF		0x80000000	/* kernel vaddr - phys */
#define	CONSOLE_DATA	0
#define	CONSOLE_CTRL	0

_start:
	movl	$s2stack_top, %sp
	movl	$s2stack_top, %fp

	movl	%r0, %r9		/* staged kernel */
	movl	%r1, %r8		/* bytes */

	call	cinit
	movl	$msg_start, %r0
	call	cputs

	/* ---- validate the ELF32 header --------------------------------- */
	movl	(%r9), %r0		/* e_ident[0..3] */
	cmpl	$0x464C457F, %r0	/* "\177ELF", little-endian order */
	bneq	bad
	movzbl	4(%r9), %r0		/* EI_CLASS */
	cmpl	$1, %r0			/* ELFCLASS32 */
	bneq	bad

	/* ---- program headers ------------------------------------------- */
	movl	0x18(%r9), %r6		/* e_entry */
	movl	0x1C(%r9), %r10		/* e_phoff */
	addl2	%r9, %r10		/* phdr cursor */
	movzwl	0x2C(%r9), %r11		/* e_phnum */

ph_loop:
	tstl	%r11
	beql	ph_done
	cmpl	$1, (%r10)		/* p_type == PT_LOAD */
	bneq	ph_next

	movl	4(%r10), %r0		/* p_offset */
	addl2	%r9, %r0		/* source */
	movl	12(%r10), %r2		/* p_paddr */
	tstl	%r2
	bneq	1f
	movl	8(%r10), %r2		/* p_vaddr */
	movl	$KBOFF, %r1
	subl2	%r1, %r2
1:
	movl	%r2, %r7		/* keep the destination */
	movl	16(%r10), %r3		/* p_filesz */
	call	memcpy

	movl	16(%r10), %r1		/* p_filesz */
	movl	20(%r10), %r3		/* p_memsz */
	subl2	%r1, %r3		/* bss length */
	tstl	%r3
	bleq	ph_next
	movl	%r7, %r2
	addl2	%r1, %r2		/* bss start */
	movl	$0, %r0
	call	memset

ph_next:
	addl2	$32, %r10		/* sizeof(Elf32_Phdr) */
	decl	%r11
	brb	ph_loop

ph_done:
	movl	$msg_done, %r0
	call	cputs
	jmp	(%r6)

bad:
	movl	$msg_bad, %r0
	call	cputs
1:
	brb	1b

/* memcpy - %r0 = src, %r2 = dst, %r3 = bytes. */
memcpy:
	tstl	%r3
	bleq	9f
1:
	movb	(%r0)+, %r1
	movb	%r1, (%r2)+
	decl	%r3
	bgtr	1b
9:
	ret

/* memset - %r0 = byte, %r2 = dst, %r3 = bytes. */
memset:
	tstl	%r3
	bleq	9f
1:
	movb	%r0, (%r2)+
	decl	%r3
	bgtr	1b
9:
	ret

cinit:
#if CONSOLE_DATA
	movl	$CONSOLE_CTRL, %r1
	movb	$0, (%r1)
#endif
	ret

/* cputs - %r0 = NUL-terminated string; no-op without a wired console. */
cputs:
#if CONSOLE_DATA
	movl	%r0, %r6
1:
	movb	(%r6)+, %r1
	tstb	%r1
	beql	9f
2:
	movl	$CONSOLE_CTRL, %r7
	movb	(%r7), %r8
	bitb	$0x04, %r8
	beql	2b
	movl	$CONSOLE_DATA, %r7
	movb	%r1, (%r7)
	brb	1b
9:
#endif
	ret

	.align	2
msg_start:	.asciz	"S2: ELF32 staged, parsing\r\n"
msg_done:	.asciz	"S2: kernel loaded, jumping\r\n"
msg_bad:	.asciz	"S2: bad ELF32 header, halted\r\n"

	.bss
	.align	2
s2stack:	.space	8192
s2stack_top:
