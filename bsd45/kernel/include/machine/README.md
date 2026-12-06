# `kernel/include/machine` — architecture-independent machine headers

<!-- assembled at build time; only the arch-neutral headers live here -->

## English

`<machine/*.h>` is the classic 4.5BSD name for the machine-dependent header set.
It used to be a byte-for-byte copy of `include/i386/`, which meant every port
silently inherited x86 definitions and the two trees drifted apart (only
`segments.h` differed, in its `__attribute__((packed))` annotations).

That duplication is gone. `<machine/...>` is now **assembled by the build**:

```
build/inc/machine/  =  kernel/include/$ARCH/*.h              (per-arch base)
                    +  kernel/include/machine/*.h            (this directory)
                    +  kernel/arch/$ARCH/include/machine/*.h (per-port overrides)
```

Later steps overwrite earlier ones, so a port can replace a single header
without forking the whole set. If `kernel/include/$ARCH/` does not exist the
build falls back to `include/i386/` and prints a note — convenient while a new
port is still being brought up.

Only the architecture-neutral headers are checked in here:

| File | Why it is arch-neutral |
|---|---|
| `ansi.h` | `_BSD_*_T_` typedefs required by `<sys/types.h>`, `<sys/times.h>` |
| `float.h` | `FLT_*`/`DBL_*` limits |
| `limits.h` | `CHAR_BIT`, `INT_MAX`, … pulled in by `<sys/param.h>` |

Never add an x86 header here. Put the x86 one in `include/i386/`; put a port
override in `kernel/arch/<port>/include/machine/`.

## 中文

`<machine/*.h>` 是 4.5BSD 里「机器相关头文件」的传统目录名。它原本是
`include/i386/` 的逐字节副本，结果是每个端口都悄悄继承了 x86 的定义，而两棵
树还会各自漂移（当时只有 `segments.h` 不同，差在 `__attribute__((packed))`）。

这份重复已经去掉了，`<machine/...>` 现在由构建过程**组装**：

```
build/inc/machine/  =  kernel/include/$ARCH/*.h              （各架构基准）
                    +  kernel/include/machine/*.h            （本目录）
                    +  kernel/arch/$ARCH/include/machine/*.h （端口覆盖层）
```

后面的覆盖前面的，所以某个端口只想替换一个头时，不必复制整套。
如果 `kernel/include/$ARCH/` 不存在，构建会回落到 `include/i386/` 并打印提示——
新端口尚未成型时这很方便。

本目录只保留与架构无关的头：

| 文件 | 为什么与架构无关 |
|---|---|
| `ansi.h` | `<sys/types.h>`、`<sys/times.h>` 需要的 `_BSD_*_T_` 类型定义 |
| `float.h` | `FLT_*`/`DBL_*` 极值 |
| `limits.h` | `<sys/param.h>` 引入的 `CHAR_BIT`、`INT_MAX` 等 |

不要往这里放 x86 的头。x86 的放 `include/i386/`，端口自己的放
`kernel/arch/<port>/include/machine/`。

## 第一个从通用层搬下来的机器头：`sysregs.h`（S487）

`struct sysregs`（保存的用户上下文）原来直接写在通用头 `<sys/platform.h>` 里，
等于把 syscall/trap 边界的**数据布局**钉成 x86：`ds, es, edi, esi, ebp, esp,
ebx, edx, ecx, eax, eip, cs, eflags, uesp, ss`。

现在它的定义在 `kernel/include/i386/sysregs.h`，`<sys/platform.h>` 只做
`#include <machine/sysregs.h>`。通用代码继续写 `struct sysregs *`，看不到布局；
一个端口要换帧格式，只需提供自己的 `machine/sysregs.h`（字段顺序必须与该端口
`usermode_asm.s` 的 push 顺序一致，`resume_user()` 按这个顺序 pop）。

七个新端口目前**仍然继承 i386 的这个文件**——和它们继承其余机器头是同一个状态，
写在这里是为了别让人误以为已经分叉。

