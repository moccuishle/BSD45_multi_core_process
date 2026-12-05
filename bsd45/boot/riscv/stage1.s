/*
 * stage1.s - first-stage loader for BSD45-ELF-riscv (RV32, S-mode).
 *
 * OpenSBI loads its payload (this flat boot blob) at 0x80200000 and enters it
 * in S-mode with a0 = hart id and a1 = DTB pointer.  The blob is laid out as
 *
 *   +0x0000  this loader            (padded to 32 KiB)
 *   +0x8000  stage 2 (ELF32 loader) (4 KiB)
 *   +0x8000+aligned  the ELF32 kernel
 *
 * and the manifest records the two offsets plus the kernel length.
 *
 * What this loader does, mirroring the i386 stage 1:
 *   1. park every hart except hart 0
 *   2. install a stack, print a banner on the 16550 UART
 *   3. copy stage 2 to 0x80300000 and the kernel to 0x82000000
 *   4. jump to stage 2 with a0 = staged kernel, a1 = bytes, a2 = DTB
 *
 * 中文：OpenSBI 把 payload（本扁平 blob）装到 0x80200000 并在 S 模式进入，
 * a0 = hart id、a1 = DTB 指针。布局见上表，manifest 记录两个偏移与内核长度。
 * 本段只让 hart 0 继续、其余 park，建栈后在 16550 串口打印横幅，再把
 * stage2 搬到 0x80300000、内核搬到 0x82000000，带参数跳进 stage2。
 */

	.option	norvc
	.text
	.globl	_start

#define	BOOT_BASE	0x80200000
#define	STAGE2_ADDR	0x80300000
#define	STAGE2_SIZE	0x00001000
#define	KERNEL_STAGE	0x82000000
#define	UART_BASE	0x10000000	/* QEMU virt 16550 */

_start:
	/* hart 0 boots, everyone else spins here until an IPI wakes them */
	bnez	a0, park

	la	sp, kstack_top
	la	t0, dtb_ptr
	sw	a1, 0(t0)		/* RV32: 32-bit DTB pointer */

	call	uart_init

	la	a0, msg_hello
	call	puts

	/* ---- stage 2 -> 0x80300000 ------------------------------------- */
	la	t0, manifest
	lw	a0, 4(t0)		/* stage 2 offset */
	li	t1, BOOT_BASE
	add	a0, a0, t1		/* source */
	li	a1, STAGE2_ADDR		/* destination */
	li	a2, STAGE2_SIZE
	call	memcpy

	la	a0, msg_stage2
	call	puts

	/* ---- kernel -> 0x82000000 -------------------------------------- */
	la	t0, manifest
	lw	a0, 8(t0)		/* kernel offset */
	li	t1, BOOT_BASE
	add	a0, a0, t1
	li	a1, KERNEL_STAGE
	lw	a2, 12(t0)		/* kernel bytes */
	call	memcpy

	la	a0, msg_loaded
	call	puts

	/* ---- hand over to stage 2 -------------------------------------- */
	li	a0, KERNEL_STAGE
	la	t0, manifest
	lw	a1, 12(t0)		/* bytes */
	la	t0, dtb_ptr
	lw	a2, 0(t0)		/* DTB */
	li	t1, STAGE2_ADDR
	jr	t1

park:
	wfi
	j	park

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

/* uart_init - 115200 8N1, FIFO on, DTR/RTS asserted. */
uart_init:
	li	t0, UART_BASE
	sb	zero, 1(t0)		/* IER = 0 */
	li	t1, 0x80
	sb	t1, 3(t0)		/* LCR = DLAB */
	li	t1, 1
	sb	t1, 0(t0)		/* divisor low  = 1 */
	sb	zero, 1(t0)		/* divisor high = 0 */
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
	sb	t1, 0(t0)		/* THR */
	addi	a0, a0, 1
	j	1b
9:
	ret

	.align	3
manifest:
	.word	0x464D4442		/* "BDMF" */
	.word	0			/* stage 2 offset (patched: 0x8000) */
	.word	0			/* kernel offset (patched) */
	.word	0			/* kernel bytes (patched) */

dtb_ptr:	.word	0

msg_hello:	.asciz	"BSD45-ELF-riscv boot\r\n"
msg_stage2:	.asciz	"stage2 relocated\r\n"
msg_loaded:	.asciz	"kernel staged, entering stage2\r\n"

	.bss
	.align	3
kstack:		.space	8192
kstack_top:

	.section	.note.GNU-stack,"",@progbits
