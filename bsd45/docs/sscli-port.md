# SSCLI 2.0 移植到 BSD45（在客机内编译）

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

## 阶段 B：客机内构建 PAL（下一步）

`pal/unix` 是 C 源码，是整棵 SSCLI 里唯一能直接用客机 gcc 2.3.3 编译的部分，
也是验证"make + gcc 能处理真实工程规模"的最小闭环。

判据：
- 客机内 `cd /mnt/sscli/pal/unix && /bin/make`（先按客机现实改 makefile）；
- 产出 `librotor_pal.a`，`ar t` 能列出目标文件；
- 全程无宿主参与，日志留在 `build/`。

已知风险：1993 年的 gcc 2.3.3 不支持 C99（`//` 注释、声明与语句混排、
`inline`、`long long`、变长数组），PAL 里 2005 年的代码会撞上；处理办法是
逐条改成 C89，而不是放宽工具链。

## 阶段 C：C++ 前端 —— 路线已改为 cfront 3.0.3 优先（S575-C，2026-12-15 决定）

**这条是路线变更，不是补充说明。** 原来的计划是"客机内自举 gcc 2.95.3 拿到
`cc1plus`"，现在改为：

| 目标 | 用的编译器 | 理由 |
|---|---|---|
| PAL 的 5 个 C++ 模块 | **cfront 3.0.3** | 老式 C++，cfront 够用，且 cfront 3.0.3 的**预翻译 C 源码就在仓库里**，用客机 gcc 2.3.3 直接编，分钟级 |
| `clr/` 本体 | gcc 2.95.3（保留） | 用了 namespace / 异常 / RTTI，cfront 3.0.3 根本不支持 |

### 为什么可以这么改：cfront 3.0.3 的预翻译 C 源码已经在仓库里

`rootfs_overlay/usr/C++ 3.0.3/source/src` 下有 **33 个 `.c` + 16 个 `.h` +
1 个 `.y`（`parse.y`），共 1.2 MB**：`alloc.c dcl.c dcl2.c dcl3.c dcl4.c del.c
discrim.c Bits.c Block.h cfront.h` 这些。这是 cfront 3.0.3 发行包里"用 cfront
自己翻译成 C"的那一份，所以**不需要先有一个 C++ 编译器来引导**，客机的 gcc
2.3.3 就能编。旁边还有 `incl-master`（头文件）、`Munch`（生成静态构造/析构
表）、`libSC`、`tools`。

注意：**不能靠 ISO 里那份**。ISO 用 `-iso-level 1` 打包，`C++ 3.0.3` 这种带
空格和加号的目录名会被压成 8.3，且深于 6 层的目录直接丢弃（构建日志里有
`mkisofs: Directories too deep ... ignored`）。必须用
`tools/mk_sscli_jlfs.ps1 -ExtraTree` 打进 JLFS 盘，保持真名。

### cfront 3.0.3 的能力边界（1992 年实现，比 C++98 标准早六年）

支持：类、单/多重继承、虚函数、运算符重载、模板、引用、`const`、重载。
不支持：**命名空间、异常（try/catch/throw）、RTTI（dynamic_cast/typeid）、
`static_cast`/`const_cast`/`reinterpret_cast`、`bool` 关键字、STL**。

### 为什么它编不了整个 SSCLI：源码实测统计

用 `static_cast<|const_cast<|reinterpret_cast<|dynamic_cast<`、
`try {`/`catch (`、`^namespace \w+` 三个模式扫源码，命中文件数：

| 代码区 | 文件数 | 用 try/catch | 用新式转型 | 用 namespace |
|---|---|---|---|---|
| `clr/src/vm` | 427 | **80** | **43** | 6 |
| `clr/src/inc` | 154 | 5 | 11 | 2 |
| `pal/unix` 的 `.cpp` | 5 | **0** | **0** | **0** |

只 try/catch 一项就有 80 个文件，cfront 3.0.3 完全没有异常机制 —— 所以
**`clr/` 不能交给 cfront，这条没有替代方案**，gcc 2.95.3 仍然必须做。

### 但 PAL 的 5 个 C++ 模块正好是 cfront 的菜

`pal/unix` 只有 5 个 `.cpp`，就是阶段 B 里为"只有 C 前端"而排除掉的那 5 个：

| 文件 | try/catch | template | bool | 新式转型 |
|---|---|---|---|---|
| `debug.cpp` | 0 | 0 | 0 | 0 |
| `cpp_exceptions.cpp` | 0 | 0 | 0 | 0 |
| `module.cpp` | 0 | 0 | 0 | 0 |
| `modulename.cpp` | 0 | 0 | 0 | 0 |
| `virtual.cpp` | 0 | 0 | 0 | 0 |

一个都没用到 cfront 缺的东西。这 5 个一进归档，`librotor_pal.a` 就从"只有 C"
变成完整 PAL，阶段 B 之后的链接验证才有意义。

### 判据与交付

1. 客机内用 gcc 2.3.3 编出**能在客机跑的 `cfront` 可执行文件**（含 `Munch`、
   `parse.y` 用客机 `yacc` 生成），并编一个含 class + 构造函数 + 虚函数的小
   `.c` 文件，产出可运行的 `a.out`；
2. `pal/unix` 的 5 个 `.cpp` 进 `librotor_pal.a`，`nm` 能看到 `PAL_*` 的
   C++ 侧符号；
3. 明确结论：哪些 C++ 模块 cfront 拿下、哪些留给 gcc 2.95.3。

备选来源（用户提供）：<https://softwarepreservation.computerhistory.org>
——计算机历史博物馆的软件保存站，有各代 cfront 与旧 Unix 源码，作为卡住时的
对拍参考，不替代上面的主路径。

### 阶段 C 补充：EDG 前端已开源（2026-09-30），但它救不了自举这一步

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

净结论：**主路径不变 —— 客机内自举 gcc 2.95.3 拿 C++98，cfront 3.0.3 只负责
PAL 那 5 个 `.cpp`。** EDG 记录为两件事：① 阶段 C 之后"升级到 C++20"的长期
路线（路线 C）；② 若客机内路线彻底失败，宿主侧用它的 C 后端做兜底翻译
（路线 B，需用户明确同意打破"客机内编译"这条约束）。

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

## 阶段 D：构建 CLR 与 mscorlib（仍需 gcc 2.95.3）

`clr/src` 的 C++ 编译 + `bcl` 的 C# 用刚编出的 `csc` 自举。多轮，预计 8–12
小时机时，含至少两轮失败重试。前置条件是阶段 C 里的 gcc 2.95.3 那条路走通
（cfront 3.0.3 只解决 PAL 的 C++ 模块，`clr/` 进不来）。

## 明确不做

- 宿主 Windows 交叉编译 C#/CLR 产物再塞进 overlay（违背"客机内编译"这条硬约束）。
- 把 116 MB 源码整树放进 `rootfs_overlay/usr/src`：JLFS 镜像体积固定
  64 MiB（`payload 193728512 + reserve 4194304 exceeds image 67108864`）。
- 客机内的 ISO 打包工具（用户原话"不方便就算了"）：源码走 JLFS 盘，不需要它。