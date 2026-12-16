# BSD45 任务恢复文本（全项目唯一恢复入口）

> ## ★ 唯一恢复入口（2026-12-13 文档重构，2026-12-16 合并更新）
>
> 新机器只读本文件即可恢复。本文件只保留：恢复步骤、当前唯一任务、当前状态、
> 构建/验收判据、提交约定、已封板清单，以及**已完成任务的概要节点索引**。
>
> - 每个任务的完整正文 → [`TASKDETAILS.md`](TASKDETAILS.md)（本文件的节点逐个链接过去）
> - 项目概览与主要完成节点 → [`README.md`](README.md)
>
> **当前唯一恢复任务：文件末尾 `### ★ S576`（2026-12-16 断点）**——SMP 多核 `make -j4` 挂死根因修复的最终验证收尾 + SSCLI 2.0 移植剩余阶段（原 S575 未完成项已并入）。
>
> 标“历史/归档”的内容只用于查细节，不得作为开工依据；与本节冲突时以本文件为准。
>
> **写作约定（2026-12-16 用户要求，仅针对本文件 `RESUME-TASK.md`）**：用户说“写这个文件”
> 一律指**追加写**（在文件末尾或对应章节追加新内容），**不是覆盖写/整篇重写**；
> 只有用户明确说“覆盖 / 重写 / 替换全文”时才允许覆盖。同步规则同样记在仓库根 `AGENTS.md`。
>
> 本版以 **2026-12-13 完成修改后的配对基线**（`RESUME-TASK.md` + `TASKDETAILS.md` +
> `sync_task_docs.py`，提交 `907cc48`）为骨架，把 12-13 之后到 2026-12-16 的全部改动
> 合并回来：S574 A–E 封板归档、S575（SSCLI/EDG 3.0）进展、VMware 4 核与 SMP
> `make -j4`、内核调试运行时开关、make 源码迁移等。

### 〇、新机器恢复（克隆 → 构建 → 验收）

1. **克隆**（主仓即完整源码；`alloc` 是独立镜像远端，内容相同，只作备份）：
   ```bash
   git clone https://github.com/moccuishle/BSD45_multi_core_process.git work
   cd work                 # 仓库根：RESUME-TASK.md 在这里，源码在 bsd45/
   git remote add alloc https://github.com/moccuishle/BSD45_multiprocess_allocation.git
   git fetch alloc
   ```
   已配 SSH 时主仓也可用
   `ssh://ssh.github.com:443/moccuishle/BSD45_multi_core_process.git`。
   只恢复任务而暂不构建时，克隆后直接读本文件 §一、§二。

2. **工具链**：
   - Windows：MSYS2 ucrt64（`make`、`gcc`、`objcopy`、`arm-none-eabi-gcc`、
     `qemu-system-*`、`xorriso`）+ PowerShell 5。脚本用 `tools-find.ps1`
     自动找工具；找不到时按提示设 `QEMU` / `QEMU_ARM`。
   - 本机另有 VMware Workstation 17.6.1（4 vCPU 并行路线，`tools\vm_pipe_run.py`）；QEMU 用 `C://msys64//ucrt64//bin//qemu-system-i386.exe`。
   - Ubuntu：`gcc make clang lld xorriso qemu-system-x86 qemu-system-arm
     qemu-system-mipsel`；ARM 交叉另装 `arm-none-eabi-gcc`。
   - 端口与 QEMU 机器：i386/amd64 → `qemu-system-i386`；ARM →
     `qemu-system-arm -M virt -cpu cortex-a15`；MIPS →
     `qemu-system-mipsel -M malta`。

3. **构建与快速验收**（生成物都不入库）：
   ```bash
   cd bsd45
   # Windows
   powershell -NoProfile -ExecutionPolicy Bypass -File build_kernel.ps1   # i386
   powershell -NoProfile -ExecutionPolicy Bypass -File tools\test_s3.ps1  # S3: PASSED
   powershell -NoProfile -ExecutionPolicy Bypass -File tools\test_arm.ps1 # arm monitor: PASSED
   # Ubuntu
   make arch=x86 && make arch=arm
   make test-arm
   bash tools/check-x86-coupling.sh        # 期望 coupling gate: OK（9 项 PASS）
   ```
   需要 ISO 时（Windows）：`build_iso.ps1`；全量回归：
   `bash tools/all_tests.sh`（含已知失效项，以单项脚本结果为准）。
4. **从哪继续**：**当前唯一恢复任务是文末 “★ S576（进行中——唯一恢复任务，2026-12-16 断点）”。**
   （原 S575“SSCLI 2.0 → BSD45 移植”未完成项已并入 S576，S575 正文保留作历史参考。）
   S574（VM 生命周期与 OOM 剩余加固）
   已全部封板并归档到 TASKDETAILS。最近交付一行一个（完整正文见 TASKDETAILS）：

   - [S574](TASKDETAILS.md#s574) — VM 生命周期与 OOM 剩余加固（A–E 五件套封板，2026-12-15）
   - S575-A：客机可写磁盘 + SSCLI 2.0 源码进客机（`0e95bdc`，2026-12-15）
   - S575-B：客机内 44 个 PAL C 对象 → `librotor_pal.a`（`64388d6`，2026-12-15）
   - S575-C：EDG 3.0 客机内编出 `cfe`、修 `sizeof(FILE)`、`hello.cpp` 闭环（`de7c851`、`318ff75`，2026-12-16）
   - [S572](TASKDETAILS.md#s572) — fork/VMA/共享映射、zcomp 保守处理、页释放防护、可复用内核堆（2026-12-13）
   - [S568](docs/in-guest-kernel-build.md) — 客机构建流程文档 + `hdd/jlfs_extract.py` 入库（2026-12-13）
   - [S567](TASKDETAILS.md#s567) — Ubuntu/bash 链路补齐（VMware 实测；`-t sh|test|yacc|flex|pcc`、`hbuild.sh`）（2026-12-13）
   - [S566](TASKDETAILS.md#s566) — 客户机内 `mkfs.jlfs`，与宿主产物逐字节相同（2026-12-13）
   - [S565](TASKDETAILS.md#s565) — 客户机内编译+链接的内核已能启动（2026-12-13）
   - [S564](TASKDETAILS.md#s564) — 修 JLFS 目录三处真 bug；客户机内 `ld` 链接跑通（2026-12-13）
   - [S563](TASKDETAILS.md#s563) — 客户机内内核编译 73/73 通过（2026-12-13）
   - [S562](TASKDETAILS.md#s562) — `execve` 透传用户环境（修 `gcc: not found`）（2026-12-13）
   - [S561](TASKDETAILS.md#s561) — `test`/`[` 内建、`mkdir -p`、`rm -f`（2026-12-13）
   - [S557](TASKDETAILS.md#s557) — Windows 全量重建 + P1 压测 17 检查点（2026-12-12）
   - [S556](TASKDETAILS.md#s556) — cfront 自举（暂停中，2026-12-11）
   - 更早（S547 → S506 的逐条提交流水）：[TASKDETAILS 当前状态快照](TASKDETAILS.md#status)

   **范围口径（2026-12-13 更新，2026-12-16 补充）：客户机内编译内核、客户机内
   `mkfs.jlfs` 都已做；客户机内的 ISO 打包不做，仍只在宿主侧做（宿主 `build_iso.ps1`
   + `mkisofs`，内核固定落 LBA 65536）。SSCLI 2.0 源码已按用户要求放到
   `rootfs_overlay\usr\shared-source-cli-2.0-master` 并编进文件系统；
   完整流程见 [`docs/in-guest-kernel-build.md`](docs/in-guest-kernel-build.md)。**

5. **提交约定（必须）**：每阶段同时推 `origin main` 与 `alloc main`；
   commit 签名固定两行：
   ```
   (Handled and submitted by the deepseekv4flash
   \本条目由 deepseekv4flash模型处理提交)
   ```

> 生成物 `bsd45/build/`、`bsd45/out/`、`bsd45/hdd/BSD45.JLFS`、`BSD45.FFS`、
> `*.iso`、`*.img` 均不入库，克隆后由脚本重建；不要提交它们。


### S575（已归档，2026-12-16；剩余项并入 ★ S576）：SSCLI 2.0 → BSD45 移植（客机内编译）

> 本节点是当前唯一开工入口。S574（VM 生命周期与 OOM 剩余加固）已全部封板并归档
> 到 [`TASKDETAILS.md#s574`](TASKDETAILS.md#s574)，历史任务只作参考，不再保留多个
> “进行中”入口。硬约束：**编译必须发生在 BSD45 客机内**，不在 Windows 宿主交叉编译；
> 源码放 `bsd45\rootfs_overlay\usr`，工具链用客机自带 gcc 2.3.3。方案以整体可达到
> 约 80% 为先，不为局部极端边界无限重构；每修一项必须带针对性回归，不猜 bug、
> 不引入新问题。

**任务定义**

把微软 SSCLI/Rotor 2.0（C# 运行时 + C# 编译器）移植到自研内核 BSD45。
客机没有 make → 已自研 BSD45 版 make（源码 `rootfs_overlay/usr/make`，二进制
`rootfs_overlay/bin/make`，原提交 `1a8ce51`；`make.c` 已修反斜杠续行 bug）。
客机没有 ISO 打包工具 → 用户已同意“不方便就算了”，改走 JLFS 可写盘。

**停在哪（2026-12-16 断点）**

| 阶段 | 内容 | 状态 |
|---|---|---|
| A | 客机可写 JLFS 盘 + SSCLI 源码进客机 | 完成（`0e95bdc`） |
| B | 客机内 44 个 PAL C 对象 → `librotor_pal.a`（`ar t` 44 成员） | 完成（`64388d6`） |
| C1 | 客机内 EDG 3.0 → `cfe`（旧配置/旧 defines） | 完成，`hello.cpp`（namespace）通过，`cfe --version` 正常（`318ff75`） |
| C2 | 修 `defines.h` 支持 64 位 `long long` 后重编 59 个 cfe `.c` | **完成**：客机内 `cfe` 重编/链接成功（`LINK_DONE`，`build\vmware\bsd45\link_make.log`、`mkfix.log`），`cfe --version` 打印 `version 3.0 (Dec 16 2026 06:01:13)`；SMP `make -j4` 仍偶发挂住，串行路线可完成 |
| C3 | `build_rt.sh` 编 EDG C++ 运行时 `libedgrt.a`（35 个 `lib_src`） | **进行中**：34/35 OK，`RT_AR_RC=0`；仅 `c99_complex` 报 `floating constant is out of range`；日志 `build\vmware\bsd45\rt.log` |
| C4 | 异常 + 模板 + 静态构造 `hello.cpp`（`build\probe25.ps1`）验收 | 未开始 |
| D | `clr/` + `bcl` 构建，`csc` 编 `hello.cs` | 未开始 |

**当前工作区未提交改动（`318ff75` 之后，`git status` 45 项）**

- EDG 配置与运行时：`rootfs_overlay\usr\edg30\src\defines.h`、`src\makefile.edg`、
  `src\lg.c`、`build_rt.sh`、`include_c++\{exception,new,stdexcept,typeinfo}`；
- libc：`libc\include\stdlib.h`、`libc\include\setjmp.h`、`libc\include\sys\syscall.h`；
- SMP / 锁修复：`kernel\arch\i386\smp.c`、`kernel\sys\kern_lock.c`、`kernel\fs\...`、
  `kernel\driver\pc\ata.c`、`atapi.c`、`kernel\thread\thread_sched.c`、`kern_exit.c`、
  `kern_exec.c`；
- 内核调试运行时开关：`kernel\include\sys\kdebug.h`（`debug_kernel` 默认 0、`KDEBUG` 宏）、
  syscall 448（`kern_syscall.c`）、`libexec\kdebug.c`、ISO `bin/KDEBUG.ELF`
  （`build_sh.ps1`/`build_iso.ps1`/`build_sh.sh`/`build_iso.sh` 已接入）；
- `rootfs_overlay\usr\make\make.c`（从 `libexec/usr.bin/make` 迁入并修续行 bug）、
  `tools\build_make.ps1`；`tools\vm_boot.ps1`、`tools\vm_pipe_run.py`、`build\probe25.ps1` 等。

**路线（已定稿，不要再来回改）**

| 环节 | 用什么 |
|---|---|
| C 编译器 | 客机自带 gcc 2.3.3（`/usr/bin/gcc`） |
| C++ 前端 | **EDG 3.0**，tag `3.0` = 2002-05-09，commit `cafd8bd` |
| C++ → 机器码 | EDG 自带 C 生成后端（`src/c_gen_be.c`）先翻成 ANSI C（必须 `.int.c` 结尾），再交 gcc 2.3.3 |
| 运行时 | EDG `lib_src/` 35 个 C++ 源 → `cfe -p` 翻 C → gcc → `/usr/bin/ar` → `/mnt/edg30/libedgrt.a` |
| gcc 2.95.3 自举 | **放弃**（用户 2026-12-15 拍板） |
| cfront 3.0.3 | **出局**：`rootfs_overlay/usr/C++ 3.0.3/source/src` 实测是 C++ 源码，gcc 2.3.3 编不了；树保留作参考 |

为什么是 EDG 3.0：它的 `src/*.c` 是纯 C89（59 个文件、277,587 行，剥掉注释与
字符串后 C++ 关键字全为 0）。宿主用 `gcc -std=c89 -pedantic-errors` 逐文件
`-fsyntax-only` 验过：**59 / 59，0 error**。它为 BSD45 改的配置现在在
`rootfs_overlay/usr/edg30/src/defines.h`；依据与链接在 `bsd45/docs/sscli-port.md`
开头的“今日技术路线”一节；并行 make 说明在 `bsd45/docs/make-parallel-jobs.md`；
客机工具链在 `bsd45/docs/guest-c-toolchain.md`。

**恢复后立刻做的三步**

1. 打盘（JLFS 可写盘）：用 `tools\mk_sscli_jlfs.ps1 -Out build\sscli.jlfs`
   把 SSCLI/PAL 树、头文件、EDG 树一起打进镜像；改动前的树已放
   `rootfs_overlay\usr\shared-source-cli-2.0-master`（12-16 新要求）。
   只打 EDG 时用：
   ```powershell
   & .\tools\mk_ksrc_jlfs.ps1 -Out build\edg_qemu.jlfs -Size 134217728 -Ipg 8192 `
       -Src rootfs_overlay\usr\edg30 -Dest /edg30
   ```
2. 客机内构建 EDG：串行稳定路线是 QEMU + `tools\boot_disk.ps1`（单核，
   `/bin/sh build_edg.sh` 一条 gcc 命令）；并行路线是 VMware 4 vCPU +
   `tools\vm_pipe_run.py --script-file`（`smpon` → `smpuser 1` → `shell` →
   `cd /mnt/edg30/src; mkdir /mnt/tmp; rm -f *.o;
   TMPDIR=/mnt/tmp make -j4 -f makefile.edg`）。预期 59 个 `.o` → `../cfe`，
   日志出现 `EDG30_COMPILE_DONE` / `EDG30_LINK_DONE`。
3. 阶段 C 验收（C3/C4）：
   ```
   cd /mnt/edg30 && sh build_rt.sh           # C3：出 libedgrt.a（先修 c99_complex）
   ../cfe --instantiate=used -p -I../include_c++ --gen_c_file_name=exc.int.c exc.cpp
   /usr/bin/gcc -o exc exc.int.c ../libedgrt.a
   ./exc                                     # 退出码应为 0
   ```
   `cfe` 必须带 `-p` 强制 C++ 模式；模板带 `--instantiate=used`；生成 C 文件名
   必须以 `.int.c` 结尾。

**未完成清单（按顺序）**

1. **C3**：修 `c99_complex` 的 `floating constant is out of range`（`(float)0.0` 等），
   完成 35/35 个 `lib_src` → `libedgrt.a`；排查 `defines.h` 的 float/long-double
   配置与客机 libc `strtod` 格式支持；`TMPDIR=/mnt/tmp` 必须带。
2. **C4**：异常 + 模板 + 静态构造 `hello.cpp`（`build\probe25.ps1`）验收：
   `cfe` 翻 C → gcc 2.3.3 → `a.out` 运行退出码 0。
3. **SMP `make -j4` 挂死定位**（用户判断很可能是 SMP 问题）：VMware 4 核下偶发
   全 CPU 空闲 / `smp: AP n did not respond` / `smp_print` 刷屏；先用串行路线拿
   可验证产物，再按快照取证（`tools\vm_screen.py` 与 `.vmem` 两次快照）
   查调度/锁/TLB shootdown，不猜 bug。
4. EDG 39 个 tag 的方言普查（`bsd45/docs/sscli-port.md` 附录 B，进度 45% 续写）。
5. 阶段 D：`clr/` 全量翻 C + gcc 2.3.3 编，`bcl` 出 `mscorlib`，`csc` 编 `hello.cs`。
6. 压力测试：每 0.5 / 1 / 1.5 / 2 / 2.5 / 3 / 3.5 / 4 / 4.5 / 5 / 5.5 / 6 / 6.5 /
   7 / 7.5 / 8 / 8.5 分钟主动轮询一次结果，别等它跑完才看。
7. 每完成一阶段：更新 `docs/sscli-port.md` 与本文件（`### Sxxx` +
   `python sync_task_docs.py`），提交并推 `origin` 与 `alloc`。

**已踩过的坑（照着躲）**

| 坑 | 真相与处置 |
|---|---|
| `ar` 报 `temporary file: No space left on device` | 4.4BSD `ar` 把临时文件放 `$TMPDIR`，客机 `/tmp` 是 16 节点 × 64 KiB 玩具 tmpfs；必须 `TMPDIR=/mnt/tmp`（`build_rt.sh` 已显式 `/usr/bin/ar`） |
| `_SC_*` 一直 undeclared | `build_sh.ps1` 的 `Prepare-Headers` 曾“`errno.h` 存在就 return”，旧头一直生效；已改成按 mtime + `.stamp` |
| ISO 里 `C++ 3.0.3` 目录名被压 8.3、深层目录丢失 | ISO 走 `-iso-level 1`；一律用 `mk_sscli_jlfs.ps1 -ExtraTree` 保真名 |
| 客机 `/bin/sh` 无 `&`/`wait`；`wc -l`、`grep -n` 把选项当文件名 | `build_edg.sh` 把 59 个文件名写死，一条 `gcc -c` 跑完 |
| gcc 2.3.3 不支持 `//`、语句后声明、`__attribute__`、`long long` | `tools/port_c89.py` 剥 `__attribute__`；EDG 的 `defines.h` 现启用 `long long` |
| 宿主 MinGW 编 EDG 报 `MSVC_IS_GENERATED_CODE_TARGET and GCC_... both TRUE` | 假警报：`basics.h` 从 `_WIN32` 推 `EDG_WIN32`；宿主检查加 `-DEDG_WIN32=0`，客机天然不触发 |
| `git clone https://github.com/...` 报 `CRYPT_E_NO_REVOCATION_CHECK` | 只有 `-c http.sslVerify=false` 能过 |
| PS 5.1 脚本里写中文注释会解析错乱 | 脚本注释一律英文 |
| `cfe` 报 `support for exception handling is disabled` | 按 `.c` 当 C 模式了，加 `-p` 强制 C++；`defines.h` 已补 `DEFAULT_EXCEPTIONS_ENABLED TRUE` |
| 模板符号 `_maxv__tm__...` 未定义 | cfe 加 `--instantiate=used` |
| `cfe --gen_c_file_name=hello.c` 报 invalid C output file | 生成 C 的文件名必须以 `.int.c` 结尾 |
| `--version` 无输出、退出 4 | 宿主/客机 `struct FILE` 大小不一致（104 vs 100），`libc/include/stdio.h` FILE 末尾已加 `char _bsd45_pad[4]`（`318ff75`）；改 libc 后要重建 libc.a + ISO |
| `check_target_config: an_integer_value is too small` | `LONG_LONG_ALLOWED 1` 时要 64 位 `TYPE_FOR_AN_INTEGER_VALUE`、`%qd/%qu/%qx`、64 位 `MAX_INTEGER_VALUE`；改 defines.h 必须**重编 cfe** |
| `floating constant is out of range`（`c99_complex` 等） | 宿主 long double 的 `sscanf("%Lf")`/`sprintf("%Le")` 在 BSD45 libc 下把 `0.0` 变越界；`defines.h` 已设 `USE_LONG_DOUBLE_FOR_HOST_FP_VALUE 0`、`LONG_DOUBLE_AS_DOUBLE_IN_GENERATED_C FALSE`，仍需核对 cfe 是否用上并处理 `strtod` |
| 内核 `smp_print()` 刷屏 | 不是卡死：cpu0 空转/进程退出触发，看统计计数在涨即可；`debug_kernel` 默认 0，运行时 `kdebug` 命令（syscall 448）切换 |
| VMware GUI 下改 vmx `numvcpus` 不生效/回退 | 旧 `vmware.exe` 实例关机时会用内存旧配置覆盖 vmx；改 vmx 前杀光 `vmware*.exe`，用 `vmware.exe -x vmx` 冷启动，`vmware.log` 核对 `NumVCPUs 4` |
| VMware 串口管道（`fileType=pipe`） | 一次只能一个客户端；客户端中途被杀后再连可能哑管道 → 重启 VM；用 `tools\vm_pipe_run.py --script-file` 驱动 |
| `vmrun stop soft` 说 ACPI 挂住 | guest 无 ACPI 驱动，用 `vmrun -T ws stop <vmx> hard` |
| hidden `Start-Process pwsh -File` 启 vmrun 不启动 VM | 沙箱 pwsh 里嵌套启动 vmrun 有时静默失败；直接前台启动 |
| PS 多参丢引号 / `-Keys` 数组被拼坏 | 长命令写进脚本文件再执行；`boot_disk.ps1 -Keys` 用脚本文件传参 |
| `build_disk.ps1`/`boot_disk.ps1` 的 Done 串 | 不能出现在键入的命令文本里；`-Keys` 延时别设超长，用 `-Done` 结束 |
| `vm_screen.py --klog` 死代码 | 永远无输出，别用来判状态；用截屏或串口日志 |
| `smpwork` 产物 | `bsd45\build\smpwork\` 是测试产物，别当正式镜像用 |

**明确不做**

- 宿主 Windows 交叉编译 C#/CLR 产物再塞进 overlay（破坏“客机内编译”硬约束）；
- 客机内自造 ISO 打包工具；
- 回头再自举 gcc 2.95.3，或再试 cfront 3.0.3（均已论证走不通）；
- 静态放大内核 `.bss`、开 WHPX（机器不支持）；
- 把 `build\vmware` 的大镜像（`edg.jlfs`、`*.vmem` 等）提交进 git。

### 一、当前状态（2026-12-16）

- **唯一活跃任务：★ S576（2026-12-16 断点，含原 S575 剩余项）**，见文末“★ S576”。阶段 A（可写盘 + 源码入客机，
  `0e95bdc`）与阶段 B（客机内 44 个 PAL C 对象 → `librotor_pal.a`，`64388d6`）完成。
  阶段 C 的 C++ 前端定为 **EDG 3.0**（2002 tag，`cafd8bd`）；cfront 3.0.3 与
  gcc 2.95.3 自举均已放弃（依据见 `bsd45/docs/sscli-port.md`）。
- 阶段 C 当前：C1 旧配置客机内编出 `cfe`、`hello.cpp`（namespace）过、`cfe --version`
  正常（`318ff75`）；C2 修 `defines.h` 后重编 59 个 cfe `.c` 并链接成功
  （`build\vmware\bsd45\link_make.log`、`mkfix.log`），`cfe --version` 打印
  `version 3.0 (Dec 16 2026 06:01:13)`；C3 `build_rt.sh` 编运行时 `libedgrt.a`
  （35 个 `lib_src`）34/35 通过、`RT_AR_RC=0`，仅 `c99_complex` 报
  `floating constant is out of range`；C4 未开始。
- **未提交工作区改动（`318ff75` 之后，45 项）**：EDG 的 `defines.h`/`makefile.edg`/
  `lg.c`/`build_rt.sh`/`include_c++`、libc `stdlib.h`/`setjmp.h`/`syscall.h`、
  SMP/锁修复（`smp.c`、`kern_lock.c`、`ata.c`、`atapi.c`、`thread_sched.c`、
  `kern_exit.c`、`kern_exec.c` 等）、内核调试运行时开关（`kdebug.h`、syscall 448、
  `libexec\kdebug.c`、ISO `bin/KDEBUG.ELF`）、`rootfs_overlay\usr\make\make.c`
  迁入、`tools\vm_pipe_run.py`、`build\probe25.ps1` 等。
- **S574 已封板并归档**：A–E 五件套合入 `main`（`d6cc005`），完整正文已搬入
  [`TASKDETAILS.md#s574`](TASKDETAILS.md#s574)。内核 `build\bsd45.elf` sha256
  `9DAA473…E673`；全量 26 套 **25 PASSED / 0 FAILED / 1 SKIP**（`test_ipl` SKIP），
  OOM 2/2、千轮 soak 17/17 在合并树复验；阻塞/唤醒协议见
  [`bsd45/docs/block-wake-protocol.md`](bsd45/docs/block-wake-protocol.md)。
- 客户机构建链：S561→S567 连续七步打通，流程文档见
  [`docs/in-guest-kernel-build.md`](docs/in-guest-kernel-build.md)。
- 宿主/虚拟机双平台构建脚本已对齐：`build_*.ps1`、`build_*.sh`、
  `make arch=x86|arm|amd64|mips`。
- 更早的提交流水（S557→S547）归档在
  [TASKDETAILS 当前状态快照](TASKDETAILS.md#status)；逐任务节点见 §六。

### 二、下一步

0. **SSCLI 移植（并入 ★ S576，唯一活跃）**：见文末“★ S576”——先收尾 C3（`c99_complex`）、
   做 C4 验收（异常 + 模板 + 静态构造 `hello.cpp`），再进阶段 D。
   另按用户 12-16 要求，把桌面 `shared-source-cli-2.0-master` 源码放进
   `rootfs_overlay\usr` 并编进内核/文件系统（见 S576 的“未完成清单”）。
1. **SMP 下 `make -j4` 挂死（根因已定位并已打补丁，待最终验证）**：根因是
   `kernel/arch/i386/smp.c` 的 `lapic_timer_calibrate()` 把 PIT 模式 2 重载跳变算成
   +53607 计数，LAPIC 周期被测短（原打印 3913），tick 速率远超 100Hz，tick 处理时间
   超过周期后每次 iret 前定时器已 pending，用户线程零进展（活锁，cc1 冻结在
   `atof("0")` 的 `fldz`/`fmuls`）。已改为 `pit_wait_wrap()` 测完整一个 PIT 周期
   （重编后 period 打印 41191）；重建内核+ISO 后验证到 18/60 个 gcc 命令时被中断，
   需按 ★ S576 的“恢复后第一步”把 4 核 `make -j4` 跑完确认 `LINK_DONE`/`ALLDONE`。
2. EDG 39 个 tag 方言普查（`bsd45/docs/sscli-port.md` 附录 B）续写。
3. 历史遗留待办（libc.a 归档、pcc ANSI 前端、ISO 深目录、JLFS 目录上限等）
   原文见 [TASKDETAILS 二、下一步](TASKDETAILS.md#next-steps)；已封板项见 §五，不要重做。

### 三、构建与验证（判据）

统一入口（Windows / Ubuntu 都可用，脚本内部自动选择 PowerShell 或 bash）：

```bash
cd bsd45
make arch=x86        # i386：全量编译 + 链接
make arch=arm        # ARM：对象级交叉编译
make arch=amd64      # amd64：对象级交叉编译
make arch=mips       # MIPS：对象 + ELF 链接（lld）
make link-arm        # ARM：对象 + ELF 链接（bsd45-arm.elf）
make link-amd64      # amd64：对象 + ELF 链接（bsd45-amd64.elf）
make test-mips       # MIPS：QEMU Malta 启动 + 自动执行 help/mem
```

MIPS 运行（QEMU Malta，`-kernel` 在本机 QEMU 上不跳转，改用 loader 设备）：

```powershell
qemu-system-mipsel -M malta -cpu 24Kc -m 128 `
  -device loader,file=build/bsd45-mips.elf,cpu-num=0 `
  -display none -serial file:build/mips-serial.log -monitor stdio -no-reboot
```

底层命令（与上面等价，便于单独排查）：

```powershell
# Windows：i386 全量构建 + 链接
cd C:\Users\Administrator\Desktop\work\bsd45
powershell -NoProfile -ExecutionPolicy Bypass -File .\build_kernel.ps1
# Windows：ARM / amd64，仅目标文件（默认 --no-link）
powershell -NoProfile -ExecutionPolicy Bypass -File .\tools\build_cross.ps1 -Arch arm
powershell -NoProfile -ExecutionPolicy Bypass -File .\tools\build_cross.ps1 -Arch amd64
```

```bash
# Ubuntu VM（仓库根克隆到 ~/bsd45，构建目录是 ~/bsd45/bsd45）
cd ~/bsd45/bsd45 && export BSD45_JOBS=$(nproc)
bash build_kernel.sh                     # i386 native
bash tools/build_cross.sh arm            # ARM
bash tools/build_cross.sh amd64          # amd64
# 耦合门禁（必须 9 项 PASS）
bash tools/check-x86-coupling.sh
```

- i386 判据：输出 `built .../bsd45.elf`，exit 0（S520 为 299692 B）。
- ARM/amd64 判据：输出 `objects built`，exit 0；`CROSS_LINK=1` 时输出
  `built .../bsd45-arm.elf` 或 `bsd45-amd64.elf`。
- MIPS 判据：输出 `built .../bsd45-mips.elf`；`make test-mips` 输出
  `mips monitor: PASSED`（串口出现 `BSD/386 monitor` 与 `Maxmem`，
  无 `EXC epc=`/`kernel TRAP`）。
- 门禁判据：`coupling gate: OK`。
- MIPS 工具链：clang（`--target=mipsel-linux-gnu`）+ `lld`；两者都经
  `tools/mipsel-clang`（过滤 GCC 专用 flag）和 `tools/mips-ld`
  （补 `_name`/`name` 别名后调用 `ld.lld`）驱动。
- amd64 工具链：主机没有 `x86_64-linux-gnu-gcc`，用 `tools/amd64-clang`
  包装 MSYS2 ucrt64 `clang --target=x86_64-linux-gnu`。
- Windows 交叉前置包（S532 补齐）：`mingw-w64-ucrt-x86_64-clang` 与
  `mingw-w64-ucrt-x86_64-lld`（缺任一则 amd64/mips 报 `exec: clang: not
  found` 或没有 `ld.lld`）；`build_iso.ps1 -Arch amd64` 的 64 位 stage2
  也依赖这两个包。
- 对象目录：`BSD45_OBJDIR`，默认 i386 仍是 `build/obj`，交叉端口是
  `build/obj-<arch>`，切换 arch 不会串用旧对象。

**客机内 EDG / VMware 路线（2026-12-16 当前）**

- 串行稳定：QEMU + `tools\boot_disk.ps1`（单核，`build_edg.sh` 一条 gcc 命令）；
- 并行：VMware Workstation 17.6.1（4 vCPU）+ `tools\vm_pipe_run.py --script-file`
  （`smpon` → `smpuser 1` → `shell` → `TMPDIR=/mnt/tmp make -j4 -f makefile.edg`）；
- EDG 恢复命令、判据与坑见文末“★ S576”（与 S575 历史正文），文档在 `bsd45/docs/guest-c-toolchain.md`、
  `bsd45/docs/make-parallel-jobs.md`；
- `build_sh.ps1 -Target sh` 会一并建出 `/test`（`test.elf`）；`build_iso.ps1` 在
  “有 `sh.elf` 无 `test.elf`”时直接报错。

### 四、仓库与提交签名

- 主仓：`git@github.com:moccuishle/BSD45_multi_core_process.git`
- 镜像：`git@github.com:moccuishle/BSD45_multiprocess_allocation.git`
- 2026-12-09 起本机克隆里 `origin` 只有主仓一个 URL，镜像用独立远端 `alloc`：
  每阶段结束先 `git push origin main`，再 `git push alloc main`（S529 暂停时
  两仓 main 同步更新）。
- 提交注释必须带：

```
(Handled and submitted by the deepseekv4flash
\本条目由 deepseekv4flash模型处理提交)
```

- 本机（Windows）git 不在 PATH：用
  `C:\Users\Administrator\.workbuddy\binaries\PortableGit\versions\1.3.0\cmd\git.exe`，
  推送时设 `GIT_SSH_COMMAND=C:/Windows/System32/OpenSSH/ssh.exe`。
- Ubuntu 虚拟机：VMnet8 NAT，`192.168.29.129`，用户 `jialiang`（2 vCPU，密码
  不写进仓库；IP 由 VMware NAT 分配，可能随重启变化，可用
  `vmrun getGuestIPAddress` 取）。仓库以 `~/bsd45` 为根克隆，构建目录
  `~/bsd45/bsd45`；虚拟机到 GitHub 的 HTTPS 被重置，代码用 `git bundle`/
  `scp` 从 Windows 传。amd64 构建/启动所需包见 S529 小节。

### 五、已封板（不要重做）

- S0–S17、§7.8.0 系列、§7.10–§7.14.22、附录 A（`sig 11 (eip == va)` 已修复）。
- S500（§7.23 全量复核）、S501（§7.25 中性符号迁出）、S506（P1 去生成）、
  S507（P2 第一步：trap 下沉 + ARM/MIPS 部分真实头）、
  S508（Windows 上直接构建 ARM/MIPS）、S509（P3 第一步：pmap 自省下沉）、
  S510（文档）、S511（P3 第二步：用户地址空间 pmap 下沉，见 §7.31.6）、
  S519（通用层解耦收尾）、S520（统一 `make arch=` 入口）、
  S521（MIPS 到 ATAPI）、S522（MIPS TLB refill 到 monitor）、
  S523（`make test-mips` 运行自动化）、S524（通用层 KVA 常量四端口化）、
  S525（按端口命名内核 ELF）、S526（ARM/amd64 链接打通）、
  S527（`make link-arm`/`link-amd64` 入口）、
  S528（ARM MMU 段表 + PL011 串口桥接，启动到 monitor）、
  S530（JLFS 二级间接块，单文件上限 4 GiB）、
  S531（JLFS 64 MiB / ipg 4096、内核 LBA 后移、项目树递归打包、inode 寻址修复）。
- S529 只做“amd64 从 ISO 启动到 monitor”这一段，已封板；剩余 ATAPI 大块 PIO /
  isofs 根写在顶部“二、下一步”。
- 标“实验、已回退”的卡只读结论，不要重复尝试。
- **S574 五件套（2026-12-15 合入 `main` `d6cc005`）**：A `sig_stop` 重复报告、
  B 延迟回收队列满降级、C 第 9 项双重释放位图、D pagecache 淘汰 + 父子退出排列、
  E 工作线程槽越界 + 堆压力；另含第 3 项跨核 TLB 票据/批量屏障、第 5 项 OOM
  最小传播、第 6 项地址空间延迟回收。完整正文见 `TASKDETAILS.md#s574`，
  阻塞/唤醒协议见 `bsd45/docs/block-wake-protocol.md`。
- 全量回归基线口径：**25 PASSED / 0 FAILED / 1 SKIP**（`test_ipl` SKIP；
  不再引用 19/7 或 24/2）。

### 六、已完成任务索引（概要节点 → TASKDETAILS.md）

<!-- SYNC:INDEX:BEGIN -->
- [S574](TASKDETAILS.md#s574) — VM 生命周期与 OOM 剩余加固（2026-12-15）
- [S573](TASKDETAILS.md#s573) — 栈增长边界、页引用覆盖修正与 17 时点 soak（2026-12-13）
<!-- SYNC:INDEX:END -->

> 一个节点一行，点节点看完整正文；更早的历史条目见 `TASKDETAILS.md` 的归档部分。

**近期（2026-12-12 ~ 2026-12-13）**

- [S568](docs/in-guest-kernel-build.md) — 客机构建流程文档 + `hdd/jlfs_extract.py` 入库（2026-12-13）
- [S567](TASKDETAILS.md#s567) — Ubuntu/bash 链路补齐（VMware Ubuntu 实测；`-t` 目标、`hbuild.sh`）（2026-12-13）
- [S566](TASKDETAILS.md#s566) — 客户机内 `mkfs.jlfs`，与宿主产物逐字节相同（2026-12-13）
- [S565](TASKDETAILS.md#s565) — 客户机内编译+链接的内核已能启动（2026-12-13）
- [S564](TASKDETAILS.md#s564) — 修 JLFS 目录三处真 bug；客户机内 `ld` 链接跑通（2026-12-13）
- [S563](TASKDETAILS.md#s563) — 客户机内内核编译 73/73 通过（2026-12-13）
- [S562](TASKDETAILS.md#s562) — `execve` 透传用户环境（修 `gcc: not found`）（2026-12-13）
- [S561](TASKDETAILS.md#s561) — `test`/`[` 内建、`mkdir -p`、`rm -f`（2026-12-13）
- [S557](TASKDETAILS.md#s557) — Windows 全量重建 + P1 压测 17 检查点；修 `cd_map()` 漏页（2026-12-12）

**工具链 / 客户机自举（2026-12-11）**

- [S556](TASKDETAILS.md#s556) — cfront 自举（暂停中）：cfront 1.0/1.2.1/2.0 源码与 ELF 入库
- [S554](TASKDETAILS.md#s554) — libc 收敛为 arch / include / src 三个子目录
- [S553](TASKDETAILS.md#s553) — libc 目录重组（通用→src、指令集→arch、程序→userland）
- [S552](TASKDETAILS.md#s552) — pcc 进 rootfs、ccom 编成 guest ELF32；pcc 编内核评估
- [S551](TASKDETAILS.md#s551) — yacc/flex 用真 libc 编成 guest ELF32
- [S550](TASKDETAILS.md#s550) — JLFS 多块目录 + gcc-2.3.3 进 rootfs
- [S549](TASKDETAILS.md#s549) — lex / yacc / bison / flex 盘点与产出
- [S548](TASKDETAILS.md#s548) — 照 pcc 框架新写 i386 后端（ccom.i386）

**多架构 / 解耦 / 安装链（2026-12-07 ~ 2026-12-11，S547–S506）**

- [S547–S544](TASKDETAILS.md#status) — gcc-2.3.3 抽取、cfront 3.0.3、i386 真 rootfs 安装、Windows P1 压测
- [S543–S533](TASKDETAILS.md#status) — 四端口回归、amd64 长模式/用户态实跑、JLFS 双间接
- [S532–S520](TASKDETAILS.md#status) — 四端口回归、JLFS 大镜像、统一 `make arch=` 入口、MIPS 启动
- [S519–S506](TASKDETAILS.md#status) — 多架构解耦 P1–P3、端口收口、中性符号迁出

**更早（S0 ~ S505，2026-11-14 ~ 2026-12-07）**

- [历史归档全文](TASKDETAILS.md#archive) — §0/§1–§7.31、附录 A、S10–S522 逐条记录


## 文档分工（2026-12-13 起）

| 文件 | 放什么 |
|---|---|
| [`README.md`](README.md) | 项目概览、已实现模块、主要完成节点（链接到本文件与 TASKDETAILS） |
| `RESUME-TASK.md`（本文件） | 恢复入口、当前唯一任务、状态、构建/验收判据、提交约定、已封板、概要节点索引 |
| [`TASKDETAILS.md`](TASKDETAILS.md) | 每个任务的完整正文 + 全部历史归档 |

### 任务收尾的固定动作（自动同步，2026-12-13 起）

以后**只改本文件**：把完成的任务写成 `### Sxxx：标题（YYYY-MM-DD）` + 正文
（任意位置，建议放在「二、下一步」之前），然后运行一次同步脚本：

```powershell
cd C:\Users\Administrator\Desktop\work
python sync_task_docs.py            # 同步
python sync_task_docs.py --check    # 只检查（有待同步项时退出码 1）
python sync_task_docs.py --dry-run  # 只打印计划，不写文件
```

脚本会做三件事：

1. 把该节正文搬进 [`TASKDETAILS.md`](TASKDETAILS.md) 的 `## Sxxx` 小节（最新在前），
   同时更新它的目录行与「第一部分」的日期范围；
2. 在本文件 §六 的 `<!-- SYNC:INDEX:BEGIN -->` / `<!-- SYNC:INDEX:END -->`
   之间插入一行概要节点 `- [Sxxx](TASKDETAILS.md#sxxx) — 标题（日期）`，点节点即跳转；
3. 幂等：重复运行不产生变化；代码围栏（三个反引号包裹的区块）里的 `### Sxxx` 不会被误搬。

> 识别规则：只有 `###` 级、且以 `S<数字>` 开头的标题才算任务节点；`####` 子标题
> 留在任务正文里。`### ★ S558` 这类不以 S 编号开头的标题不受影响。

---

### ★ S576（进行中 —— 唯一恢复任务，2026-12-16 断点）：SMP make -j4 挂死验证收尾 + SSCLI 2.0 移植剩余项

> **这是 `RESUME-TASK.md` 中唯一的恢复入口（唯一 `### ★` 任务节点）**。原
> `S575` 章节已去星归档（仅作历史细节参考）；其未完成项全部并入本节点。
> 硬约束不变：所有客机编译必须在 BSD45 客机内完成（Windows 宿主只负责构建内核/ISO
> /打包 JLFS 盘与驱动 VMware/QEMU）；不猜 bug、不引入新问题。
> 写作约定不变：对本文件说“写”一律指**追加写**，不是覆盖写（规则见 `AGENTS.md`）。

#### A. 今天已完成（2026-12-16，均已写入工作区，随本次提交入库）

1. **SMP 多核 `make -j4` 挂死的根因已定位（证据充分）**
   - 现象：VMware 4 vCPU 下 `smpon` → `smpuser 1` → `shell` →
     `TMPDIR=/mnt/tmp make -j4 -f makefile.edg`，最后停在 `cc1` 启动早期；
     `trans_corresp.c/trans_unit.c/types.c/lg.c` 等最后派发的作业卡住，不打印
     `LINK_DONE`/错误，也不打印 `user fault:`。
   - 快照取证（`bsd45/build/vmware/bsd45/bsd45-Snapshot5/6/7.vmem`，`bsd45-Snapshot4.vmem`）：
     - 4 CPU 均在线；CPU1/2/3 `state=KT_RUNNING`、`sc_parked=0`，CPU0 parked；
     - 三个进程的保存用户上下文（`struct process` 内 `uk_regs`，在 proc 物理页偏移
       `+0x428`/`+0x450`）跨 8 秒快照**完全不变**：`eip=0x0805a5b0`（`cc1`
       `_atof+0x34` 的 `fldz`，上一版 `Snapshot4` 是 `0x0805a5b4` 的 `fmuls`），
       `edx=0x08140ce4` 指向 `.rdata` 字符串 `"0"`，`eax=0x09003530`、
       `ebx=0x09003500`、`ecx=0`、`ebp=0xbfbffe74`、`uesp=0xbfbffe60`；
       用户栈显示调用链 `_compile_file → _init_emit_once → _atof("0")`
       （`cc1` 每次启动必经路径，所以多个 cc1 状态完全相同）；
     - 同时 `sc_tick == sc_userticks` 每 8 秒增长约 `37k`（≈4600 Hz，正常应为
       100 Hz），`sc_switches` 不变（9411/1190/1550）。
   - 结论：**不是调度丢失/页表缺页循环/信号未投递，而是 tick 活锁**。用户态一条指令
     都没执行就被下一次定时器中断打断（中断在 `iret` 前已是 pending），EIP/寄存器
     被永久冻结在 `fldz`/`fmuls`。
2. **根因**：`kernel/arch/i386/smp.c` 的 `lapic_timer_calibrate()` 用
   `acc += (prev - cur) & 0xffff` 累加 PIT channel-0 计数。PIT mode 2 在重载时
   计数从 ~1 跳到 divisor（`11931`），这一跳被当成 `+53607`，循环在随机的一小段
   PIT 周期后提前退出；LAPIC 周期被严重测短（修改前 `smpon` 打印
   `smp: lapic timer calibrated (period 3913)`），AP LAPIC tick 速率远高于 100 Hz。
   当 tick 处理时间超过定时器周期时即活锁。
3. **已打补丁**（`kernel/arch/i386/smp.c`）：
   - 新增 `pit_wait_wrap()`：按 `cur > prev` 正确检测 PIT mode 2 重载沿；
   - `lapic_timer_calibrate()` 改为测量**完整一个 PIT 周期（10 ms）**：等待重载沿 →
     读 `LAPIC_TIMER_CUR`/TSC → 再等重载沿 → 再读；`tsc_per_ms = (t1-t0)/10`；
   - 重编后 `smpon` 打印 `smp: lapic timer calibrated (period 41191)`（约为原值的
     10.5 倍），说明周期已回到正确量级。
   - 临时加在 `kernel/arch/i386/trap.c` 的 PFLOOP 探测已撤掉（该文件已恢复原状）。
4. **构建脚本兼容 `shared-source-cli-2.0-master`**：
   - 该目录已解压到 `bsd45/rootfs_overlay/usr/shared-source-cli-2.0-master`
     （175 MB、12300 文件，仅本机存在，**不入库**，已加入 `.gitignore`）；
   - `hdd/make_rootfs_jlfs.ps1` 与 `build_iso.ps1` 已改为跳过
     `usr/shared-source-cli-2.0-master/`，否则 64 MiB rootfs 会超限
     （`make_rootfs_jlfs.ps1 failed` / payload exceeds image）；
   - 宿主机重建结果：`build_kernel.ps1` 成功（68 C + 5 asm，`build/bsd45.elf`
     300,156 字节）；`build_iso.ps1` 成功（`out/BSD45-ELF-x86.iso` 143,661,056
     字节，kernel LBA 70000；rootfs payload 44,322,816 字节）。
5. **验证进度（未完成，卡在这里）**：
   - 用修后的 ISO 在 VMware 4 vCPU 重跑 `j4fix_steps.txt`，日志
     `bsd45/build/vmware/bsd45/j4fixed.log`：`smp: lapic timer calibrated (period
     41191)` → `smpon: 4 CPU(s) online` → `smpuser 1` → `make -j4`；日志推进到
     `18` 条 `gcc -O ... -c` 例行（`cmd_line.c`、`const_ints.c`、`cp_gen_be.c`、
     `debug.c`…`extasm.c`）时用户要求停止等待、先写恢复文档并提交。
   - 因此：**根因已修、编译链已通，但“4 核 make -j4 完整通过 60 个 .o → 链接
     `../cfe` → `cfe --version`”尚未最终确认**。下次第一件事就是把它跑完。

#### B. 恢复后立刻做（按顺序）

1. **确认 SMP 定时器修复**（约 3–5 分钟）
   ```powershell
   cd C:\Users\Administrator\Desktop\work\bsd45
   & .\build_kernel.ps1          # 确认 0 error，产出 build\bsd45.elf
   & .\build_iso.ps1             # 产出 out\BSD45-ELF-x86.iso（kernel LBA 70000）
   $vmrun = "C:\Program Files (x86)\VMware\VMware Workstation\vmrun.exe"
   $vmx = "$PWD\build\vmware\bsd45\bsd45.vmx"
   & $vmrun -T ws stop $vmx hard; Start-Process $vmrun -ArgumentList @('-T','ws','start',$vmx,'nogui')
   # 另开终端：
   python tools\vm_pipe_run.py --pipe bsd45_vm_serial `
     --log build\vmware\bsd45\j4fixed.log `
     --script-file build\vmware\bsd45\j4fix_steps.txt --done ALLDONE --timeout 300
   ```
   判据（全部满足才算修复确认）：
   - 串口出现 `smp: lapic timer calibrated (period 4xxxx)`（不是 3913）；
   - 4 核下 `make -j4 -f makefile.edg` 出现 `LINK_DONE`、`MAKERC=0`、
     `ALLDONE`，`ls ../cfe` 有文件，`../cfe --version` 打印
     `version 3.0 (Dec 16 2026 ...)`；
   - 若再卡：先 `vmrun snapshot` 取两份间隔 8 s 的快照，确认
     `sc_tick` 增速是否 ≈100/s（`bsd45/build/an_smp.py` 思路可复用：`sched_cpu`
     在 VA `0xfe13e280`、stride `0x44`；`uk_regs` 在 `proc` 物理页 `+0x428`/`+0x450`；
     页表 PD 在 `0x1f3000`）。若仍 >1000/s，继续查 PIT/LAPIC 校准（可用 TSC
     或多周期平均交叉验证）；若 `sc_tick≈100/s` 但仍卡，再查 `make` 的
     `wait4(-1)` 是否误返回导致一次派发超过 4 个作业（日志里 60 条命令行全 echo
     后停在最后 4 个文件，需核实是正常逐步派发还是 wait4 提前返回）。
2. **把 `shared-source-cli-2.0-master` 真正编进内核/文件系统**（用户 12-16 要求，未完成）
   - 源码当前只在 `rootfs_overlay\usr\shared-source-cli-2.0-master`（175 MB），
     64 MiB rootfs / ISO LBA 上限放不下；
   - 方向：用 `tools\mk_sscli_jlfs.ps1 -Src rootfs_overlay\usr\shared-source-cli-2.0-master
     -Dest /sscli -Out build\sscli.jlfs -Size 536870912` 单独打 JLFS 数据盘（或改脚本
     把 `third_party` 默认路径指到该目录），VMware/QEMU 作为第二块数据盘挂 `/mnt`；
     验收：客机里能 `ls /mnt/...` 看到树并可 `make`/编译 SSCLI；文档里补挂载与构建命令。
3. **SSCLI 2.0 移植剩余（原 S575 C3/D）**
   - C3：`rootfs_overlay/usr/edg30/build_rt.sh` 只剩 `c99_complex` 报
     `floating constant is out of range`，34/35 → 修到 35/35 出 `libedgrt.a`
     （参考 `build/vmware/bsd45/rt.log`）；
   - C4：异常 + 模板 + 静态构造 `hello.cpp`（`build\probe25.ps1`）；
   - EDG 39 tag 方言普查（`bsd45/docs/sscli-port.md` 附录 B）；
   - 阶段 D：`clr/` + `bcl` 构建，`csc` 编 `hello.cs`。
4. **宿主机构建加速（用户 12-16 提示）**：`build_kernel.ps1` 已按 16 并发编译；可把
   `build_iso.ps1` 的 `rootfs_overlay` 拷贝 / mkisofs 阶段并行化（目前单线程拷贝
   约几十秒），并保持 ISO 输出与 LBA 70000 不变。

#### C. 关键文件与坑（本次新增）

- 修复点：`bsd45/kernel/arch/i386/smp.c` → `pit_counter()`、`pit_wait_wrap()`、
  `lapic_timer_calibrate()`、`lapic_timer_init()`（period 写 `LAPIC_TIMER_INIT`，
  divide=16，periodic 向量 0x20）；
- 证据快照：`bsd45/build/vmware/bsd45/bsd45-Snapshot4.vmem`（旧：eip=fmuls、period 3913
  那次实验前）与 `Snapshot5/6/7.vmem`（新：eip=fldz、period 41191 后，tick 8 s 增 ~37k）；
- 验证日志：`build/vmware/bsd45/j4fixed.log`（未完成），步骤脚本
  `build/vmware/bsd45/j4fix_steps.txt`；
- 分析脚本（不入库，`build/` 忽略）：`bsd45/build/an_smp.py`、`an_stacks.py`、
  `qemu_j4_drive.py`（QEMU 4 核驱动，带 `-d int` 日志）；
- 坑：VMware 4 vCPU AP 上电打印 `smp: AP n did not respond` 但随后
  `smpon: 4 CPU(s) online`（启动慢，不一定致命）；`build_iso.ps1` 报
  “still open in VMware/QEMU” 时先停 VM/杀旧 qemu 进程；`rootfs_overlay` 里大目录
  （`edg30`、`shared-source-cli-2.0-master`）必须留在 ISO/rootfs 跳过列表里；
  客机 `tmpfs /tmp` 只有 16×64 KiB，编译临时目录用 `TMPDIR=/mnt/tmp`；
- 提交约定：提交身份 `deepseekv4flash` 两行签名；推 `origin`
  (`git@github.com:moccuishle/BSD45_multi_core_process.git`) 与 `alloc`
  (`git@github.com:moccuishle/BSD45_multiprocess_allocation.git`，勿用 443 别名)。

#### D. 2026-12-17 进展（SMP make -j4 已修复并实测；C3/C4 通过）

1. **4 核 `make -j4` 完整通过**（`build/vmware/bsd45/j4test1.log`）：
   - 修复点 `bsd45/kernel/arch/i386/smp.c`：
     - `mp_detect()`：MADT enabled CPU 数大于 CPUID 逻辑核数时以 MADT 为准
       （VMware 17 + AMD 宿主：MADT 4 enabled，CPUID 只报 2 逻辑/2 核）；
       APIC id 按 MADT enabled 项打包分配（跳过 disabled 项）；
     - `ap_start()`：`lidt(&r_idt)` 后调用 `npx_init()`（FNINIT）初始化每个 AP 的
       x87；否则 AP 上 `cc1` 在 `atof("0")` 的 `fldz`/`fmuls` 挂死。
   - 验证：4 CPU online → `make -j4 -f makefile.edg` 60 个 `.o` 全部编译并链接
     `../cfe` → `LINK_DONE`、`MAKERC=0`；`cfe --version` =
     `version 3.0 (Dec 17 2026 03:03:24)`（`verify_cfe.log`）。
   - 临时诊断探针（timer.c/trap.c 的 `dbg_*`）已全部撤掉，内核已干净重建
     （`build/bsd45.elf`，nm 无 `dbg_` 符号）。
   - `bsd45/tools/vm_pipe_run.py`：串口发送改为逐字节 20 ms 间隔（客机串口 RX 由
     100 Hz tick 服务、16 字节 FIFO，整行突发会丢尾部，如 `cd /mnt/edg30` 收成
     `cd /mn`）。
2. **C3 完成（35/35）**：`build_rt.sh` 在 4 核客机内全部 `RT_OK`（含 `c99_complex`），
   `RT_COMPILE_DONE`、`RT_AR_RC=0`、`RTRC=0`，产出 `/mnt/edg30/libedgrt.a`
   （`build/vmware/bsd45/rt.log`）。
3. **C4 完成（异常 + 模板 + 静态构造）**：
   - 用例：`bsd45/rootfs_overlay/usr/demo/hello.cpp`（已进 ISO `/usr/demo/hello.cpp`）；
   - 客机命令（cwd 必须在可写目录，否则 cfe 的 `.ti` 临时文件打不开）：
     ```
     cd /mnt/edg30
     /mnt/edg30/cfe -D__signed=signed --instantiate=used -p \
       -I/mnt/edg30/include_c++ --gen_c_file_name=/mnt/tmp/hello.int.c \
       /usr/demo/hello.cpp
     TMPDIR=/mnt/tmp /usr/bin/gcc -O -I/mnt/edg30/include_c++ \
       -c /mnt/tmp/hello.int.c -o /mnt/tmp/hello.o
     # gcc 2.3.3 不认识 constructor 属性；用一份 _ctors 表覆盖 libedgrt 里的空表：
     echo 'extern void __sti__hello_cpp_main(void); typedef void (*PFV)(); PFV _ctors[] = { __sti__hello_cpp_main, 0 };' > /mnt/tmp/ctors.c
     TMPDIR=/mnt/tmp /usr/bin/gcc -c /mnt/tmp/ctors.c -o /mnt/tmp/ctors.o
     TMPDIR=/mnt/tmp /usr/bin/gcc -o /mnt/tmp/hello /mnt/tmp/ctors.o \
       /mnt/tmp/hello.o /mnt/edg30/libedgrt.a
     /mnt/tmp/hello
     ```
   - 结果：输出 `static ctor`、`c4: ctor=1 caught=7 sum=42 kind=5 ok=1`、`static dtor`，
     退出码 0（日志 `build/vmware/bsd45/c4e.log`）。
   - 已知点：`__signed` 报错用 `-D__signed=signed` 绕过（EDG 构建未开
     `GNU_EXTENSIONS_ALLOWED`）；静态构造目前单 TU 手工提供 `_ctors`，多 TU 阶段 D 前
     需要 munch 工具（`util/edg_munch.c` 思路：扫描对象 `__sti__*` 生成 `_ctors/_dtors`）。
4. **下一步（顺序）**：
   - 阶段 D：`clr/` + `bcl` 构建、`csc` 编 `hello.cs`（先补 munch 或多 TU 构造注册）；
   - `shared-source-cli-2.0-master` 单独打 JLFS 数据盘并在客机挂载/验证；
   - EDG 39 tag 方言普查收尾（`docs/sscli-port.md` 附录 B）；
   - 宿主 `build_iso.ps1` 拷贝/mkisofs 并行化（保持 LBA 70000）。

#### E. 2026-12-17 06:05 进展（SSCLI 2.0 源码已进客机数据盘）

1. 源码：用户提供的 `Desktop\shared-source-cli-2.0-master.zip`（32 MB）解压到
   `bsd45/rootfs_overlay/usr/shared-source-cli-2.0-master`（175 MB、12300 文件，
   `.gitignore` 已忽略，不入库）。
2. 合并数据盘 `build/edg30s.jlfs`（512 MiB，ipg 16384）：
   - 用 `tools/mk_ksrc_jlfs.ps1 -Src rootfs_overlay\usr\edg30 -Dest /edg30
     -TreeFile build\tree-sscli.txt -ExtraFile build\extra-sscli.txt
     -Out build\edg30s.jlfs -Size 536870912 -Ipg 16384` 打包；
   - `/edg30` 224 文件，`/sscli` 12297 文件；共 12523 文件 / 175,856,377 字节，
     剩余 361 MB 给构建产物；
   - `tools/mk_ksrc_jlfs.ps1` 改为跳过超过客机 VFS 路径限制的 3 个
     `tests/palsuite/...pal_registerlibraryw...` 文件（原先是 throw，导致整盘失败）；
   - 上次客机内产出的 `cfe`（1,449,928 B）与 `libedgrt.a`（42,436 B）先用
     `hdd/jlfs_extract.py` 从旧 `build/edg30.jlfs` 提取到 `build/guest_artifacts/`
     （注意 Git Bash 下调用要 `MSYS2_ARG_CONV_EXCL='*'`，否则 `/edg30/...` 被转成 `C:/...`），
     再作为 `-ExtraFile` 放进新盘，省去重编 EDG；
   - `build/edg30.vmdk` 改为 `RW 1048576 FLAT "edg30s.jlfs" 0`（512 MiB）。
3. 客机验证（`build/vmware/bsd45/ssdisk.log`）：4 CPU online；`ls /mnt` 见
   `edg30 sscli`；`/mnt/edg30/cfe --version` 正常（`version 3.0 (Dec 17 2026 03:03:24)`）；
   `/mnt/edg30/libedgrt.a` 存在；`ls /mnt/sscli/clr/src` 见
   `vm bcl ilasm ildasm tools classlibnative jit64 ...`。
4. **下一步**：阶段 D 从 `/mnt/sscli` 开始：先摸清 SSCLI 的 `pal`/`clr` 构建入口并
   准备客机版 munch（多 TU `__sti__*`→`_ctors`）；目标 `csc` 编 `hello.cs`。

#### F. 2026-12-17 06:12 进展（多 TU 静态构造 munch 已通）

1. 新增 `bsd45/rootfs_overlay/usr/edg30/util/munch.c`（已进数据盘 `/mnt/edg30/util/`）：
   - 客机 gcc 2.3.3 产出的是 **a.out OMAGIC（0x107）对象**，不是 ELF；nlist 符号名带
     前导下划线：C 的 `__sti__*` 在对象里是 `___sti__*`（`N_TEXT|N_EXT`，0x5）。
   - munch 扫描各 a.out 的符号表，收集 `__sti__*`/`__std__*`，输出 C 定义
     `PFV _ctors[]` / `PFV _dtors[]`（覆盖 libedgrt 里默认空表，链接时放在
     `libedgrt.a` 之前）。
   - 客机编译：`/usr/bin/gcc -O -o /mnt/tmp/munch util/munch.c`；
     用法：`munch hello.o extra.o > munch_gen.c` → gcc -c → 与对象和
     `/mnt/edg30/libedgrt.a` 一起链接。
2. 客机验证（`build/vmware/bsd45/c4m.log`）：hello.cpp + 新加的单行 `extra.cpp`
   两个 TU 各带全局对象；`munch` 输出
   `__sti__hello_cpp_main`、`__sti__extra_cpp_8e2720ec`；链接运行输出
   `static ctor` → `extra ctor` → `c4: ctor=1 caught=7 sum=42 kind=5 ok=1` →
   `extra dtor` → `static dtor`，`RUN2_RC=0`（析构逆序，正确）。
3. **下一步**：阶段 D 主体——读 `/mnt/sscli/pal` 与 `/mnt/sscli/clr` 的构建入口，
   在客机用 EDG 3.0 + gcc 2.3.3 + munch 推进 CLR/BCL -> csc -> `hello.cs`。

#### G. 2026-12-17 07:10 进展（S576：完整 PAL 58 对象 + librotor_pal.a 在 4 核客机内构建成功）

1. **完整 4.4BSD-Lite2 头文件树 `/mnt/sscli/hdr`**（此前误用裁剪过的 `libc/include`）：
   - 新增 `bsd45/tools/mk_hdr_lite2.py`：从用户提供的
     `C:/Users/Administrator/Desktop/4.4BSD-Lite2.tar.gz` 抽取
     `usr/src/include` + `usr/src/sys/{sys,net,netccitt,netinet,netiso,netns,nfs,ufs,vm}`
     + bsd45 的 `machine/i386`（Lite2 的 CVS i386 machine 头是
     `../../hp300/...` 悬空符号链接），按 `make install` 布局生成 `build/sscli-hdr`
     （373 文件），再把 `bsd45/libc/include` 递归覆盖（241 文件，bsd45 ABI 优先）。
2. **PAL 补丁（`tools/port_pal_bsd45.ps1` 全部可复现）**：
   - 开启 `HAVE_GETCONTEXT=1`、`HAVE_PT_REGS=1`、`HAVE_IN_ADDR_T=1`、
     `HAVE_PTHREAD_SUSPEND=1`、`HAVE_PTHREAD_CONTINUE=1`；
   - `socket/async.c`：EBADF 分支声明前置（gcc 2.3.3 不允许语句后声明）；
     `timespec.tv_sec/tv_nsec` → `ts_sec/ts_nsec`；
   - `arch/i386/interlock.c` 的 `MemoryBarrier`：改 `lock; addl $0,(%1)` +
     哑输出操作数（原 `xchg`/无输出 asm 触发 gcc 2.3.3 `inconsistent operand constraints`）。
3. **libc 补齐（C89 + 新系统调用接口）**：
   - `libc/include/sched.h`（`sched_yield` 等）、`libc/include/netinet/in.h`
     （Lite2 in.h + 守卫 + `in_addr_t` 的 `u_int32_t` 别名）；
   - `libc/include/sys/signal.h`：POSIX `FPE_*`、`ILL_*`、`SEGV_*`、`BUS_*`、
     `TRAP_*`、`SI_USER/SI_KERNEL` 等 si_code 常量；`limits.h` 加
     `PTHREAD_STACK_MIN`；`machine/i386/trap.h` 加 `T_MCHK`；
     `netdb.h` 声明 `extern int h_errno`（BSD 4.4 只在注释提到它）；
   - `asm/ptrace.h` + `machine/i386/ptrace.h`：`struct pt_regs`、`PT_GETREGS/PT_SETREGS`
     编号（libc `ptrace()` 桩返回 `ENOSYS`）；
   - `libc_sys.c`：实现 `getcontext()`（i386 内联汇编抓 eax..eflags/eip）；
   - `pthread.h/pthread.c`：`pthread_attr_*`、`pthread_cleanup_push/pop`（每线程栈）、
     `pthread_cond_timedwait`（等价 wait）、`getschedparam/setschedparam`、
     `pthread_suspend/continue/resume`（协作式：在 `pthread_yield()` 停靠，
     无内核挂起源语，注释已说明限制）、`sched_yield`/`sched_get_priority_max/min`/
     `sched_setscheduler` 等。
4. **内核 bug 修复：`fcntl(F_GETFL)` 恒返回 0 → `fdopen(fd,"r+")` 失败、ranlib 崩溃**：
   - 现象：`ranlib librotor_pal.a` 段错误（`_fseek` 里 `mov 0x28(%ebx)`、va=0x28，ebx=NULL）；
     栈回溯到 `ranlib/build.c:build()` 的 `fp = fdopen(afd,"r+")` 返回 NULL 后
     `fseek(fp,...)`。
   - 根因：`kernel/sys/kern_syscall.c` case 92 对 cmd 1..4 一律 `tf_ret=0`，
     `F_GETFL` 报 O_RDONLY，`fdopen` 的 access-mode 子集检查（tmp != O_RDWR）判 EINVAL。
   - 修复：`struct kfd` 增加 `int flags`（`kernel/include/sys/kproc.h`）；
     open(2) 字符设备/vnode、pipe 两端、exec/proc 控制台 fd 都记录
     `O_ACCMODE|O_APPEND|O_NONBLOCK`；fcntl cmd 1/2 返回 0、3 返回真实 flags、
     4 更新 `O_APPEND|O_NONBLOCK`；`um_private.h` 补 `O_NONBLOCK 0x0004`。
     改动后重建 libc/userland/内核/ISO（`build_all.ps1`、`build_kernel.ps1`、`build_iso.ps1`）。
5. **验证（`build/vmware/bsd45/pal6.log`，4 vCPU VMware）**：
   - `TMPDIR=/mnt/tmp /bin/make -j4 -f makefile.bsd45` 编译全部 **58 个** PAL C 对象
     （含上次失败的 shmemory/socket.c/socket2.c/async.c/thread.c/context.c/interlock.c）；
   - `ar -rc` + `ranlib librotor_pal.a` 成功（无 SIGSEGV），make 输出
     `PAL C objects: 58`；从数据盘提取产物到
     `build/guest_artifacts/librotor_pal.a`（375 KB，`ar t` 58 成员），
     并加入 `build/extra-sscli.txt`（未来重打包保留 `/edg30/librotor_pal.a`）。
6. **下一步**：阶段 D 实体——从 `/mnt/sscli/clr/src` 选真实 C++ 源用 EDG 3.0 试翻
   （`priorityqueue.cpp` 等），记录方言缺口，推进 `clr`/`bcl` → `csc` → `hello.cs`；
   注意当前 `pthread_suspend/resume` 为协作式近似，CLR GC 线程挂起前需评估或升级为内核级。

#### H. 2026-12-17 07:35 进展（阶段 D：EDG 3.0 批量翻译 CLR utilcode，36/57 出 .o）

1. **首个真实 CLR C++ 文件经 EDG 3.0 + gcc 2.3.3 编译出对象**：
   - `clr/src/utilcode/check.cpp` → `check.int.c`（108,711 B）→ `check.o`（18,290 B，
     a.out OMAGIC 0x107）；证据提取在 `build/guest_artifacts/check.int.c`、`check.o`。
   - 关键方言修复：
     - EDG 开启 `-D__signed=signed`、`-D__inline=inline`、`--no_wchar_t_keyword`
       （PAL 自己 typedef 16 位 `wchar_t`）；
     - `src/defines.h` 把 `TARG_WCHAR_T_INT_KIND` 改为 `ik_unsigned_short`、
       `TARG_SIZEOF_WCHAR_T 2`：此前 32 位 `wchar_t` 使 `L"*"` 变成 `long*`，
       与 `LPCWSTR` 不兼容（safewrap.h/utilcode.h 的 4 个错误）；
     - 新增 `tools/patch_sscli_hdrs.py`（已运行，幂等）：`prebuilt/idl/mscoree.h`
       的 `WAITORTIMERCALLBACK` 重复 typedef 加 `!defined(__EDG__)` 守卫；
       `clr/src/inc/corhdr.h` 的 `BYTE MIHData[0]` 改 `[1]`；
     - cfe 参数：`-p --instantiate=used -DPLATFORM_UNIX -D_X86_ -DUNICODE
       -D_UNICODE -DHAVE_CONFIG_H`，include 顺序 `clr/src/inc`、`clr/src/utilcode`、
       `palrt/inc`、`pal-c89/inc`、`pal-c89/unix/include`、`pal-c89/unix`、
       `/mnt/sscli/hdr`、`/mnt/sscli/prebuilt/idl`。
   - 新版 `cfe`（16 位 wchar 配置）在客机 `make -j4 -f makefile.edg` 重编 60 个
     对象并链接成功（`LINK_DONE`）；注意旧 `../cfe` 的 mtime 可能比新 `.o` 新，
     make 会跳过链接——需 `rm ../cfe` 再链接。新 cfe 已提取回
     `build/guest_artifacts/cfe`（供 `extra-sscli.txt` 下次打包）。
2. **批量翻译/编译（用户要求的 makefile 方式）**：
   - 新增 `bsd45/rootfs_overlay/usr/edg30/makefile.clr`（客机路径 `/mnt/edg30/makefile.clr`）：
     对 `DIRS=utilcode` 下全部 57 个 `.cpp`，用 `cfe` 翻成
     `/mnt/tmp/clr/utilcode/*.int.c`，再用 `/usr/bin/gcc` 编成 `.o`；
     命令：`cd /mnt/edg30 && TMPDIR=/mnt/tmp /bin/make -j4 -k -f makefile.clr`；
     目录用 `$(BUILD)/.dirs` 目录戳（不依赖 phony，支持增量）。
   - 实测结果（4 vCPU，`build/vmware/bsd45/lsclr2.log`）：
     - **36 / 57** 个 utilcode `.cpp` 完成了 cfe 翻译 + gcc 编译，产出 `.o`；
     - 42 / 57 产出了 `.int.c`（`dacutil ex perflog posterror sstring
       utilmessagebox` 6 个翻译成功但 gcc 编译失败，错误日志见
       `/mnt/tmp/clr_err.log`，待提取清理）；
     - cfe 阶段失败的 15 个：`arraylist clrhost format1 loaderheap memorypool
       memoryreport overrides prettyprintsig rangetree securitywrapper sighelper
       sigparser stgpool tls util`。
   - 失败原因待逐类收：当前并行输出直接写同一日志会交错，下一轮把每个目标输出
     重定向到独立 `$@.log` 再汇总。
3. **串口驱动注意**：`vm_pipe_run.py --done X` 会把命令回显里的 `X` 当成完成标记
   （例如命令本身含 `; echo X` 会立即误判退出），应使用
   `echo MARK_$(echo OK)` 这种“回显不含结果串”的写法，或先重定向到盘上日志再
   停机用 `jlfs_extract.py` 提取。
4. **下一步**：按类别修 15 个 cfe 失败（预计是 `__declspec`/`__try`/内联汇编/
   64 位常量/模板方言）；清理 6 个 gcc 失败（多为生成的 C 里内联头文件问题）；
   然后批量扩大到 `clr/src/vm` 与 `bcl`，推进到托管编译器与 hello.cs 运行。

#### I. 2026-12-17 07:45 进展（阶段 D 诊断暂停；用户规则：用 makefile 配合 CFE 批量编译 cpp）

1. **规则（用户 2026-12-17 明确要求，后续必须遵守）**：编译 CLR `.cpp` 一律通过
   `makefile.clr` 调 `cfe` 批量翻译（`TMPDIR=/mnt/tmp /bin/make -j4 -k -f makefile.clr`），
   不要逐个手工调用 `cfe`；连诊断单个失败文件也用 `make -f makefile.clr <目标>.int.c`。
2. **本轮状态**：`d743b38` 已推 origin/main 与 alloc/main（36/57 utilcode 出 .o）。
   当天暂停任务时 bsd45 客机已 `vmrun stop hard`，VM 未运行。
3. **15 个 cfe 失败分类**（单目标 make 日志已提取到 `build/guest_artifacts/diag/*.log`）：
   - **零长数组（EDG 拒绝）4 个**：`arraylist` → `clr/src/inc/arraylist.h:52 void *m_array[0];`；
     `clrhost`/`memorypool`/`memoryreport` → `clr/src/inc/memorypool.h:70 Element elements[0];`。
     处理：加入 `tools/patch_sscli_hdrs.py`（`[0]` 改 `[1]`）后重打包数据盘。
   - **recordpool.h 连锁错误 4 个**：`format1`/`prettyprintsig`/`sighelper`/`util` 报
     `clr/src/md/inc/recordpool.h:169 ULONG m_cbRec; expected a declaration`，
     紧接 `recordpool.h:19 #endif for this directive is missing`，再连带 `rwutil.h` 大量
     `expected a declaration` 与 `metamodel.h` 警告；括号/预处理指令确认平衡，根因待查
     （怀疑 EDG 对该文件某构造或宏/`#pragma` 方言问题，下一步用最小化复现定位）。
   - **overrides（1 个）**：`overrides.cpp:67 REGUTIL::GetLong 无成员`、
     `HKEY_LOCAL_MACHINE`/`HKEY_POLICY_ROOT` 未定义——`PLATFORM_UNIX` 下 regutil/PAL
     条件编译缺 Win32 注册表常量与接口，需补 PAL 兼容声明或按 Unix 分支裁剪。
   - **securitywrapper（1 个）**：`securitywrapper.h:35 PSID 未定义`（文件注释称 Rotor
     不应包含；需补 `#include <rotor_pal.h>`/Win32 类型前置或文件级 `#if` 排除）。
   - **stgpool（1 个）**：`stgpool.cpp:374 _msize/_expand 未定义`，需在 PAL 头/库补
     `_msize`/`_expand` 兼容垫片（或改走 PAL 堆接口）。
   - **未跑到的 4 个**：`loaderheap`/`rangetree`/`sigparser`/`tls`——串口一次发送多行
     丢字符（`tls` 的命令被截成 `ake -f ...`），下一轮需分批发送并在行间加 `!wait`，
     或把循环写进客机脚本文件执行。
4. **6 个 gcc 失败**（`.int.c` 已产出但 gcc 编译失败）：`dacutil ex perflog posterror
   sstring utilmessagebox`，错误日志尚未采集（下轮用 make 目标重跑并把每目标 gcc 输出
   重定向到 `$@.gcc.log`）。
5. **下一步**：
   - 修 `tools/patch_sscli_hdrs.py`（`arraylist.h`、`memorypool.h` 零长数组）并查明
     `recordpool.h:169` 根因；把 `makefile.clr` 的 cfe/gcc 日志改为每目标独立
     `$@.clr.log`/`$@.gcc.log` 防并行交错；重打包 `build/edg30s.jlfs`
     （`tools/mk_ksrc_jlfs.ps1 -Src rootfs_overlay\usr\edg30 -Dest /edg30
     -TreeFile build\tree-sscli.txt -ExtraFile build\extra-sscli.txt
     -Out build\edg30s.jlfs -Size 536870912 -Ipg 16384`）；
   - 客机再跑 `make -j4 -k -f makefile.clr` 验收 utilcode 接近全量，再扩 `DIRS` 到
     `clr/src/vm`、`bcl`，继续推进托管编译器构建。
