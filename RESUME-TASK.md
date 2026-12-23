# BSD45 任务恢复文本（全项目唯一恢复入口）

> ## ★ 唯一恢复入口（2026-12-17 整理，2026-12-24 更新）
>
> 新机器只读本文件即可恢复。**当前未完成的任务只有文末 `### ★ S577` 一处入口**
> （在 BSD45 客机内运行 `hello.exe`（托管运行时）；验收：客机内打印
> `Hello from BSD45 C#` 并退出 0）。**硬约束：一定要用 BSD45 上的 gdb 调试 BSD45 上的 CLR
> 运行 `hello.exe`；执行任务时开启多核编译（host `windows make -j6` + guest `bsd45 make -j6`）。**
> 2026-12-24 已完成 [S578](TASKDETAILS.md#s578)：4.3-Reno `kdb` 移植为 BSD45 内核调试器
> （`bsd45/kernel/kdb/` + `kernel/arch/i386/kdb_machdep.c` + `tools/gen_kdb_syms.py`，
> 内嵌 1475 符号，QEMU 串口实测 `kdb` 进入/断点命中/寄存器/栈回溯/表达式/符号解析全通过），
> 现在内核态故障可直接用 `kdb` 定位，CLR 仍用客机 gdb-4.7 调试。
>
> 任务 2026-12-23 06:58 暂停在 S577-18：
> EDG C++ EH 状态每线程化已实现（`e92e6c56`），客机 `libedgrt.a` 已重编（36 成员含 `eh_tls.o`）；
> 客机 CLR 对象续编中（`utilcode` 54/54 已完成，`vm` 约 81/247）；`eh_fix.awk` v3 修掉 cfe 在
> 跨行声明中间插 `#line` 导致 `codeman.int.c` 漏删 `extern int __catch_clause_number;` 的问题
> （已在客机真实输出验证）。下一步：续编 `vm` 剩余对象 → `vm/i386` → FJIT/more/wave2 →
> 重链 → 运行验证（见 ★ S577 B.1）。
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
   - 本机另有 VMware Workstation 17.6.1（6 vCPU 路线，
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
   需要 ISO 时：`build_iso.ps1`（VM 开着会报被占用，先 `vmrun -T ws stop <vmx> hard`）。
   VMware 6 核客机走 `build\vmware\bsd45\bsd45.vmx`，数据盘 `build\boot.vmdk` → `build\boot.jlfs`
   （1.5 GiB）；启动/停止：`vmrun -T ws start <vmx> nogui` / `vmrun -T ws stop <vmx> hard`；
   起 VM 前删 `build\*.lck`、`build\vmware\bsd45\*.lck`。

4. **从哪继续（唯一未完成任务 ★ S577）**：其余均已完成（含 S576-23/24），一行一个见 §六；
   已封板项见 §五，不要重做。S577 已完成正文（S577-1..18）见 [`TASKDETAILS.md#s577`](TASKDETAILS.md#s577)，
   当前现场与未完成清单见文末 `★ S577`。新机器从零重建盘/ISO/客机环境：按
   `TASKDETAILS.md#s576` 的 I.3 节（放外部源码树→补丁→`build_kernel.ps1`/`build_iso.ps1`→
   `tools\mk_ksrc_jlfs.ps1` 打 1.5 GiB `build/boot.jlfs`），再注入 gdb 树
   （`MSYS2_ARG_CONV_EXCL='*' python tools/jlfs_addtree.py build/boot.jlfs /edg30/gdb-4.7.LBL rootfs_overlay/usr/gdb-4.7.LBL`）；
   客机内 `sh /mnt/edg30/run_w99.sh` 全量重建 `/mnt/tmp/runtime_wks`（`csc_wks`/`hello.exe` 另按
   `build_wave3.sh`/`link_csc.sh`/`test_csc.sh`），之后每次改 stub/CLR 用 `sh /mnt/edg30/relink_rt.sh`。

5. **提交约定（必须）**：每阶段同时推 `origin main` 与 `alloc main`；本机推送可用
   `GIT_SSH_COMMAND="ssh -o StrictHostKeyChecking=accept-new -p 443 -o HostName=ssh.github.com" git push ...`；
   提交身份 `deepseekv4flash`。

> 生成物 `bsd45/build/`、`bsd45/out/`、`bsd45/hdd/BSD45.JLFS`、`BSD45.FFS`、
> `*.iso`、`*.img`、`rootfs_overlay\usr\shared-source-cli-2.0-master`（175 MB）
> 均不入库，克隆后由脚本/素材重建；不要提交它们。

### 一、当前状态（2026-12-24 更新；S577 现场仍为 2026-12-23 暂停点）

- **今日已完成（2026-12-24）**：[S578](TASKDETAILS.md#s578) — 4.3-Reno `kdb` 移植为 BSD45 i386 内核调试器（唯一命名 `kdb`），符号表内嵌 1475 符号，QEMU 串口全功能验收通过，已重编内核/ISO；配套把 scratch/zcomp 窗口挪到 `0xFE400000`/`0xFE470000` 避开镜像末尾。
- **唯一未完成任务：★ S577（进行中，正文见文末）**：在 BSD45 客机内运行 `hello.exe`（托管运行时）。
  最近进展：今日完成 S577-12..17（正文见 `TASKDETAILS.md#s577`）——PAL 只读 `MapViewOfFile`
  改 `MAP_PRIVATE`（修 S577-10 `LayoutILOnly` `memcpy` SIGSEGV）、EDG C++ 静态构造 `rt_ctors.c`、
  `#pragma pack` 工具链修复（gcc `HANDLE_SYSV_PRAGMA` + EDG `USER_CONTROL_OF_STRUCT_PACKING`）、
  客机 `make -j6` 重建 247/247 CLR 对象、libc pthread TLS 每线程修复并重打 ISO 重启验证；
  `hello.exe` 推进到打开 `mscorlib`，停在 `___throw+0x571`（`pc 0x8820759`，`va 0x56e58959`，
  EDG C++ EH 全局状态被多线程踩踏，见 `#s577` S577-17）。**今日最后一段 S577-18（`e92e6c56`）**
  已完成 EH 状态每线程化的代码/脚本入库（`eh_tls.h/.c`、`eh_fix.awk`、`fix_eh_intc.sh` + 5 个
  makefile 后处理钩子）并在客机重编 `libedgrt.a`（36 成员含 `eh_tls.o`）；**尚未重编 CLR/FJIT/more/wave2
  对象、尚未重链/运行验证**，精确续做步骤见文末 ★ S577 B.1。
- **已完成任务**（正文全文均在 [`TASKDETAILS.md`](TASKDETAILS.md)，一行一个链接见 §六）：
  S577 已完成 S577-1..18（`#s577`：gdb-4.7/lex 入库、内核 `ptrace(2)`、gdb 客机构建与 `bt`、
  GAS helper cdecl 修正、内核 poll/select 按 TCB 唤醒修复、PAL 只读映射修复、静态构造 `rt_ctors.c`、
  `#pragma pack` 工具链修复、247/247 CLR 对象重建、pthread TLS 每线程修复、EDG EH 状态每线程化
  实现与 `libedgrt.a` 重编）、S576 客机内 CLR 全量链接与 C# 编译器链路（`#s576`）、S575 客机内
  SSCLI PAL 构建链（`#s575`）。
- 范围口径：客户机内编译内核、`mkfs.jlfs` 都已做；ISO 打包只在宿主侧做（`build_iso.ps1`；
  VMware 用数据盘 `build\boot.jlfs`，由 `build\boot.vmdk` 指向）。
  **硬约束：所有客机编译必须在 BSD45 客机内完成**（宿主只负责构建内核/ISO/打包 JLFS 盘与驱动 VM）。

### 二、下一步

只做文末 `### ★ S577` 列出的未完成项。内核调试已可用 [S578](TASKDETAILS.md#s578) 的 `kdb`
（monitor 输入 `kdb`，或 panic/断点自动进入；`:b`/`:d`/`:c`/`:s`/`$r`/`$c`/`?`），
但 CLR 调试必须用客机 gdb-4.7，编译必须 host/guest 双端 `make -j6`。当前正是 S577-18 做到一半：EH 每线程化的库/脚本已入库、
客机 `libedgrt.a` 已重编，直接按 ★ S577 B.1 的步骤续做——客机内逐文件删旧对象，用带
`fix_eh_intc.sh` 的新规则重编 CLR（`utilcode vm` 与 `vm/i386`）/FJIT/more/wave2 对象，然后
`sh /mnt/edg30/relink_rt.sh` 重链并运行 `/mnt/tmp/runtime_wks /mnt/tmp/hello.exe`，确认
`___throw+0x571` 崩溃消失并继续推进 CLR EE 启动（`mscorlib.dll`、FJIT、`_CorExeMain2`），
直到在 BSD45 客机内打印 `Hello from BSD45 C#` 并退出 0；随后回归、清理诊断打印、备份盘并按 §四 推送。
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

**近期（2026-12-15 ~ 2026-12-24）**

- [S578](TASKDETAILS.md#s578) — 4.3-Reno `kdb` 移植为 BSD45 i386 内核调试器（`kernel/kdb/` 9 文件 + `arch/i386/kdb_machdep.c` + `tools/gen_kdb_syms.py` 内嵌 1475 符号；scratch/zcomp 窗口挪到 `0xFE400000`/`0xFE470000`；QEMU 串口实测进入/断点命中/寄存器/栈回溯/表达式/符号解析全通过；2026-12-24）
- [S577](TASKDETAILS.md#s577) — S577 已完成 S577-1..18：gdb-4.7/lex 源码入库、内核 ptrace(2)、gdb 客机构建验证（`025017ba`）、GAS helper cdecl 修正（`33399095`）、内核 poll/select 按 TCB 唤醒修复（`fe687f2a`）、PAL 只读 `MapViewOfFile` 改 `MAP_PRIVATE`、EDG 静态构造 `rt_ctors.c`、`#pragma pack` 工具链修复（gcc `HANDLE_SYSV_PRAGMA` + EDG `USER_CONTROL_OF_STRUCT_PACKING` + ISO 快速打包）、247/247 CLR 对象重建与重链、libc pthread TLS 每线程修复、定位 `___throw`/EDG EH 全局态多线程崩溃、EDG EH 状态每线程化实现（`eh_tls.h/.c`、`eh_fix.awk`、`fix_eh_intc.sh`、5 个 makefile 后处理钩子；客机 `libedgrt.a` 重编为 36 成员含 `eh_tls.o`，`e92e6c56`；CLR/FJIT/more/wave2 对象重编与重链/运行验证待续；2026-12-20 ~ 2026-12-23；任务本身进行中，已完成正文见 `TASKDETAILS.md#s577`，未完成正文见文末 ★ S577）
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

- [S547–S544](TASKDETAILS.md#status) — gcc-2.3.3 抽取、cfront 3.0.3、i386 真 rootfs 安装、Windows P1 压测（2026-12-07 ~ 2026-12-11）
- [S543–S533](TASKDETAILS.md#status) — 四端口回归、amd64 长模式/用户态实跑、JLFS 双间接（2026-12-07 ~ 2026-12-11）
- [S532–S520](TASKDETAILS.md#status) — 四端口回归、JLFS 大镜像、统一 `make arch=` 入口、MIPS 启动（2026-12-07 ~ 2026-12-11）
- [S519–S506](TASKDETAILS.md#status) — 多架构解耦 P1–P3、端口收口、中性符号迁出（2026-12-07 ~ 2026-12-11）
- [历史归档全文](TASKDETAILS.md#archive) — S0 ~ S505、§0/§1–§7.31、附录 A 逐条记录（2026-11-14 ~ 2026-12-09）

---


### ★ S577（进行中 —— 唯一恢复任务，2026-12-20 新立，2026-12-23 更新）：在 BSD45 客机内运行 `hello.exe`（托管运行时）

**目标（验收判据）**：在 BSD45 客机（VMware，6 vCPU）里执行 `/mnt/tmp/hello.exe`
（或经 host 如 `/mnt/tmp/clix /mnt/tmp/hello.exe`），stdout 打印 `Hello from BSD45 C#`，
退出码 0；不依赖宿主代跑。

> 说明：`hello.exe` 是 **PE32/ECMA-335 托管程序集**（IL + 元数据，不是 BSD45 内核直接执行的
> ELF）；客机里原生运行的是 `csc_wks`/运行时 host 这些 ELF，托管程序集由 CLR EE 加载、
> FJIT 编译后执行。S576 已完成（见 §六 S576 行与 `TASKDETAILS.md#s576`）。
>
> 外部源码仓库（`shared-source-cli-2.0-master`、`4.4BSD-Lite2.tar.gz`、`reno-src-main.zip` 等）
> 由用户下次提供，不入库；我方的编译脚本、补丁、内核/libc/gdb/lex 源码与配置产物均入库。

#### A. 当前现场（2026-12-23 06:58 暂停点；2026-12-24 补充）

- **2026-12-24 补充**：[S578](TASKDETAILS.md#s578) 已完成 `kdb` 内核调试器（monitor 输入 `kdb` 进入，panic/断点自动进入，内嵌 1475 符号，`kdb_verify.py` 验收通过），内核态故障可直接用 `kdb` 定位；CLR 侧仍按硬约束用客机 gdb-4.7 调试，编译继续 host `make -j6` + guest `make -j6`。kdb 移植前主线最新现场：CLR 启动已推进到内核态 `SHMSetInfo` 崩溃（mmap/页缓存相关），恢复时先按 B.1 续做 S577-18，再用 kdb + 客机 gdb 排查该故障。
- **最新（2026-12-23 06:58）**：`eh_fix.awk` 升级到 v3，`fix_eh_intc.sh` 同步（本次提交）；
  v2 在 `codeman.cpp` 上漏删 `extern int __catch_clause_number;` 的根因与 v3 验证见下一条。
- **v3 awk 修复（2026-12-23）**：v2 逐行版在 `codeman.cpp` 上失败，根因是 cfe 在跨行声明的两段
  之间插了 `#line 28`：原始 `/mnt/tmp/y3.int.c` 第 6719-6723 行是
  `extern POPTIMIZEDTHREADGETTER GetThread; ... extern struct __T152642932` /
  `#line 28` / ` ... extern int ` / `#line 28` / `__catch_clause_number; extern struct ...`。
  v2 在追加行里第一次见到 `;` 就 flush，结果把 6719+6721 并成一行（行尾留下悬空 `extern int `），
  6723 行的 `__catch_clause_number;` 单独成行；gcc 展开 `eh_tls.h` 宏后报
  `parse error before '->'`（`codeman.int.c:3699`）。
  v3 的做法：每行（跳过 `#line`）原样累加到 `buf`，取 `buf` 最后一个语句分隔符（`;` `{` `}`）之后的文本 `t`；
  若 `t` 含 `extern` 且不含 `;` 就继续收下一行，否则 `flushbuf(buf)` 并清空。
  这样被 `#line` 隔开的跨行声明会完整拼回，`gsub` 能一次删掉；`#line` 在收集期间同样丢弃。
  验证：宿主合成样本通过；v3 已用 `jlfs_put.py` 写入 `build/boot.jlfs` 的 `/edg30/eh_fix.awk`
  （停 VM 后写，重启 VM 后客机 `grep -c 'no longer looks'` = 1）；对 codeman 原始输出
  `y3.int.c` 的副本跑 `fix_eh_intc.sh` 得 8501 行、行首 `__catch_clause_number` 0 条、
  行尾悬空 `extern` 0 条（`build/vm136_v3test.log`、`vm137_v3chk.log`、`vm138_v3tail.log`）。
  未及验证：用 v3 重编 `codeman.o`（下一步第一件事）。
- **对象续编进度与现场（2026-12-23 06:58 暂停）**：
  - 上次清点：`/mnt/tmp/clr/utilcode` 54/54 个 `.o` 已用新规则编出；`/mnt/tmp/clr/vm` 约 81/247，
    约 166 个待编；`/mnt/tmp/clr/vm/i386`、`/mnt/tmp/fjit`、`/mnt/tmp/more`、`/mnt/tmp/wave2`
    尚未重编（仍是旧对象，直接重链会因 4 个 EH 全局符号已从 `libedgrt.a` 删除而 undefined）。
    `vm` 中 `codeman.o` 因 v2 漏删 `__catch_clause_number` 编译失败（`build/snap_codeman_gcc.log`），
    其他个别残留（如 `fusionbind`/`fusionsink` 的 `.int.c`/`.fix`）用 v3 清掉重编即可。
  - 工作盘 `build/boot.jlfs` 已含 v3 `/edg30/eh_fix.awk`；VM 于 06:52 重启后仍在运行（串口 shell 正常），
    尚未重链，`/mnt/tmp/runtime_wks` 仍是旧版；客机 `/mnt/tmp` 留有调试样本 `y.int.c`、`y3.int.c`
    （原始 cfe 输出）、`y5.int.c`（v3 fix 后），不影响构建。
  - VM 启停：本次 `vm_boot.ps1` 在发送 `shell` 后异常退出（exit 1，未留日志），改用
    `vmrun -T ws start <vmx> nogui` + `python bsd45/tools/vm_pipe_run.py --shell --steps "echo OK"
    --done OK --log ...` 进入 `#` 正常；改盘前必须先 `vmrun -T ws stop <vmx> hard`。
  - 单文件调试脚本：`build/dbg_codeman{2,3}.txt`（cfe 生成 + 可选 fix），用
    `vm_pipe_run.py --script-file ...` 下发；日志 `build/vm127`~`vm138_*.log`。
- **已完成（S577-1..18）正文一律见 [`TASKDETAILS.md#s577`](TASKDETAILS.md#s577)**，本文件不再展开；
  概要：S577-1..6 完成 gdb-4.7/lex 入库、内核 `ptrace(2)`、gdb i386/bfd 配置、客机 make 修复、
  客机内编出并验证 gdb-4.7、GAS helper cdecl/栈平衡修正（`025017ba`、`33399095`）；S577-7..11
  完成内核/ISO 重建链验证、多线程 poll/select 唤醒死锁根因定位与按 TCB 修复（`fe687f2a`）、
  S577-10 崩溃现场记录；S577-12..17（今日，`86e75230`）完成 PAL 只读 `MapViewOfFile` 改
  `MAP_PRIVATE`（修 `LayoutILOnly` `memcpy` SIGSEGV）、EDG C++ 静态构造 `rt_ctors.c`、`#pragma pack`
  工具链修复（新 `cc1` + 客机重编 `cfe`，验证 `sizeof=5`）、客机 `make -j6` 重建 247/247 CLR 对象、
  主机 `BSD45_JOBS=8` 并行构建内核、libc pthread TLS 每线程修复并重打 ISO 重启验证；
  S577-18（今日最后一段，`e92e6c56`）实现 EDG C++ EH 状态每线程化（见 B.1 与 `#s577` S577-18），
  代码/脚本已入库、客机 `libedgrt.a` 已重编，但对象重编/重链/运行验证尚未做。
- **05:24 时点的验证现场（历史记录，最新现场见上面两条；工作盘 `build/boot.jlfs`；备份
  `build/boot_before_ehtls.jlfs`（05:05）、`build/boot_before_tlsfix.jlfs`、`build/boot_before_packfix.jlfs`）**：
  - 上次运行结果仍是 S577-16/17 的 `build/vm50_relink_tls.log`（旧 `runtime_wks`）：CLR 正常创建
    3 个线程（pid 43，tid 43/1688/1689），完成大量 `mmap_fault` 与 `mscorlib` 打开/映射，越过
    S577-10 的 `memcpy` 崩溃；随后停在 `user fault: pid 43 tid 43 sig 11 pc 0x8820759 va 0x56e58959`
    （`HOST_RUN_RC=139`）。`pc = ___throw + 0x571`（符号由宿主 nm 表 `build/runtime_wks_tls.nm`
    解析，二进制副本 `build/runtime_wks_tls.bin`）；`fault dump user esp bfbfedc4: 56e58955
    088f2c9c bfbfee00 088208bc 088cc42c ...`；`mmap_fault: no vma va=56e58000`。根因：EDG C++ EH
    运行时的 `__curr_eh_stack_entry`/`__eh_curr_region`/`__catch_clause_number`/
    `__caught_object_address` 是进程级全局变量，多线程 throw/catch 互相踩踏，
    `__curr_eh_stack_entry` 被写成代码字节 `0x56e58955`，沿其取值落在未映射的 `0x56e58959`
    → SIGSEGV。详见 `#s577` S577-17。
  - **S577-18 已做完的部分**：新文件 `rootfs_overlay/usr/edg30/{eh_tls.h,eh_tls.c,eh_fix.awk,
    fix_eh_intc.sh}` 与 `makefile.{rt,clr,fjit,more,wave2}` 的 `fix_eh_intc.sh` 钩子已入库
    （`e92e6c56`）并热补进客机 `/mnt/edg30`；客机已清空 `rt_out`/`libedgrt.a` 重跑
    `sh /mnt/edg30/build_rt.sh`，`rt_out` 有 35 个运行库对象与 `eh_tls.o`，
    `/usr/bin/ar t /mnt/edg30/libedgrt.a` 为 36 成员（末尾 `eh_tls.o`）。验证日志：
    `build/vm68_t2.log`（中间版 awk：`FX=0`/`T2_RC=0`，有 `assignment from incompatible pointer
    type` 警告）、`build/vm69_t3.log`（最终版：`FX=0`/`T3_RC=0` 无警告）、
    `build/vm70_rt_rebuild4.log`（`RT_BUILD_START`，宿主采集被暂停截断但客机已跑完），状态核对
    `build/vm71_status.log`~`build/vm75_status5.log`。
  - **尚未做**：`/mnt/tmp/clr`（247 个 `utilcode`/`vm` + `vm/i386`）、`/mnt/tmp/fjit`、
    `/mnt/tmp/more`、`/mnt/tmp/wave2` 里的旧对象仍是旧 cfe 产物（还引用已从 `vars.o` 删除的 4 个
    全局符号），尚未用带 `fix_eh_intc.sh` 的新规则重编；`/mnt/tmp/runtime_wks` 仍为旧版，未重链、
    未重跑 `hello.exe`。客机 `/usr/lib/libc.a` 为 TLS 修复版（219,672 B，133 成员）；ISO
    `out/BSD45-ELF-x86.iso` 143,671,296 B；VM 仍在运行。精确续做命令见 B.1。
- **gdb 现状**：客机 gdb-4.7（`/mnt/edg30/gdb-4.7.LBL/gdb/gdb`）可用 `file`/断点/`bt`/符号解析
  （gdb 4.7 无 `set pagination off`，用 `set height 0`；`Makefile` 已从 `Makefile.in` 补全后在客机重编）。
  宿主侧也可用 `/c/msys64/mingw32/bin/nm.exe -n` 对提取的 `runtime_wks` 生成符号表解析地址。
- **工作盘/日志**：`build/boot.jlfs`（1.5 GiB；盘上 `/mnt/edg30` 已是热补后的脚本/makefile 与
  36 成员新 `libedgrt.a`，但 `/mnt/tmp/clr`、`/mnt/tmp/fjit`、`/mnt/tmp/more`、`/mnt/tmp/wave2`
  与 `/mnt/tmp/runtime_wks` 仍是 S577-16/17 旧版）；`build/runtime_wks_tls.bin/.nm` 是旧
  `runtime_wks` 提取副本与符号表（重链后按需重取）；日志 `build/vm50_relink_tls.log`、
  `build/vm68_t2.log`、`build/vm69_t3.log`、`build/vm70_rt_rebuild4.log`、
  `build/vm71_status.log`~`build/vm75_status5.log`（另有 `build/vm41_clr_rebuild.log`、
  `build/vm47_boot.log`、`build/host_kernel_j8.log`、`build/host_libc_*.log`、
  `build/host_iso_tlsfix.log`）；`build/` 不入库，新机器按 §〇.4 重建。

#### B. 唯一未完成清单（按顺序做）

1. **P0（进行中）：EDG C++ 异常运行时（EH）状态每线程存储 —— 修 `___throw+0x571` SIGSEGV**
   - 根因（S577-17）：4 个进程级全局变量 `__curr_eh_stack_entry`、`__eh_curr_region`、
     `__catch_clause_number`、`__caught_object_address`（声明 `lib_src/eh.h`（`EXTERN`）、定义
     `lib_src/vars.c`（`#define EXTERN` 为空 + `VAR_INITIALIZERS 1`）、读写
     `lib_src/throw.c`/`vec_newdel.c`/`eh_util.c`，cfe `src/lower_eh.c` 生成直接符号读写）；
     多线程 throw/catch 互相踩踏，`__curr_eh_stack_entry` 被写成代码字节 `0x56e58955`。
   - **已实现（S577-18，`e92e6c56`，不改 cfe / `lower_eh.c`）**：cfe 产出 `.int.c` 后由
     `rootfs_overlay/usr/edg30/fix_eh_intc.sh`（调 `eh_fix.awk` v3）就地改写：逐行流式处理，
     把 cfe 跨行换行的声明原样拼接（连夹在中间的 `#line` 行一起丢掉）直到语句完整，
     删 4 个 `extern` 声明与 `vars.c` 的 4 个初始化定义，
     文件头插 `#include "/mnt/edg30/eh_tls.h"` 与每文件宏
     `#define __curr_eh_stack_entry (*(<该文件声明类型> *)__edg_eh_stack_slot())`（各翻译单元 EH
     栈结构体类型名不同）；`eh_tls.h` 用宏把另 3 个名字映射到 `__edg_eh_state()->field`；
     `eh_tls.c`（普通 C，gcc 直接编译）用 `pthread_key_create`+`getspecific`/`setspecific` 给每线程
     懒分配 `calloc` 清零的 `struct __edg_eh_tls_state { unsigned short region; int
     catch_clause_number; void *caught_object_address; void *stack_entry; }`，导出
     `__edg_eh_state()`/`__edg_eh_stack_slot()`；`makefile.rt` 编译 `eh_tls.o` 并在
     `%.int.c -> %.o` 前跑 `fix_eh_intc.sh`；`makefile.{clr,fjit,more,wave2}` 在 cfe 后、gcc 前插
     `/bin/sh /mnt/edg30/fix_eh_intc.sh $$t`。客机内已热补并重编 `libedgrt.a`（36 成员含
     `eh_tls.o`，见 A 现场）；**还差对象重编（已续编一部分，见 A 现场与下面步骤）、重链、运行验证**。
   - **接下来按顺序做（客机内，VM 还开着；命令用 `build/vm_cmd.py ... --marker ...` 或
     `tools/vm_pipe_run.py` 下发，日志带显式 marker）**：
     1) 续编状态与清旧对象：`utilcode` 54/54、`vm` 约 81/247 已用新规则编好，**不要删它们**；
        先把失败/残留的 CLR 半成品清掉（至少 `/mnt/tmp/clr/vm/codeman.o`、
        `codeman.int.c`、`codeman.o.gcc.log`，以及 `fusionbind`/`fusionsink` 的 `.int.c`/`.fix`/`.o`
        等，按 `*.gcc.log` 逐个看），再续跑 `makefile.clr DIRS="utilcode vm"`。
        `vm/i386`、`fjit`、`more`、`wave2` 里的还是旧 cfe 产物，重编前整树删旧 `.o`（JLFS mtime=0，
        make 不会因源/规则变化重编；必须逐文件删，单条 `rm` 展开超 4096 B 会静默失败）：
        `for f in /mnt/tmp/clr/*/*/*.o /mnt/tmp/fjit/*/*.o /mnt/tmp/more/*/*.o /mnt/tmp/more/*/*/*.o /mnt/tmp/more/*/*/*/*.o /mnt/tmp/more/*/*/*/*/*.o /mnt/tmp/wave2/*/*.o /mnt/tmp/wave2/*/*/*.o /mnt/tmp/wave2/*/*/*/*.o; do rm -f "$f"; done`
        （`/mnt/tmp/clr/*/*/*.o` 是 `vm/i386`；保留 `utilcode`/`vm` 已编好的 `.o`，
        保留 `/mnt/sscli/pal-c89/unix/librotor_pal.a`、`/mnt/edg30/libedgrt.a` 与 asm 源文件；
        客机 `ls` 不支持 `-l`）。
     2) 重编四类对象（`cd /mnt/edg30`，全部 `TMPDIR=/mnt/tmp /bin/make -j6 -k -f <makefile>`，
        源码树 `/mnt/sscli`、产物在 `/mnt/tmp/{clr,fjit,more,wave2}`）：
        `makefile.clr DIRS="utilcode vm"`（续编 `vm` 余下约 166 个，之后 `vm` 共 247 个 `.o`，
        期望 `CLR objects: 247`、退出 0）；`makefile.clr DIRS="vm/i386"`（i386 对象）；
        `makefile.fjit`；`makefile.more`；`makefile.wave2`；
        每个 make 后检查其 RC（`make -k` 收集全部失败后再逐个修，关注 `*.clr.log`/`*.gcc.log`
        里的 `fix_eh_intc.sh` 报错与 gcc 的 `incompatible pointer type` 警告）。
     3) `sh /mnt/edg30/relink_rt.sh`：重编 `extra_stubs.o`/`run_host.o`/`rt_ctors.o` → `link_cee.sh`
        重建 `/mnt/tmp/cee_partial.o` → 最终链 `/mnt/tmp/runtime_wks` → 自动跑 `hello.exe`；期望
        `STUB_CC_RC=0`/`HOST_CC_RC=0`/`CTOR_CC_RC=0`/`HOST_LINK_RC=0`。若链接报
        `undefined symbol __curr_eh_stack_entry` / `__eh_curr_region` / `__catch_clause_number` /
        `__caught_object_address`，说明还有旧对象没清干净：把对应 `.o` 或 `cee_partial.o` 取到宿主用
        `/c/msys64/mingw32/bin/nm.exe` 查哪个 `ldpart_XX.o` 成员引用它，回 1) 重删重编。
     4) 运行验证：看 `HOST_RUN_RC` 与 fault dump。若 `___throw+0x571 va=0x56e58959` 消失，EH 踩踏
        已修，继续按 P1 推进；若出新崩溃：`MSYS2_ARG_CONV_EXCL='*' python tools/jlfs_get.py
        build/boot.jlfs /mnt/tmp/runtime_wks build/runtime_wks_eh.bin` + `nm.exe -n` 解析 pc，
        必要时用客机 gdb-4.7（`file`/`break *addr`/`run`/`bt`/`info registers`）；若仍是原崩溃，
        用 gdb 断 `___throw`，查 `nm` 上 `__edg_eh_state`/`__edg_eh_stack_slot` 是否链入、
        `eh_tls.o` 是否在最终链接里。
     5) 通过后备份工作盘 `build/boot_before_ehok.jlfs`（或类似名），再继续 P1/回归收尾；
        改盘前先备份 `build/boot.jlfs`。
   - 可选：`__edg_eh_key` 首次 `pthread_key_create` 有多线程竞争（最坏多建一个 key、泄漏一块，
     不影响正确性），需要严谨可加锁；若后续还有别的进程级共享状态被多线程踩踏（EDG RTTI/
     terminate handler、PAL 全局、`errno` 等），同法改每线程或启动早期只读一次。
   - 修好后继续推进 CLR EE 启动：`mscorlib.dll` 加载（已在推进）→ `BindToSystem` → FJIT →
     `_CorExeMain2` → 运行期 PAL/GC 路径（见 P1 与 `#s577`）。
2. **P1：剩余缺项（仍未完成）**
   - EE 启动 + 运行期 PAL 缺口：线程/事件/管道（`select`+`fd_poll` 已支撑）、GC 堆
     （`VirtualAlloc`/`VirtualProtect` → `mmap`/`mprotect`）、`PAL_RegisterLibrary`、文件映射
     （只读视图已改 `MAP_PRIVATE`，写视图/可执行视图待实测）、信号/异常链路；
     `port_pal_bsd45.ps1` (13) 旁路 PAL 信号处理只保留内核 fault dump，先让无异常
     `Console.WriteLine` 跑通。
   - `mscorlib.dll`：CLR 已在打开/映射 `mscorlib`（继续确认其来源与版本）；正路用 `csc_wks`
     编 `clr/src/bcl`（811 个 `.cs`，`clr/src/bcl/mscorlib.txt`，引用
     `prebuilt/asmmeta/mscorlib.asmmeta`），可能需跳过/实现强名校验与 `clr/src/ilasm`。
     确认 stdout 在串口日志可见。
   - FJIT 路径验证（`fjit/*.o` 已进 `runtime_wks` 最终链接）；`CLRLoadSystemLibrary`/`GetProcAddress`
     内建 `mscorejt` → `getJit`；host 入口 `run_host.c` 已进最终链接，若需 `clix` 完整路线再补桩。
3. **回归与收尾**：`test_csc.sh` 不得退化（`H_RC=0`/`O_RC=0`）；把 §六 的 S577 行收成最终验收结论、
   正文细节进 `TASKDETAILS.md#s577`，`RESUME-TASK.md` 只保留唯一入口 `★ S577`（不再并存
   “进行中/已完成”两处入口）；清理 DBG/诊断打印（`kern_syscall.c` `DBG PIPEOPEN`/`DBG PIPEWR`、
   `vfs_pipe.c` `DBG POLLBLK`/`DBG POLLWAKE`、`thread_life.c` `DBG KBLK`、`vm_mmap.c`/`vm_fault.c`、
   `run_host.c` 等）、同步 `patch_sscli_hdrs.py`（幂等）、备份可用盘、推送 `origin main` + `alloc main`。
4. **（可选）修 ptrace 返回值歧义**（`#s577` S577-9）：内核读请求失败用 `-(4096+errno)` 编码 +
   `libc/src/libc_sys.c` 的 `ptrace()` 相应识别 + 重编 `libc.a` 并重链接 gdb。当前 gdb `bt` 可用，
   此项仅作清理，不阻塞主线。

#### C. 关键坑与约束（恢复必读）

- 硬约束：所有客机编译在 BSD45 客机内完成；宿主只做内核/ISO/打盘/JLFS 注入/驱动 VM（VMware）；
  缺依赖/源码先问用户，不自行从网上下载（已有外部源码：桌面 `4.4BSD-Lite2.tar.gz`、
  `shared-source-cli-2.0-master` 等）。
- **并行构建**：宿主 PowerShell 先 `$env:BSD45_JOBS='8'` 再跑 `build_kernel.ps1`/`build_sh.ps1`/
  `build_bsdtools_guest.ps1`/`build_iso.ps1`（今天实测主机内核 38.7 s、ISO 24.5 s）；客机统一
  `TMPDIR=/mnt/tmp /bin/make -j6 -k ...`（6 vCPU）。客机仓库路径 `/mnt/edg30`、CLR 对象 `/mnt/tmp/clr`。
- **BSD45 是多线程多进程内核，真正 TCB 是线程（`struct kthread`）**：`kthread_block_tcb()` 对
  多线程进程只挂起当前 TCB、进程 `uk_state` 保持 `P_RUN`（仅单线程进程才置 `P_BLOCKED`）；
  阻塞/唤醒的等待状态必须存在 TCB（`t_pipeidx`/`t_piperw`、每线程 regs：主线程 `proc->uk_regs`、
  其余 `t->t_regs`），按 TCB 唤醒，不能 `proc_wake()` 整进程（会唤醒所有阻塞兄弟线程）。
  `select`/`poll` 走内核 syscall 470 `fd_poll`（`vfs_pipe.c` `pipe_poll`/`pipe_wake_pollers_locked`）。
- **libc pthread TLS 已改每线程**（S577-16，`libc/src/pthread.c`）：`key_value[NTHREADS+1]`
  按线程行存，主线程用额外行 `NTHREADS`，`pthread_exit` 对当前线程行跑 key 析构器。
  改 libc 后必须重建 `libc.a`（`build_sh.ps1 -Target test` + `build_bsdtools_guest.ps1 -Tool libc`，
  产物 `rootfs_overlay/usr/lib/libc.a`）→ **重打 ISO**（libc.a 在 ISO rootfs，不在 JLFS 数据盘）→
  重启 VM 才生效。
- **客机 `execve` 参数上限 4096 B**：一次 `rm -f` 展开 247 个 `.o`（4553 B）会静默失败，`make`
  于是误判对象齐全直接返回。删大批文件用 shell 循环 `for f in ...; do rm -f "$f"; done`；
  其它长参数命令同样注意。
- **客机 `/tmp` 是 64 KiB tmpfs**：所有编译/临时目录必须 `TMPDIR=/mnt/tmp`（`make ... TMPDIR=/mnt/tmp`
  或 `export TMPDIR=/mnt/tmp`），日志放 `/mnt/tmp` 或直接串口 stdout；否则 gcc/as 会报
  `parse error at end of input`/`I/O error` 或文件被截断到 65536 B。
- **串口命令**：`tools/vm_cmd.py --log build/vmNN.log --cmd '...' --marker XXX --timeout 900
  --pace 0.05`（逐字节慢发 + 等显式 marker，串口 RX FIFO 只有 16 B，快发会截断命令）；
  串口刷屏大量 `DBG PIPEWR`/`DBG POLL*`/`mmap_fault`/`DBG KBLK`，查看时 `grep -a -v` 过滤。
  开机用 `tools/vm_pipe_run.py --pipe bsd45_vm_serial --log build/vmNN.log --script-file build/vmNN.txt`
  （`!wait 3 / smpon / !wait 8 / smpuser 1 / !wait 1 / !shell / !wait 1 / ...`，后台起）再
  `vmrun -T ws start <vmx> nogui`；收尾 `vmrun -T ws stop <vmx> hard`。
- **JLFS 热补**：Git Bash 必须 `MSYS2_ARG_CONV_EXCL='*'`，否则 `/edg30/...` 被转成
  `C:/Program Files/Git/...`（会建出垃圾树）；`jlfs_put.py` 只改已有文件，`jlfs_add.py` 只加新文件
  不建目录，整树用 `tools/jlfs_addtree.py`（跳过断链 `kgdb_proto.h`/`remote-sl.h`）；读回/校验用
  `tools/jlfs_get.py`；改盘前备份 `build/boot.jlfs`（含 `/tmp` 编译产物，是恢复关键；已有备份
  `boot_before_ehtls.jlfs`/`boot_before_tlsfix.jlfs`/`boot_before_packfix.jlfs`）。
- **VMware/ISO**：`build_iso.ps1` 必须保留 UTF-8 BOM；ISO 上限 `kernel LBA 70000`（143,360,000 B），
  `$skipSub` 对 `usr` 跳过 `edg30`/`shared-source-cli-2.0-master`/`gdb-4.7.LBL`/`src`，所以 gdb 源码
  只进 JLFS 盘不进 ISO；VM 开着时 `build_iso.ps1` 报 ISO 被占用，先 `vmrun stop hard`；起 VM 前删
  `build/*.lck`、`build/vmware/bsd45/*.lck`。`hdd/make_rootfs_jlfs.sh` 设 `BSD45_PYTHON` 时走
  `hdd/mkjlfs.py` 快速路径（Qoder 实测约 85 s；PowerShell 先 `$env:BSD45_PYTHON='<python.exe>'`）；
  `build_iso.ps1` 走 `make_rootfs_jlfs.ps1` 本机约 25 s。
- **EDG/gcc 工具链（S577-14 起）**：gcc 2.3.3 的 `tm.h`/`config/i386bsd.h` 已 `#define
  HANDLE_SYSV_PRAGMA 1`（`rootfs_overlay/usr/bin/cc1` 为新版，`build_gcc233.ps1` 重编，libc 子集含
  `bcmp.c`）；EDG 的 `build_edg.sh`/`src/makefile.edg` CFLAGS 已加
  `-DUSER_CONTROL_OF_STRUCT_PACKING=1`（`pshpack1.h` 才会输出 `#pragma pack(n)`）；客机内改 EDG 后
  重编 `cfe` 用 `sh /mnt/edg30/build_edg.sh`，运行库用 `sh /mnt/edg30/build_rt.sh`，CLR 对象用
  `makefile.clr`，最后 `sh /mnt/edg30/relink_rt.sh`。`lib_src`/`src` 改动需同步进 `rootfs_overlay`
  （`/sscli` 是盘上共享源码，不入库）。
- **EDG EH 每线程化（S577-18 起）**：cfe 产出的每个 `.int.c` 在给 gcc 前必须先跑
  `/bin/sh /mnt/edg30/fix_eh_intc.sh <file.int.c>`（`makefile.rt/.clr/.fjit/.more/.wave2` 已内建；
  若新增/手工跑 cfe 编译路径，别忘了这一步，否则会重新引入 4 个全局 EH 符号）。`eh_tls.c` 由 gcc
  直接编译进 `libedgrt.a`，不走 cfe；`fix_eh_intc.sh` 依赖盘上 `/mnt/edg30/eh_fix.awk` 与
  `/usr/bin/awk`（已移植）。改了 `eh_tls.*`/`eh_fix.awk`/`fix_eh_intc.sh` 后，所有 cfe 产出的对象
  （CLR/FJIT/more/wave2）都要按 B.1 步骤删旧重编，只重链不够。
- **客机命令小坑**：`/bin/ls` 不支持 `-l` 等选项（`ls -l` 报 `ls: -l: No such file or directory`），
  `wc -l` 同样不可用，查看状态用无选项 `ls` 或 `/usr/bin/ar t`；`ar` 不在 PATH，要用 `/usr/bin/ar`；
  观察 `/mnt/edg30/libedgrt.a` 成员用 `/usr/bin/ar t`。
- **客机 make**：已修 `.c.o` 后缀规则（模式 `%.o`/`%.c`）与空 recipe 规则（`.always.` 视为满足）；
  `-j6`、大量 GNU make 函数可用但不支持 `VPATH`/`eval`/归档成员语法。
- **gdb/bfd/ptrace**：客机 gdb-4.7 在 `/mnt/edg30/gdb-4.7.LBL/gdb/gdb`，`Makefile` 已从 `Makefile.in`
  补全并在客机重编；可用 `file`/`break *addr`/`run`/`bt`/`info functions`，无 `set pagination off`
  （用 `set height 0`）。BSD45 可执行是 ELF32；bfd 的 `i386bsd_vec` 只是 a.out，所以
  `bfd/config/i386-bsd.mt` 已设 `SELECT_VECS='&elf_little_vec,&i386bsd_vec,&trad_core_vec'` 等；
  `gdb/i386b-nat.c` 用 `PT_GETREGS`/`PT_SETREGS`（16 寄存器顺序 `eax ecx edx ebx esp ebp esi edi eip
  eflags cs ss ds es fs gs`）；ptrace 读写是“从精确地址起的 4 字节小端字”（允许非对齐/跨页）；
  `PT_READ_I/D` 返回字本身、`PT_WRITE_I/D` 写整字；普通请求要求 tracee `P_STOPPED` 否则 `-EBUSY`；
  `PT_CONTINUE` 的 `addr=1` 表示不改 eip；**libc `ptrace()` 把返回值 `[-4095,-1]` 当 `-errno`，
  读到合法字 `0xffffffff` 会误判 `EPERM`**（见 S577-9，暂未修，遇到 `Cannot access memory` 时注意）。
  宿主侧快速定位可用 `jlfs_get.py` 抽 `/mnt/tmp/runtime_wks` 后 `/c/msys64/mingw32/bin/nm.exe -n`。
- **libc/工具链**：`build_bsdtools_guest.ps1` 的 libc 子集含 `wait.c`/`waitpid.c`（133 成员）；
  ucrt64 `ar` 吃 130+ 绝对路径会 0xC0000409 崩溃，已改为 `Push-Location $elfobj` 后传相对成员名。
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
