# BSD45 任务恢复文本（全项目唯一恢复入口）

> ## ★ 唯一恢复入口（2026-12-17 整理，2026-12-24 暂停更新）
>
> 新机器只读本文件即可恢复。**当前未完成的任务只有文末 `### ★ S577` 一处入口**
> （在 BSD45 客机内运行 `hello.exe`（托管运行时）；验收：客机内打印
> `Hello from BSD45 C#` 并退出 0）。**硬约束：一定要用 BSD45 上的 gdb 调试 BSD45 上的 CLR
> 运行 `hello.exe`，用 `kdb` 调试内核来定位问题；执行任务时开启多核编译
> （host `windows make -j6` + guest `bsd45 make -j6`）。**
> 2026-12-24 已完成 [S578](TASKDETAILS.md#s578)：4.3-Reno `kdb` 移植为 BSD45 内核调试器
> （`bsd45/kernel/kdb/` + `kernel/arch/i386/kdb_machdep.c` + `tools/gen_kdb_syms.py`，
> 内嵌 1475 符号，QEMU 串口实测 `kdb` 进入/断点命中/寄存器/栈回溯/表达式/符号解析全通过，
> 提交 `0170dce3` 已推 `origin main`），现在内核态故障可直接用 `kdb` 定位，CLR 仍用客机 gdb-4.7 调试。
>
> 任务 2026-12-24 暂停在 S577-19（调试定位正文见 [`TASKDETAILS.md#s577`](TASKDETAILS.md#s577)）：
> EH 每线程化后 `___throw+0x571` 已消失；6 核 SMP 下新崩溃 `pc 08422003 va 8` =
> `MethodTable::IsClassInited(NULL)`，客机 gdb 确认 `JIT_InitClass(NULL)` 来自 JIT 代码中
> `CEEInfo::findClass` 返回 NULL；内核 kdb 在 `mmap_fault+244`（no-vma 分支）下断点命中，
> fault dump 出现 `no vma va=0` 与 `no vma va=bf8cd000`（栈 VMA 丢失待查）。下一步见文末 ★ S577。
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

### 一、当前状态（2026-12-24 暂停点）

- **今日已完成（2026-12-24）**：[S578](TASKDETAILS.md#s578) — 4.3-Reno `kdb` 移植为 BSD45 i386 内核调试器（唯一命名 `kdb`），符号表内嵌 1475 符号，QEMU 串口全功能验收通过，已重编内核/ISO 并上库（`0170dce3`）；配套把 scratch/zcomp 窗口挪到 `0xFE400000`/`0xFE470000` 避开镜像末尾。S577 今日已完成调试定位 S577-19，正文见 `TASKDETAILS.md#s577`。
- **唯一未完成任务：★ S577（进行中，正文见文末）**：在 BSD45 客机内运行 `hello.exe`（托管运行时），最新现场为 2026-12-24 暂停点（见文末 ★ S577 A/B）。
- **已完成任务**（正文全文均在 [`TASKDETAILS.md`](TASKDETAILS.md)，一行一个链接见 §六）：
  S578 内核 `kdb` 移植（`#s578`）、S577 已完成 S577-1..19（`#s577`）、S576 客机内 CLR 全量链接与 C# 编译器链路（`#s576`）、S575 客机内 SSCLI PAL 构建链（`#s575`）。
- 范围口径：客户机内编译内核、`mkfs.jlfs` 都已做；ISO 打包只在宿主侧做（`build_iso.ps1`；
  VMware 用数据盘 `build\boot.jlfs`，由 `build\boot.vmdk` 指向）。
  **硬约束：所有客机编译必须在 BSD45 客机内完成**（宿主只负责构建内核/ISO/打包 JLFS 盘与驱动 VM）。

### 二、下一步

只做文末 `### ★ S577` 列出的未完成项。内核调试用 [S578](TASKDETAILS.md#s578) 的 `kdb`
（monitor 输入 `kdb`，或 panic/断点自动进入；`:b`/`:d`/`:c`/`:s`/`$r`/`$c`/`?`；地址需 `0x` 前缀），
CLR 调试必须用客机 gdb-4.7，编译必须 host/guest 双端 `make -j6`。当前按 ★ S577 B.1：先用客机 gdb
查 `CEEInfo::findClass` 为何对 `hello.exe` 的类 token 返回 NULL，再用 kdb 查 `mmap_fault` no-vma
（`bf8cd000` 栈地址）的内核 VMA 丢失根因，修复后继续推进 CLR EE 启动（FJIT、`_CorExeMain2`），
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
- [S577](TASKDETAILS.md#s577) — S577 已完成 S577-1..19（2026-12-20 ~ 2026-12-24；任务本身进行中，已完成正文见 `TASKDETAILS.md#s577`，唯一未完成现场见文末 ★ S577）：gdb-4.7/lex 源码入库、内核 `ptrace(2)`、GAS helper cdecl 修正、内核 poll/select 按 TCB 唤醒修复、PAL 只读 `MapViewOfFile` 改 `MAP_PRIVATE`、EDG 静态构造 `rt_ctors.c`、`#pragma pack` 工具链修复、247/247 CLR 对象重建与重链、libc pthread TLS 每线程修复、EDG EH 状态每线程化（`eh_tls.*`/`eh_fix.awk` v3/`fix_eh_intc.sh` + 5 个 makefile 钩子，`e92e6c56`）、客机 gdb 与内核 kdb 定位 `JIT_InitClass(NULL)`/`findClass` 返回 NULL 与 `mmap_fault` no-vma（S577-19）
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


### ★ S577（进行中 —— 唯一恢复任务，2026-12-20 新立，2026-12-24 暂停更新）：在 BSD45 客机内运行 `hello.exe`（托管运行时）

**目标（验收判据）**：在 BSD45 客机（VMware，6 vCPU）里执行 `/mnt/tmp/hello.exe`
（或经 host 如 `/mnt/tmp/clix /mnt/tmp/hello.exe`），stdout 打印 `Hello from BSD45 C#`，
退出码 0；不依赖宿主代跑。

> 说明：`hello.exe` 是 **PE32/ECMA-335 托管程序集**（IL + 元数据，不是 BSD45 内核直接执行的
> ELF）；客机里原生运行的是 `csc_wks`/运行时 host 这些 ELF，托管程序集由 CLR EE 加载、
> FJIT 编译后执行。S576 已完成（见 §六 S576 行与 `TASKDETAILS.md#s576`）。
>
> 外部源码仓库（`shared-source-cli-2.0-master`、`4.4BSD-Lite2.tar.gz`、`reno-src-main.zip` 等）
> 由用户下次提供，不入库；我方的编译脚本、补丁、内核/libc/gdb/lex 源码与配置产物均入库。

#### A. 当前现场（2026-12-24 暂停点；唯一未完成任务 ★ S577 的现场细节）

> S577-1..19 的**已完成任务正文**一律见 [`TASKDETAILS.md#s577`](TASKDETAILS.md#s577)；
> [S578](TASKDETAILS.md#s578) 的 `kdb` 内核调试器已上线（monitor `kdb` 或 panic/断点自动进入），
> 本文件只保留下面这些**尚未完成问题的现场与续做信息**。

- **崩溃现场（6 核 SMP，2026-12-24）**：客机内续编 CLR/FJIT/more/wave2 并重链 `/mnt/tmp/runtime_wks` 后，
  `___throw+0x571` 已消失；稳定复现 `user fault: pid 2 tid 1032 sig 11 pc 08422003 va 8`、
  `AFTER_RUN_RC=139`（`build/shm_smp.log`、`build/shm_repro4.log`）。宿主 `nm` 解析
  `pc 0x8422003 = _IsClassInited__11MethodTableFP9AppDomain+7`（`this=NULL`）。
- **客机 gdb 定位**：`Program received signal 11, SIGSEGV` at `0x8422003 in MethodTable::IsClassInited (0,0,0,0)`
  （`build/gdb_cls_cat3.log`），栈返回 `0x083b0265`（`_JIT_InitClass`）；条件断点
  `break *0x83b0244 if *(int*)($esp+4) == 0` 确认 `JIT_InitClass(NULL)`（`build/gdb_jitcode5.log`）。
  JIT 生成代码 `0x4b63e0f0..0x4b63e109`：`movl $0x4b5ef8b4,%eax; call *(%eax)` 调 `CEEInfo::findClass`
  助手返回 `%eax=0`，随后 `pushl %eax; popl %eax` 把 0 当 `CORINFO_CLASS_STRUCT` 传入 `JIT_InitClass`。
  gdb 在 `findClassInternal`（`0x83e9104`）追踪到 token `0x2000033`/`0x200009b`/`0x200009c`
  （`build/fc3.out`）；宿主解析 `hello.exe`/`mscorlib.dll` 元数据副本 `build/hello.exe.ext`、
  `build/mscorlib.dll.ext` 核对 TypeRef/MemberRef/TypeDef。
- **内核 kdb 定位**：`kdb` 断点 `0xfe11cad0`（`mmap_fault+244`，no-vma 分支）稳定命中
  （`build/kdb_novma2.log`：`kdb: breakpoint` / `stopped at mmap_fault+244: <178080a1>`）。
  fault dump 出现 `mmap_fault: no vma va=0` 与 `mmap_fault: no vma va=bf8cd000`
  （用户栈地址无 VMA；`build/gdb_findcls4.log`、`build/gdb_fc_crash.log`）：`va=0` 与
  `JIT_InitClass(NULL)` 一致，`bf8cd000` 栈 VMA 丢失原因待查。kdb 表达式须带 `0x` 前缀
  （`0xfe11cad0:b`，写成 `fe11cad0:b` 报 symbol not found）。
- **gdb 现状**：客机 gdb-4.7（`/mnt/edg30/gdb-4.7.LBL/gdb/gdb`）可用 `file`/断点/`bt`/符号解析
  （gdb 4.7 无 `set pagination off`，用 `set height 0`）；宿主用 `/c/msys64/mingw32/bin/nm.exe -n`
  对提取的 `runtime_wks` 生成符号表解析地址（副本 `build/runtime_wks_now.bin/.nm2`）。
- **工作盘/日志**：`build/boot.jlfs`（1.5 GiB，含已重编的 CLR/FJIT/more/wave2 对象与
  `/mnt/tmp/runtime_wks`；备份 `build/boot_before_ehtls.jlfs`、`build/boot_before_tlsfix.jlfs`、
  `build/boot_before_packfix.jlfs`）；今日日志 `build/shm_smp.log`、`build/gdb_cls_cat3.log`、
  `build/gdb_jitcode5.log`、`build/fc3.out`、`build/kdb_novma2.log`、`build/gdb_findcls4.log`、
  `build/gdb_fc_crash.log`；ISO `out/BSD45-ELF-x86.iso` 已含 kdb；`build/` 不入库，新机器按 §〇.4 重建。

#### B. 唯一未完成清单（按顺序做）

1. **P0（进行中，S577-19）：定位并修复 `JIT_InitClass(NULL)` / `CEEInfo::findClass` 返回 NULL，以及内核 `mmap_fault` no-vma**
   - 已完成定位（正文见 `TASKDETAILS.md#s577` S577-19，现场见 A）：EH 每线程化后 `___throw+0x571`
     已消失；6 核下 `pc 08422003 va 8`（`MethodTable::IsClassInited(NULL)`）由客机 gdb 确认来自
     JIT 代码 `0x4b63e0f0` 调 `CEEInfo::findClass` 得 `%eax=0` 后传给 `JIT_InitClass`；
     `findClassInternal` 追踪到 token `0x2000033`/`0x200009b`/`0x200009c`。kdb 在 `mmap_fault+244`
     no-vma 分支命中，fault dump 出现 `no vma va=0` 与 `no vma va=bf8cd000`（栈 VMA 丢失）。
   - **接下来按顺序做（客机 gdb 调 CLR、kdb 调内核；命令用 `build/vm_cmd.py ... --marker ...` 或
     `tools/vm_pipe_run.py` 下发，日志带显式 marker）**：
     1) 客机 gdb 在 `CEEInfo::findClass` 返回点（`0x83d1bf0`）记录每次 token 与返回 `MethodTable*`，
        并结合 `findClassInternal`（`0x83e9104`）与 `hello.exe`/`mscorlib.dll` 元数据
        （`build/hello.exe.ext`、`build/mscorlib.dll.ext`），查清为何对 `0x2000033`/`0x200009b`/
        `0x200009c` 返回 NULL（mscorlib 加载/系统程序集绑定/强名校验/元数据解析或内核缺页）。
     2) 内核 kdb 在 `mmap_fault+244`（`0xfe11cad0`，no-vma 分支）和 VMA 分配/删除路径下断，
        查 `bf8cd000` 用户栈 VMA 为何丢失（对照 `kernel/vm/vm_mmap.c`、`kernel/vm/vm_fault.c`），
        并确认 `va=0` 是否仅由 `JIT_InitClass(NULL)` 引起；注意 kdb 地址表达式必须带 `0x` 前缀。
     3) 按定位结果修 CLR/PAL 或内核 VMA，客机内 `TMPDIR=/mnt/tmp /bin/make -j6 -k` 重编受影响对象，
        `sh /mnt/edg30/relink_rt.sh` 重链并运行 `/mnt/tmp/runtime_wks /mnt/tmp/hello.exe`；
        主机侧改内核时 `$env:BSD45_JOBS='8'` 跑 `build_kernel.ps1`/`build_iso.ps1`，停 VM 后重打 ISO。
     4) 验证后再推进 CLR EE 启动：`mscorlib.dll` 加载 → `BindToSystem` → FJIT → `_CorExeMain2` →
        运行期 PAL/GC 路径（见 P1 与 `#s577`）；改盘前先备份 `build/boot.jlfs`。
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
