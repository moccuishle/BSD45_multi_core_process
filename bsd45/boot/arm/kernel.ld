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
 *
 * S528: KBOFF is now the VA-PA delta (0x80000000), not the VA base, so AT()
 * yields the QEMU virt load address 0x40100000 while the kernel still runs
 * linked at 0xC0100000.  The loader starts the CPU with the MMU off, so the
 * ELF entry must be a physical address: `start_pa' below is that entry, and
 * locore.s builds the L1 table and turns the MMU on before branching to the
 * virtual address.
 * 中文：KBOFF 改为 VA-PA 差值（0x80000000），AT() 得到 QEMU virt 的装载地址
 * 0x40100000，而内核仍按 0xC0100000 链接。装载器让 CPU 在 MMU 关闭状态下启动，
 * 所以 ELF 入口必须是物理地址：下面的 `start_pa` 就是入口，locore.s 建好 L1
 * 页表并打开 MMU 后再跳到虚拟地址。
 */
KBOFF = 0x80000000;

ENTRY(start_pa)
PHDRS
{
	text PT_LOAD FLAGS(5);		/* R+X */
	data PT_LOAD FLAGS(6);		/* R+W */
}
SECTIONS
{
	. = 0xC0100000;
	start_pa = . - KBOFF;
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
