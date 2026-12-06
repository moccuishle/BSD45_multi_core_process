# `kernel/arch/sparc/include/machine` — sparc machine headers

## English

This port has **not forked its machine headers yet**.  Since S506 the build no
longer assembles `<machine/*.h>` from three layers and no longer falls back to
`include/i386`: it reads `kernel/arch/sparc/include/machine/` directly and
stops with an error if that directory has no headers.

To build this port, copy the i386 set here as an explicit baseline (what arm and
mips do in P1) and then replace it with real sparc definitions (P2).

## 中文

本端口**尚未分出机器头**。S506 之后，构建不再按三层组装 `<machine/*.h>`，
也不再回落到 `include/i386`：它直接读 `kernel/arch/sparc/include/machine/`，
目录里没有头就报错停止。

要让本端口可编译，先把 i386 那套头显式复制到这里作为基线（arm/mips 在 P1
就是这么做的），再按 sparc 的真实定义逐个替换（P2）。
