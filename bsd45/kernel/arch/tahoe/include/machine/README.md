# `kernel/arch/tahoe/include/machine` — tahoe machine-header overrides

## English

Put a header here **only** when it genuinely differs from `kernel/include/i386/`.
The build assembles `<machine/*.h>` in three layers, later wins:

```
kernel/include/$ARCH/*.h
kernel/include/machine/*.h              (arch-neutral: ansi, float, limits)
kernel/arch/$ARCH/include/machine/*.h   (this directory)
```

A file placed here therefore replaces the base copy for this port alone, without
forking all 23 headers. Leaving the directory empty is the correct state while
the port still shares the x86 definitions.

## 中文

只有当某个头**确实**与 `kernel/include/i386/` 不同时才放这里。构建时 `<machine/*.h>`
按三层组装，后面的覆盖前面的：

```
kernel/include/$ARCH/*.h
kernel/include/machine/*.h              （架构无关：ansi、float、limits）
kernel/arch/$ARCH/include/machine/*.h   （本目录）
```

放在这里的文件只替换本端口的基准副本，不必把 23 个头整份复制。
在端口仍沿用 x86 定义时，本目录保持为空才是正确状态。
