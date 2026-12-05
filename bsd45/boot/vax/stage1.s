/*
 * stage1.s - first-stage loader for BSD45-ELF-vax.
 *
 * VAX is little-endian, 32-bit, byte addressed, with autoincrement and
 * autodecrement addressing modes.  A VAX boot ROM reads the console storage
 * block and the secondary bootstrap brings in the rest; this loader takes
 * the x86 stage-1 job in that idiom - an in-memory copy of the flat blob
 * instead of INT 13h reads.
 *
 * Blob layout (padded so each part starts on a page):
 *
 *   +0x0000  this loader            (padded to 20 KiB, ends at 0x9000)
 *   +0x5000  stage 2 (ELF32 loader) (4 KiB)
 *   +0x6000  the ELF32 kernel
 *
 * Console: the VAX operator console CSR differs per machine, so it stays
 * behind CONSOLE_DATA / CONSOLE_CTRL.  At 0 the loader only drops progress
 * markers in the scratch page at 0x2000 (one byte per milestone, readable
 * from the console microcode or a debugger); set them to the machine's CSR
 * pair to get real output.
 *
 * 中文：VAX 是小端、32 位、按字节编址，有自增/自减寻址模式。boot ROM 读控制台
 * 存储块，二级引导拉入其余部分；本文件用 VAX 的写法承担 x86 stage1 的职责。
 * 控制台 CSR 各机型不同，收在 CONSOLE_DATA/CONSOLE_CTRL 后面；为 0 时只在
 * 0x2000 暂存页留进度标记（每里程碑一字节）。填上 CSR 才有真正输出。
 */

	.text
	.globl	_start

#define	BOOT_BASE	0x00004000
#define	STAGE2_ADDR	0x00009000
#define	STAGE2_SIZE	0x00001000
#define	KERNEL_STAGE	0x00010000
#define	SCRATCH		0x00002000

/* 0 = no console wired on this machine (see the header comment). */
#define	CONSOLE_DATA	0
#define	CONSOLE_CTRL	0

_start:
	movl	$kstack_top, %sp
	movl	$kstack_top, %fp

	call	mark1

	call	cinit

	movl	$msg_hello, %r0
	call	cputs

	/* ---- stage 2 -> 0x9000 ----------------------------------------- */
	movl	$manifest, %r4
	movl	4(%r4), %r0		/* stage 2 offset */
	addl2	$BOOT_BASE, %r0		/* source */
	movl	$STAGE2_ADDR, %r2
	movl	$STAGE2_SIZE, %r3
	call	memcpy

	call	mark2

	/* ---- kernel -> 0x10000 ----------------------------------------- */
	movl	$manifest, %r4
	movl	8(%r4), %r0		/* kernel offset */
	addl2	$BOOT_BASE, %r0
	movl	$KERNEL_STAGE, %r2
	movl	12(%r4), %r3		/* kernel bytes */
	call	memcpy

	movl	$msg_loaded, %r0
	call	cputs

	/* ---- hand over to stage 2 -------------------------------------- */
	movl	$KERNEL_STAGE, %r0
	movl	$manifest, %r4
	movl	12(%r4), %r1		/* bytes */
	movl	$STAGE2_ADDR, %r5
	jmp	(%r5)

mark1:
	movl	$SCRATCH, %r1
	movb	$0x31, (%r1)
	ret
mark2:
	movl	$SCRATCH, %r1
	movb	$0x32, 1(%r1)
	ret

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

cinit:
#if CONSOLE_DATA
	movl	$CONSOLE_CTRL, %r1
	movb	$0, (%r1)
	movl	$CONSOLE_DATA, %r1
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
	bitb	$0x04, %r8		/* Tx ready */
	beql	2b
	movl	$CONSOLE_DATA, %r7
	movb	%r1, (%r7)
	brb	1b
9:
#endif
	ret

	.align	2
manifest:
	.long	0x464D4442		/* "BDMF" */
	.long	0			/* stage 2 offset (patched: 0x5000) */
	.long	0			/* kernel offset (patched: 0x6000) */
	.long	0			/* kernel bytes (patched) */

msg_hello:	.asciz	"BSD45-ELF-vax boot\r\n"
msg_loaded:	.asciz	"kernel staged, entering stage2\r\n"

	.bss
	.align	2
kstack:		.space	8192
kstack_top:
