# BSD45 客机内 C 工具链与自举 make（S575）

目标：把 SSCLI 2.0（Rotor）移植到 BSD45，且**编译发生在 QEMU 客机内**，不在 Windows 宿主交叉编译。
这一阶段把"客机能自己编译并运行一个多文件 C 工程"这条链路打通，作为移植 SSCLI 的地基。

## 1. 客机工具链现状

`rootfs_overlay/usr/bin/` 提供 1993 年的 gcc 2.3.3 全套：

| 组件 | 说明 |
| --- | --- |
| `gcc` | 驱动，仅 C（STARTFILE_SPEC 硬编码依赖 `crt0.o`） |
| `cpp` / `cc1` / `ccom` | 预处理与 C 前端 |
| `as` / `ld` / `ar` / `ranlib` | 汇编、链接、归档 |
| `yacc` / `flex` | 语法工具（客机内自举用得上） |
| `cfront10/121/20` | 前标准 C++，不支持 namespace/exception，`clr/` 用不了；PAL 的 5 个 `.cpp` 可以。**已降为备选**——主线改 EDG 3.0，见 `sscli-port.md` 阶段 C |

**没有** `cc1plus`/`g++`、`make`、`perl`、`tar`。因此需要一个 BSD45 自己的 make。

## 2. 打通链路上修掉的四个真问题

1. **execve 参数上限过小**：`kern_exec.c` 用 `user_str(p, b, 128)` 且 `argbuf[8192]`，而 gcc 拉起 ld 时带很长的 `-L/usr/lib/gcc-lib/...`，直接 EFAULT。
   → `um_private.h` 新增 `EXEC_STRMAX 512` / `EXEC_ARGBUF 16384`，`kern_exec.c` 改用这两个宏。
2. **`crt0.o` 缺失导致链接失败**：1993 gcc 的 STARTFILE_SPEC 无条件找 `crt0.o`。自己写空对象能过链接但运行 SIGSEGV（`_start` 没链进来，入口落到 `.text` 首字节）。
   → 正解是从 `libc.a` 里 `ar x` 出它自带的 `crt0.o`（elf32-i386、`T _start`、引用 `_environ`/`_exit`），装成 `/usr/lib/crt0.o`。
3. **完全没有头文件**：`rootfs_overlay/usr/include` 为空。新增 `tools/stage_guest_headers.ps1`，把 `libc/include` 的 4.4BSD 头树按 ISO9660 level 1 可表示的名字（≤8 字符、单点）筛进镜像，共 177 个文件，并生成 `errno.h`/`fcntl.h` 转发 shim。
4. **libc.a 符号两套命名混用**：i386/COFF 前缀版与 amd64/ELF 版混在一个归档里（`lc_exit.o` 要 `__atexit` 而 `lc_atexit.o` 定义 `___atexit`）。
   → 备份 `build/shobj` 为 `shobj.mixed`，重跑 `build_sh.ps1 -Target sh` 得到纯 i386 目标文件，再 `build_bsdtools_guest.ps1 -Tool libc` 重出 `rootfs_overlay/usr/lib/libc.a`（207,076 字节 / 125 成员，符号自洽）。

另外 `build_iso.ps1` 的 overlay 覆盖复制有嵌套 bug（`/bin/make` 被复制成 `/bin/bin/make`），已改为"先建目录、再合并内容"。

## 3. BSD45 make

源码：`rootfs_overlay/usr/src/make/make.c`（单文件 C89、纯 ASCII，约 2200 行）。
宿主侧构建脚本：`tools/build_make.ps1`（mingw gcc 编译 → `ld -m i386pe -Ttext 0x08048000` 与 125 个 libc 目标对象链接 → `objcopy -O elf32-i386`）。
产物：`rootfs_overlay/bin/make`（154,320 字节静态 ELF32），客机内路径 `/bin/make`。

支持：规则/多目标/order-only、模式规则 `%.o: %.c`、后缀规则、`= := += ?=`、命令行变量优先、`$(VAR:%.c=%.o)`、`$@ $< $^ $? $*` 与 `$(@D) $(@F)`、`include`、`ifeq/ifneq/ifdef/ifndef`、`export`、`.PHONY/.SUFFIXES/.SILENT/.IGNORE/.DEFAULT_GOAL`，以及 subst patsubst strip findstring filter sort word words firstword dir notdir suffix basename addprefix addsuffix wildcard foreach if call shell origin value info warning error。
不支持（已写进 make 的 README）：并行 `-j`、`$(eval)`、目标专属变量、VPATH、双冒号规则、归档成员、`define/endef`。

### 联调中修掉的三个真 bug

1. **展开深度算错**：跳过 `$(` 却未计深度，`$(wildcard $(SRCDIR)/*.c)` 被截成 `/*.c)`。改为无条件计数所有括号。
2. **use-after-free（本轮最后一个）**：`run_recipe` 把依赖名指针塞进 `Words` 后 `words_free()`，而这些指针归 `build()` 所有，于是 `$<`/`$^` 指向被回收的堆（表现为 `gcc -O -c $(CC) $(CFLAGS) -c ...` 这种串味）。改为新增 `join_strings()`——只拼接、不接管所有权。
3. **`.PHONY` 目标被误判为缺失**：`all: $(BIN)` 加 `.PHONY: all` 时，`all` 没有 recipe 也不存在文件，构建完依赖后仍报 `No rule to make target 'all'`。改为 phony 目标不参与该报错分支。

## 4. 客机实测（可复现）

镜像内固定探针工程：`/usr/src/make/test/{makefile,hello.c,util.c}`（文件名全小写，因为 ISO9660 全小写 + 客机 isofs 驱动大小写敏感）。

```
/bin/make -C /usr/src/make/test
  /usr/bin/gcc -O -c /usr/src/make/test/hello.c -o /tmp/t-hello.o
  /usr/bin/gcc -O -c /usr/src/make/test/util.c -o /tmp/t-util.o
  /usr/bin/gcc /tmp/t-hello.o /tmp/t-util.o -o /tmp/t-app
  link: /tmp/t-app from 2 object(s)

/bin/make -C /usr/src/make/test
  make: Nothing to be done for `all'.        # 增量不重建

/bin/make -C /usr/src/make/test run
  util: banner from make self-test
  hello from a makefile: 20 + 22 = 42 (argc=1)

/bin/make -C /usr/src/make/test show
  SRCS = /usr/src/make/test/hello.c /usr/src/make/test/util.c
  first = /tmp/t-hello.o
  suffixes = .c .c
```

即：客机内用客机 gcc 编译两个 `.c`、链接、运行、二次调用正确跳过——make 与 C 工具链都可用。

## 5. 下一步（SSCLI 本体）

- 缺 C++ 前端曾是硬约束：客机只有 cfront（前标准 C++），SSCLI 的 `clr/` 用 namespace/exception。**路线已于 2026-12-15 定稿为 EDG 3.0（2002 tag）客机内自举**（详见 [`sscli-port.md`](sscli-port.md) 阶段 C）：EDG 3.0 的 `src/*.c` 是**纯 C89**（59 个文件，剥注释后 namespace/class/template/异常/RTTI/新式转型全为 0，宿主严格 C89 检查 59/59 通过），客机 gcc 2.3.3 可直接编译，再用它自带的 C 生成后端把 C++ 翻成 C 交回 gcc 2.3.3。
- **gcc 2.95.3 自举已放弃**（用户 2026-12-15 拍板）：它是 1999 年的 autoconf 2.13 + `fixinc` + `libstdc++` 三级自举，在 4.4BSD 上坑多、耗 3–6 小时机时，而 EDG 3.0 用一个循环编 59 个 C 文件即可。cfront 3.0.3 降为备选（仅兜底 PAL 的 5 个 `.cpp`）。
- live CD 的 `/` 是 iso9660 只读、`/tmp` 是 tmpfs，没有持久可写盘；116 MB 源码整树又不能塞进 64 MiB JLFS。需要先解决"源码怎么进客机 + 可写盘"。