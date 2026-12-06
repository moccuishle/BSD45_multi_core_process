/*
 * kernel.ld - link the BSD45 kernel for the arm (AArch32) port.
 *
 * Virtual base 0xC0100000, physical load address 0x40100000: the classic
 * 3 GiB/1 GiB split applied to a reference board whose RAM starts at
 * 0x40000000 (QEMU virt, Versatile Express).  PHDRS plus AT() put the
 * physical address in p_paddr so boot/arm/stage2.s copies segments without
 * guessing KERNBASE.
 *
 * Moving to a board with a different RAM base means changing the two numbers
 * below and the matching constants in boot/arm/stage1.s.
 *
 * The entry point is `start` from arch/arm/locore.s.
 */

/*
 * KBOFF is a linker-script symbol, not a cpp macro: GNU ld does not run the
 * preprocessor on -T scripts, and `#define' would be read as a comment.
 */
KBOFF = 0xC0000000;

ENTRY(start)
PHDRS
{
	text PT_LOAD FLAGS(5);		/* R+X */
	data PT_LOAD FLAGS(6);		/* R+W */
}
SECTIONS
{
	. = 0xC0100000;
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
