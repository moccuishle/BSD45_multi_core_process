/*
 * stage1.s - first-stage loader for BSD45-ELF-tahoe.
 *
 * Tahoe (the CCI Power 6/32) is VAX-family: little-endian, 32-bit, byte
 * addressed with autodecrement/autoincrement modes.  There is no BIOS; the
 * boot ROM reads a console storage block and the secondary bootstrap pulls
 * the rest in.  This loader takes the same job as the x86 stage 1 but in the
 * VAX idiom: an in-memory copy of the flat blob instead of INT 13h reads.
 *
 * Blob layout (padded so each part starts on a page):
 *
 *   +0x0000  this loader            (padded to 20 KiB, ends at 0x9000)
 *   +0x5000  stage 2 (ELF32 loader) (4 KiB)
 *   +0x6000  the ELF32 kernel
 *
 * The manifest records the two offsets and the kernel length.
 *
 * Console: tahoe machines each wire their operator console differently, so
 * this file keeps the console behind CONSOLE_DATA / CONSOLE_CTRL.  With them
 * at 0 the loader only leaves progress markers in the scratch page at 0x2000
 * (one byte per milestone, readable from a PROM monitor); set them to the
 * machine's CSR pair to get real output.
 *
 * 中文：Tahoe（CCI Power 6/32）属 VAX 家族：大端、32 位、按字节编址，有自减/自增
 * 寻址模式。没有 BIOS，boot ROM 读控制台存储块，二级引导再把其余部分拉进来。
 * 本文件承担与 x86 stage1 相同的职责，只是用 VAX 的写法：整块 blob 的内存拷贝
 * 取代 INT 13h 读盘。布局见上表。控制台在各机型上接线不同，故收在
 * CONSOLE_DATA/CONSOLE_CTRL 后面；两者为 0 时只在 0x2000 的暂存页留进度标记
 * （每个里程碑一个字节，可从 PROM monitor 读），填上 CSR 才有真正输出。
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

	/* milestone 1: entered */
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

	/* milestone 2: stage 2 in place */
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

/* Progress markers: one byte each in the scratch page. */
mark1:
	movl	$SCRATCH, %r1
	movb	$0x31, (%r1)
	ret
mark2:
	movl	$SCRATCH, %r1
	movb	$0x32, 1(%r1)
	ret

/*
 * memcpy - %r0 = src, %r2 = dst, %r3 = bytes.  Uses autodecrement on the
 * count so the loop is a single branch, the VAX idiom.
 */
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

/* cinit - program the console, if this machine has one wired up. */
cinit:
#if CONSOLE_DATA
	movl	$CONSOLE_CTRL, %r1
	movb	$0, (%r1)		/* reset / clear status */
	movl	$CONSOLE_DATA, %r1
	movb	$0, (%r1)
#endif
	ret

/*
 * cputs - %r0 = NUL-terminated string.
 * With no console wired this compiles to a plain return; the markers above
 * are then the only progress evidence.
 */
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

msg_hello:	.asciz	"BSD45-ELF-tahoe boot\r\n"
msg_loaded:	.asciz	"kernel staged, entering stage2\r\n"

	.bss
	.align	2
kstack:		.space	8192
kstack_top:
