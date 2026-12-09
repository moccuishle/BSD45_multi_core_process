<!-- Copyright (c) 2026 jialiang.  All rights reserved. -->

# `libc/arch/amd64`

## English

This directory contains the amd64 platform backend for the userland C
library: crt0 startup, setjmp/longjmp, the int 0x80 syscall stubs and the
pthread trampoline.  The C sources are the same 4.4BSD files as on i386;
only the machine headers (`libc/arch/bsd/sys/amd64/include`, LP64) and these
assembly files differ.  `config.mk` lists the assembly objects that the build
links for this architecture.

## 中文

本目录包含用户态 C 库的 amd64 平台后端：crt0 启动、setjmp/longjmp、int 0x80
系统调用桩和 pthread trampoline。C 源与 i386 相同（4.4BSD 源码），差异只在
机器头文件（`libc/arch/bsd/sys/amd64/include`，LP64）与本目录汇编。
`config.mk` 列出该架构需要编译链接的汇编对象。
