# BSD45 任务恢复文本（全项目唯一恢复入口）

> ## ★ 唯一恢复入口（2026-12-17 整理，2026-12-21 更新）
>
> 新机器只读本文件即可恢复。**当前未完成的任务只有文末 `### ★ S577` 一处入口**
> （在 BSD45 客机内运行 `hello.exe`（托管运行时）；验收：客机内打印
> `Hello from BSD45 C#` 并退出 0）。任务 2026-12-21 暂停在 CLR PE 映像转换崩溃（见 ★ S577）。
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
   已封板项见 §五，不要重做。S577 已完成正文（S577-1..11）见 [`TASKDETAILS.md#s577`](TASKDETAILS.md#s577)，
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

### 一、当前状态（2026-12-21，暂停点）

- **唯一未完成任务：★ S577（进行中，正文见文末）**：在 BSD45 客机内运行 `hello.exe`（托管运行时）。
  最近进展：多线程 poll/select 唤醒丢失根因已修（按 TCB 保存/唤醒等待者，`fe687f2a`），
  线程创建/恢复已通；当前停在 CLR `ConvertedImageLayout` 内 `memcpy` SIGSEGV（`va=0x4b47dffc`，
  见 `TASKDETAILS.md#s577` S577-10）。
- **已完成任务**（正文全文均在 [`TASKDETAILS.md`](TASKDETAILS.md)，一行一个链接见 §六）：
  S577 已完成 S577-1..11（`#s577`：gdb-4.7/lex 入库、内核 `ptrace(2)`、gdb 客机构建验证、
  GAS helper cdecl 修正、内核 poll/select 与按 TCB 唤醒修复、当前崩溃现场），S576 客机内 CLR
  全量链接与 C# 编译器链路（`#s576`）、S575 客机内 SSCLI PAL 构建链（`#s575`）。
- 范围口径：客户机内编译内核、`mkfs.jlfs` 都已做；ISO 打包只在宿主侧做（`build_iso.ps1`；
  VMware 用数据盘 `build\boot.jlfs`，由 `build\boot.vmdk` 指向）。
  **硬约束：所有客机编译必须在 BSD45 客机内完成**（宿主只负责构建内核/ISO/打包 JLFS 盘与驱动 VM）。

### 二、下一步

只做文末 `### ★ S577` 列出的未完成项：先查 `ConvertedImageLayout`/`PEDecoder::LayoutILOnly` 处
`memcpy` 访问未映射地址 `0x4b47dffc` 的崩溃（PE 视图大小 / PE 头 / section 拷贝范围，见 S577-10），
修复后继续推进 CLR EE 启动（GC 堆、FJIT、`_CorExeMain2`），直到 `/mnt/tmp/hello.exe` 在 BSD45 客机内
打印 `Hello from BSD45 C#` 并退出 0；随后回归、清理诊断打印、备份盘并按 §四 推送。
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

**近期（2026-12-15 ~ 2026-12-21）**

- [S577](TASKDETAILS.md#s577) — S577 已完成 S577-1..11：gdb-4.7/lex 源码入库、内核 ptrace(2)、gdb 客机构建与验证（`025017ba`）、GAS helper cdecl 修正（`33399095`）、内核 poll/select 与按 TCB 唤醒多线程等待者修复并验证线程创建/恢复、定位当前 CLR `ConvertedImageLayout` memcpy SIGSEGV（`fe687f2a`，2026-12-21；任务本身进行中，已完成正文见 `TASKDETAILS.md#s577`，未完成正文见文末 ★ S577）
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


### ★ S577（进行中 —— 唯一恢复任务，2026-12-20 新立，2026-12-21 更新）：在 BSD45 客机内运行 `hello.exe`（托管运行时）

**目标（验收判据）**：在 BSD45 客机（VMware，6 vCPU）里执行 `/mnt/tmp/hello.exe`
（或经 host 如 `/mnt/tmp/clix /mnt/tmp/hello.exe`），stdout 打印 `Hello from BSD45 C#`，
退出码 0；不依赖宿主代跑。

> 说明：`hello.exe` 是 **PE32/ECMA-335 托管程序集**（IL + 元数据，不是 BSD45 内核直接执行的
> ELF）；客机里原生运行的是 `csc_wks`/运行时 host 这些 ELF，托管程序集由 CLR EE 加载、
> FJIT 编译后执行。S576 已完成（见 §六 S576 行与 `TASKDETAILS.md#s576`）。
>
> 外部源码仓库（`shared-source-cli-2.0-master`、`4.4BSD-Lite2.tar.gz`、`reno-src-main.zip` 等）
> 由用户下次提供，不入库；我方的编译脚本、补丁、内核/libc/gdb/lex 源码与配置产物均入库。

#### A. 当前现场（2026-12-21 暂停点）

- **已完成（S577-1..11）正文一律见 [`TASKDETAILS.md#s577`](TASKDETAILS.md#s577)**，本文件不再展开；
  概要：S577-1..6 完成 gdb-4.7/lex 入库、内核 `ptrace(2)`、gdb i386/bfd 配置、客机 make 修复、
  客机内编出并验证 gdb-4.7、GAS helper cdecl/栈平衡修正（`025017ba`、`33399095`）；S577-7..11
  完成内核/ISO 重建链验证、多线程 poll/select 唤醒死锁根因定位与按 TCB 修复（`fe687f2a`）、
  gdb ptrace 返回值歧义定位（未修）、当前崩溃现场记录（详见下）。
- **当前验证现场（`build/vm239_tcbwake.log`，工作盘 `build/boot.jlfs`，内核 `fe687f2a`）**：
  - `sh /mnt/edg30/relink_rt.sh` 重编 `extra_stubs.o`/`run_host.o` 成功，`cee_partial.o` 更新，
    最终链接 `/mnt/tmp/runtime_wks` 成功（`link_cee.sh` 末尾 `cee_wks` 的 `_getJit` 失败属预期）。
  - 运行 `/mnt/tmp/runtime_wks /mnt/tmp/hello.exe`：`DBG PIPEOPEN tid=5/1080/1081`、
    `DBG PIPEWR`→`DBG POLLWAKE` 全部命中（`pidx=0→tid=5`、`pidx=1→tid=1080`、`pidx=2→tid=1081`），
    线程创建、自挂起与 `ResumeThread` 恢复通过；主线程推进到 CLR PE 映像加载。
  - **新崩溃**：`user fault: pid 5 tid 5 sig 11 pc 884abd4 va 4b47dffc`；
    `pc=_memcpy+0xcc`，调用链 `_memcpy ← _LayoutILOnly__9PEDecoderCFPvi ← ___ct__20ConvertedImageLayoutFP13PEImageLayout`
    （`clr/src/vm/peimagelayout.cpp:171`，`CLRMapViewOfFile` 视图 `0x4b0c0000`，VMA `4b0c0000+11000`）；
    `va 4b47dffc` 未映射（PTE 不存在），用户栈上有 `4b0d1178`/`4b0d11f0`（刚过视图末尾 `4b0d1000`）
    与 `4b53b000`/`4b53d000`（疑似源 PE 视图）。详见 `#s577` S577-10。
- **gdb 现状**：客机 gdb 能启动、`file`/`break *addr`/`run` 命中并读寄存器；`bt` 读栈内存会因
  `ptrace` 返回值歧义报 `Operation not permitted`（详见 `#s577` S577-9；修法未实施，非必须）。
- **工作盘/日志**：`build/boot.jlfs`（1.5 GiB，未在本次改盘，仍含更新后的 `/mnt/tmp/runtime_wks`
  与 `hello.exe`）；`build/runtime_wks_now.bin`/`runtime_wks_now.nm` 是盘上 `runtime_wks` 的提取副本
  与符号表；`build/vm239_tcbwake.log` 为本轮验证日志；`build/` 不入库，新机器按 §〇.4 重建。

#### B. 唯一未完成清单（按顺序做）

1. **P0：修当前 CLR 崩溃（`ConvertedImageLayout` → `PEDecoder::LayoutILOnly` 的 `memcpy` SIGSEGV）**
   - 先核对 `ConvertedImageLayout` 构造（`clr/src/vm/peimagelayout.cpp:138-174`）：`source->GetVirtualSize()`
     得到的映射大小（`0x11000`）与 PE 头 `SizeOfImage`/section 表（`VirtualAddress`、`SizeOfRawData`、
     `PointerToRawData`）是否一致；`LayoutILOnly`（`clr/src/utilcode/pedecoder.cpp:1531`）里每次
     `memcpy(base+rva, this+ptr, size)` 的目标/源范围。
   - 检查 `va 4b47dffc = 4b0c0000 + 0x3bdffc` 来自哪个入参（目标越界还是源越界）、`4b0d1178/4b0d11f0`
     与 `4b53b000/4b53d000` 指向什么；核对 `mmap` 固定匿名 VMA 的 update/commit 路径
     （`kernel/vm/vm_mmap.c`，`mmap: fixed anon start=4b0c0000 len=11000`）与 `mprotect` 语义，
     以及先前 GC 堆/线程运行是否写坏 PE 数据。
   - 定位手段：客机 gdb 断 `_LayoutILOnly__9PEDecoderCFPvi`/`_memcpy` 入口打印寄存器/参数
     （避免读非法字触发 ptrace 歧义）；必要时加内核 `vm_fault`/用户态诊断打印；改动走
     `rootfs_overlay` 或盘上 `/sscli` 源码 → `jlfs_put.py` 热补（改盘前备份 `build/boot.jlfs`）→
     客机 `sh /mnt/edg30/relink_rt.sh`（或 `makefile.*` 增量 + `link_cee.sh` + 最终链接）。
   - 修好后继续推进 CLR EE 启动：`GCHeap::Initialize`/`FinalizerThreadCreate` 之后还有
     `AppDomain`、`mscorlib.dll` 加载、FJIT、`_CorExeMain2` 等路径（见 P1 与 `#s577`）。
2. **P1：剩余缺项（仍未完成）**
   - EE 启动 + 运行期 PAL 缺口：线程（PAL 线程/事件/线程管道已由 `select`+`fd_poll` 支撑）、
     GC 堆（`VirtualAlloc`/`VirtualProtect` → `mmap`/`mprotect`）、`PAL_RegisterLibrary`、
     文件映射、信号/异常链路；`port_pal_bsd45.ps1` (13) 目前旁路 PAL 信号处理只保留内核 fault dump，
     先让无异常 `Console.WriteLine` 跑通。
   - `mscorlib.dll`：先用桌面版探路；正路用 `csc_wks` 编 `clr/src/bcl`（811 个 `.cs`，
     `clr/src/bcl/mscorlib.txt`，引用 `prebuilt/asmmeta/mscorlib.asmmeta`），可能需跳过/实现强名校验与
     `clr/src/ilasm`。确认 stdout 在串口日志可见。
   - FJIT 路径验证（`fjit/*.o` 已进 `runtime_wks` 最终链接）；`CLRLoadSystemLibrary`/`GetProcAddress`
     内建 `mscorejt` → `getJit`；host 入口 `run_host.c` 已进最终链接，若需 `clix` 完整路线再补桩。
3. **回归与收尾**：`test_csc.sh` 不得退化（`H_RC=0`/`O_RC=0`）；把 §六 的 S577 行收成最终验收结论、
   正文细节进 `TASKDETAILS.md#s577`，`RESUME-TASK.md` 只保留唯一入口 `★ S577`（不再并存
   “进行中/已完成”两处入口）；清理 DBG/诊断打印（`kern_syscall.c` `DBG PIPEOPEN`/`DBG PIPEWR`、
   `vfs_pipe.c` `DBG POLLBLK`/`DBG POLLWAKE`、`thread_life.c` `DBG KBLK`、`vm_mmap.c`/`vm_fault.c`、
   `run_host.c` 等）、同步 `patch_sscli_hdrs.py`（幂等）、备份可用盘、推送 `origin main` + `alloc main`。
4. **（可选）修 ptrace 返回值歧义让 gdb `bt` 可用**（`#s577` S577-9）：内核读请求失败用
   `-(4096+errno)` 编码 + `libc/src/libc_sys.c` 的 `ptrace()` 相应识别 + 重编 `libc.a` 并重链接 gdb。

#### C. 关键坑与约束（恢复必读）

- 硬约束：所有客机编译在 BSD45 客机内完成；宿主只做内核/ISO/打盘/JLFS 注入/驱动 VM（VMware）。
- **BSD45 是多线程多进程内核，真正 TCB 是线程（`struct kthread`）**：`kthread_block_tcb()` 对
  多线程进程只挂起当前 TCB、进程 `uk_state` 保持 `P_RUN`（仅单线程进程才置 `P_BLOCKED`）；
  阻塞/唤醒的等待状态必须存在 TCB（`t_pipeidx`/`t_piperw`、每线程 regs：主线程 `proc->uk_regs`、
  其余 `t->t_regs`），按 TCB 唤醒，不能 `proc_wake()` 整进程（会唤醒所有阻塞兄弟线程）。
  `select`/`poll` 走内核 syscall 470 `fd_poll`（`vfs_pipe.c` `pipe_poll`/`pipe_wake_pollers_locked`）。
- **客机 `/tmp` 是 64 KiB tmpfs**：所有编译/临时目录必须 `TMPDIR=/mnt/tmp`（`make ... TMPDIR=/mnt/tmp`
  或 `export TMPDIR=/mnt/tmp`），日志放 `/mnt/tmp` 或直接串口 stdout；否则 gcc/as 会报
  `parse error at end of input`/`I/O error` 或文件被截断到 65536 B。
- **JLFS 热补**：Git Bash 必须 `MSYS2_ARG_CONV_EXCL='*'`，否则 `/edg30/...` 被转成
  `C:/Program Files/Git/...`（会建出垃圾树）；`jlfs_put.py` 只改已有文件，`jlfs_add.py` 只加新文件
  不建目录，整树用 `tools/jlfs_addtree.py`（跳过断链 `kgdb_proto.h`/`remote-sl.h`）；读回/校验用
  `tools/jlfs_get.py`；改盘前备份 `build/boot.jlfs`（含 `/tmp` 编译产物，是恢复关键）。
- **VMware/ISO**：`build_iso.ps1` 必须保留 UTF-8 BOM；ISO 上限 `kernel LBA 70000`（143,360,000 B），
  `$skipSub` 对 `usr` 跳过 `edg30`/`shared-source-cli-2.0-master`/`gdb-4.7.LBL`/`src`，所以 gdb 源码
  只进 JLFS 盘不进 ISO；VM 开着时 `build_iso.ps1` 报 ISO 被占用，先 `vmrun stop hard`；起 VM 前删
  `build/*.lck`、`build/vmware/bsd45/*.lck`。
- **串口脚本**：`!wait 3 / smpon / !wait 8 / smpuser 1 / !wait 1 / !shell / !wait 1 / ...`；
  用 `tools/vm_pipe_run.py --pipe bsd45_vm_serial --log build/vmNN.log --script-file build/vmNN.txt`
  （后台起）再 `vmrun -T ws start ... nogui`。
- **客机 make**：已修 `.c.o` 后缀规则（模式 `%.o`/`%.c`）与空 recipe 规则（`.always.` 视为满足）；
  `-j6`、大量 GNU make 函数可用但不支持 `VPATH`/`eval`/归档成员语法。
- **gdb/bfd/ptrace**：BSD45 可执行是 ELF32；bfd 的 `i386bsd_vec` 只是 a.out，所以
  `bfd/config/i386-bsd.mt` 已设 `SELECT_VECS='&elf_little_vec,&i386bsd_vec,&trad_core_vec'` 等；
  `gdb/i386b-nat.c` 用 `PT_GETREGS`/`PT_SETREGS`（16 寄存器顺序 `eax ecx edx ebx esp ebp esi edi eip
  eflags cs ss ds es fs gs`）；ptrace 读写是“从精确地址起的 4 字节小端字”（允许非对齐/跨页）；
  `PT_READ_I/D` 返回字本身、`PT_WRITE_I/D` 写整字；普通请求要求 tracee `P_STOPPED` 否则 `-EBUSY`；
  `PT_CONTINUE` 的 `addr=1` 表示不改 eip；**libc `ptrace()` 把返回值 `[-4095,-1]` 当 `-errno`，
  读到合法字 `0xffffffff` 会误判 `EPERM`**（见 S577-9）。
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
