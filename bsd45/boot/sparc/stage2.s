/*
 * stage2.s - ELF32 loader for BSD45-ELF-sparc, linked at 0x9000.
 *
 * Stage 1 hands over with %o0 = address of the staged ELF32 kernel
 * (0x10000), %o1 = kernel byte count, %o2 = boot device.
 *
 * The image is big-endian ELF32, which is also the CPU's byte order, so the
 * program header fields can be loaded with plain `ld`/`lduh` - no byte
 * swapping anywhere.  The loader copies each PT_LOAD segment to p_paddr
 * (or p_vaddr - KBOFF when the linker left p_paddr unset), zeroes the bss
 * tail and jumps to e_entry with the MMU in whatever state the PROM left.
 *
 * 中文：stage1 以 %o0=暂存内核地址、%o1=字节数、%o2=启动设备交接。镜像是大端
 * ELF32，与 CPU 字节序一致，所以程序头字段直接 ld/lduh 读，全流程不需要换字节序。
 * 装载器把每个 PT_LOAD 段拷到 p_paddr（未填则 p_vaddr - KBOFF）、清零 bss 尾部，
 * 然后跳到 e_entry。
 */

	.section	".text"
	.align	4
	.globl	_start

#define	KBOFF		0xFE000000	/* kernel vaddr - phys */
#define	ZS_CTRL		0xF1000004
#define	ZS_DATA		0xF1000006

_start:
	set	s2_stack_top, %sp
	set	s2_stack_top, %fp

	mov	%o0, %g2		/* staged kernel */
	mov	%o1, %g6		/* byte count */

	set	msg_start, %o0
	call	cputs
	nop

	/* ---- validate the ELF32 header -------------------------------- */
	ld	[%g2], %g1		/* e_ident[0..3] */
	set	0x7F454C46, %o3		/* "\177ELF", big-endian order */
	cmp	%g1, %o3
	bne	bad
	nop
	ldub	[%g2 + 4], %g1		/* EI_CLASS */
	cmp	%g1, 1			/* ELFCLASS32 */
	bne	bad
	nop

	/* ---- program headers ------------------------------------------ */
	ld	[%g2 + 0x18], %g5	/* e_entry */
	ld	[%g2 + 0x1C], %g3	/* e_phoff */
	add	%g3, %g2, %g3		/* phdr cursor */
	lduh	[%g2 + 0x2C], %g4	/* e_phnum */

ph_loop:
	cmp	%g4, 0
	ble	ph_done
	nop
	ld	[%g3], %g1		/* p_type */
	cmp	%g1, 1			/* PT_LOAD */
	bne	ph_next
	nop

	ld	[%g3 + 0x04], %o0	/* p_offset */
	add	%o0, %g2, %o0		/* source */
	ld	[%g3 + 0x0C], %o1	/* p_paddr */
	cmp	%o1, 0
	bne	1f
	nop
	ld	[%g3 + 0x08], %o1	/* p_vaddr */
	set	KBOFF, %o3
	sub	%o1, %o3, %o1
1:
	mov	%o1, %g7		/* keep the destination */

	ld	[%g3 + 0x10], %o2	/* p_filesz */
	call	memcpy
	nop

	ld	[%g3 + 0x10], %g1	/* p_filesz */
	ld	[%g3 + 0x14], %o2	/* p_memsz */
	sub	%o2, %g1, %o2		/* bss length */
	cmp	%o2, 0
	ble	ph_next
	nop
	add	%g7, %g1, %o1		/* bss start */
	mov	0, %o0
	call	memset
	nop

ph_next:
	add	%g3, 32, %g3		/* sizeof(Elf32_Phdr) */
	dec	%g4
	ba	ph_loop
	nop

ph_done:
	set	msg_done, %o0
	call	cputs
	nop
	jmp	%g5
	nop

bad:
	set	msg_bad, %o0
	call	cputs
	nop
1:
	ba	1b
	nop

/* memcpy - %o0 = src, %o1 = dst, %o2 = bytes.  Clobbers %g1 only. */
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

/* memset - %o0 = byte, %o1 = dst, %o2 = bytes.  Clobbers nothing else. */
memset:
	cmp	%o2, 0
	ble	2f
	nop
1:
	stb	%o0, [%o1]
	inc	%o1
	deccc	%o2
	bg	1b
	nop
2:
	retl
	nop

/*
 * cputs - %o0 = NUL-terminated string.
 * Clobbers %g1, %o3, %o4, %o5 only: stage2 keeps its cursors in %g2-%g7, so
 * the console routine must not touch those.
 */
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

/*
 * The strings stay in .text on purpose: the build extracts the blob with
 * `objcopy --only-section=.text`, so anything parked in .rodata/.data would
 * simply not be there at run time.
 */
	.align	4
msg_start:	.asciz	"S2: ELF32 staged, parsing\r\n"
msg_done:	.asciz	"S2: kernel loaded, jumping\r\n"
msg_bad:	.asciz	"S2: bad ELF32 header, halted\r\n"

	.section	".bss"
	.align	4
s2_stack:	.space	8192
s2_stack_top:
