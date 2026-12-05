# `boot/arm` — ARM (AArch32) boot chain

与 x86 最大的区别：**没有 BIOS**。引导 ROM / U-Boot 把一整块扁平 blob 放进 RAM
并从首字节跳入，所以 stage1 做的是内存拷贝而不是读盘。

## 文件

| 文件 | 链接地址 | 作用 |
|---|---|---|
| `stage1.s` | 0x40008000 | 装各模式栈、关 MMU/缓存、PL011 打印、搬 stage2 与内核、带参数跳 stage2 |
| `stage2.s` | 0x40090000 | ELF32 装载器：校验头、遍历程序头、按 `p_paddr` 拷贝、清 bss、跳 `e_entry` |
| `kernel.ld` | — | 虚拟基址 0xC0100000、物理基址 0x40100000（3G/1G 划分） |

## blob 布局

U-Boot 加载的是一整块，构建阶段拼接：

```
+0x0000          stage1（补齐到 32 KiB）
+0x8000          stage2（4 KiB）
+0x8000+对齐     内核 ELF32
```

`manifest`（魔数 `BDMF`）记录 stage2 偏移、内核偏移、内核字节数，由构建脚本回填。

## 交接约定

**进（U-Boot `go 0x40008000`）**：`r0 = 0`、`r1 = machine id`、`r2 = ATAGS/DTB`。
stage1 先把 r1/r2 存下来，因为后面关 MMU 和打印都会用到这些寄存器。

**出（stage1 → stage2）**：`r0 = 0x41000000`（暂存内核）、`r1 = 内核字节数`、
`r2 = machine id`、`r3 = ATAGS/DTB`。

**出（stage2 → 内核）**：`r0 = 0`（argc）、`r1 = 0`（argv）、跳 `e_entry`。
`bx` 会按 `e_entry` 的 bit0 自动选择 ARM / Thumb 状态。

## 内存布局

```
0x40008000  blob（stage1 + stage2 + 内核）
0x40090000  stage2 运行地址
0x41000000  内核暂存区
0x40100000  内核物理装载地址（p_paddr）
```

## 实现要点

- **每个 CPU 模式一个栈**。异常进来时还没切栈就已经压了现场，共用 SVC 栈会在
  第一次 IRQ 就把 stage1 自己踩坏。
- **关 MMU 和两条 cache**。blob 是按物理地址链接的，U-Boot 如果留着 MMU 开，
  跳转后取指地址就不可控了。
- **PL011 需要正确波特率**。`IBRD=13 / FBRD=1` 是按 24 MHz 参考时钟算的
  115200；板子时钟变了要一起改，否则串口是乱码而不是没输出。
- **memcpy 不能重叠**。每个目的地都严格高于源地址，所以正向逐字节拷贝是安全的；
  这一点在注释里写明了，将来改布局时要重新确认。

## 构建

```
arm-linux-gnueabi-as -march=armv7-a -o stage1.o stage1.s
arm-linux-gnueabi-ld -Ttext 0x40008000 -e _start -o stage1.elf stage1.o
arm-linux-gnueabi-objcopy -O binary stage1.elf stage1.bin   # 补齐到 32 KiB
```

stage2 同理，`-Ttext 0x40090000`、入口 `_start`。最后把 `stage1.bin`（补齐）、
`stage2.bin`、内核 ELF 拼成一个 blob，并回填 manifest 的两个偏移与内核长度。
