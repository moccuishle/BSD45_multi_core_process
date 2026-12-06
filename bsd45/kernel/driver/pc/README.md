# `kernel/driver/pc` — PC-specific drivers

<!-- S494: split out of kernel/driver/ -->

## English

Files here need a **PC**: an 80x86 I/O port space, a VGA text buffer at physical
`0xB8000`, a 16550 at `0x3F8`, or an ATA task-file register set. A port that is
not a PC does not have these and should not have to compile them.

| File | Why it is PC-only |
|---|---|
| `pccon.c` | VGA text console at `0xFE0B8000` plus a COM1 mirror at `0x3F8`; `Crtat` is consumed by `locore.s` before `init386()` runs |
| `ata.c` | ATA PATA task-file registers, PIO read/write |
| `atapi.c` | ATAPI packet commands on top of the same PATA registers |

What stayed one level up:

- `ata.h`, `atapi.h` — the interfaces the filesystem and `usermode.c` call.
  They are the contract, so they sit at `driver/` where callers find them with
  the existing `-I kernel/driver`.
- the drivers still reach hardware through `arch/io.h` (`hal_inb`/`hal_outb`/
  `hal_insw`/`hal_outsw`), so "PC-only" is about the *device*, not about writing
  raw instructions: all assembly stays in `kernel/arch/`.

The two build scripts are authoritative for what gets compiled; both list
`driver/pc/{pccon,ata,atapi}.c` after this split.

## 中文

这里的文件都需要一台 **PC**：x86 的 I/O 端口空间、物理 `0xB8000` 的 VGA 文本
缓冲、`0x3F8` 的 16550、或 ATA 任务文件寄存器。不是 PC 的端口既没有这些设备，
也不该被迫编译它们。

| 文件 | 为什么是 PC 专属 |
|---|---|
| `pccon.c` | `0xFE0B8000` 的 VGA 文本控制台 + `0x3F8` 的 COM1 镜像；`Crtat` 在 `init386()` 之前就被 `locore.s` 使用 |
| `ata.c` | ATA PATA 任务文件寄存器、PIO 读写 |
| `atapi.c` | 在 PATA 寄存器上用 ATAPI 包命令读光盘 |

留在一层之外的：`ata.h`/`atapi.h` 是文件系统与 `usermode.c` 调用的**契约**，
所以留在 `driver/`，调用方仍用现有的 `-I kernel/driver` 找到它们。

驱动访问硬件仍然走 `arch/io.h`（`hal_inb`/`hal_outb`/`hal_insw`/`hal_outsw`），
所以"PC 专属"说的是**设备**，不是"直接操作硬件"：汇编全部留在 `kernel/arch/`。
