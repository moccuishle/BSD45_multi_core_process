# `boot/mips` — MIPS32 (kseg0) boot chain

固件（YAMON / PMON / U-Boot）把扁平 blob 放到 kseg0 的 0x80010000 并跳入。
kseg0 是 0x80000000 起、经 TLB 的固定窗口（vaddr = phys + 0x80000000），所以
内核在建立自己的 TLB 映射之前就能直接运行。

## 文件

| 文件 | 链接地址 | 作用 |
|---|---|---|
| `stage1.s` | 0x80010000 | 关 CP0 中断、清 EXL、建栈、16550 打印、搬 stage2 与内核 |
| `stage2.s` | 0x80080000 | ELF32 装载器：校验头、遍历程序头、按 `p_paddr` 拷贝、清 bss、跳 `e_entry` |
| `kernel.ld` | — | 虚拟基址 0x80101000（kseg0），物理 0x101000 |

## blob 布局

```
+0x0000          stage1（补齐到 32 KiB）
+0x8000          stage2（4 KiB）
+0x8000+对齐     内核 ELF32
```

`manifest`（`BDMF`）记录两个偏移和内核字节数。

## 交接约定

**进**：固件按 MIPS U-Boot 的习惯给 `a0 = argc`、`a1 = argv`、`a2 = envp`
（不同 PROM 含义不同）。stage1 原样存进 `saved_arg0..2`。

**出（stage1 → stage2）**：`a0 = 0x82000000`（暂存内核）、`a1 = 字节数`、
`a2 = saved_arg0`。

**出（stage2 → 内核）**：跳 `e_entry`，`sp` 已就位，MMU/TLB 关闭。

## 内存布局

```
0x80010000  blob
0x80080000  stage2 运行地址
0x82000000  内核暂存区
0x80101000  内核物理装载地址（kseg0，物理 0x101000）
```

## 实现要点

- **延迟槽**。全文件 `.set noreorder`，每个分支后面显式写 `nop`。这是移植时最容易
  出错的地方：漏一个延迟槽，行为取决于下一条指令恰好是什么。
- **`.set noat`**。避免汇编器偷偷用 `$at` 做伪指令展开，导致保存/恢复现场时多出
  未预期的寄存器破坏。
- **CP0 Status**。清 bit0（IE）和 bit1（EXL），保证进来时不在异常态、中断关闭。
- **串口是 16550**。这里按 Malta 的 `0xBF000900` 配 COM1；换板子改 `UART_BASE`
  一个常量即可，寄存器偏移（THR 0 / LSR 5 / LCR 3 / IER 1 / FCR 2 / MCR 4）通用。

## 构建

```
mips-linux-gnu-as -mips32 -o stage1.o stage1.s
mips-linux-gnu-ld -Ttext 0x80010000 -e _start -o stage1.elf stage1.o
mips-linux-gnu-objcopy -O binary stage1.elf stage1.bin     # 补齐到 32 KiB
```

> 注：Ubuntu 26.04 的软件源里已经没有 `gcc-mips-linux-gnu`，只有 `binutils-mips-linux-gnu`
> （`as` / `ld` / `objcopy` 齐全）。纯汇编的引导代码只需要 binutils，够用。
