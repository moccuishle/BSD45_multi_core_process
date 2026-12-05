/*
 * stage1.s - first-stage loader for BSD45-ELF-sparc (SPARC V8, big-endian).
 *
 * OpenBoot loads the boot program at physical 0x4000 and jumps to its first
 * instruction with %o4 = boot device and %o5 = a PROM-specific second word.
 * There is no BIOS-INT13h equivalent in this path: the whole blob arrives as
 * one file, so stage 1 only has to copy the pieces to their run addresses.
 *
 * Blob layout (padded so each part starts on a page):
 *
 *   +0x0000  this loader            (padded to 20 KiB, ends at 0x9000)
 *   +0x5000  stage 2 (ELF32 loader) (4 KiB)
 *   +0x6000  the ELF32 kernel
 *
 * The manifest records the two offsets and the kernel length so the builder
 * can patch them.
 *
 * 中文：OpenBoot 把 boot 程序装到物理 0x4000 并从第一条指令跳入，%o4 = 启动设备、
 * %o5 = PROM 相关的第二个字。这里没有 BIOS INT13h 那套：整块 blob 作为一个文件
 * 一次到位，所以 stage1 只负责把各部分搬到运行地址。布局见上表，manifest 记录
 * 两个偏移和内核长度，由构建脚本回填。
 *
 * SPARC 注意：分支指令后有一条延迟槽，本文件所有分支都显式填了 nop。
 */

	.section	".text"
	.align	4
	.globl	_start

#define	BOOT_BASE	0x00004000
#define	STAGE2_ADDR	0x00009000
#define	STAGE2_SIZE	0x00001000
#define	KERNEL_STAGE	0x00010000

/* Sun ZS8530 channel A on sun4c.  sun4m boards use 0xFB000000 instead. */
#define	ZS_CTRL		0xF1000004	/* RR0: bit 2 = Tx buffer empty */
#define	ZS_DATA		0xF1000006

_start:
	/* the PROM hands us no stack; set up our own before any call */
	set	kstack_top, %sp
	set	kstack_top, %fp

	/* keep the firmware hand-off registers for the kernel */
	set	boot_dev, %g2
	st	%o4, [%g2]
	set	boot_arg, %g3
	st	%o5, [%g3]

	set	msg_hello, %o0
	call	cputs
	nop

	/* ---- stage 2 -> 0x9000 ----------------------------------------- */
	set	manifest, %g1
	ld	[%g1 + 4], %o0		/* stage 2 offset inside the blob */
	set	BOOT_BASE, %g2
	add	%o0, %g2, %o0		/* source address */
	set	STAGE2_ADDR, %o1
	set	STAGE2_SIZE, %o2
	call	memcpy
	nop

	set	msg_stage2, %o0
	call	cputs
	nop

	/* ---- kernel -> 0x10000 ----------------------------------------- */
	set	manifest, %g1
	ld	[%g1 + 8], %o0		/* kernel offset */
	set	BOOT_BASE, %g2
	add	%o0, %g2, %o0
	set	KERNEL_STAGE, %o1
	ld	[%g1 + 12], %o2		/* kernel bytes */
	call	memcpy
	nop

	set	msg_loaded, %o0
	call	cputs
	nop

	/* ---- hand over to stage 2 -------------------------------------- */
	set	KERNEL_STAGE, %o0
	set	manifest, %g1
	ld	[%g1 + 12], %o1		/* bytes */
	set	boot_dev, %g2
	ld	[%g2], %o2		/* boot device */
	set	STAGE2_ADDR, %g3
	jmp	%g3
	nop

/*
 * memcpy - %o0 = src, %o1 = dst, %o2 = bytes.  Byte-wise and leaf, so it may
 * be called with `call` without a register window save.  Clobbers %g1.
 */
memcpy:
	cmp	%o2, 0
	ble	2f
	nop
1:
	ldub	[%o0], %g1
	stb	%g1, [%o1]
	inc	%o0
	inc	%o1
	deccc	%o2
	bg	1b
	nop
2:
	retl
	nop

/* cputs - %o0 = NUL-terminated string.  Clobbers %g1, %o3, %o4, %o5. */
cputs:
	set	ZS_DATA, %o3
	set	ZS_CTRL, %o4
1:
	ldub	[%o0], %g1
	cmp	%g1, 0
	be	3f
	nop
2:
	ldub	[%o4], %o5		/* RR0 */
	and	%o5, 4, %o5		/* Tx buffer empty */
	be	2b
	nop
	stb	%g1, [%o3]
	inc	%o0
	ba	1b
	nop
3:
	retl
	nop

	.align	4
manifest:
	.word	0x464D4442		! "BDMF"
	.word	0			! stage 2 offset (patched: 0x5000)
	.word	0			! kernel offset (patched: 0x6000)
	.word	0			! kernel bytes (patched)

boot_dev:	.word	0
boot_arg:	.word	0

msg_hello:	.asciz	"BSD45-ELF-sparc boot\r\n"
msg_stage2:	.asciz	"stage2 relocated\r\n"
msg_loaded:	.asciz	"kernel staged, entering stage2\r\n"

	.section	".bss"
	.align	4
kstack:		.space	8192
kstack_top:
