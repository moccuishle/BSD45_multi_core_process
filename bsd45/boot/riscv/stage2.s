/*
 * stage2.s - ELF32 loader for BSD45-ELF-riscv, linked at 0x80300000.
 *
 * Stage 1 hands over with a0 = address of the staged ELF32 kernel
 * (0x82000000), a1 = kernel byte count and a2 = the DTB pointer.
 *
 * The kernel is linked and loaded at the same address on this port (identity
 * mapping: KBOFF is 0), so p_vaddr and the physical address coincide.  The
 * loader still prefers p_paddr when the linker fills it in, copies each
 * PT_LOAD segment, zeroes the bss tail, then jumps to e_entry with paging
 * still off - the state the kernel's locore.s expects.
 *
 * 中文：stage1 以 a0=暂存内核地址、a1=字节数、a2=DTB 交接。本端口的 KBOFF 为 0，
 * 内核链接地址即物理地址，所以 p_vaddr 与物理地址一致。装载时仍优先用链接器
 * 填好的 p_paddr，逐段拷贝、清零 bss 尾部，然后在分页仍关闭时跳 e_entry。
 */

	.option	norvc
	.text
	.globl	_start

#define	UART_BASE	0x10000000

_start:
	move	s0, a0			/* staged kernel */
	move	s1, a1			/* bytes */
	move	s2, a2			/* DTB */

	la	sp, s2stack_top
	call	uart_init
	la	a0, msg_start
	call	puts

	/* ---- validate the ELF32 header --------------------------------- */
	lw	t0, 0(s0)
	li	t1, 0x464C457F
	bne	t0, t1, bad
	lbu	t0, 4(s0)		/* EI_CLASS */
	li	t1, 1			/* ELFCLASS32 */
	bne	t0, t1, bad

	/* ---- program headers ------------------------------------------- */
	lw	s3, 0x18(s0)		/* e_entry */
	lw	t0, 0x1C(s0)		/* e_phoff */
	add	s4, s0, t0		/* phdr cursor */
	lhu	s5, 0x2C(s0)		/* e_phnum */

ph_loop:
	beqz	s5, ph_done
	lw	t0, 0(s4)		/* p_type */
	li	t1, 1			/* PT_LOAD */
	bne	t0, t1, ph_next

	lw	a0, 4(s4)		/* p_offset */
	add	a0, a0, s0		/* source */
	lw	a1, 12(s4)		/* p_paddr */
	bnez	a1, 1f
	lw	a1, 8(s4)		/* p_vaddr (identity mapping) */
1:
	move	s6, a1			/* keep the destination */
	lw	a2, 16(s4)		/* p_filesz */
	call	memcpy

	lw	t0, 16(s4)		/* p_filesz */
	lw	a2, 20(s4)		/* p_memsz */
	sub	a2, a2, t0		/* bss length */
	beqz	a2, ph_next
	add	a1, s6, t0		/* bss start */
	li	a0, 0
	call	memset

ph_next:
	addi	s4, s4, 32		/* sizeof(Elf32_Phdr) */
	addi	s5, s5, -1
	j	ph_loop

ph_done:
	la	a0, msg_done
	call	puts
	jr	s3

bad:
	la	a0, msg_bad
	call	puts
1:
	wfi
	j	1b

/* memcpy - a0 = src, a1 = dst, a2 = bytes.  Clobbers t0 only. */
memcpy:
	beqz	a2, 9f
1:
	lbu	t0, 0(a0)
	sb	t0, 0(a1)
	addi	a0, a0, 1
	addi	a1, a1, 1
	addi	a2, a2, -1
	bnez	a2, 1b
9:
	ret

/* memset - a0 = byte, a1 = dst, a2 = bytes. */
memset:
	beqz	a2, 9f
1:
	sb	a0, 0(a1)
	addi	a1, a1, 1
	addi	a2, a2, -1
	bnez	a2, 1b
9:
	ret

/* uart_init - 115200 8N1, FIFO on, DTR/RTS asserted. */
uart_init:
	li	t0, UART_BASE
	sb	zero, 1(t0)		/* IER = 0 */
	li	t1, 0x80
	sb	t1, 3(t0)		/* LCR = DLAB */
	li	t1, 1
	sb	t1, 0(t0)
	sb	zero, 1(t0)
	li	t1, 0x03
	sb	t1, 3(t0)		/* 8N1, DLAB off */
	li	t1, 0xC7
	sb	t1, 2(t0)		/* FIFO on, clear */
	li	t1, 0x03
	sb	t1, 4(t0)		/* DTR | RTS */
	ret

/* puts - a0 = NUL-terminated string.  Clobbers t0-t2, a0. */
puts:
	li	t0, UART_BASE
1:
	lbu	t1, 0(a0)
	beqz	t1, 9f
2:
	lbu	t2, 5(t0)		/* LSR */
	andi	t2, t2, 0x20		/* THRE */
	beqz	t2, 2b
	sb	t1, 0(t0)
	addi	a0, a0, 1
	j	1b
9:
	ret

	.align	3
msg_start:	.asciz	"S2: ELF32 staged, parsing\r\n"
msg_done:	.asciz	"S2: kernel loaded, jumping\r\n"
msg_bad:	.asciz	"S2: bad ELF32 header, halted\r\n"

	.bss
	.align	3
s2stack:	.space	8192
s2stack_top:

	.section	.note.GNU-stack,"",@progbits
