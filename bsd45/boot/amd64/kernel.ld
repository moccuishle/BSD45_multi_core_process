/*
 * kernel.ld - link the BSD45 kernel for the amd64 port.
 *
 * Virtual base 0xFFFFFFFF80101000 (the -2 GiB window), physical load address
 * 0x101000.  PHDRS plus AT() make p_paddr carry the physical address, so
 * boot/amd64/stage2.s never has to subtract a hard-coded KERNBASE - and a
 * port that moves RAM only changes the two numbers below.
 *
 * The entry point is `start` from arch/amd64/locore.s.
 */

/*
 * KBOFF is a linker-script symbol, not a cpp macro: GNU ld and lld do not run
 * the C preprocessor over a script, and a `#define` line is just a comment.
 * 中文：KBOFF 必须是链接脚本里的真实赋值。GNU ld/lld 不会对脚本跑 C 预处理器，
 * `#define` 行只是注释，KBOFF 会变成未定义符号（S526 之前从未真正链接过）。
 */
KBOFF = 0xFFFFFFFF80000000;

ENTRY(start)
PHDRS
{
	text PT_LOAD FLAGS(5);		/* R+X */
	data PT_LOAD FLAGS(6);		/* R+W */
}
SECTIONS
{
	. = 0xFFFFFFFF80101000;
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

	/*
	 * locore.s clears _bss.._ebss on amd64 and __bss_start..__bss_end on
	 * the 32-bit ports; define all four so every stub style links.
	 */
	. = ALIGN(4096);
	_bss = ADDR(.bss);
	_ebss = .;
	__bss_start = _bss;
	__bss_end = _ebss;
	_end = .;

	/*
	 * S526: amd64 C is compiled without -fleading-underscore (clang 21
	 * removed the flag), so mon.c reads `etext'/'edata'/'end' while this
	 * script defines the underscore names.  Provide both spellings.
	 * 中文：amd64 的 C 侧没有前导下划线（clang 21 删了该 flag），mon.c 读
	 * `etext`/`edata`/`end`，而脚本定义的是下划线名；两种拼写都给。
	 */
	etext = _etext;
	edata = _edata;
	end = _end;
}
