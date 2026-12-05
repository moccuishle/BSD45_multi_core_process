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

#define	KBOFF	0xFFFFFFFF80000000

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
}
