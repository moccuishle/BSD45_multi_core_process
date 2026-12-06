# `kernel/arch/mips/include/machine` — MIPS machine headers

## English

P1 baseline (S506): the 26 headers here are an **explicit copy of the i386
machine ABI**. They exist so MIPS keeps compiling after the build stopped
assembling `<machine/*.h>` from layers. They are not MIPS definitions yet.

P2 replaces them one by one with real MIPS32 facts: 4 KB pages, TLB entries and
EntryHi/EntryLo layout, CP0 Status/Cause/EPC, kseg0/kseg1 windows, and the MIPS
trap frame.

- the build finds this directory directly with `-I kernel/arch/mips/include`;
- the copy is deliberate: it makes the current x86 ABI dependency visible
  instead of hiding it behind a build-time fallback.

## 中文

P1 基线（S506）：这里的 26 个头是 **i386 机器 ABI 的显式副本**。它们的作用是
在构建不再分层拼装 `<machine/*.h>` 之后，让 MIPS 继续可编译；它们还不是 MIPS
的真实定义。

P2 会按 MIPS32 事实逐个替换：4KB 页、TLB 与 EntryHi/EntryLo 布局、CP0
Status/Cause/EPC、kseg0/kseg1 窗口，以及 MIPS 的 trap frame。

- 构建通过 `-I kernel/arch/mips/include` 直接命中本目录；
- 这份副本是故意的：把当前对 x86 ABI 的依赖摆到明面上，而不是藏在构建期的
  回落逻辑里。
