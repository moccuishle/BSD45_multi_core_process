/*
 * kernel.ld - link the BSD45 kernel for the mips (MIPS32) port.
 *
 * Virtual base 0x80101000 in kseg0, i.e. physical 0x101000 through the fixed
 * 0x80000000 kseg0 offset.  PHDRS plus AT() put that physical address in
 * p_paddr so boot/mips/stage2.s copies segments without guessing KERNBASE.
 *
 * kseg0 is the cached unmapped window, which is why the kernel can run with
 * the TLB off until arch/mips sets up its own mappings.
 *
 * The entry point is `start` from arch/mips/locore.s.
 */

/*
 * KBOFF is a linker-script symbol, not a cpp macro: GNU ld does not run the
 * preprocessor on -T scripts, and `#define' would be read as a comment.
 */
KBOFF = 0x80000000;

ENTRY(start)
PHDRS
{
	vec PT_LOAD FLAGS(5);		/* exception vectors at 0x80000000 */
	text PT_LOAD FLAGS(5);		/* R+X */
	data PT_LOAD FLAGS(6);		/* R+W */
}
SECTIONS
{
	/*
	 * BEV=0 vectors: TLB refill at 0x80000000 and the general exception
	 * entry at 0x80000180 (.org 0x180 inside the section).  Landing them
	 * in their own PT_LOAD keeps the 1 MB gap out of the text segment.
	 * 中文：BEV=0 的异常向量：0x80000000 做 TLB refill，0x80000180 是通用
	 * 异常入口（段内 .org 0x180）。单独 PT_LOAD，避免 1MB 空洞进 text 段。
	 */
	. = 0x80000000;
	.vectors : AT(ADDR(.vectors) - KBOFF) {
		KEEP(*(.vectors))
	} :vec

	. = 0x80101000;
	.text : AT(ADDR(.text) - KBOFF) {
		*(.text*)
	} :text
	_etext = .;

	. = ALIGN(4096);
	.data : AT(ADDR(.data) - KBOFF) {
		*(.data*)
		*(.rodata*)
		*(.rdata*)
	} :data
	_edata = .;

	. = ALIGN(4096);
	.bss : AT(ADDR(.bss) - KBOFF) {
		*(.bss*)
		*(COMMON)
	} :data

	. = ALIGN(4096);
	_bss = ADDR(.bss);
	_ebss = .;
	__bss_start = _bss;
	__bss_end = _ebss;
	_end = .;

	/* sys/mon.c declares char etext[], edata[], end[]; keep the historic
	 * names so the generic kernel links on this port too. */
	etext = _etext;
	edata = _edata;
	end = _end;
}
