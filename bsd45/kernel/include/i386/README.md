# `kernel/include/i386` — x86 machine headers (canonical)

## English

These 23 headers (`cpu.h`, `param.h`, `pmap.h`, `pte.h`, `segments.h`, `trap.h`, …)
are the machine-dependent set for ARCH=i386, and the fallback base for any port
that does not have its own `kernel/include/<arch>/` yet.

`<machine/*.h>` is generated from this directory at build time — the checked-in
`kernel/include/machine/` is no longer a copy of it. So:

- x86 definition changes go **here**;
- a port-specific change goes in `kernel/arch/<port>/include/machine/`;
- `kernel/include/machine/` only keeps the arch-neutral `ansi.h`/`float.h`/`limits.h`.

## 中文

这 23 个头（`cpu.h`、`param.h`、`pmap.h`、`pte.h`、`segments.h`、`trap.h` 等）
是 ARCH=i386 的机器相关头集合，也是尚未建立自己 `kernel/include/<arch>/` 的端口的
回落基准。

构建时 `<machine/*.h>` 由本目录生成——仓库里的 `kernel/include/machine/`
不再是它的副本。所以：

- x86 的定义改动放**这里**；
- 端口专属改动放 `kernel/arch/<port>/include/machine/`；
- `kernel/include/machine/` 只保留架构无关的 `ansi.h`/`float.h`/`limits.h`。
