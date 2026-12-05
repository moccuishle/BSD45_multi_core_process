# `boot/amd64` — x86-64 boot chain (BIOS → long mode)

参照 `boot/i386` 的三段式结构，把每一段改写为 64 位版本。

## 文件

| 文件 | 链接地址 | 作用 |
|---|---|---|
| `stage1.s` | 0x7C00 | El Torito 无仿真引导扇区：读 2048 字节 CD 扇区，把 ELF64 内核搬到 0x10000、stage2 搬到 0x90000，建页表并进长模式 |
| `stage1_hdd.s` | 0x7C00 | MBR 版本：512 字节扇区，stage2 装到 0x8000，供 `install` 写到磁盘 LBA 0 |
| `stage2.s` | 0x90000 | 64 位 ELF64 装载器：校验 `e_ident`、遍历程序头、按 `p_paddr` 拷贝段、清 bss、跳 `e_entry` |
| `kernel.ld` | — | 虚拟基址 0xFFFFFFFF80101000、物理基址 0x101000 |

## 从 i386 改了什么

**进长模式**。i386 的 stage1 只开 CR0.PE；这里还要：

1. 在 0x70000 起建 4 级页表（先清零 12 KiB，因为 BDA/EBDA 就在下面，内存不保证是干净的）
2. `PML4[0] → PDPT_LO`、`PDPT_LO[0] → PD_LO`，`PD_LO` 填 512 个 2 MiB 页覆盖低 1 GiB（stage1/stage2 自己要用）
3. `PML4[511] → PDPT_HI`、`PDPT_HI[510] → PD_LO`，让 `0xFFFFFFFF80000000` 以上也指向同一片物理内存
4. `CR3 = PML4`、`CR4.PAE`、`IA32_EFER.LME`，最后 `CR0.PG | CR0.PE`
5. 32 位远跳进 64 位代码段（`CS.L = 1`）

第 3 步是关键：`kernel.ld` 把镜像链在 `0xFFFFFFFF80101000`，经 PML4[511] 落到
PDPT 索引 510、PD 索引 0、页内偏移 0x101000 —— 和恒等映射的物理地址一致。所以
stage2 可以直接跳 `e_entry`，不用做地址换算。

**stage2 用 64 位**。程序头是 `Elf64_Phdr`（56 字节），字段偏移与 ELF32 不同
（`p_offset` 8、`p_vaddr` 16、`p_paddr` 24、`p_filesz` 32、`p_memsz` 40）。

**位置无关**。stage2 只汇编一次却要装在 0x90000（ISO）或 0x8000（MBR），所以
访问自身数据一律用 `lea sym(%rip)`。只有暂存区 0x10000、ELF 头快照 0x600000、
调用约定里的固定地址是绝对的。

## 内存布局

```
0x07C00   本引导扇区
0x10000   ELF64 内核暂存区
0x70000   PML4 / PDPT_LO / PD_LO / PDPT_HI
0x90000   stage2（ISO 路径）
0x08000   stage2（MBR 路径）
0x600000  ELF 头快照（拷贝段会覆盖暂存区，所以先快照）
0x101000  内核物理装载地址
```

## 构建

与 i386 的 `build_raw_stage` 相同，只是 emulation 换成 `elf_x86_64`、`-Ttext`
换成上表的地址、汇编时不要加 `-m32`：

```
gcc -c -x assembler-with-cpp -o stage2.o stage2.s
ld -m elf_x86_64 -Ttext 0x90000 -e _start64 -o stage2.elf stage2.o
objcopy -O binary --only-section=.text stage2.elf stage2.bin
```

`stage1.s` / `stage1_hdd.s` 仍是 16 位代码，用 `-m32` + `ld -m elf_i386`
（和 i386 一样），只有 `stage2.s` 需要 64 位工具链。
