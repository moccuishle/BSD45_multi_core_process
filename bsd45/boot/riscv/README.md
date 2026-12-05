# `boot/riscv` — RISC-V (RV32, S-mode) boot chain

OpenSBI 把 payload（本目录产出的扁平 blob）装到 0x80200000，并在 **S 模式**
进入，`a0 = hart id`、`a1 = DTB 指针`。没有 BIOS、没有 M 模式代码——SBI 已经
把这些做完了。

## 文件

| 文件 | 链接地址 | 作用 |
|---|---|---|
| `stage1.s` | 0x80200000 | 只留 hart 0、建栈、16550 打印、搬 stage2 与内核 |
| `stage2.s` | 0x80300000 | ELF32 装载器：校验头、遍历程序头、按 `p_paddr` 拷贝、清 bss、跳 `e_entry` |
| `kernel.ld` | — | 虚拟基址 = 物理基址 = 0x81000000（恒等映射） |

## blob 布局

```
+0x0000          stage1（补齐到 32 KiB）
+0x8000          stage2（4 KiB）
+0x8000+对齐     内核 ELF32
```

## 交接约定

**进**：`a0 = hart id`、`a1 = DTB`。

**出（stage1 → stage2）**：`a0 = 0x82000000`（暂存内核）、`a1 = 字节数`、
`a2 = DTB`。

**出（stage2 → 内核）**：跳 `e_entry`，分页（`satp`）仍关闭。

## 内存布局

```
0x80200000  blob（OpenSBI 的 payload 地址）
0x80300000  stage2 运行地址
0x82000000  内核暂存区
0x81000000  内核链接/装载地址（恒等）
```

## 实现要点

- **只有 hart 0 继续**。其余 hart 在 `wfi` 循环里停住，等内核起来后再用 IPI 唤醒
  ——和 `kernel/arch/riscv/smp_ipi.s` 的分工一致。
- **KBOFF 为 0**。这个端口是恒等映射，`p_vaddr` 就是物理地址；stage2 仍然优先用
  链接器填的 `p_paddr`，形状与另外三个架构保持一致。
- **RV32 不要写 `sd`**。早期草稿里用 `sd` 存 DTB 指针会写 8 字节，踩掉相邻变量；
  RV32 上必须用 `sw`。
- **串口在 0x10000000**（QEMU virt 的 16550）。换板子改 `UART_BASE`。

## 构建

```
riscv64-linux-gnu-as -march=rv32i -mabi=ilp32 -o stage1.o stage1.s
riscv64-linux-gnu-ld -m elf32lriscv -Ttext 0x80200000 -e _start -o stage1.elf stage1.o
riscv64-linux-gnu-objcopy -O binary stage1.elf stage1.bin   # 补齐到 32 KiB
```

启动时把拼好的 blob 交给 OpenSBI：

```
qemu-system-riscv32 -M virt -bios default -kernel boot.bin ...
```

> OpenSBI 与 `-bios default` 的具体参数随版本略有差异；关键是把 payload 的
> 装载地址对齐到 0x80200000，和本目录的链接地址一致。
