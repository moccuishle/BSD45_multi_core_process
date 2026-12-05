/*
 * stage1.s - first-stage loader for BSD45-ELF-arm (AArch32).
 *
 * Unlike x86 there is no BIOS here: a boot ROM / U-Boot has already put a
 * single flat "boot blob" in RAM and jumped to its first byte.  The blob is
 *
 *   +0x0000  this loader            (padded to 32 KiB)
 *   +0x8000  stage 2 (ELF32 loader) (4 KiB)
 *   +0x8000+aligned  the ELF32 kernel
 *
 * and the manifest below records where each part starts and how long the
 * kernel is, so the builder can append them in any order.
 *
 * Entry contract (U-Boot `go 0x40008000`): r0 = 0, r1 = machine id,
 * r2 = ATAGS or DTB pointer.  We keep r1/r2 and hand them to stage 2.
 *
 * What this loader does, mirroring the i386 stage 1:
 *   1. mask IRQ/FIQ, install a stack for every CPU mode
 *   2. bring the MMU and caches to a known-off state
 *   3. print a banner on the PL011 UART
 *   4. copy stage 2 to 0x40090000 and the kernel to 0x41000000
 *   5. branch to stage 2 with r0 = staged kernel, r1 = bytes,
 *      r2 = machine id, r3 = ATAGS/DTB
 *
 * 中文：ARM 没有 BIOS。引导 ROM / U-Boot 把一整块扁平 boot blob 放进 RAM 并从
 * 首字节跳入；blob 布局见上表，manifest 记录各段偏移与内核长度。入口约定是
 * U-Boot 的 `go 0x40008000`：r0=0、r1=machine id、r2=ATAGS/DTB。本段保存
 * r1/r2、给各 CPU 模式装栈、关 MMU/缓存、在 PL011 串口打印横幅，然后把
 * stage2 搬到 0x40090000、内核搬到 0x41000000，再带参数跳进 stage2。
 */

	.syntax	unified
	.arch	armv7-a
	.arm
	.text
	.globl	_start

#define	BOOT_BASE	0x40008000	/* where the blob is loaded */
#define	STAGE2_ADDR	0x40090000	/* stage 2 runs here */
#define	STAGE2_SIZE	0x00001000	/* 4 KiB, one page */
#define	KERNEL_STAGE	0x41000000	/* kernel is copied here */
#define	UART_BASE	0x09000000	/* QEMU virt PL011 */

_start:
	cpsid	iaf			/* mask IRQ and FIQ, stay in SVC */

	/* keep the firmware hand-off registers before anything clobbers them */
	ldr	r4, =machine_id
	str	r1, [r4]
	ldr	r4, =dtb_ptr
	str	r2, [r4]

	/* one stack per mode: an exception must never land on the SVC stack */
	msr	cpsr_c, #0xD2		/* IRQ */
	ldr	sp, =irq_stack
	msr	cpsr_c, #0xD1		/* FIQ */
	ldr	sp, =fiq_stack
	msr	cpsr_c, #0xD7		/* ABT */
	ldr	sp, =abt_stack
	msr	cpsr_c, #0xDB		/* UND */
	ldr	sp, =und_stack
	msr	cpsr_c, #0xD3		/* back to SVC */
	ldr	sp, =svc_stack

	/* MMU, D-cache and I-cache off: the blob is linked for flat phys */
	mrc	p15, 0, r4, c1, c0, 0
	bic	r4, r4, #0x0001		/* M  */
	bic	r4, r4, #0x0004		/* D  */
	bic	r4, r4, #0x1000		/* I  */
	mcr	p15, 0, r4, c1, c0, 0
	isb

	bl	uart_init
	ldr	r0, =msg_hello
	bl	puts

	/* ---- stage 2 -> 0x40090000 ------------------------------------- */
	ldr	r4, =manifest
	ldr	r5, [r4, #4]		/* stage 2 offset inside the blob */
	ldr	r6, =BOOT_BASE
	add	r5, r5, r6		/* source address */
	ldr	r7, =STAGE2_ADDR
	ldr	r8, =STAGE2_SIZE
	bl	memcpy
	ldr	r0, =msg_stage2
	bl	puts

	/* ---- kernel -> 0x41000000 -------------------------------------- */
	ldr	r4, =manifest
	ldr	r5, [r4, #8]		/* kernel offset inside the blob */
	ldr	r6, =BOOT_BASE
	add	r5, r5, r6
	ldr	r7, =KERNEL_STAGE
	ldr	r8, [r4, #12]		/* kernel bytes */
	bl	memcpy
	ldr	r0, =msg_loaded
	bl	puts

	/* ---- hand over to stage 2 -------------------------------------- */
	ldr	r0, =KERNEL_STAGE
	ldr	r1, =manifest
	ldr	r1, [r1, #12]
	ldr	r2, =machine_id
	ldr	r2, [r2]
	ldr	r3, =dtb_ptr
	ldr	r3, [r3]
	ldr	r4, =STAGE2_ADDR
	bx	r4

/*
 * memcpy - r5 = src, r7 = dst, r8 = bytes.  Byte-wise, so callers do not
 * have to round lengths up.  Does not honour overlap: every destination
 * here is strictly above its source.
 */
memcpy:
	cmp	r8, #0
	bxeq	lr
1:	ldrb	r9, [r5], #1
	strb	r9, [r7], #1
	subs	r8, r8, #1
	bhi	1b
	bx	lr

/* PL011: 115200 8N1, FIFO on.  Assumes a 24 MHz reference clock. */
uart_init:
	ldr	r0, =UART_BASE
	mov	r1, #0
	str	r1, [r0, #0x30]		/* CR    = 0 */
	mov	r1, #13
	str	r1, [r0, #0x24]		/* IBRD  = 13 */
	mov	r1, #1
	str	r1, [r0, #0x28]		/* FBRD  = 1 */
	mov	r1, #0x70
	str	r1, [r0, #0x2C]		/* LCR_H = 8n1, FIFO */
	mov	r1, #0x301
	str	r1, [r0, #0x30]		/* CR    = UARTEN|TXE|RXE */
	isb
	bx	lr

/* puts - r0 = NUL-terminated string.  Clobbers r1-r4. */
puts:
	mov	r1, r0
	ldr	r2, =UART_BASE
1:	ldrb	r3, [r1], #1
	cmp	r3, #0
	beq	3f
2:	ldr	r4, [r2, #0x18]		/* FR */
	tst	r4, #0x20		/* TXFF: FIFO full */
	bne	2b
	str	r3, [r2, #0x00]		/* DR */
	b	1b
3:	bx	lr

	.align	3
manifest:
	.word	0x464D4442		/* "BDMF" */
	.word	0			/* stage 2 offset (patched: 0x8000) */
	.word	0			/* kernel offset (patched) */
	.word	0			/* kernel bytes (patched) */

machine_id:	.word	0
dtb_ptr:	.word	0

msg_hello:	.asciz	"BSD45-ELF-arm boot\r\n"
msg_stage2:	.asciz	"stage2 relocated\r\n"
msg_loaded:	.asciz	"kernel staged, entering stage2\r\n"

	.bss
	.align	3
svc_stack:	.space	4096
irq_stack:	.space	4096
fiq_stack:	.space	4096
abt_stack:	.space	4096
und_stack:	.space	4096

	.section	.note.GNU-stack,"",%progbits
