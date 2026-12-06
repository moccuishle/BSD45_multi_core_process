# `toolchains` — what the seven ports need on the build host

This directory is **intentionally empty**: no compiler binaries are checked in.
It exists so the requirement has one place to live, next to the scripts that
enforce it (`tools-find.sh`, `build_kernel.sh`, `tools/build_blob.sh`).

## What the build actually asks for

`tools-find.sh` overrides `CC`/`LD`/`OBJCOPY`/`OBJDUMP` per `ARCH` and honours
`CROSS_CC` / `CROSS_LD` / `CROSS_OBJCOPY` / `CROSS_OBJDUMP` if you have the
tools under different names or in a non-PATH prefix:

```
CROSS_CC=/opt/cross/bin/arm-none-eabi-gcc ARCH=arm bash build_all.sh
```

| port | Ubuntu package | default tool prefix | state |
|---|---|---|---|
| i386 | `gcc` (native) or `gcc-mingw-w64-i686` | host / `i686-w64-mingw32` | builds today |
| amd64 | `gcc-x86-64-linux-gnu` | `x86_64-linux-gnu-` | wired, never run |
| arm | `gcc-arm-linux-gnueabi` + `binutils-arm-linux-gnueabi` | `arm-linux-gnueabi-` | wired, never run |
| mips | `gcc-mipsel-linux-gnu` + `binutils-mipsel-linux-gnu` | `mipsel-linux-gnu-` | wired, never run |
| riscv | `gcc-riscv64-linux-gnu` + `binutils-riscv64-linux-gnu` | `riscv64-linux-gnu-` | wired, never run |
| sparc | `gcc-sparc-linux-gnu` + `binutils-sparc-linux-gnu` | `sparc-linux-gnu-` | wired, never run |
| tahoe | **none exists** | — | refused by `tools-find.sh` |
| vax | **none exists** | — | refused by `tools-find.sh` |

## Two things the toolchain alone does not give you

1. **The byte order of mips is a choice, and the tree chose little-endian.**
   `boot/mips/stage2.s` compares the ELF magic against `0x464C457F`, the
   little-endian reading of `\177ELF`.  A big-endian `mips-linux-gnu-*` would
   produce images that stage2 rejects as "not ELF".  That is why the prefix is
   `mipsel-`, and why `build_kernel.sh` links it with `elf32-tradlittlemips`.
2. **tahoe and vax have no mainstream GNU toolchain at all.**  Their boot chains
   are written in a common instruction subset and their instruction encoding is
   whatever the target assembler produces; nothing in the BSD45 build can
   produce them.  The scripts say this once, where the toolchain is selected,
   instead of failing later with an unrelated linker error.

## Checking a host without building

```
bash tools/check_ports.sh          # static: files, boot chain, manifest, wiring
bash tools/check_ports.sh --verbose
```

The `toolchain` column reports `on-path`, `absent`, or `none(refused)`.  An
`absent` toolchain is a note, not a failure - the common case is running the
check on a machine that only has i386.
