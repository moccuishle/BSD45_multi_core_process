/*
 * stage2.s - ELF32 loader for BSD45-ELF-arm, linked at 0x40090000.
 *
 * Stage 1 hands over with:
 *   r0 = address of the staged ELF32 kernel (0x41000000)
 *   r1 = kernel byte count
 *   r2 = machine id from the firmware
 *   r3 = ATAGS / DTB pointer
 *
 * This half validates the image, walks the program header table, copies each
 * PT_LOAD segment to its physical address (p_paddr, or p_vaddr - KBOFF when
 * the linker left p_paddr unset), zeroes the bss tail, then branches to
 * e_entry with the MMU still off - which is exactly the state the kernel's
 * locore.s expects.
 *
 * 中文：stage1 以 r0=暂存内核地址、r1=字节数、r2=machine id、r3=ATAGS/DTB 交接。
 * 本段校验镜像、遍历程序头、把每个 PT_LOAD 段拷到物理地址（p_paddr；若链接器
 * 未填则用 p_vaddr - KBOFF）、清零 bss 尾部，然后在 MMU 仍关闭的状态下跳到
 * e_entry —— 这正是内核 locore.s 期望的状态。
 */

	.syntax	unified
	.arch	armv7-a
	.arm
	.text
	.globl	_start

#define	KBOFF		0xC0000000	/* kernel vaddr - phys (3G/1G split) */
#define	UART_BASE	0x09000000

_start:
	cpsid	iaf
	ldr	sp, =s2_stack

	/* keep the hand-off values: r10 = staged kernel, r11 = bytes */
	mov	r10, r0
	mov	r11, r1
	ldr	r4, =handoff
	str	r2, [r4, #0]		/* machine id */
	str	r3, [r4, #4]		/* ATAGS / DTB */

	bl	uart_init
	ldr	r0, =msg_start
	bl	puts

	/* ---- validate the ELF32 header -------------------------------- */
	ldr	r4, [r10]		/* e_ident[0..3] */
	ldr	r5, =0x464C457F
	cmp	r4, r5
	bne	bad
	ldrb	r4, [r10, #4]		/* EI_CLASS */
	cmp	r4, #1			/* ELFCLASS32 */
	bne	bad

	/* ---- parse the program headers -------------------------------- */
	ldr	r6, [r10, #0x1C]	/* e_phoff */
	add	r6, r6, r10
	ldrh	r7, [r10, #0x2C]	/* e_phnum */
	ldr	r8, [r10, #0x18]	/* e_entry */
	ldr	r4, =entry_save
	str	r8, [r4]

ph_loop:
	cmp	r7, #0
	beq	ph_done
	ldr	r4, [r6, #0x00]		/* p_type */
	cmp	r4, #1			/* PT_LOAD */
	bne	ph_next

	ldr	r5, [r6, #0x04]		/* p_offset */
	add	r5, r5, r10		/* source */
	ldr	r9, [r6, #0x0C]		/* p_paddr */
	cmp	r9, #0
	bne	1f
	ldr	r9, [r6, #0x08]	/* p_vaddr */
	ldr	r3, =KBOFF
	sub	r9, r9, r3
1:
	mov	r0, r5
	mov	r1, r9
	ldr	r2, [r6, #0x10]	/* p_filesz */
	bl	memcpy

	ldr	r3, [r6, #0x10]		/* p_filesz again */
	ldr	r2, [r6, #0x14]		/* p_memsz */
	subs	r2, r2, r3
	beq	ph_next
	add	r1, r9, r3		/* bss start */
	mov	r0, #0
	bl	memset

ph_next:
	add	r6, r6, #32		/* sizeof(Elf32_Phdr) */
	sub	r7, r7, #1
	b	ph_loop

ph_done:
	ldr	r0, =msg_done
	bl	puts
	ldr	r4, =entry_save
	ldr	r4, [r4]
	mov	r0, #0			/* argc */
	mov	r1, #0			/* argv */
	bx	r4

bad:
	ldr	r0, =msg_bad
	bl	puts
1:	wfi
	b	1b

/* memcpy - r0 = src, r1 = dst, r2 = bytes.  Clobbers r3 only. */
memcpy:
	cmp	r2, #0
	bxeq	lr
1:	ldrb	r3, [r0], #1
	strb	r3, [r1], #1
	subs	r2, r2, #1
	bhi	1b
	bx	lr

/* memset - r0 = byte, r1 = dst, r2 = bytes.  Clobbers r3 only. */
memset:
	cmp	r2, #0
	bxeq	lr
1:	strb	r0, [r1], #1
	subs	r2, r2, #1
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
	tst	r4, #0x20		/* TXFF */
	bne	2b
	str	r3, [r2, #0x00]		/* DR */
	b	1b
3:	bx	lr

	.align	2
handoff:
	.word	0			/* machine id */
	.word	0			/* ATAGS / DTB */
entry_save:
	.word	0

msg_start:	.asciz	"S2: ELF32 staged, parsing\r\n"
msg_done:	.asciz	"S2: kernel loaded, jumping\r\n"
msg_bad:	.asciz	"S2: bad ELF32 header, halted\r\n"

	.bss
	.align	3
s2_stack:	.space	4096

	.section	.note.GNU-stack,"",%progbits
