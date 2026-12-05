/*
 * kernel.ld - link the BSD45 kernel for the vax port.
 *
 * Virtual base 0x80101000, physical 0x101000 through S0 space at 0x80000000.
 * The first page of S0 stays free for the boot block, which is why the image
 * starts at +0x101000 rather than at the window base.
 *
 * PHDRS plus AT() put the physical address in p_paddr so boot/vax/stage2.s
 * copies segments without guessing KERNBASE.
 *
 * The entry point is `start` from the vax machine-dependent layer.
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
