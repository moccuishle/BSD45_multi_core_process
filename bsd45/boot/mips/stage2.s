/*
 * stage2.s - ELF32 loader for BSD45-ELF-mips, linked at 0x80080000.
 *
 * Stage 1 hands over with a0 = address of the staged ELF32 kernel
 * (0x82000000), a1 = kernel byte count and a2 = the firmware argument it
 * saved (hart id / argc depending on the PROM).  All three registers are
 * preserved across the jump because this loader only uses a0-a2 for calls.
 *
 * The loader validates the header, walks the program headers, copies every
 * PT_LOAD segment to its physical address (p_paddr, or p_vaddr - KBOFF when
 * the linker left p_paddr unset), zeroes the bss tail and jumps to e_entry
 * with the MMU still off - the state the kernel's locore.s expects.
 *
 * 中文：stage1 以 a0=暂存内核地址、a1=字节数、a2=固件参数交接。本段校验头、
 * 遍历程序头、把每个 PT_LOAD 段拷到物理地址（p_paddr；未填则 p_vaddr-KBOFF）、
 * 清零 bss 尾部，然后在 MMU 仍关闭时跳 e_entry。
 * 全文件 .set noreorder，分支后显式填 nop 延迟槽。
 */

	.set	noreorder
	.set	noat
	.text
	.globl	_start
	.ent	_start

#define	KBOFF		0x80000000	/* kseg0 offset: vaddr - phys */
#define	UART_BASE	0xBF000900

_start:
	/* s0 = staged kernel, s1 = bytes, s2 = firmware arg */
	move	$s0, $a0
	move	$s1, $a1
	move	$s2, $a2

	la	$sp, s2stack_top

	jal	uart_init
	nop
	la	$a0, msg_start
	jal	puts
	nop

	/* ---- validate the ELF32 header --------------------------------- */
	lw	$t0, 0($s0)
	li	$t1, 0x464C457F
	bne	$t0, $t1, bad
	nop
	lbu	$t0, 4($s0)		/* EI_CLASS */
	li	$t1, 1			/* ELFCLASS32 */
	bne	$t0, $t1, bad
	nop

	/* ---- program headers ------------------------------------------- */
	lw	$s3, 0x18($s0)		/* e_entry */
	lw	$t0, 0x1C($s0)		/* e_phoff */
	addu	$s4, $s0, $t0		/* phdr cursor */
	lhu	$s5, 0x2C($s0)		/* e_phnum */

ph_loop:
	beq	$s5, $zero, ph_done
	nop
	lw	$t0, 0($s4)		/* p_type */
	li	$t1, 1			/* PT_LOAD */
	bne	$t0, $t1, ph_next
	nop

	lw	$a0, 4($s4)		/* p_offset */
	addu	$a0, $a0, $s0		/* source */
	lw	$a1, 12($s4)		/* p_paddr */
	bne	$a1, $zero, 1f
	nop
	lw	$a1, 8($s4)		/* p_vaddr */
	li	$t2, KBOFF
	subu	$a1, $a1, $t2
1:
	move	$s6, $a1		/* keep the destination */
	lw	$a2, 16($s4)		/* p_filesz */
	jal	memcpy
	nop

	lw	$t0, 16($s4)		/* p_filesz */
	lw	$a2, 20($s4)		/* p_memsz */
	subu	$a2, $a2, $t0		/* bss length */
	beq	$a2, $zero, ph_next
	nop
	addu	$a1, $s6, $t0		/* bss start */
	move	$a0, $zero
	jal	memset
	nop

ph_next:
	addiu	$s4, $s4, 32		/* sizeof(Elf32_Phdr) */
	addiu	$s5, $s5, -1
	b	ph_loop
	nop

ph_done:
	la	$a0, msg_done
	jal	puts
	nop
	jr	$s3
	nop

bad:
	la	$a0, msg_bad
	jal	puts
	nop
1:	b	1b
	nop
	.end	_start

/* memcpy - a0 = src, a1 = dst, a2 = bytes.  Clobbers t0 only. */
memcpy:
	beq	$a2, $zero, 9f
	nop
1:
	lbu	$t0, 0($a0)
	sb	$t0, 0($a1)
	addiu	$a0, $a0, 1
	addiu	$a1, $a1, 1
	addiu	$a2, $a2, -1
	bne	$a2, $zero, 1b
	nop
9:
	jr	$ra
	nop

/* memset - a0 = byte, a1 = dst, a2 = bytes.  Clobbers nothing else. */
memset:
	beq	$a2, $zero, 9f
	nop
1:
	sb	$a0, 0($a1)
	addiu	$a1, $a1, 1
	addiu	$a2, $a2, -1
	bne	$a2, $zero, 1b
	nop
9:
	jr	$ra
	nop

/* uart_init - 115200 8N1, FIFO on, DTR/RTS asserted. */
uart_init:
	li	$t0, UART_BASE
	sb	$zero, 1($t0)		/* IER = 0 */
	li	$t1, 0x80
	sb	$t1, 3($t0)		/* LCR = DLAB */
	li	$t1, 1
	sb	$t1, 0($t0)
	sb	$zero, 1($t0)
	li	$t1, 0x03
	sb	$t1, 3($t0)		/* 8N1, DLAB off */
	li	$t1, 0xC7
	sb	$t1, 2($t0)		/* FIFO on, clear */
	li	$t1, 0x03
	sb	$t1, 4($t0)		/* DTR | RTS */
	jr	$ra
	nop

/* puts - a0 = NUL-terminated string.  Clobbers t0, t1, t6, a0. */
puts:
	move	$t6, $ra
	li	$t7, UART_BASE
1:
	lbu	$t0, 0($a0)
	beq	$t0, $zero, 9f
	nop
2:
	lbu	$t1, 5($t7)		/* LSR */
	andi	$t1, $t1, 0x20		/* THRE */
	beq	$t1, $zero, 2b
	nop
	sb	$t0, 0($t7)
	addiu	$a0, $a0, 1
	b	1b
	nop
9:
	jr	$t6
	nop

	.data
	.align	3
msg_start:	.asciiz	"S2: ELF32 staged, parsing\r\n"
msg_done:	.asciiz	"S2: kernel loaded, jumping\r\n"
msg_bad:	.asciiz	"S2: bad ELF32 header, halted\r\n"

	.bss
	.align	3
s2stack:	.space	8192
s2stack_top:

	.section	.note.GNU-stack,"",@progbits
