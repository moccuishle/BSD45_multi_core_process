# RESUME-TASK — 全项目唯一恢复入口

> 本文件**只保留一个入库任务**：SSCLI 2.0 → BSD45 的移植（当前未完成）。
> 历史节点、已完成任务正文不再堆在这里 —— 完整技术档案在 `bsd45/docs/`，
> 历史在 `git log`，项目概览在 `README.md`。与本文冲突时以本文为准。

## 〇、新机器恢复（克隆 → 就位）

```bash
git clone https://github.com/moccuishle/BSD45_multi_core_process.git work
cd work                      # 仓库根：本文件在这里，源码在 bsd45/
git remote add alloc https://github.com/moccuishle/BSD45_multiprocess_allocation.git
git fetch alloc
```

Windows 侧：PowerShell 7 + 便携版 Git（`C:\Users\Administrator\.workbuddy\binaries\PortableGit\versions\1.3.0`）
+ Python 3.13（`...\binaries\python\versions\3.13.12`）。QEMU 用 `qemu-system-i386.exe`，
本机只有 tcg、无 WHPX（网吧机不能重启），所以 `-CpuCount 4` 就是上限。

每次新 shell 先设两个环境变量（推 GitHub 用）：

```powershell
$env:Path = "C:\Users\Administrator\.workbuddy\binaries\PortableGit\versions\1.3.0\cmd;" + $env:Path
$env:GIT_SSH_COMMAND = '"C:/Users/Administrator/.workbuddy/binaries/PortableGit/versions/1.3.0/usr/bin/ssh.exe" -i C:/Users/Administrator/.ssh/id_rsa -o StrictHostKeyChecking=no'
```

---

# 【唯一未完成任务】SSCLI 2.0 → BSD45（客机内编译）

## 1. 任务定义

把微软 SSCLI/Rotor 2.0（C# 运行时 + C# 编译器）移植到自研内核 BSD45。

**硬约束：编译必须发生在 QEMU 里的 BSD45 客机内**，不在 Windows 宿主交叉编译。
源码放 `bsd45\rootfs_overlay\usr`，工具链用客机自带的 gcc 2.3.3。
客机没有 make → 已自研 BSD45 版 make（源码 `rootfs_overlay/usr/src/make`，
二进制 `rootfs_overlay/bin/make`，提交 `1a8ce51`）。
客机没有 ISO 打包工具 → 用户已同意"不方便就算了"，改走 JLFS 可写盘。

## 2. 停在哪（2026-12-15 断点）

| 阶段 | 内容 | 状态 |
|---|---|---|
| A | 客机可写 JLFS 盘 + SSCLI 源码进客机 | 完成（`0e95bdc`） |
| B | 客机内 44 个 PAL C 对象 → `librotor_pal.a`（`ar t` 44 成员） | 完成（`64388d6`） |
| C | C++ 前端 = **EDG 3.0（2002 tag）客机内编译** | **完成（2026-12-16）**：客机内 59/59 个 `.c` 编过（零报错），`/usr/bin/gcc -o ../cfe *.o` 链接成功（`LINKRC=0`），产出 `/mnt/edg30/cfe`（在 `build\edg.jlfs` 盘上）。日志 `build\edg30-20.log`、`build\probe-09.log` |
| D | `clr/` + `bcl` 构建，`csc` 编 `hello.cs` | 未开始 |

**下一步：用 `cfe` 编 `hello.cpp`（namespace + 异常 + 模板）→ C → gcc → `a.out`（§4.3 判据）。**
（2026-12-16 进展：`hello.cpp`（namespace，`N::add(1,2)`）已过：`cfe --gen_c_file_name=hello.int.c hello.cpp`
→ gcc 2.3.3 编 hello.int.c + `void _main(){}` stub → 运行退出码 0。注意生成 C 的文件名必须以 `.int.c`
结尾（`GEN_C_FILE_SUFFIX`，否则 `cfe` 报 `invalid C output file`），生成的 main 开头会调 `_main()`
（EDG lib_src/main.c 的 `_main` 负责静态构造，目前用 stub 顶着，还没编 lib_src）。）

**2026-12-16 重大 bug（已修）：stderr 全丢 → cfe 静默退出 4。** 宿主（i686-w64-mingw32-gcc -m32）
和客机（gcc 2.3.3）对齐 `off_t`（long long）不同：宿主 struct FILE = 104 字节，客机 = 100 字节
（fpos_t/off_t 尾部对齐差 4）。客机程序里 `&__sF[2]` 偏 8 字节 → `fprintf(stderr, ...)` 把坏 FILE
交给 libc，返回 -1 什么都不打；cfe 所有诊断走 stderr，所以 `--version` 也只看到退出码 4。
修法：`libc/include/stdio.h` 的 FILE 末尾加 `char _bsd45_pad[4];`（两边都 104）。**以后凡是
带 long long 的公共 struct 都要确认宿主/客机 sizeof 一致。** 修后重建 libc + ISO + edg.jlfs，
客机重新编 cfe（`EDG30_COMPILE_DONE` / `EDG30_LINK_DONE` / `EDGDONE rc=0`），`cfe --version`
打印 "Edison Design Group C/C++ Front End, version 3.0"。诊断日志：probe-18/19/20/21.log。

补充（2026-12-16，阶段 C 过程里补的 libc 缺口，均已入库）：
- `libc/include/malloc.h` 新建（只声明 `valloc`）；`libc/include/sys/dirent.h` 加 `_SYS_DIRENT_H_` guard；
  `libc/include/limits.h` 内联限值；`libc/include/float.h` 新建；`time.h` 补 `CLOCKS_PER_SEC 100`。
- `build_bsdtools_guest.ps1` 的 `$lcSrcExtra` 增 `bsearch.c`、`qsort.c`、`remove.c`、`clock.c`、`difftime.c`
  → libc.a 129 members。
- `tools/boot_disk.ps1`：`Send` 改逐字节 25ms（串口 FIFO 只有 16 字节，整行发会掉尾巴）；
  新增 `-SmpOn`（在 `bsd45>` 后发 `smpon` + `smpuser 1` 再 `shell`）。
- `rootfs_overlay/usr/edg30/build_edg.sh`：顶部 `TMPDIR=/mnt/tmp`（客机 `/tmp` 是 16×64KiB 玩具 tmpfs，
  会静默截断预处理临时文件）；去掉 `ls -l *.o | wc -l`（客机 ls/wc 不认选项，`set -e` 下直接中断）；
  `ls -l ../cfe` 改 `ls ../cfe`。`src/err_codes.h`、`src/err_data.h` 已预置到树里，客机不再现场生成。

## 3. 路线（已定稿，不要再来回改）

| 环节 | 用什么 |
|---|---|
| C 编译器 | 客机自带 gcc 2.3.3（`/usr/bin/gcc`） |
| C++ 前端 | **EDG 3.0**，tag `3.0` = 2002-05-09，commit `cafd8bd` |
| C++ → 机器码 | EDG 自带 C 生成后端（`src/c_gen_be.c`）先翻成 ANSI C，再交 gcc 2.3.3 |
| gcc 2.95.3 自举 | **放弃**（用户 2026-12-15 拍板） |
| cfront 3.0.3 | **出局**：`rootfs_overlay/usr/C++ 3.0.3/source/src` 实测是 C++ 源码（225 处 `class X`、20 处 `operator new`、2607 行 `//`），gcc 2.3.3 编不了。树保留作参考，不作任何阶段的依赖 |

为什么是 EDG 3.0：它的 `src/*.c` 是**纯 C89**（59 个文件、277,587 行，剥掉注释与
字符串后 `namespace`/`class`/`template`/`try`/`catch`/`throw`/`typeid`/新式转型/
`bool`/`inline`/`new`/`::` 全为 0）。宿主用 `gcc -std=c89 -pedantic-errors` 逐文件
`-fsyntax-only` 验过：**59 / 59，0 error**。它为 BSD45 改的四处见
`rootfs_overlay/usr/edg30/README.md`（`long long`→`long`、`LONG_LONG_ALLOWED 0`、
`TARG_JMP_BUF_NUM_ELEMENTS 10`、删重复的 `IGNORE_CARRIAGE_RETURN_IN_SOURCE`）。

全部依据与链接（tag 页、BUILD.md、edgcpp.org、cppalliance、guix log、
softwarepreservation）在 `bsd45/docs/sscli-port.md` 开头的"今日技术路线"一节。

## 4. 恢复后立刻做的三步

### 4.1 打盘（PAL 树 + 头文件 + EDG 树一起进 JLFS）

```powershell
cd C:\Users\Administrator\Desktop\work\bsd45
& .\tools\mk_sscli_jlfs.ps1 -Out build\sscli.jlfs `
    -ExtraTree @("/sscli/pal-c89=$PWD\build\pal-c89",
                 "/sscli/hdr=$PWD\libc\include",
                 "/edg30=$PWD\rootfs_overlay\usr\edg30")
```

必须用 `&` 在 pwsh 里直接调；`powershell -File ... -ExtraTree a,b,c` 会把数组拆成
位置参数，报 `SSCLI source tree not found: /sscli/hdr=...`。

### 4.2 客机内构建 EDG

```powershell
& .\tools\boot_disk.ps1 -Hda build\sscli.jlfs -Log build\edg30-01.log `
    -Done 'EDG30_LINK_DONE' -DoneTimeoutMs 3600000 `
    -Keys @('cd /mnt/edg30::1500','/bin/sh build_edg.sh::3600000','echo ALLDONE::2000')
```

预期 59 个 `.o` → `../cfe`，日志出现 `EDG30_COMPILE_DONE` / `EDG30_LINK_DONE`。
日志噪音过滤：排除 `tmpfs:`/`execve `/`free_address_space`/`kthread:`/`usermode:`/
`zcomp:`/`aio:`/`smp:`/`clock:`/`atapi:`/`jlfs:`/`root:`/`kstr` 前缀行。

### 4.3 阶段 C 的验收判据

1. `cfe` 能编一个用 namespace + 异常 + 模板的 `.cpp`，吐出 C；
2. 那份 C 交 `/usr/bin/gcc` 编成 `a.out` 并跑起来 —— "客机内 C++98 闭环"成立；
3. 再拿 `clr/src/vm` 的真实文件试，列出 EDG 3.0 吃不下的构造。

## 5. 未完成清单（按顺序）

1. **客机内编 EDG 3.0 并链接 `cfe`**（§4.2）—— **完成（2026-12-16）**，见 §2 表 C 行；
2. `cfe` 编 `hello.cpp`（namespace + 异常 + 模板）→ C → `a.out` 跑通（§4.3）；
   - 之后想把 59 个文件改成 `make -j4` + SMP 多核跑（内核明文 `SMP_ENABLE 0`，需 `bsmon` 发 `smpon`；
     实测 `-CpuCount 4` + `smpon` 下 `smp: 4 CPU(s) online`，但跑到第 24 个文件附近出现全 CPU idle 挂死，
     疑 lost wakeup，未查；单核基线 59 文件 ~7 分钟已跑通）；
3. `clr/src/vm` 方言覆盖实测；
   - 附带一条已启动、未完成的调研：**EDG 39 个 tag 的方言普查**（找"`src/` 仍是
     C89 但 C++98 覆盖更好"的版本，用来替掉 3.0）。进度 45%，方法、已确认结论、
     恢复要点全在 `bsd45/docs/sscli-port.md` **附录 B**，接着那里往下写；
4. 阶段 D：`clr/` 全量翻 C + gcc 2.3.3 编，`bcl` 出 `mscorlib`，`csc` 编 `hello.cs`；
5. 压力测试：每 **0.5 / 1 / 1.5 / 2 / 2.5 / 3 / 3.5 / 4 / 4.5 / 5 / 5.5 / 6 / 6.5 / 7 /
   7.5 / 8 / 8.5** 分钟主动轮询一次结果（用户明确要求，别等它跑完才看）；
6. 每完成一阶段：commit + 推 `origin` + 推 `alloc` + 更新 `docs/sscli-port.md`。

## 6. 已踩过的坑（照着躲）

| 坑 | 真相与处置 |
|---|---|
| `ar` 报 `temporary file: No space left on device` | 4.4BSD `ar` 把重写归档的临时文件放 `$TMPDIR`，客机 `/tmp` 是 16 节点 × 64 KiB 的玩具 tmpfs；归档行必须带 `TMPDIR=/mnt/tmp` |
| `_SC_*` 一直 undeclared | `build_sh.ps1` 的 `Prepare-Headers` 曾有"`errno.h` 存在就 return"的早退，`build\incu` 里旧头一直生效（编译用 `-nostdinc`）；已改成按 mtime + `.stamp` |
| ISO 里 `C++ 3.0.3` 目录名被压 8.3、深层目录丢失 | ISO 走 `-iso-level 1`；一律用 `mk_sscli_jlfs.ps1 -ExtraTree` 保真名 |
| 客机 `/bin/sh` 无 `&` / `wait`；`wc -l`、`grep -n` 把选项当文件名 | 所以 `build_edg.sh` 把 59 个文件名全写死，一条 `gcc -c` 跑完 |
| gcc 2.3.3 不支持 `//`、语句后声明、`__attribute__`、`long long` | `tools/port_c89.py` 剥 `__attribute__`；EDG 的 `defines.h` 已把 `long long` 降 `long` |
| 宿主 MinGW 编 EDG 报 `MSVC_IS_GENERATED_CODE_TARGET and GCC_... both TRUE` | 假警报：`basics.h` 从 `_WIN32` 推 `EDG_WIN32`。宿主检查加 `-DEDG_WIN32=0`；客机天然不触发 |
| `git clone https://github.com/...` 报 `CRYPT_E_NO_REVOCATION_CHECK` | 只有 `-c http.sslVerify=false` 能过；SSH 访问别人仓库被拒（这把 key 只能推自己两个仓） |
| PS 5.1 脚本里写中文注释会解析错乱 | 脚本注释一律英文 |

## 7. 仓库、提交约定、构建链

- 主仓 `origin`：`ssh://ssh.github.com:443/moccuishle/BSD45_multi_core_process.git`
- 镜像仓 `alloc`：`ssh://ssh.github.com:443/moccuishle/BSD45_multiprocess_allocation.git`
- **两仓都要推**；提交身份 `-c user.name=deepseekv4flash -c user.email=deepseekv4flash@users.noreply.github.com`
- 最近提交：`f1c9bde`（docs 改线 EDG 3.0）→ 本次（EDG 树入库 + 今日路线 + 本文件）
- 构建链（在 `bsd45\` 内）：`build_all.ps1`（`-Jobs N`，默认 16 逻辑核）→
  `build_userland.ps1` → `build_sh.ps1 -Target sh` → `-Target test` →
  `build_kernel.ps1` → `build_iso.ps1`；libc 单跑 `build_bsdtools_guest.ps1 -Tool libc`；
  自研 make 用 `tools\build_make.ps1`
- 最近全量产物：`out\BSD45-ELF-x86.iso`（134,518,784 B）

## 8. 明确不做

- 宿主 Windows 交叉编译 C#/CLR 产物再塞进 overlay（破坏"客机内编译"硬约束）；
- 把 116 MB SSCLI 整树放进 `rootfs_overlay/usr/src`（JLFS 体积受限）；
- 客机内自造 ISO 打包工具（用户原话"不方便就算了"）；
- 回头再自举 gcc 2.95.3，或再试 cfront 3.0.3（均已论证走不通）；
- 静态放大内核 `.bss`、开 WHPX（机器不支持）。