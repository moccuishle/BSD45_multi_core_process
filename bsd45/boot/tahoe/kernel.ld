/*
 * kernel.ld - link the BSD45 kernel for the tahoe port.
 *
 * Virtual base 0x80101000, physical 0x101000 through the VAX-family S0 space
 * window at 0x80000000.  PHDRS plus AT() put that physical address in
 * p_paddr so boot/tahoe/stage2.s copies segments without guessing KERNBASE.
 *
 * The entry point is `start` from the tahoe machine-dependent layer.
 */

#define	KBOFF	0x80000000

ENTRY(start)
PHDRS
{
	text PT_LOAD FLAGS(5);		/* R+X */
	data PT_LOAD FLAGS(6);		/* R+W */
}
SECTIONS
{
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
}
