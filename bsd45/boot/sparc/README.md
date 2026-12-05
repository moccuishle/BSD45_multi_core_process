# `boot/sparc` — SPARC V8 boot chain

OpenBoot 把 boot 程序装到物理 **0x4000** 并从首条指令跳入，`%o4 = 启动设备`、
`%o5 = PROM 相关的第二个字`。这里没有 BIOS INT13h 那套：整块 blob 作为一个文件
一次到位，所以 stage1 做的是内存拷贝。

## 文件

| 文件 | 链接地址 | 作用 |
|---|---|---|
| `stage1.s` | 0x4000 | 建栈、保存 PROM 交接寄存器、zs 串口打印、搬 stage2 与内核 |
| `stage2.s` | 0x9000 | 大端 ELF32 装载器：校验头、遍历程序头、按 `p_paddr` 拷贝、清 bss、跳 `e_entry` |
| `kernel.ld` | — | 虚拟基址 0xFE101000、物理 0x101000（经 0xFE000000 内核窗口） |

## blob 布局

```
+0x0000  stage1（补齐到 20 KiB，结束于 0x9000）
+0x5000  stage2（4 KiB）
+0x6000  内核 ELF32
```

`manifest`（魔数 `BDMF`）记录两个偏移和内核字节数，由构建脚本回填。

## 实现要点

- **大端**。SPARC 是大端，ELF32 也是大端，所以程序头字段直接 `ld`/`lduh` 读，
  全流程不需要换字节序。`e_ident` 首字比较值是 `0x7F454C46`。
- **延迟槽**。每个分支后都显式写了 `nop`。漏一个，行为取决于下一条恰好是什么指令。
- **叶子函数用 `call` 而不 `save`**。`call` 只把返回地址放 `%o7`，不切寄存器窗口，
  所以被调用者看到的 `%o0`-`%o7` 就是调用者的——`memcpy`/`cputs` 都写成叶子函数，
  最后用 `retl` 返回。
- **`cputs` 只碰 `%g1`/`%o3`-`%o5`**。stage2 把游标放在 `%g2`-`%g7`，控制台例程要是
  顺手用了 `%g2`，内核镜像就会被写坏——这个约束在两个文件里都标了。
- **串口地址随机型变**。sun4c 的 ZS8530 通道 A 在 `0xF1000000`（数据 `+6`、
  控制 `+4`，RR0 bit2 = 发送缓冲空）；sun4m 在 `0xFB000000`。换机型改
  `ZS_CTRL`/`ZS_DATA` 两个常量。

## 构建

```
sparc-linux-gnu-as -o stage1.o stage1.s
sparc-linux-gnu-ld -Ttext 0x4000 -e _start -o stage1.elf stage1.o
sparc-linux-gnu-objcopy -O binary stage1.elf stage1.bin      # 补齐到 20 KiB
```

> 三份文件都只用到整数指令，不涉及 FPU/寄存器窗口管理的复杂用法，交叉工具链
> 可用 `sparc-linux-gnu-*`（Debian/Ubuntu 的 `binutils-sparc-linux-gnu`）。
