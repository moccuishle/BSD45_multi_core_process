# `kernel/arch/arm/include/machine` — ARM machine headers

## English

P1 baseline (S506): the 26 headers here are an **explicit copy of the i386
machine ABI**. They exist so ARM keeps compiling after the build stopped
assembling `<machine/*.h>` from layers. They are not ARM definitions yet.

P2 replaces them one by one with real ARMv7-A facts: 4 KB pages, short-descriptor
L1/L2 tables, CPSR, exception vectors, TTBR0/TTBR1, and the ARM frame layout.

- the build finds this directory directly with `-I kernel/arch/arm/include`;
- the copy is deliberate: it makes the current x86 ABI dependency visible
  instead of hiding it behind a build-time fallback.

## 中文

P1 基线（S506）：这里的 26 个头是 **i386 机器 ABI 的显式副本**。它们的作用是
在构建不再分层拼装 `<machine/*.h>` 之后，让 ARM 继续可编译；它们还不是 ARM
的真实定义。

P2 会按 ARMv7-A 事实逐个替换：4KB 页、短描述符 L1/L2 页表、CPSR、异常向量、
TTBR0/TTBR1，以及 ARM 的 trap frame 布局。

- 构建通过 `-I kernel/arch/arm/include` 直接命中本目录；
- 这份副本是故意的：把当前对 x86 ABI 的依赖摆到明面上，而不是藏在构建期的
  回落逻辑里。
