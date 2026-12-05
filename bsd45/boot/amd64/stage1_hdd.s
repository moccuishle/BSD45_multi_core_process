/*
 * stage1_hdd.s - MBR / hard-disk boot sector for an installed BSD45 amd64
 * system.
 *
 * This is the disk counterpart of stage1.s (which boots the live ISO).  It is
 * embedded as a byte array in the kernel by the build scripts and written to
 * LBA 0 of the target disk by the `install` command.
 *
 * Runs in 16-bit real mode at 0x7C00 with DL = BIOS boot drive (0x80).  Uses
 * INT 13h AH=42h (LBA extended read, 512-byte sectors) to load:
 *   - the raw ELF64 kernel from <kernel_lba> (manifest) to 0x10000;
 *   - stage 2 (the 64-bit ELF loader) from LBA 1 to 0x8000.
 * Then enables A20, builds the page tables, and enters long mode.
 *
 * 中文：这是 stage1.s（ISO 启动）的硬盘对应版本，由构建脚本内嵌进内核，
 * 由 install 命令写到磁盘 LBA 0。实模式 0x7C00 进入，用 INT 13h AH=42h
 * 以 512 字节扇区把 ELF64 内核读进 0x10000、stage2 读进 0x8000，然后开 A20、
 * 建页表、进长模式。扇区算术是 512 字节（ISO 路径是 2048 字节）。
 */

	.code16
	.text
	.globl	_start

#define	STAGE2_ADDR	0x8000
#define	STAGE2_LBA	1
#define	STAGE2_SECTORS	8		/* 4 KiB, enough for the loader */
#define	PML4_ADDR	0x70000
#define	PDPT_LO		0x71000
#define	PD_LO		0x72000
#define	PDPT_HI		0x73000

_start:
	cli
	xorw	%ax, %ax
	movw	%ax, %ds
	movw	%ax, %es
	movw	%ax, %ss
	movw	$0x7C00, %sp
	cld
	movb	%dl, boot_drive
	movb	$0x41, %al
	outb	%al, $0xE9

	/* BIOS memory query -> 0x9000, same "MEM1" contract as stage1.s */
	movl	$0, 0x9000
	movw	$0xE801, %ax
	xorw	%bx, %bx
	int	$0x15
	jc	1f
	testw	%ax, %ax
	jnz	2f
	testw	%bx, %bx
	jnz	2f
	movw	%cx, %ax
	movw	%dx, %bx
2:
	movw	%ax, 0x9004
	movw	%bx, 0x9006
	movl	$0x4D454D31, 0x9000
1:

	movw	$msg_hello, %si
	call	puts

	movb	$0x42, %al
	outb	%al, $0xE9
	movw	$msg_load, %si
	call	puts

	/* ---- load the ELF64 kernel from <kernel_lba> into 0x10000 ------ */
	movl	manifest+4, %eax	/* kernel LBA */
	movl	%eax, dap_lba
	movl	manifest+8, %eax	/* kernel byte count */
	addl	$511, %eax
	shrl	$9, %eax		/* 512-byte sectors */
	movl	%eax, remaining
	movw	$0x1000, bufseg

read_loop:
	cmpl	$0, remaining
	je	read_done
	movl	remaining, %eax
	cmpl	$16, %eax
	jbe	1f
	movl	$16, %eax
1:
	movl	%eax, chunk
	movw	%ax, dap_count
	movw	$0, dap_off
	movw	bufseg, %ax
	movw	%ax, dap_seg
	call	read_sectors

	movl	chunk, %eax
	addl	%eax, dap_lba
	subl	%eax, remaining
	shlw	$5, %ax		/* sectors * 512 / 16 = paragraphs */
	addw	%ax, bufseg
	jmp	read_loop
read_done:
	movb	$0x43, %al
	outb	%al, $0xE9

	/* ---- load stage 2 LAST, into 0x8000 (below the staging area) --- */
	movl	$STAGE2_LBA, dap_lba
	movw	$STAGE2_SECTORS, dap_count
	movw	$0, dap_off
	movw	$(STAGE2_ADDR >> 4), dap_seg
	call	read_sectors

	movw	$msg_stage2, %si
	call	puts

	/* ---- A20 gate --------------------------------------------------- */
	inb	$0x92, %al
	orb	$0x02, %al
	andb	$0xFE, %al
	outb	%al, $0x92

	/* ---- page tables: zero 12 KiB then fill -------------------------- */
	movw	$0x7000, %ax
	movw	%ax, %es
	xorw	%di, %di
	xorl	%eax, %eax
	movw	$0xC00, %cx
	cld
	rep	stosl

	xorw	%di, %di
	movl	$PDPT_LO|0x3, %eax
	movl	%eax, %es:0(%di)		/* PML4[0] */
	movl	$0, %es:4(%di)
	movl	$PDPT_HI|0x3, %eax
	movl	%eax, %es:0xFF8(%di)		/* PML4[511] */
	movl	$0, %es:0xFFC(%di)
	movl	$PD_LO|0x3, %eax
	movl	%eax, %es:0x1000(%di)		/* PDPT_LO[0] */
	movl	$0, %es:0x1004(%di)
	movl	$PD_LO|0x3, %eax
	movl	%eax, %es:0x3FF0(%di)		/* PDPT_HI[510] */
	movl	$0, %es:0x3FF4(%di)

	movw	$0x7200, %ax
	movw	%ax, %es
	xorw	%di, %di
	movl	$0x00000083, %eax
	movw	$512, %cx
3:
	movl	%eax, %es:0(%di)
	movl	$0, %es:4(%di)
	addl	$0x200000, %eax
	addw	$8, %di
	decw	%cx
	jnz	3b

	/* ---- enter long mode ---- */
	cli
	movb	$0x44, %al
	outb	%al, $0xE9
	lgdt	gdt_desc

	movl	$PML4_ADDR, %eax
	movl	%eax, %cr3
	movl	%cr4, %eax
	orl	$0x20, %eax		/* CR4.PAE */
	movl	%eax, %cr4
	movl	$0xC0000080, %ecx
	rdmsr
	orl	$0x100, %eax		/* EFER.LME */
	wrmsr
	movl	%cr0, %eax
	orl	$0x80000001, %eax	/* CR0.PG | CR0.PE */
	movl	%eax, %cr0

	/* 32-bit far jump into the 64-bit code segment at 0x8000 */
	.byte	0x66, 0xEA
	.long	STAGE2_ADDR
	.word	0x08

/* ---- INT 13h extended read: dap ---- */
read_sectors:
	movw	$3, %cx
retry:
	movw	$dap, %si
	movb	boot_drive, %dl
	movb	$0x42, %ah
	int	$0x13
	jnc	ok
	movw	$msg_err, %si
	call	puts
	decw	%cx
	jnz	retry
	jmp	halt
ok:
	ret

puts:
	lodsb
	testb	%al, %al
	jz	1f
	movb	$0x0E, %ah
	movw	$7, %bx
	int	$0x10
	jmp	puts
1:
	ret

halt:
	cli
	hlt
	jmp	halt

.align	8
manifest:
	.long	0x464D4442	/* "BDMF" */
	.long	0		/* kernel LBA (patched: 2048) */
	.long	0		/* kernel bytes (patched) */
	.long	0		/* stage2 bytes (patched) */

.align	8
gdt:
	.quad	0
	.quad	0x00AF9A000000FFFF	/* 0x08: 64-bit code, L=1 */
	.quad	0x00CF92000000FFFF	/* 0x10: flat data */
gdt_desc:
	.word	23
	.long	gdt

.align	8
dap:
	.word	0x10
dap_count:	.word	0
dap_off:	.word	0
dap_seg:	.word	0
dap_lba:	.long	0
	.long	0
remaining:	.long	0
chunk:		.long	0
bufseg:		.word	0
boot_drive:	.byte	0

msg_hello:	.asciz "BSD45 amd64 HDD boot\r\n"
msg_load:	.asciz "loading ELF64 kernel from disk...\r\n"
msg_stage2:	.asciz "entering long mode...\r\n"
msg_err:	.asciz "disk read error\r\n"

	.org	510
	.word	0xAA55
