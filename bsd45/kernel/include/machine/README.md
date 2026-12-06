# `kernel/include/machine` — architecture-neutral machine headers

## English

Only headers that do not depend on the CPU live here:

| File | Why it is neutral |
|---|---|
| `ansi.h` | `_BSD_*_T_` typedefs required by `<sys/types.h>` |
| `float.h` | `FLT_*` / `DBL_*` limits |
| `limits.h` | `CHAR_BIT`, `INT_MAX`, … pulled in by `<sys/param.h>` |
| `endian.h` | asks the compiler for the target byte order |
| `stdarg.h` | thin wrapper around the compiler's `<stdarg.h>` |

Machine-dependent headers live in `kernel/arch/<arch>/include/machine/`. Both
build systems include the arch directory directly; there is no three-layer
assembly and no fallback to `include/i386` any more (S506).

## 中文

本目录只放不依赖 CPU 的头：

| 文件 | 为什么与架构无关 |
|---|---|
| `ansi.h` | `<sys/types.h>` 需要的 `_BSD_*_T_` 类型定义 |
| `float.h` | `FLT_*` / `DBL_*` 极值 |
| `limits.h` | `<sys/param.h>` 引入的 `CHAR_BIT`、`INT_MAX` 等 |
| `endian.h` | 向编译器查询目标字节序 |
| `stdarg.h` | 编译器 `<stdarg.h>` 的薄包装 |

机器相关的头在 `kernel/arch/<arch>/include/machine/`。两个构建系统都直接
`-I` 对应 arch 目录；不再有三层拼装，也不再回落到 `include/i386`（S506）。
