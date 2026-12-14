# SSCLI 2.0 移植到 BSD45（在客机内编译）

> **今日技术路线（2026-12-15 定稿，本文件最重要的一节）**
>
> 一句话：**C++ 前端用 EDG 3.0（2002 tag），在 QEMU 的 BSD45 客机内用客机自带
> 的 gcc 2.3.3 直接编译**；`gcc 2.95.3` 自举**放弃**；`cfront 3.0.3` **出局**
> （它的源码是 C++，客机编不了，见下文更正）。
>
> 三次改线的顺序，以及每次的依据：

| # | 路线 | 结果 | 依据 |
|---|---|---|---|
| 1 | 客机内自举 gcc 2.95.3 拿 `cc1plus` | **放弃**（2026-12-15） | 1999 年的 autoconf 2.13 + `fixinc` + `libstdc++`，4.4BSD 上坑多，3–6 小时机时，且等价问题已有一条更短的路 |
| 2 | cfront 3.0.3 预翻译 C 源码，客机 gcc 直编 | **出局**（2026-12-15 更正） | `rootfs_overlay/usr/C++ 3.0.3/source/src` 实测是 **C++ 源码**：225 处 `class X`、20 处 `operator new`、2607 行 `//` 注释。用 gcc 2.3.3 编不了，"预翻译 C"这个前提本身是错的 |
| 3 | **EDG 3.0（2002 tag）客机内编译** | **主线，进行中** | 源码是纯 C89，59/59 文件严格 C89 零错误；自带 C 生成后端，把 C++ 翻成 C 再交回 gcc 2.3.3 |

关于第 2 条要特别说明：仓库里那棵树**保留**（1322 个文件已入库，作为历史参考与
cfront 运行时研究素材），但它**不再是任何阶段的依赖**。cfront 3.0.3 支持模板 /
多继承 / 默认参数是真的，可是"客机能编出 cfront"是假的 —— 它自己需要 C++ 编译器。

### 为什么 EDG 3.0 能行，2026 年开源的最新版不行

同一家公司、同一份代码，隔了 24 年，方言完全相反：

| | EDG 3.0（2002-05-09，commit `cafd8bd`） | EDG 最新版（2026-09-30 开源） |
|---|---|---|
| `src/*.c` | 59 个，277,587 行，15.4 MB | 75 个，81.7 MB |
| `namespace`（剥注释后） | **0** | 75 / 75 文件 |
| `class` / `template<` | **0** / **0** | 0 / 40 |
| `try` / `catch` / `throw` | **0** | 有 |
| `typeid` / `dynamic_cast` / `static_cast` 家族 | **0** | 有 |
| `bool` / `inline` / `new` / `::` | **0** | 有 |
| 构建要求 | 任意 C89 编译器 | g++ >= 5.2.0（C++14） |

统计方法：先剥掉注释与字符串再匹配。原始文本里 `delete` 有 219 次命中，全部在
注释里（"deletes the temporary file"）；`//` 出现在 26 个文件，代码里为 0。

### 硬证据：严格 C89 语法检查 59 / 59 通过

宿主 gcc 16.2.0 只当"替身检查器"，`-std=c89 -pedantic-errors`（任何 C99 特性一律
判 error），逐文件 `-fsyntax-only`：

```
files=59  bad=0  errors=0
gcc -std=c89 -pedantic-errors -DEDG_WIN32=0 -fsyntax-only -I. <file>.c
```

`-DEDG_WIN32=0` 只因为宿主是 MinGW：`basics.h` 从 `_WIN32` 推 `EDG_WIN32`，而
`__GNUC__` 同时为真就撞上"MSVC 与 GCC 不能同时是生成目标"的 `#error`。客机上
`EDG_WIN32` 天然为 0，不会触发。

### 为 BSD45 改了什么（全部在 `rootfs_overlay/usr/edg30/src/defines.h`）

| 改动 | 原因 |
|---|---|
| `TYPE_FOR_AN_INTEGER_VALUE` `unsigned long long` → `unsigned long`（signed 同理，`MAX_/MIN_` 与 `%lld` → `%ld`） | C89 与 gcc 2.3.3 都没有 `long long`，4.4BSD/i386 也没有 64 位整型 |
| `LONG_LONG_ALLOWED` 1 → 0 | 后端吐出的 C 要直接交给 gcc 2.3.3 |
| `TARG_JMP_BUF_NUM_ELEMENTS` 39 → 10 | `libc/include/setjmp.h` 里 i386 的 `_JBLEN` |
| 删掉 `IGNORE_CARRIAGE_RETURN_IN_SOURCE` | `host_envir.h` 已定义，重复定义在 `-Werror` 下是硬错误 |

刻意不动：gcc 的位域分配模型（`TARG_BIT_FIELD_CONTAINER_SIZE -1`）、
`C_GEN_BE_GENERATES_ANSI_C 1`、`TARG_ALIGNOF_DOUBLE 4`、`TARG_SIZEOF_LONG_DOUBLE 12`
—— 这些正是让生成的 C 与客机 gcc 布局一致的前提。

### 代码位置与入口

| 东西 | 位置 |
|---|---|
| EDG 3.0 全树（src + include_c++ + include_c99 + lib_src + util，210 文件 16.1 MB） | `rootfs_overlay/usr/edg30/` |
| BSD45 配置 | `rootfs_overlay/usr/edg30/src/defines.h`（原版留 `defines_internal.h.orig`） |
| 客机内构建脚本 | `rootfs_overlay/usr/edg30/build_edg.sh`（59 个文件名全写死，一条 `gcc -c`） |
| 阶段 B 的 PAL 移植树与 makefile | `build/pal-c89/`、`tools/sscli-port/makefile.bsd45` |

### 判据（下一阶段，还没做）

客机内 `/bin/sh build_edg.sh` 之后：`cfe` 链接成功 → 编一个用 namespace + 异常的
`.cpp` → 吐出 C → 把那份 C 交给 gcc 2.3.3 编成 `a.out` 并跑起来。这一步通了，
"客机内 C++98 闭环"才算成立。

### 全部链接（本节判断的依据，含用户提供的）

| 用途 | 链接 |
|---|---|
| 2002 tag（本次主线） | <https://github.com/edgcpp/compiler/tree/3.0> |
| tag 列表页（方言普查用） | <https://github.com/edgcpp/compiler/tags> |
| 源码仓库 | <https://github.com/edgcpp/compiler> |
| 最新版构建要求（对比证据） | <https://github.com/edgcpp/compiler/blob/main/BUILD.md> |
| README（含 C 后端说明） | <https://github.com/edgcpp/compiler/blob/main/README.md> |
| 项目主页 / 过渡说明 | <https://edgcpp.org/> 、<https://edgcpp.org/announcement/> |
| C++ Alliance 接收说明 | <https://cppalliance.org/newsmedia/video-gallery/saving-four-decades-of-c-compiler-engineering/> |
| 社区 "TinyCC → EDG → GCC" 自举链讨论 | <https://logs.guix.gnu.org/bootstrappable/2026-10-01.log> |
| 旧 C++/cfront 源码（用户提供） | <https://softwarepreservation.computerhistory.org> |


目标：把 `shared-source-cli-2.0`（微软 SSCLI/Rotor 2.0）移植到 BSD45。
硬约束：**编译发生在 QEMU 客机内**，不在 Windows 宿主交叉编译；客机工具链是
`rootfs_overlay/usr/bin` 那套 gcc 2.3.3；客机没有 make，用自实现的
`/bin/make`（见 [`guest-c-toolchain.md`](guest-c-toolchain.md)）。

本文件按阶段记录：已完成的阶段给证据，未完成的给方案与判据。

---

## 阶段 A：客机可写盘 + 源码进客机（已完成，S575-A）

### 为什么必须解决"可写盘"

live CD 的 `/` 是 iso9660 只读，`/tmp` 是 tmpfs（掉电即失），客机原本没有任何
持久可写空间。而源码走 ISO 也不行：`mkisofs -iso-level 1` 会把名字全部转小写、
8.3 截断、超过 6 层丢弃，SSCLI 有 8266 个文件、最长文件名 52 字符、最长相对路径
98 字符，进 CD 就被打烂。

做法：宿主侧把源码打成一块 **JLFS（可写 4.4BSD FFS）磁盘镜像**，作为 QEMU
主通道主盘挂给客机；内核启动时探测 ATA 主盘并把 JLFS 挂到 `/mnt`
（`kernel/sys/glue.c` 里的既有逻辑），于是源码在客机里就是 `/mnt/sscli`，
且整块盘可读可写。

```powershell
powershell -NoProfile -File tools\mk_sscli_jlfs.ps1          # -> build\sscli.jlfs (512 MiB)
powershell -NoProfile -File tools\boot_disk.ps1 -Hda build\sscli.jlfs -Keys 'ls /mnt/sscli'
```

### 阶段 A 修掉的三个真问题

1. **单段名字上限 48 字节**（`kernel/fs/vfs.c`、`vfs_cache.c`、`vfs.h`）
   SSCLI 的文件名最长 52 字符（如
   `applicationdirectorymembershipcondition.cs`），旧内核在 `vfs_namei()` 里
   遇到 `n >= sizeof(name)` 直接回 `-ENOENT`，这些文件根本打不开。
   修法：新增 `VFS_NAMELEN 96`，`vfs_namei()`/`vfs_create()`/`vfs_remove()`/
   `vfs_rename()`/`vfs_lookup_parent()` 的每段缓冲统一用它，名字缓存
   `NC_NAMELEN` 改为 `VFS_NAMELEN + 8`（放不下的名字不缓存，安全）。
   整条路径仍受 256 字节 `kstr` 缓冲约束，文件系统侧没有新增限制
   （JLFS/FFS 的 `d_namlen` 是 u16）。

2. **JLFS 位图缓冲把镜像卡在 64 MiB**（`kernel/fs/jlfs/jlfs.c`）
   位图大小是 `64 + ipg/8 + fs_size/4096`，旧的静态数组只有 17,920 字节，
   于是一个 512 MiB 的源码盘在挂载时被 `jlfs: cg too large` 拒绝。
   第一次尝试把它静态改成 512 KiB，**下一次启动就 panic**：
   `panic: device window .. overlaps scratch ..`。
   根因不是猜测出来的——`jlfs.c` 自己的注释就写着内核 `.bss` 决定
   `atdevbase`，而 `glue.c` 的布局护栏在 1 MB 设备窗口顶到
   `KVA_SCRATCH_BASE`（0xFE300000）时立即 panic，余量只有几十 KB；
   这次启动日志里 `VM: virtual_avail fe267000` 正好证明余量约 612 KB，
   512 KB 的静态数组必然顶穿。
   最终修法：位图改为**挂载时从内核堆分配**（`malloc(f_cgsize, M_TEMP,
   M_WAITOK)`），`JLFS_CGMAX`（512 KiB）只作为接受的最大几何（≈2 GiB 镜像）的
   上界，`.bss` 不再增长；`cg_flush()` 增加 `f_cg == 0` 保护。

3. **镜像布局把 inode 表钉在 frag 64**（`hdd/mkjlfs.ps1`）
   CG 块原来必须塞在 `csaddr`(frag 24) 与 inode 表(frag 64) 之间，即
   ≤20,480 字节，于是碎片位图上限 ~18 KB → 镜像上限 ~75 MB。
   修法：`iblkno` 改为"紧跟 CG 块之后"算出（`ceil((csaddr*512 + cgSize)/4096)*8`）。
   64 MiB 老镜像算出来仍是 frag 64，与旧布局逐字节一致（向后兼容）。

### 阶段 A 的证据（客机实测，8 次启动取样）

```
jlfs: mounted bsize 4096 fsize 512 frag 8 ipg 16384
ata: ATA disk 1048576 sectors, JLFS mounted (rw)
/mnt jlfs rw                                  # df 三段：/ iso9660 ro，/tmp tmpfs rw，/mnt jlfs rw
sscli                                         # ls /mnt
bcl classlibnative dacupdatedll debug ...     # ls /mnt/sscli/clr/src
// ==++==                                     # cat 52 字符名文件成功（旧内核此处 ENOENT）
wtest2.sh                                     # cp /mnt/sscli/env.sh /mnt/wtest2.sh 成功后可见
hello from a makefile: 20 + 22 = 42 (argc=1)  # 同一次启动里 /bin/make 仍正常（无回归）
```

回归门禁：全量 26 套 **25 PASSED / 0 FAILED / 1 SKIP**（`test_ipl` 恒 SKIP）。
`tools/test_hdd_install.ps1` 的 phase 2 报 `DISK BOOT FAILED`，用**基线内核**
（`git stash` 掉本轮改动、sha256 `6BAADF0B…`）跑同一脚本得到逐字相同的输出——
它断言的是 `root: FFS on ATA disk`，而安装写出的是 JLFS，属于脚本判据过期，
不是本轮回归。

镜像内容：8266 个文件 / 121,934,980 字节，inode 8,804/16,384，剩余
414,935,932 字节给构建产物。

---

## 阶段 B：客机内构建 PAL（已完成，S575-B）

`pal/unix` 是 C 源码，是整棵 SSCLI 里唯一能直接用客机 gcc 2.3.3 编译的部分，
也是验证"make + gcc 能处理真实工程规模"的最小闭环。

结果：**44 个 PAL C 对象在客机内全部编过**，`/usr/bin/ar -rc` + `ranlib` 产出
`librotor_pal.a`，客机内 `/usr/bin/ar t` 列出 44 个成员。全程无宿主编译参与，
日志在 `build/pal*.log`。

这一阶段真正修掉的 bug（都是日志定位，不是猜）：

- **`ar` 归档失败 `temporary file: No space left on device`**：`ar` 重写归档时把
  临时文件落在 `/tmp/ar.XXXXXX`，而客机 `/tmp` 是 16 节点 x 64 KiB 的玩具 tmpfs。
  4.4BSD `ar` 认 `TMPDIR`，给 `makefile.bsd45` 的归档行加 `TMPDIR=/mnt/tmp` 后一次过。
- **`_SC_* undeclared`**：`build_sh.ps1` 的 `Prepare-Headers` 有"`errno.h` 已存在
  就 return"的早退，`build/incu` 里的旧 `unistd.h` 一直生效（编译用 `-nostdinc`）。
  改成按最新头文件 mtime 与 `.stamp` 比较。
- **`siginfo_t` / `si_addr` 缺失**：`HAVE_SIGINFO_T 0` 时 PAL 把 `siginfo_t` 退化成
  `void *`。补 4.4BSD-Lite2 的 `union sigval` + 真 `siginfo_t`（含 `si_addr`）+
  `SA_SIGINFO`，`struct sigaction` 改成 `union {__sa_handler; __sa_sigaction;}`
  + 宏 —— **布局逐字节不变**，与内核头仍 ABI 一致。
- **`context.h:141 parse error before '*'`**：该头用 `siginfo_t` 却不包含
  `<signal.h>`，而 `exception/signal.c` 是先 `context.h` 后 `<signal.h>`；让头自包含。

另补齐的客机 C 库缺口：`pthread_key_*` / `pthread_rwlock_*`（rwlock 用 mutex 伪装，
读者串行）、`dlfcn.h`、`syslog.h`、`ucontext.h`（`mc_*` 12+1 字段）、
`sys/ucontext.h`、`sys/vmparam.h`、`MAP_FAILED`、`tzname`、`copysign`、`timegm`、
6 个 4.4BSD 缺失的 `_SC_*`。

已知风险：1993 年的 gcc 2.3.3 不支持 C99（`//` 注释、声明与语句混排、
`inline`、`long long`、变长数组），PAL 里 2005 年的代码会撞上；处理办法是
逐条改成 C89，而不是放宽工具链。

## 阶段 C：C++ 前端 —— 主线改为 EDG 3.0（2002 tag）客机内自举（S575-C，2026-12-15 决定）

**路线变更（定稿）**：放弃"客机内自举 gcc 2.95.3"，改用 **EDG 3.0**
（tag `3.0`，2002-05-09，commit `cafd8bd`）作为 C++ 前端。理由不是偏好，是实测：
**它的源码是 C 写的，严格 C89 干净，客机的 gcc 2.3.3 直接就能编。**

| 环节 | 用什么 | 状态 |
|---|---|---|
| C 编译器 | 客机自带 gcc 2.3.3 | 已可用（阶段 B 用它编过 44 个 PAL 对象） |
| C++ 前端 | **EDG 3.0**（`src/*.c` 59 个文件，C89） | 主线，宿主语法验证已 59/59 通过，客机内编译待做 |
| C++ 到机器码 | EDG 的 C 生成后端（`c_gen_be.c`）先翻成 C，再由 gcc 2.3.3 编 | 主线 |
| gcc 2.95.3 自举 | —— | **放弃**（用户 2026-12-15 拍板） |
| cfront 3.0.3 | 只在 EDG 3.0 卡住时兜底 PAL 的 5 个 `.cpp` | 降为备选 |

### 为什么 EDG 3.0 能行，而 2026 年开源的最新版不行

同一家公司、同一份代码，隔了 24 年，方言完全相反：

| | EDG 3.0（2002-05-09，tag `3.0`） | EDG 最新版（2026-09-30 开源） |
|---|---|---|
| `src/*.c` | 59 个，27.8 万行，15.4 MB | 75 个，81.7 MB |
| `namespace` | **0** | 75 / 75 文件 |
| `class` / `template<` | **0** / **0** | 0 / 40 |
| `try` / `catch` / `throw` | **0** | 有 |
| `typeid` / `dynamic_cast` / `static_cast` 家族 | **0** | 有 |
| `bool` / `inline` / `new` / `::` | **0** | 有 |
| 构建要求 | 任意 C89 编译器 | g++ >= 5.2.0（C++14） |

统计方法：先剥掉注释与字符串再匹配（脚本 `work/edg30/analyze.py`）。原始文本里
`delete` 有 219 次命中，全部落在注释里（"deletes the file" 之类）；`//` 在 26 个
文件里出现，也都在注释或字符串内 —— 剥完即为 0。

### 硬证据：严格 C89 语法检查 59 / 59 通过

用宿主 gcc 16.2.0 当"替身检查器"，`-std=c89 -pedantic-errors`（任何 C99 特性一律判
error），逐个文件 `-fsyntax-only`：

```
C89(EDG_WIN32=0): files=59  bad=0  errors=0
命令: gcc -std=c89 -pedantic-errors -DEDG_WIN32=0 -fsyntax-only -I probe probe\X.c
```

过程中只暴露两处真实的移植点（都已改）：

1. `defines.h` 与 `host_envir.h` 重复定义 `IGNORE_CARRIAGE_RETURN_IN_SOURCE` ——
   删掉 `defines.h` 里那一行；
2. `TYPE_FOR_AN_INTEGER_VALUE` / `TYPE_FOR_A_SIGNED_INTEGER_VALUE` 用了
   `unsigned long long` / `long long` —— C89 与 gcc 2.3.3 都没有，降为
   `unsigned long` / `long`。

另外那个 `#error MSVC_IS_GENERATED_CODE_TARGET and GCC_IS_GENERATED_CODE_TARGET
may not both be TRUE` 是**宿主 MinGW 的假警报**（`EDG_WIN32` 自动为真 + `__GNUC__`
为真）。客机上 `EDG_WIN32` 为假，本来不会触发；检查时加 `-DEDG_WIN32=0` 即归零。

### 为什么这条路线优于自举 gcc 2.95.3

| | 自举 gcc 2.95.3 | EDG 3.0 直接编 |
|---|---|---|
| 前置 | 要先用 C 编译器假装成 C++ 编译器（靠 `cp/*.c` 是 C 绕开鸡生蛋） | 只要 C89 编译器，客机已有 |
| 工作量 | 三级自举 + 3–6 小时机时 + 大量 1999 年 GCC 的宿主适配 | 循环编 59 个 C 文件 + 配一份 `defines.h` |
| 失败模式 | autoconf 2.13、`fixinc`、`libstdc++` 在 4.4BSD 上坑极多 | 纯 C89、无构建系统 |
| 产出 | C++98 编译器 | C++98 前端 + C 后端（EDG 3.0 实现的正是 C++98 时代方言） |
| 后续升级 | 想上 C++20 还要再来三级 | 换新版前端即可（前提是先有 C++14 编译器） |

### 客机内落地步骤

1. 把 `compiler-3.0/{src,include_c++,include_c99,lib_src,util}` 打进 JLFS（必须
   真名；ISO 走 `-iso-level 1`，深层目录会被直接丢弃）；
2. 客机内 `cd /mnt/edg/src`，用 `/usr/bin/gcc -c` 配一份 C89 的 `defines.h` preset
   编出前端目标文件；
3. 链接成 `edg`，先编一个 `hello.cpp`，确认能吐出 C；
4. 把吐出的 C 交给 gcc 2.3.3 编成 `a.out` 并跑起来 —— 这是"客机内 C++ 闭环"的判据；
5. 拿 `clr/src/vm` 的真实文件试（它用 namespace / 异常 / RTTI，正是 EDG 3.0 的菜）。

### 风险与待验证项（不猜，逐条列清）

- **未验证**：`lib_src`（自带 C++ 运行库）与 `util`（prelinker、`eccp.sh` 等）在
  4.4BSD 上是否必需、能否编过；
- **未验证**：C 后端吐出的 C 是 ANSI C 还是 K&R（开关 `C_GEN_BE_GENERATES_ANSI_C`
  存在，说明可切），gcc 2.3.3 吃不吃；
- **未验证**：链接期需要哪些符号（`src` 里是否有 `main`、驱动怎么起）；
- 整数字面量的内部表示降为 32 位（4.4BSD/i386 无 64 位整型），大常量要另行处理；
- `defines.h` 里 `EDG_WIN32`、`EDG_UNIX`、字节序、`PTR_SIZE` 等平台开关要按
  4.4BSD/i386 配 —— 这是主要手工活。

### 链接（本节判断的全部依据）

| 用途 | 链接 |
|---|---|
| 2002 tag（本次路线） | <https://github.com/edgcpp/compiler/tree/3.0> |
| 源码仓库 | <https://github.com/edgcpp/compiler> |
| 最新版构建要求（对比用） | <https://github.com/edgcpp/compiler/blob/main/BUILD.md> |
| 项目主页 / 过渡说明 | <https://edgcpp.org/> 、<https://edgcpp.org/announcement/> |
| C++ Alliance 接收说明 | <https://cppalliance.org/newsmedia/video-gallery/saving-four-decades-of-c-compiler-engineering/> |
| 旧 C++/cfront 源码 | <https://softwarepreservation.computerhistory.org> |

### 附录 A：2026 年最新版 EDG 与 cfront 的判定（历史论证，S575-C 前两轮）

用户提供的线索：Edison Design Group 的 C/C++ 前端已于 2026-09-30 公开源码
（Apache-2.0 + LLVM exception，由 C++ Alliance 做非营利托管）。这是一件真事，
也确实和我们相关，但**它不能替代 gcc 2.95.3 自举**，原因写在它的构建要求里。

链接（全部为本节判断的依据）：

| 用途 | 链接 |
|---|---|
| 源码仓库 | <https://github.com/edgcpp/compiler> |
| 项目主页 / 过渡说明 | <https://edgcpp.org/> 、<https://edgcpp.org/announcement/> |
| **构建要求（关键证据）** | <https://github.com/edgcpp/compiler/blob/main/BUILD.md> |
| README（含 C 后端说明） | <https://github.com/edgcpp/compiler/blob/main/README.md> |
| C++ Alliance 的接收说明 | <https://cppalliance.org/newsmedia/video-gallery/saving-four-decades-of-c-compiler-engineering/> |
| 社区关于 "TinyCC → EDG → GCC" 自举链的讨论 | <https://logs.guix.gnu.org/bootstrappable/2026-10-01.log> |
| 旧 C++/cfront 源码 | <https://softwarepreservation.computerhistory.org> |

`BUILD.md` 原文要求（不是转述）：Python 3.6+、CMake 3.19+，以及
**g++ 5.2.0 / clang 3.4 / MSVC 2017 或更新**；最省事的构建方式是
`g++ -std=c++14 *.c`。README 同时说明它自带 **C 代码生成后端**、C++ 源码
转换后端、prelinker、IL 读写工具、demangler。

于是三条路线，逐条判定：

| 路线 | 前置条件 | 是否满足"客机内编译"硬约束 | 结论 |
|---|---|---|---|
| **A. 客机内直接用 EDG 替掉 gcc 2.95.3** | 客机内先有 C++14 编译器（g++ ≥ 5.2） | 不成立 | **不可行**：客机现在连 C++98 都没有，这是"鸡生蛋"，EDG 比 gcc 2.95.3 要求更高，不是更低 |
| **B. 宿主跑 EDG，把 CLR 的 C++ 翻成 C，再进客机用 gcc 2.3.3 编** | 宿主有 C++14 工具链（本机 msys2 就有） | **不成立**（前端在 Windows 跑） | 只能作为"客机内实在走不通"时的兜底，且要先验证 EDG 产出的 C 是什么方言——多半用到 C99/C11，客机 gcc 2.3.3 未必吃得下 |
| **C. 等客机有了 gcc 4.x，再在客机内构建 EDG** | gcc 2.95.3 → gcc 3.4 → gcc 4.x 三级自举完成后 | 成立 | **可行但滞后**：这是"以后把 C++ 从 C++98 升到 C++20"的升级路线，不是现在这一关的解法 |

另外要澄清一件常被误解的事：**EDG 不是"可以摘出来补进 cfront 的模块"**。它是
独立完整的前端（自己的符号表与中间表示），与 cfront 3.0.3 那种"边解析边翻译
成 C"的直译式架构没有接口可接。所以"参考 EDG 源码给 cfront 补 namespace /
异常 / RTTI"在工程上等于重写，不是移植。

净结论（当时的判断，**已被本节开头的 EDG 3.0 路线取代**）：最新版 EDG 进不了客机，
cfront 3.0.3 只能兜底 PAL 的 5 个 `.cpp`。这两条判断只对"最新版 EDG"和"cfront"
成立；EDG **3.0** 是另一份代码（纯 C89），不走这一套结论。

#### 实测证据：EDG 源码到底需要什么方言（2026-12-15，本机 clone 后统计）

源码已取到本机 `work/edg`（`git clone --depth 1 --filter=blob:none`，
`src/` 下 **75 个 `.c`**，共 81.7 MB）。按关键字统计命中文件数：

| 关键字 | 命中 | 说明 |
|---|---|---|
| `namespace` | **75 / 75** | 每一个文件都用 |
| `constexpr` | 52 / 75 | C++11 |
| `template<` | 40 / 75 | 模板 |
| `nullptr` | 34 / 75 | C++11 |
| `class ` | 0 / 75 | 它用别的方式声明类型 |
| `bool ` | 0 / 75 | 同上 |

这组数字把两条路都堵死了：

- **cfront 3.0.3 编不了 EDG**：`namespace` 在 75 个文件里全部出现，而 cfront
  3.0.3 的 `NAMESPACE` 只是个保留 token（`token.h` 的 102），没有任何语义。
  第一个文件就会语法错误，不是"改几处"的量级。
- **gcc 2.95.3 也编不了 EDG**：`constexpr` / `nullptr` 是 C++11，
  gcc 2.95.3 只到 C++98 之前。

所以"cfront + EDG 组合"在技术上不成立，原因是**方向相反且方言不匹配**：
cfront 吃 1992 年的 C++、吐 C；EDG 吃 C++14、吐 C 或 IL。两者之间没有任何
可以对接的层（EDG 的 C 后端输出的是 C，cfront 的输入是 C++，接不上）。

**为什么偏偏是 gcc 2.95.3**：它是唯一一个"自己的 C++ 前端用 C 写成"的目标
编译器 —— `cp/*.c` 是 C 代码，客机的 gcc 2.3.3 能直接编，不需要先有 C++。
这就是 Rotor 官方在 FreeBSD 上用的组合，也是这条链里唯一不需要"鸡生蛋"的一环。

## 阶段 D：构建 CLR 与 mscorlib（C++ 走 EDG 3.0 翻 C）

`clr/src` 的 C++ 先用阶段 C 的 EDG 3.0 翻成 C，再由客机 gcc 2.3.3 编；`bcl` 的
C# 用刚编出的 `csc` 自举。多轮，预计 8–12 小时机时，含至少两轮失败重试。
前置条件是阶段 C 的 EDG 3.0 在客机内链接成功并能吐出可编译的 C。

## 明确不做

- 宿主 Windows 交叉编译 C#/CLR 产物再塞进 overlay（违背"客机内编译"这条硬约束）。
- 把 116 MB 源码整树放进 `rootfs_overlay/usr/src`：JLFS 镜像体积固定
  64 MiB（`payload 193728512 + reserve 4194304 exceeds image 67108864`）。
- 客机内的 ISO 打包工具（用户原话"不方便就算了"）：源码走 JLFS 盘，不需要它。

## 附录 B：EDG 各 tag 方言普查（2026-12-15 启动，进行中）

目的只有一个：**除了 tag `3.0` 之外，还有没有"编译器实现仍是 C89、但对 C++98 覆盖
更全"的版本。** 如果有，它就是比 3.0 更好的目标 —— 一样能被客机 gcc 2.3.3 编，
却能吃下更多 SSCLI 的 C++ 代码。

### 方法与两条必须分开的线

1. 39 个 tag 全部枚举（`3.0` → `7.0`，2002 到 2020s），逐个拉源码包；
2. 先剥掉注释与字符串再匹配，只认**强结构特征**：`class`、`namespace`、
   `template`、访问说明符、`virtual`、运算符重载、`::`、`try`-`catch`；
3. **`src/` 与 `lib_src/` 必须分开统计** —— 这是本轮最重要的结构发现；
4. 用两个已知点校准检测器：tag `3.0` 必须判成纯 C89，`main` 必须判成 C++14，
   两头都对才相信中间那些 tag 的结论。

### 已经确认的结论

| 结论 | 证据 |
|---|---|
| 39 个 tag 全部在（`3.0`–`7.0`），时间跨度 2002 到 2020s | GitHub API 枚举，逐个可下载 |
| tag `3.0` 复验为**纯 C89** | 59 个 `src/*.c`，强结构特征命中 0；与本仓库宿主 `-std=c89 -pedantic-errors` 的 59/59 零错误互相印证 |
| **`lib_src/` 是 C++98 运行库，不是编译器实现** | 里面有 `bad_alloc.c`、`exception.c`、`operator new` 等，后缀却是 `.c`；**每个 tag 都有**。混在一起统计会得出"每个 tag 都是 C++"的假结论 |
| 启发式检测器会误报 | `defarg`、`ref_param`、`pure_virtual`、`brace_init` 四条会误命中，已收紧为只认强结构特征 |

由此得到一条对施工直接有用的推论：**`lib_src/` 不能用客机 gcc 2.3.3 编**（它是
C++ 源码），所以 `build_edg.sh` 只编 `src/*.c`，不碰 `lib_src` —— 先把它编进来
就是死循环（要 C++ 编译器才能建 C++ 运行库）。

### 还没定的事（恢复后从这里接）

- 逐 tag 的 `src/` 方言表（哪个 tag 开始从 C89 翻成 C++）；
- 若存在"`src/` 仍是 C89 且 C++98 覆盖更好"的 tag，评估它替掉 3.0 的收益；
- 后期 tag 的体量代价：`7.0` 的源码包已 **222 MB**，全量解包要留足磁盘。

### 进度与恢复方式

- 2026-12-15 状态：**45%，执行中**（tag `3.0` 校准完成、`lib_src` 结构定性完成，
  正在解 `7.0` 看 `src/` 布局，之后按 tag 分组并行扫）；
- 恢复要点：沿用"剥注释 + 只认强结构特征 + `src/` 与 `lib_src/` 分开 + 双校准点"
  这套方法，别退回关键词粗筛；结论继续往本附录追加，不要另开文件。

### 链接

| 用途 | 链接 |
|---|---|
| tag 列表（本附录的输入） | <https://github.com/edgcpp/compiler/tags> |
| 已确认 C89 的 tag | <https://github.com/edgcpp/compiler/tree/3.0> |
| 已确认 C++14 的对照点 | <https://github.com/edgcpp/compiler> |
| 构建要求（对照用） | <https://github.com/edgcpp/compiler/blob/main/BUILD.md> |
