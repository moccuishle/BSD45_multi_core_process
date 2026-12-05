/*
 * kernel.ld - link the BSD45 kernel as a plain ELF at KERNBASE + 1 MB.
 *
 * amd64 port.  Same section layout as the i386 script so the generic kernel
 * C code and the ELF-loading stage-2 see the same _etext/_edata/_end symbols.
 * The entry point is `start` from arch/amd64/locore.s.
 */
ENTRY(start)
SECTIONS
{
    . = 0xFFFFFFFF80101000;
    .text : {
        *(.text*)
    }
    _etext = .;
    . = ALIGN(4096);
    .data : {
        *(.data*)
        *(.rodata*)
        *(.rdata*)
    }
    _edata = .;
    . = ALIGN(4096);
    .bss : {
        *(.bss*)
        *(COMMON)
    }
    _end = .;
}
