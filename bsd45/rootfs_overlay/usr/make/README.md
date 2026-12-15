# BSD45 make（SSCLI 移植用的构建引擎）

本目录是给 BSD45 客机自带的一份 `make` 实现。放在这里的原因很简单：客机是
4.5BSD 时代的用户态——1993 年的 gcc 2.3.3 只能编 C，libc 来自 4.4BSD-Lite2，
没有 perl、没有 autoconf，也没有 GNU make 需要的引导链。而 SSCLI 2.0 的
`buildall` / `makefile.in` 只用到 make 的一个规矩子集，所以这里直接对着 BSD45
的 libc 把那个子集实现出来。

- 源码：`bsd45/rootfs_overlay/usr/make/make.c`（纯 C89，纯 ASCII，客机自己的 gcc 也能编；
  打包后客机里只有自测工程 `test/`，源码本身不进 ISO）
- 二进制：`/bin/make`（由 `bsd45/tools/build_make.ps1` 交叉链接后放进
  `rootfs_overlay/bin/make`，打包进 ISO 与 JLFS rootfs）
- 自测工程：`/usr/make/test/`（仓库内 `bsd45/rootfs_overlay/usr/make/test/`；另有 ISO 探针工程
  `bsd45/rootfs_overlay/usr/src/make/test/`，客机内路径 `/usr/src/make/test/`）

## 用法

```
make [-f makefile] [-C dir] [-nsiBkwv] [-j n] [target ...] [VAR=VALUE ...]
```

| 选项 | 含义 |
| --- | --- |
| `-f file` | 指定 makefile（默认依次找 `makefile`、`Makefile`、`GNUmakefile`） |
| `-C dir` | 先切换目录 |
| `-n` | 只打印命令不执行 |
| `-s` | 不打印命令 |
| `-i` | 忽略命令错误 |
| `-k` | 一个目标失败后继续做其它目标 |
| `-B` | 无条件重建 |
| `-w` | 引用未定义变量时告警 |
| `-j n` | 同时最多跑 n 个目标的 recipe；不带数字的 `-j` 表示不限数量（内部上限 64）；默认（不给 `-j`）为串行，`-j 1` 与串行行为、输出顺序一致 |

### 并行语义

- 一个目标只在全部前置依赖（含 order-only）成功结束后才会被派发；前置失败的目标不会执行其 recipe。
- 不加 `-k` 时，出现失败即停止派发新作业，已在跑的作业收尾回收，整体退出码非 0；加 `-k` 时其它独立分支继续构建。
- 单个目标的 recipe 内部仍逐行串行，一行出错即停；并行粒度是"目标"，不是 recipe 内的单行命令。
- `-n` 干跑只回显命令，不 fork 子进程。

## 支持的语法

- 规则：`target: deps`、一行多个目标、`|` 之后的 order-only 依赖
- 模式规则：`%.o: %.c`；老式后缀规则 `.c.o`（`.c .s .S .y .l .cc .C`）
- 变量：`=`、`:=`、`+=`、`?=`；命令行 `VAR=VALUE`（优先级高于 makefile，
  与 GNU make 一致）；环境变量导入；`$(VAR:%.c=%.o)` 替换引用
- 自动变量：`$@ $< $^ $? $*`，以及 `$(@D) $(@F) $(<D) $(<F)`
- 指令：`include`、`-include`、`sinclude`、`ifeq/ifneq/ifdef/ifndef/else/endif`、
  `export`、`unexport`、`.PHONY`、`.SUFFIXES`、`.SILENT`、`.IGNORE`
- 函数：`subst patsubst strip findstring filter filter-out sort word wordlist
  words firstword lastword dir notdir suffix basename addprefix addsuffix
  wildcard foreach if call shell origin value info warning error`

## 明确不支持（SSCLI 用不到）

`$(eval)`、目标专属变量、`VPATH`、双冒号规则、归档成员语法
（`lib.a(member.o)`）、`define/endef` 多行定义（当作空操作跳过）。

## 与客机 libc 的两处适配

1. **不用 `exit()`，改用 `fflush` + `_exit`。** 客机 `libc.a` 里 `lc_exit.o`
   引用 `__atexit`，`lc_atexit.o` 定义的却是 `___atexit`（两套符号命名），
   凡是拉进 `exit()` 的程序都会链接失败。
2. **不用 `popen`/`system`，改用 `fork` + `execve` + `wait4`。** 客机 libc 里
   没有这两个函数；`$(shell ...)` 的输出通过临时文件 `/tmp/.make-sh-<pid>`
   读回。

## 自测

在客机里：

```
make -f /usr/src/make/test/makefile
```

它会用客机自己的 gcc 编两个 .c、链成 `/tmp/t-app` 并运行。构建产物写 `/tmp`，
因为 live ISO 的 `/` 是只读的。