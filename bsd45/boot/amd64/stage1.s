/*
 * stage1.s - El Torito no-emulation boot sector for BSD45-ELF-amd64.
 *
 * Runs in 16-bit real mode at 0x7C00.  Reads the ELF64 kernel from a fixed
 * CD LBA (recorded in the manifest by the ISO builder), copies the 64-bit
 * stage 2 to 0x90000, enables A20, builds a 4-level page table, and enters
 * IA-32e long mode before jumping to stage 2.
 *
 * Memory layout (identical to the i386 chain unless noted):
 *   0x07C00  this sector
 *   0x10000  ELF64 kernel staged by this loader
 *   0x70000  PML4          (one entry, low 1 GiB identity)
 *   0x71000  PDPT low      PML4[0]   -> PDPT_LO
 *   0x72000  PD   low      PDPT_LO[0]-> PD_LO   (512 x 2 MiB = 1 GiB)
 *   0x73000  PDPT high     PML4[511] -> PDPT_HI
 *   0x90000  stage 2 (this loader's 64-bit half)
 *   0x101000 kernel physical load address (link-time p_paddr)
 *
 * Why the high-half alias: kernel.ld links the image at
 * 0xFFFFFFFF80101000, i.e. phys 0x101000 seen through the -2 GiB window.
 * PML4[511] covers 0xFFFFFF8000000000 and higher, so 0xFFFFFFFF80101000
 * lands at PDPT index 510, PD index 0, page offset 0x101000.  Pointing
 * PDPT_HI[510] at the same PD_LO makes the low identity map and the kernel's
 * linked address agree, so stage 2 can jump straight to e_entry.
 * 中文：kernel.ld 把镜像链在 0xFFFFFFFF80101000（经 -2GiB 窗口即物理 0x101000）。
 * PML4[511] 覆盖 0xFFFFFF8000000000 以上，故该地址落在 PDPT 索引 510、PD 索引 0、
 * 页内偏移 0x101000。让 PDPT_HI[510] 指向同一个 PD_LO，低端恒等映射与内核链接地址
 * 就一致了，stage2 可以直接跳到 e_entry。
 */

	.code16
	.text
	.globl	_start

#define	STAGE2_ADDR	0x90000
#define	STAGE2_OFF	0x200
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
	movb	$0x31, %al
	outb	%al, $0xE9

	/*
	 * BIOS memory query, same contract as the i386 stage 1: leave
	 * "MEM1" + one dword (AX low half, BX high half) at 0x9000 so the
	 * kernel can size RAM without CMOS' 64 MB ceiling.
	 */
	movl	$0, 0x9000
	movw	$0xE801, %ax
	xorw	%bx, %bx
	int	$0x15
	jc	1f
	testw	%ax, %ax
	jnz	2f
	testw	%bx, %bx
	jnz	2f
	movw	%cx, %ax		/* some BIOSes answer in CX/DX */
	movw	%dx, %bx
2:
	movw	%ax, 0x9004
	movw	%bx, 0x9006
	movl	$0x4D454D31, 0x9000
1:

	movw	$msg_hello, %si
	call	puts

	/* ---- read the ELF64 kernel from the manifest LBA to 0x10000 ---- */
	movl	manifest+4, %eax	/* kernel LBA (2048-byte CD sectors) */
	movl	%eax, dap_lba
	movl	manifest+8, %eax	/* kernel bytes */
	addl	$2047, %eax
	shrl	$11, %eax
	movl	%eax, remaining
	movw	$0x1000, bufseg

	movw	$msg_load, %si
	call	puts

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
	shlw	$7, %ax		/* 2048-byte sectors -> paragraphs */
	addw	%ax, bufseg
	jmp	read_loop
read_done:
	movb	$0x32, %al
	outb	%al, $0xE9

	movw	$msg_stage2, %si
	call	puts

	/* ---- relocate stage 2 to 0x90000 (above the staged kernel) ---- */
	movw	manifest+12, %cx	/* stage 2 bytes */
	shrw	$1, %cx
	movw	$0x7C00+STAGE2_OFF, %si
	movw	$(STAGE2_ADDR >> 4), %ax
	movw	%ax, %es
	xorw	%di, %di
	rep	movsw

	/* ---- A20 gate ---- */
	inb	$0x92, %al
	orb	$0x02, %al
	andb	$0xFE, %al
	outb	%al, $0x92

	/*
	 * ---- build the page tables ----------------------------------
	 * 0x70000..0x73000 must be zero before the entries go in: the BDA
	 * and EBDA live below 0xA0000, so this is not guaranteed clear.
	 * Zero 12 KiB (0x3000 bytes = 0xC00 dwords) with ES:DI.
	 */
	movw	$0x7000, %ax
	movw	%ax, %es
	xorw	%di, %di
	xorl	%eax, %eax
	movw	$0xC00, %cx
	cld
	rep	stosl

	/* PML4[0] = PDPT_LO | P|RW ; PML4[511] = PDPT_HI | P|RW */
	xorw	%di, %di
	movl	$PDPT_LO|0x3, %eax
	movl	%eax, %es:0(%di)
	movl	$0, %es:4(%di)
	movl	$PDPT_HI|0x3, %eax
	movl	%eax, %es:0xFF8(%di)	/* 511 * 8 */
	movl	$0, %es:0xFFC(%di)

	/* PDPT_LO[0] = PD_LO | P|RW  (offset 0x1000 from 0x70000) */
	movl	$PD_LO|0x3, %eax
	movl	%eax, %es:0x1000(%di)
	movl	$0, %es:0x1004(%di)

	/* PDPT_HI[510] = PD_LO | P|RW (offset 0x3000 + 510*8 = 0x3FF0) */
	movl	$PD_LO|0x3, %eax
	movl	%eax, %es:0x3FF0(%di)
	movl	$0, %es:0x3FF4(%di)

	/* PD_LO: 512 x 2 MiB identity pages covering the low 1 GiB */
	movw	$0x7200, %ax
	movw	%ax, %es
	xorw	%di, %di
	movl	$0x00000083, %eax	/* present | rw | PS, phys 0 */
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
	movb	$0x33, %al
	outb	%al, $0xE9
	lgdt	gdt_desc

	movl	$PML4_ADDR, %eax
	movl	%eax, %cr3

	movl	%cr4, %eax
	orl	$0x20, %eax		/* CR4.PAE */
	movl	%eax, %cr4

	movl	$0xC0000080, %ecx	/* IA32_EFER */
	rdmsr
	orl	$0x100, %eax		/* EFER.LME */
	wrmsr

	movl	%cr0, %eax
	orl	$0x80000001, %eax	/* CR0.PG | CR0.PE */
	movl	%eax, %cr0

	/* 32-bit far jump into the 64-bit code segment (CS.L = 1) */
	.byte	0x66, 0xEA
	.long	STAGE2_ADDR
	.word	0x08

/* ---- INT 13h extended read: dap ---- */
read_sectors:
	movw	$3, %cx		/* retries */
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
	.long	0		/* kernel LBA */
	.long	0		/* kernel bytes */
	.long	0		/* stage 2 bytes */

.align	8
gdt:
	.quad	0
	.quad	0x00AF9A000000FFFF	/* 0x08: 64-bit code, L=1, DPL0 */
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

msg_hello:	.asciz "BSD45-ELF-amd64 boot\r\n"
msg_load:	.asciz "loading ELF64 kernel...\r\n"
msg_stage2:	.asciz "entering long mode...\r\n"
msg_err:	.asciz "disk read error\r\n"

	.org	510
	.word	0xAA55
