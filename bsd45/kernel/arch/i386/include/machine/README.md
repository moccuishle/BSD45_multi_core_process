# `kernel/arch/i386/include/machine` — i386 machine headers (canonical)

## English

These 26 headers are the machine-dependent set for `ARCH=i386`. They are
**checked in here** and both build systems find them directly through
`-I kernel/arch/i386/include`; no build step copies or generates them (S506).

- x86 machine definitions go here;
- a port's own definitions go in `kernel/arch/<port>/include/machine/`;
- `kernel/include/machine/` keeps only arch-neutral headers
  (`ansi.h`, `float.h`, `limits.h`, `endian.h`, `stdarg.h`).

`assym.s` and `vector.s` are also real files here now: they are generated from
`genassym.c` / the interrupt table once and committed, so the build only reads
them.

## 中文

这 26 个头是 `ARCH=i386` 的机器相关头。它们**直接签入在这里**，两个构建系统都
通过 `-I kernel/arch/i386/include` 找到它们；构建过程不再拷贝或生成（S506）。

- x86 的机器定义改这里；
- 端口自己的定义放 `kernel/arch/<port>/include/machine/`；
- `kernel/include/machine/` 只保留架构无关头
  （`ansi.h`、`float.h`、`limits.h`、`endian.h`、`stdarg.h`）。

`assym.s` 和 `vector.s` 现在也是本目录下的真实文件：从 `genassym.c` / 中断表
生成一次后签入，构建只读取它们。
