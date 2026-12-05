/*
 * kernel.ld - link the BSD45 kernel for the riscv (RV32) port.
 *
 * This port runs in S-mode above OpenSBI with identity mapping, so the
 * virtual and physical bases are the same: 0x81000000.  KBOFF is therefore 0
 * and p_paddr == p_vaddr; boot/riscv/stage2.s still prefers p_paddr when it
 * is present, which keeps the loader identical in shape to the other three.
 *
 * The base sits 16 MiB above the OpenSBI payload at 0x80200000, clear of the
 * boot blob, stage 2 and the staged kernel copy.
 *
 * The entry point is `start` from arch/riscv/locore.s.
 */

#define	KBOFF	0

ENTRY(start)
PHDRS
{
	text PT_LOAD FLAGS(5);		/* R+X */
	data PT_LOAD FLAGS(6);		/* R+W */
}
SECTIONS
{
	. = 0x81000000;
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
