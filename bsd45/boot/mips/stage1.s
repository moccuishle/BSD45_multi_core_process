/*
 * stage1.s - first-stage loader for BSD45-ELF-mips (MIPS32, kseg0).
 *
 * Firmware (YAMON / PMON / U-Boot) drops the flat boot blob at 0x80010000 in
 * kseg0 and jumps to its first byte:
 *
 *   +0x0000  this loader            (padded to 32 KiB)
 *   +0x8000  stage 2 (ELF32 loader) (4 KiB)
 *   +0x8000+aligned  the ELF32 kernel
 *
 * The manifest records the two offsets and the kernel length.
 *
 * What this loader does, mirroring the i386 stage 1:
 *   1. mask CP0 interrupts, clear EXL, set up the stack
 *   2. print a banner on the 16550 UART
 *   3. copy stage 2 to 0x80080000 and the kernel to 0x82000000
 *   4. jump to stage 2 with a0 = staged kernel, a1 = bytes, a2 = firmware arg
 *
 * 中文：固件（YAMON/PMON/U-Boot）把扁平 boot blob 放到 kseg0 的 0x80010000 并跳入，
 * 布局见上表。本段关 CP0 中断、清 EXL、建栈、在 16550 串口打印横幅，然后把
 * stage2 搬到 0x80080000、内核搬到 0x82000000，带参数跳进 stage2。
 * 全文件 .set noreorder，所有分支后显式填 nop 延迟槽。
 */

	.set	noreorder
	.set	noat
	.text
	.globl	_start
	.ent	_start

#define	BOOT_BASE	0x80010000
#define	STAGE2_ADDR	0x80080000
#define	STAGE2_SIZE	0x00001000
#define	KERNEL_STAGE	0x82000000
#define	UART_BASE	0xBF000900	/* Malta COM1 (16550) */

_start:
	/* CP0 Status: clear IE (bit0) and EXL (bit1), stay in kernel mode */
	mfc0	$t0, $12
	li	$t1, 0xfffffffc
	and	$t0, $t0, $t1
	mtc0	$t0, $12
	nop

	/* keep the firmware arguments (a0/a1/a2) for stage 2 */
	sw	$a0, saved_arg0
	sw	$a1, saved_arg1
	sw	$a2, saved_arg2

	la	$sp, kstack_top

	jal	uart_init
	nop

	la	$a0, msg_hello
	jal	puts
	nop

	/* ---- stage 2 -> 0x80080000 ------------------------------------- */
	la	$t0, manifest
	lw	$a0, 4($t0)		/* stage 2 offset */
	li	$t1, BOOT_BASE
	addu	$a0, $a0, $t1		/* source */
	li	$a1, STAGE2_ADDR	/* destination */
	li	$a2, STAGE2_SIZE
	jal	memcpy
	nop

	la	$a0, msg_stage2
	jal	puts
	nop

	/* ---- kernel -> 0x82000000 -------------------------------------- */
	la	$t0, manifest
	lw	$a0, 8($t0)		/* kernel offset */
	li	$t1, BOOT_BASE
	addu	$a0, $a0, $t1
	li	$a1, KERNEL_STAGE
	lw	$a2, 12($t0)		/* kernel bytes */
	jal	memcpy
	nop

	la	$a0, msg_loaded
	jal	puts
	nop

	/* ---- hand over to stage 2 -------------------------------------- */
	li	$a0, KERNEL_STAGE
	la	$t0, manifest
	lw	$a1, 12($t0)		/* bytes */
	lw	$a2, saved_arg0		/* firmware arg (hart/argc) */
	li	$t9, STAGE2_ADDR
	jalr	$t9
	nop

	/* never returns */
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

/* uart_init - 115200 8N1, FIFO on, DTR/RTS asserted. */
uart_init:
	li	$t0, UART_BASE
	sb	$zero, 1($t0)		/* IER = 0 */
	li	$t1, 0x80
	sb	$t1, 3($t0)		/* LCR = DLAB */
	li	$t1, 1
	sb	$t1, 0($t0)		/* divisor low  = 1 */
	sb	$zero, 1($t0)		/* divisor high = 0 */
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
	sb	$t0, 0($t7)		/* THR */
	addiu	$a0, $a0, 1
	b	1b
	nop
9:
	jr	$t6
	nop

	.data
	.align	3
manifest:
	.word	0x464D4442		/* "BDMF" */
	.word	0			/* stage 2 offset (patched: 0x8000) */
	.word	0			/* kernel offset (patched) */
	.word	0			/* kernel bytes (patched) */

saved_arg0:	.word	0
saved_arg1:	.word	0
saved_arg2:	.word	0

msg_hello:	.asciiz	"BSD45-ELF-mips boot\r\n"
msg_stage2:	.asciiz	"stage2 relocated\r\n"
msg_loaded:	.asciiz	"kernel staged, entering stage2\r\n"

	.bss
	.align	3
kstack:		.space	8192
kstack_top:

	.section	.note.GNU-stack,"",@progbits
