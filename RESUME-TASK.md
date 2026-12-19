# BSD45 任务恢复文本（全项目唯一恢复入口）

> ## ★ 唯一恢复入口（2026-12-17 整理，2026-12-20 更新）
>
> 新机器只读本文件即可恢复。**当前未完成的任务只有文末 `### ★ S577` 一处入口**
> （在 BSD45 客机内运行 `hello.exe`（托管运行时）；验收：客机内打印
> `Hello from BSD45 C#` 并退出 0）。
>
> **本文件只保留未完成任务（★ S577）的正文全文与细节**；§六 是全部**已完成任务**的
> 索引，一行一个（`- [Sxxx](TASKDETAILS.md#sxxx) — 摘要（日期）`，格式同 `S572` 行），
> 正文全文在 [`TASKDETAILS.md`](TASKDETAILS.md) 的 `## Sxxx` 小节；更新本文件时必须
> 同步更新 `TASKDETAILS.md`。项目概览见 [`README.md`](README.md)。
>
> 写作约定（仅针对本文件）：用户说“写这个文件”默认指追加写；只有明确说
> “覆盖 / 重写 / 替换全文 / 整理重排”时才允许重排。

### 〇、新机器恢复（克隆 → 构建 → 验收）

1. **克隆**（主仓即完整源码；`alloc` 是独立镜像远端，内容相同，只作备份）：
   ```bash
   git clone https://github.com/moccuishle/BSD45_multi_core_process.git work
   cd work                 # 仓库根：RESUME-TASK.md 在这里，源码在 bsd45/
   git remote add alloc https://github.com/moccuishle/BSD45_multiprocess_allocation.git
   git fetch alloc
   ```
   已配 SSH 时可用 `ssh://ssh.github.com:443/moccuishle/BSD45_multi_core_process.git`。
   只恢复任务而暂不构建时，读本文件 §〇.4 与文末 `★ S577`。

2. **工具链**：
   - Windows：MSYS2 ucrt64（`make`、`gcc`、`objcopy`、`arm-none-eabi-gcc`、
     `qemu-system-*`、`xorriso`）+ PowerShell 5；脚本用 `tools-find.ps1` 找工具。
   - 本机另有 VMware Workstation 17.6.1（4 vCPU 并行路线，
     `tools\vm_pipe_run.py` 经命名管道 `bsd45_vm_serial` 驱动串口）；
     Python 用 `C:\Users\Administrator\.workbuddy\binaries\python\versions\3.13.12\python.exe`
     或 PATH 里的 `python`。
   - 端口与 QEMU 机器：i386/amd64 → `qemu-system-i386`；ARM →
     `qemu-system-arm -M virt -cpu cortex-a15`；MIPS → `qemu-system-mipsel -M malta`。

3. **构建与快速验收**（生成物都不入库）：
   ```bash
   cd bsd45
   powershell -NoProfile -ExecutionPolicy Bypass -File build_kernel.ps1   # i386
   powershell -NoProfile -ExecutionPolicy Bypass -File tools\test_s3.ps1  # S3: PASSED
   powershell -NoProfile -ExecutionPolicy Bypass -File tools\test_arm.ps1 # arm monitor: PASSED
   bash tools/check-x86-coupling.sh        # 期望 coupling gate: OK（9 项 PASS）
   ```
   需要 ISO 时：`build_iso.ps1`。VMware 4 核客机走 `build\vmware\bsd45\bsd45.vmx`
   （数据盘 `build\edg30.vmdk` → `build\edg30s.jlfs`）；启动/停止：
   `vmrun -T ws start <vmx> nogui` / `vmrun -T ws stop <vmx> hard`。

4. **从哪继续**：**只从文末 `### ★ S577`（进行中）继续**。其余均已完成（含 S576-23/24），
   一行一个见 §六；已封板项见 §五，不要重做。S577 的 gdb/lex 源码与 gdb 配置产物已在仓库
   `rootfs_overlay/usr/{gdb-4.7.LBL,lex}`；盘上 `/edg30/gdb-4.7.LBL` 用
   `MSYS2_ARG_CONV_EXCL='*' python tools/jlfs_addtree.py build/boot.jlfs /edg30/gdb-4.7.LBL rootfs_overlay/usr/gdb-4.7.LBL`
   注入（`build/` 不入库，新机器按 `TASKDETAILS.md#s576` 的 J 节重建盘后再注入）。

5. **提交约定（必须）**：每阶段同时推 `origin main` 与 `alloc main`；本机推送可用
   `GIT_SSH_COMMAND="ssh -o StrictHostKeyChecking=accept-new -p 443 -o HostName=ssh.github.com" git push ...`；
   提交身份 `deepseekv4flash`。

> 生成物 `bsd45/build/`、`bsd45/out/`、`bsd45/hdd/BSD45.JLFS`、`BSD45.FFS`、
> `*.iso`、`*.img`、`rootfs_overlay\usr\shared-source-cli-2.0-master`（175 MB）
> 均不入库，克隆后由脚本/素材重建；不要提交它们。

### 一、当前状态（2026-12-20）

- **唯一未完成任务：★ S577（进行中，正文见文末）**：在 BSD45 客机内运行 `hello.exe`（托管运行时）。
- **已完成任务**（正文全文均在 [`TASKDETAILS.md`](TASKDETAILS.md)，一行一个链接见 §六）：
  S576 客机内 CLR 全量链接与 C# 编译器链路（`TASKDETAILS.md#s576`）、S575 客机内 SSCLI PAL
  构建链（`#s575`）、S577 已完成前置 S577-1..4（`#s577`：gdb-4.7/lex 源码入库、内核 `ptrace(2)`
  客机冒烟通过、gdb i386 配置、bfd ELF32 目标、客机 make 修复）。
- 范围口径：客户机内编译内核、`mkfs.jlfs` 都已做；ISO 打包只在宿主侧做（`build_iso.ps1`；
  VMware 用数据盘 `build\boot.jlfs`，由 `build\boot.vmdk` 指向）。
  **硬约束：所有客机编译必须在 BSD45 客机内完成**（宿主只负责构建内核/ISO/打包 JLFS 盘与驱动 VM）。

### 二、下一步

只做文末 `### ★ S577` 列出的未完成项：先在客机内用 `TMPDIR=/mnt/tmp` 编出 gdb-4.7
（盘上 `/edg30/run_gdb_build.sh`；源码在 `/edg30/gdb-4.7.LBL`），再用 gdb 调试并修 CLR
运行时 `AppDomain::Init` 崩溃，最终让 `/mnt/tmp/hello.exe` 在 BSD45 客机内执行，打印
`Hello from BSD45 C#` 并退出 0。

### 三、构建与验证（判据）

```bash
cd bsd45
make arch=x86        # i386：全量编译 + 链接
make arch=arm        # ARM：对象级交叉编译
make arch=amd64      # amd64：对象级交叉编译
make arch=mips       # MIPS：对象 + ELF 链接（lld）
make test-mips       # MIPS：QEMU Malta 启动 + 自动执行 help/mem
bash tools/check-x86-coupling.sh   # 必须 9 项 PASS / coupling gate: OK
```

- i386 判据：输出 `built .../bsd45.elf`，exit 0。
- ARM/amd64 判据：输出 `objects built`，exit 0；`CROSS_LINK=1` 时出 ELF。
- Windows 交叉前置包：`mingw-w64-ucrt-x86_64-clang`、`mingw-w64-ucrt-x86_64-lld`。
- 对象目录：`BSD45_OBJDIR`，默认 i386 `build/obj`，交叉为 `build/obj-<arch>`。
- 客机 EDG/VMware 路线：`tools\vm_pipe_run.py --pipe bsd45_vm_serial --log <log>
  --script-file <txt> --done <MARK>`，脚本开头 `smpon` → `smpuser 1` → `shell`；
  编译临时目录一律 `TMPDIR=/mnt/tmp`；日志在 `build\vmware\bsd45\`。
- 证据提取（从 JLFS 盘取客机文件，Git Bash 下必须带 `MSYS2_ARG_CONV_EXCL='*'`）：
  `MSYS2_ARG_CONV_EXCL='*' python hdd/jlfs_extract.py build/edg30s.jlfs /mnt/tmp/<x> build/guest_artifacts/<x>`

### 四、仓库与提交签名

- 主仓：`git@github.com:moccuishle/BSD45_multi_core_process.git`
- 镜像：`git@github.com:moccuishle/BSD45_multiprocess_allocation.git`（远端名 `alloc`）
- 每阶段：`git push origin main` 后 `git push alloc main`；身份 `deepseekv4flash`。

### 五、已封板（不要重做）

- S0–S17、附录 A（`sig 11 (eip == va)` 已修复）、S500–S531 多架构/解耦/JLFS 系列
  （详见 `TASKDETAILS.md` 与 §六）。
- S532–S547 四端口回归、amd64 长模式、JLFS 双间接等；S548–S557 工具链自举；
  S561–S568 客机内构建链（内核、mkfs.jlfs、ld、文档）。
- [S574](TASKDETAILS.md#s574) — VM 生命周期与 OOM 剩余加固（A–E 五件套封板，`d6cc005`，2026-12-15）
- 全量回归基线：**25 PASSED / 0 FAILED / 1 SKIP**（`test_ipl` SKIP）。
- 明确不做：宿主交叉编译 CLR 产物；回头自举 gcc 2.95.3 / cfront 3.0.3；
  静态放大内核 `.bss`、开 WHPX；把 `build/vmware` 大镜像提交进 git。

### 六、已完成任务索引（一行一个，格式同 S572 行；点链接看 TASKDETAILS.md 正文全文）

**近期（2026-12-15 ~ 2026-12-20）**

- [S577](TASKDETAILS.md#s577) — S577 已完成前置 S577-1..4：gdb-4.7/lex 源码入库、内核 ptrace(2) 客机冒烟通过、gdb i386 配置、bfd ELF32 目标、客机 make 修复（2026-12-20；任务本身进行中，正文见文末 ★ S577）
- [S576](TASKDETAILS.md#s576) — 客机内 CLR 全量链接与 C# 编译器链路（S576-1..24：SMP 修复、247/247 对象、`cee_wks`、`csc_wks`、`hello.exe` 2048 B PE32；2026-12-17 ~ 2026-12-20）
- [S575](TASKDETAILS.md#s575) — 客机内 SSCLI PAL 构建链（A 可写 JLFS 盘 + 源码进客机 / B 44 个 PAL C 对象 → `librotor_pal.a` / C EDG 3.0 编出 `cfe` + `hello.cpp` 闭环；2026-12-15 ~ 2026-12-16）
- [S574](TASKDETAILS.md#s574) — VM 生命周期与 OOM 剩余加固（A–E 五件套封板，2026-12-15）

**更早（2026-12-11 ~ 2026-12-13）**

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
- [S556](TASKDETAILS.md#s556) — cfront 自举（暂停中）（2026-12-11）
- [S554](TASKDETAILS.md#s554) — libc 收敛为 arch / include / src（2026-12-11）
- [S553](TASKDETAILS.md#s553) — libc 目录重组（通用→src、指令集→arch、程序→userland）（2026-12-11）
- [S552](TASKDETAILS.md#s552) — pcc 进 rootfs、ccom 编成 guest ELF32（2026-12-11）
- [S551](TASKDETAILS.md#s551) — yacc/flex 用真 libc 编成 guest ELF32（2026-12-11）
- [S550](TASKDETAILS.md#s550) — JLFS 多块目录 + gcc-2.3.3 进 rootfs（2026-12-11）
- [S549](TASKDETAILS.md#s549) — lex / yacc / bison / flex 盘点与产出（2026-12-11）
- [S548](TASKDETAILS.md#s548) — 照 pcc 框架新写 i386 后端（ccom.i386）（2026-12-11）

**多架构 / 解耦 / 安装链（2026-12-07 ~ 2026-12-11）**

- [S547–S544](TASKDETAILS.md#status) — gcc-2.3.3 抽取、cfront 3.0.3、i386 真 rootfs 安装、Windows P1 压测
- [S543–S533](TASKDETAILS.md#status) — 四端口回归、amd64 长模式/用户态实跑、JLFS 双间接
- [S532–S520](TASKDETAILS.md#status) — 四端口回归、JLFS 大镜像、统一 `make arch=` 入口、MIPS 启动
- [S519–S506](TASKDETAILS.md#status) — 多架构解耦 P1–P3、端口收口、中性符号迁出
- [历史归档全文](TASKDETAILS.md#archive) — S0 ~ S505、§0/§1–§7.31、附录 A 逐条记录

---

### ★ S577（进行中 —— 唯一恢复任务，2026-12-20 新立/更新）：在 BSD45 客机内运行 `hello.exe`（托管运行时）

**目标（验收判据）**：在 BSD45 客机（VMware，6 vCPU）里执行 `/mnt/tmp/hello.exe`
（或经 host 如 `/mnt/tmp/clix /mnt/tmp/hello.exe`），stdout 打印 `Hello from BSD45 C#`，
退出码 0；不依赖宿主代跑。

> 说明：`hello.exe` 是 **PE32/ECMA-335 托管程序集**（IL + 元数据，不是 BSD45 内核直接执行的
> ELF）；客机里原生运行的是 `csc_wks`/运行时 host 这些 ELF，托管程序集由 CLR EE 加载、
> FJIT 编译后执行。S576 已完成（见 §六 S576-23/24 与文末 S576 的 J.5/J.6）。
>
> 外部源码仓库（`shared-source-cli-2.0-master`、`4.4BSD-Lite2.tar.gz`、`reno-src-main.zip` 等）
> 由用户下次提供，不入库；我方的编译脚本、补丁、内核/libc/gdb/lex 源码与配置产物均入库。

#### A. 当前现场（2026-12-20 更新；上一版 04:52 盘点见 git 历史）

- **今天已完成并入库**（见 [`TASKDETAILS.md#s577`](TASKDETAILS.md#s577) 的 S577-1..4：`e98cee6`、`0d63450`、`63db86b`、`151d9c2`）：
  - `rootfs_overlay/usr/gdb-4.7.LBL`：gdb-4.7.LBL 源码（含已配置的 Makefile/config.status/
    xm.h/tm.h/nm.h；`gdb/config/i386bsd.mt` 去 `-DKERNELDEBUG`/`-lkvm`；`bfd/config/i386-bsd.mt`
    加 ELF32 目标；`gdb/i386b-nat.c` 用 PT_GETREGS/PT_SETREGS）。
  - `rootfs_overlay/usr/lex`：4.3BSD-Reno 经典 lex 源码（`old/lex` 20 文件，含 `libln`，未编译）。
  - 内核 ptrace(2) + libc `ptrace/wait/waitpid`（`libc.a` 131 成员）+ 客机 make 两处规则修复
    （`rootfs_overlay/bin/make` 已重编进 ISO）。
  - 客机 w96 冒烟通过（`build/vm96.log`）：child `int3` → wait 报 SIGTRAP 停止 → GETREGS 16
    寄存器 → `PT_READ_I(eip-1)` 读到断点字节 `0xcc` → `PT_WRITE_D` 写回 NOP（保留相邻字节）
    → SETREGS 改 eip → CONTINUE → child 打印 `child-after` 正常退出 0。
  - 客机脚本 `run_gdb_build.sh`（内置 `TMPDIR=/mnt/tmp`）已入库并已在 `build/boot.jlfs`；
    `tools/jlfs_addtree.py` 可批量注入目录树。
- **盘与 VM**：`build/boot.jlfs`（1.5 GiB，含上轮 `/tmp/cee_wks`、`/tmp/hello.exe`、
  `/tmp/clr/*.o` 等全部 CLR 产物，**勿重打覆盖**；本机备份 `build/boot_before_w97.jlfs`、
  `boot_before_w96run.jlfs`，只读基线 `build/boot_w76_ok.jlfs`）。盘上已有
  `/edg30/gdb-4.7.LBL`（988 文件；Makefile 等已用 `jlfs_put` 更新为 i386 配置）与
  `/edg30/run_gdb_build.sh`、`/edg30/test_ptrace.c`。VM 已硬停
  （`vmrun -T ws stop "C:/Users/Administrator/Desktop/work/bsd45/build/vmware/bsd45/bsd45.vmx" hard`）。
- **gdb 客机构建失败原因（已定位，关键）**：w97 在客机内 `make -j6` 编 libiberty/bfd/opcodes/
  readline/mmalloc/gdb 全部很快失败并报 `parse error at end of input` / `I/O error` /
  `version..c`。原因不是源码损坏：**客机 `/tmp` 是 64 KiB tmpfs**（`df` 显示 `/tmp tmpfs`），
  未设 `TMPDIR` 时 gcc/cc1/as 把临时/汇编文件写 `/tmp` 被截断（`cat elf.c > /tmp/elf_copy.c`
  仅 65536 B，而 `wc elf.c` 是完整 2609 行/80026 B）。w97 已跑完两轮（第一轮还暴露 guest
  make 后缀规则 bug，已修）；`TMPDIR=/mnt/tmp` 的修复尚未实跑。日志 `build/vm97.log`、
  `build/gdb_build.log` 仅留档。
- **未决 CLR 运行时崩溃（S577 主线）**：w94 日志显示 `PAL_Initialize` rc=0，EE `EEStartup`/
  `AppDomain::Attach` 进入后 `CreateDefaultDomain` 内 `HndCreateHandle` 返回地址附近破坏
  `this`/ESI（`this` 0x88eea0c → 0x809ea05），最终
  `user fault: pid 22 tid 22 sig 11 pc 0x82a84a6 va 0x6608c483`（`_Leave__8CrstBaseFv` 内
  `mov (%eax),%edx`；反汇编 `0x809e6a6` 处有 `rep movsl` 内联拷贝）。`build/vm94.log` 为现场；
  `shared-source-cli-2.0-master` 内仍有本轮 DBG 打印（未入库，用户下次提供源码后按补丁重建）。
- **其余盘上产物**（04:52 盘点仍有效）：`/tmp/hello.exe` 2048 B PE32、`/tmp/csc_wks`、
  `/tmp/cee_wks` 9,810,796 B（已含最小 host `run_host.c` + FJIT 静态加载补丁）、
  `/tmp/clr/{utilcode,vm}/*.o` 247 个、`/tmp/mscorlib.dll` 桌面版仅探路；
  `/tmp/cee_partial.o`、`/tmp/more`、`/tmp/wave2`、`/tmp/wave3`。

#### B. 唯一未完成清单（按顺序做）

1. **P0：客机内编出 gdb 并验证**（恢复第一步）
   - 启动 VM 后执行 `sh /mnt/edg30/run_gdb_build.sh`（已 `export TMPDIR=/mnt/tmp`，逐目录
     输出 `STEP_<dir>`/`RC_<dir>`，日志 `/mnt/tmp/gdb_<dir>.log`）。等价命令：
     `cd /mnt/edg30/gdb-4.7.LBL/<dir> && TMPDIR=/mnt/tmp /bin/make -j6 CC=/usr/bin/gcc AR=/usr/bin/ar RANLIB=/usr/bin/ranlib AS=/usr/bin/as`，
     顺序 `libiberty bfd opcodes readline glob mmalloc gdb`。
   - 新机器盘上没有 gdb 源码树时：`build_iso.ps1` 后执行
     `MSYS2_ARG_CONV_EXCL='*' python tools/jlfs_addtree.py build/boot.jlfs /edg30/gdb-4.7.LBL rootfs_overlay/usr/gdb-4.7.LBL`
     ，再 `jlfs_add.py ... /edg30/run_gdb_build.sh rootfs_overlay/usr/edg30/run_gdb_build.sh`。
     gdb 源码在仓库里已配置好，**不要在 Windows 上重跑 configure**（若必须重跑，在 Git Bash 用
     `sh ./configure --host=i386-unknown-bsd --target=i386-unknown-bsd --prefix=/usr`，并将生成
     文件 `jlfs_put` 回盘）。
   - 预计后续错误与处理：链接 `-ltermcap` 时客机没有 `libtermcap.a` → 编最小
     `tgetent/tgetstr/tgetnum/tgetflag/tgoto/tputs` 桩（放 `rootfs_overlay/usr/lib/libtermcap.a`
     或客机内 `ar`）或改 readline/gdb Makefile 去掉 termcap；gcc 2.3.3 与老代码的编译错误
     逐个按日志修（`build_iso.ps1` 注意保留 UTF-8 BOM）。验收：
     `/mnt/edg30/gdb-4.7.LBL/gdb/gdb` 存在且可执行；用 `test_ptrace` 或带 `-g` 小程序验证
     `break`/`run`/`bt`/`info registers`/`x`，确认能读 BSD45 ELF32（bfd ELF 目标已加）。
2. **P0：用 gdb（或继续断点打印）修 CLR 运行时崩溃**：针对 w94 的
   `AppDomain::Init`/`HndCreateHandle` 破坏 this/ESI、`_Leave__8CrstBaseFv` sig11 现场定位根因；
   修 `appdomain.cpp`/`ceemain.cpp`。改动流程：宿主改 `rootfs_overlay/usr/...` 或
   `/sscli` 文件 → 同步进 `tools/patch_sscli_hdrs.py`（幂等）→ `jlfs_put.py` 热补进盘（改盘前
   备份 `build/boot.jlfs`）→ 客机脚本 `TMPDIR=/mnt/tmp /bin/make -j6 ...` 重编重链。
3. **P1：原 S577 缺项（仍未完成）**
   - FJIT 静态编进运行时：`clr/src/fjit` 4 个 `.cpp` + `i386/x86fjitasm.s`（`makefile.fjit`、
     `fjit/`、`tools/prep_fjit_asm.py` 已在库），`CLRLoadSystemLibrary`/`GetProcAddress` 内建
     `mscorejt` → `getJit`；重链 `/tmp/cee_wks`（guest ld 最后定义胜出，顺序见
     `tools/gen_link_cee.py`）。
   - host 入口：`stubs/run_host.c` 已在库并进 `/tmp/cee_wks`；若需 clix 完整路线再补
     `PAL_RegisterLibraryW` 等桩。
   - `mscorlib.dll`：先桌面版 `/tmp/mscorlib.dll` 探路；正路用 `csc_wks` 编 `clr/src/bcl`
     （811 个 `.cs`，`clr/src/bcl/mscorlib.txt`，引用 `prebuilt/asmmeta/mscorlib.asmmeta`），
     可能需跳过/实现强名校验与 `clr/src/ilasm`。
   - EE 启动 + 运行期 PAL 缺口：线程、GC 堆（`VirtualAlloc`/`VirtualProtect` →
     `mmap`/`mprotect`）、`PAL_RegisterLibrary`（无 `.so`）、文件映射、信号/异常；
     `port_pal_bsd45.ps1` (13) 当前旁路 PAL 信号处理只保留内核 fault dump，先让无异常
     `Console.WriteLine` 跑通再恢复信号链路；确认 stdout 在串口日志 `build/vmNN.log` 可见。
4. **回归**：`TMPDIR=/mnt/tmp`、`make -j6`；最终 `test_csc.sh` 不得退化（`H_RC=0`/`O_RC=0`）。
5. **收尾**：清理 DBG/诊断打印（`vm_mmap.c`/`vm_fault.c`/`appdomain.cpp`/`ceemain.cpp`/
   `stubs/run_host.c` 等）、同步 `patch_sscli_hdrs.py`（幂等）、更新 §六新增 S577 完成行、
   备份可用盘（`build/boot_w77_ok.jlfs` 等）、推送 `origin main` + `alloc main`。

#### C. 关键坑与约束（恢复必读）

- 硬约束：所有客机编译在 BSD45 客机内完成；宿主只做内核/ISO/打盘/JLFS 注入/驱动 VM（VMware）。
- **客机 `/tmp` 是 64 KiB tmpfs**：所有编译/临时目录必须 `TMPDIR=/mnt/tmp`（`make ... TMPDIR=/mnt/tmp`
  或 `export TMPDIR=/mnt/tmp`），日志放 `/mnt/tmp` 或直接串口 stdout；否则 gcc/as 会报
  `parse error at end of input`/`I/O error` 或文件被截断到 65536 B。
- **JLFS 热补**：Git Bash 必须 `MSYS2_ARG_CONV_EXCL='*'`，否则 `/edg30/...` 被转成
  `C:/Program Files/Git/...`（会建出垃圾树）；`jlfs_put.py` 只改已有文件，`jlfs_add.py` 只加新文件
  不建目录，整树用 `tools/jlfs_addtree.py`（跳过断链 `kgdb_proto.h`/`remote-sl.h`）；改盘前备份
  `build/boot.jlfs`（含 `/tmp` 编译产物，是恢复关键）。
- **VMware/ISO**：`build_iso.ps1` 必须保留 UTF-8 BOM；ISO 上限 `kernel LBA 70000`（143,360,000 B），
  `$skipSub` 对 `usr` 跳过 `edg30`/`shared-source-cli-2.0-master`/`gdb-4.7.LBL`/`src`，所以 gdb 源码
  只进 JLFS 盘不进 ISO；VM 开着时 `build_iso.ps1` 报 ISO 被占用，先 `vmrun stop hard`。
- **串口脚本**：`!wait 3 / smpon / !wait 8 / smpuser 1 / !wait 1 / !shell / !wait 1 / sh /mnt/edg30/run_xxx.sh; echo VMNN_$(echo DONE)`；
  用 `tools/vm_pipe_run.py --pipe bsd45_vm_serial --log build/vmNN.log --script-file build/vmNN.txt --done VMNN_DONE --timeout 600 --wait-pipe-ms 120000`（后台起）再 `vmrun -T ws start ... nogui`。
- **客机 make**：已修 `.c.o` 后缀规则（模式 `%.o`/`%.c`）与空 recipe 规则（`.always.` 视为满足）；
  `-j6`、大量 GNU make 函数可用但不支持 `VPATH`/`eval`/归档成员语法。
- **gdb/bfd**：BSD45 可执行是 ELF32；bfd 的 `i386bsd_vec` 只是 a.out，所以 `bfd/config/i386-bsd.mt`
  已设 `SELECT_VECS='&elf_little_vec,&i386bsd_vec,&trad_core_vec'`、`TDEPFILES= i386bsd.o elf.o`、
  `BFD_MACHINES=cpu-i386.o`；`gdb/config/i386bsd.mt` 已去 `-DKERNELDEBUG`/`-lkvm`；
  `gdb/i386b-nat.c` 用 PT_GETREGS/PT_SETREGS（16 寄存器顺序 `eax ecx edx ebx esp ebp esi edi eip
  eflags cs ss ds es fs gs`，fs/gs 返回 0）；`gdb/tm-i386bsd.h` 等为符号链接目标，盘上已是实体文件。
- **ptrace**：读写是“从精确地址起的 4 字节小端字”（允许非对齐/跨页，不要按 4 字节对齐降位）；
  `PT_READ_I/D` 返回字本身、`PT_WRITE_I/D` 写整字，GDB 断点恢复需读整字改低字节再整字写回；
  普通请求要求 tracee `P_STOPPED` 否则 `-EBUSY`；`PT_CONTINUE` 的 `addr=1` 表示不改 eip；
  `kern_exec.c` 对 traced 进程 exec 完成后发 SIGTRAP 停止。
- **libc/工具链**：`build_bsdtools_guest.ps1` 的 libc 子集含 `wait.c`/`waitpid.c`（131 对象）；
  ucrt64 `ar` 吃 130+ 绝对路径会 0xC0000409 崩溃，已改为 `Push-Location $elfobj` 后传相对成员名；
  `libc.a` 重建后需重打 ISO 才生效。
- **仓库边界**：外部源码（SSCLI/4.4BSD-Lite2/reno-src）不入库，由用户下次提供；我方所有脚本/
  补丁/内核/libc/gdb/lex/make 改动与配置产物必须入库并推 `origin main` + `alloc main`（身份
  `deepseekv4flash`）。

#### D. 收尾约束（用户 2026-12-20 明确要求）

- **本文件与 `TASKDETAILS.md` 配合**：本文件只保留**未完成任务**的正文全文与细节；**已完成**
  任务一律写成一行 `- [Sxxx](TASKDETAILS.md#sxxx) — 摘要（日期）`（格式同 §六 `S572` 行），
  正文全文放 `TASKDETAILS.md` 的 `## Sxxx` 小节；每次更新本文件时同步更新 `TASKDETAILS.md`。
- **任务最终完成时全文只保留一个恢复任务入口**：S577 验收通过后，把 ★ S577 收成最终验收
  结论（唯一入口），正文细节按上面约定进 `TASKDETAILS.md`（`#s577`），不再保留多个
  `★ Sxxx` 入口或“进行中/唯一恢复入口”并存的写法。
- 触发时机：`hello.exe` 在客机打印 `Hello from BSD45 C#` 并退出 0、回归通过、收尾清理完成后，
  在最后一次提交里同步做这次文档收敛。
