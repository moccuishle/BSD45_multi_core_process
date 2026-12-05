/*
 * kernel.ld - link the BSD45 kernel for the sparc (SPARC V8) port.
 *
 * Virtual base 0xFE101000, physical 0x101000 through the classic 0xFE000000
 * kernel window.  PHDRS plus AT() put that physical address in p_paddr, so
 * boot/sparc/stage2.s copies segments without guessing KERNBASE.
 *
 * A sun4c/sun4m port that wants the kernel at the OpenBoot load address only
 * changes the two numbers below and the matching constants in
 * boot/sparc/stage1.s.
 *
 * The entry point is `start` from the sparc machine-dependent layer.
 */

#define	KBOFF	0xFE000000

ENTRY(start)
PHDRS
{
	text PT_LOAD FLAGS(5);		/* R+X */
	data PT_LOAD FLAGS(6);		/* R+W */
}
SECTIONS
{
	. = 0xFE101000;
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
}
