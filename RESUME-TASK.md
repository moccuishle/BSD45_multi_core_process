# BSD45 任务恢复文本（全项目唯一恢复入口）

> ## ★ 最终验收结论（2026-12-28）：全部任务已完成，唯一恢复入口是文末 `### ★ S577`
>
> **S577 已于 2026-12-28 验收通过**：BSD45 客机（VMware 6 vCPU，新内核）里执行
> `/mnt/tmp/runtime_wks /mnt/tmp/hello.exe`，stdout 打印 `Hello from BSD45 C#`，退出码 0。
> 客机 gdb-4.7 验证日志 `bsd45/build/vm_s577gdb_run.log`：命中 `InitializeDefaultDomain`(0x080c8c34)
> 与 `InitializeDomainContext`(0x080b58dc)，无 `ERRNO_MAP_FAIL`，随后打印目标输出并退出；
> 普通运行日志 `bsd45/build/vm_s577a_run.log` 显示 `Hello from BSD45 C#` 与 `EXIT=0`。
> 根因：内核 fd 表 `NFD=16`（仅 13 个可用槽）在 CLR 启动时被 PAL 的 SHM/线程管道/mscorlib 句柄占满，
> `open("/mnt/tmp/hello.exe")` 返回 `EMFILE(24)` → PAL 映射为 `ERROR_INTERNAL_ERROR(0x54f)` →
> 抛 `COMException 0x8007054f`，默认域 `SetupDomain` 从未执行 → `_FusionStore==NULL` → SIGSEGV。
> 修复（2026-12-28）：`NFD`/`KPROC_NFD` 16→64，`struct process.uk_fds` 改为指向独立窗口
> `KVA_FD_TABLE`(0xFD420000, 1024×64×52 B=3.25 MB) 的指针；`build_kernel.ps1` + `build_iso.ps1`
> 重建内核/ISO 后验收。回归 `test_csc.sh`：`H_RC=0`、`O_RC=0`。正文全文见
> [`TASKDETAILS.md#s580`](TASKDETAILS.md#s580) 与 [`TASKDETAILS.md#s577`](TASKDETAILS.md#s577)。
>
> **硬约束（保持）**：CLR/`hello.exe` 必须用 BSD45 客机 gdb 调试，内核用 BSD45 `kdb` 调试；
> 双端多核编译（host 用 P-cores 0-11 / affinity 0xFFF；guest `make -j6`）；本次只走
> Windows + PowerShell 构建路线；45 分钟自动备份到 `BSD45_temporary.git` 仍由
> `autopush_temporary.ps1` 维护（手工备注写 `bsd45\build\progress_note.txt`）。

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

4. **从哪继续（全部任务已完成，S577 最终验收于 2026-12-28 通过）**：其余均已完成（含 S576-23/24、
   12-26 的 S579、12-28 的 S580）；一行一个见 §六；已封板项见 §五，不要重做。S577 的完整历史正文
   （S577-1..19）见 [`TASKDETAILS.md#s577`](TASKDETAILS.md#s577)，12-26 续做见
   [`TASKDETAILS.md#s579`](TASKDETAILS.md#s579)，12-28 重建、EMFILE 根因、NFD=64 修复与最终验收见
   [`TASKDETAILS.md#s580`](TASKDETAILS.md#s580)（旧 ★S577 现场/清单/约束已原样归档在 `#s577` 末尾）。
   新机器从零重建盘/ISO/客机环境：按 `TASKDETAILS.md#s576` 的 I.3 节（放外部源码树→补丁→
   `build_kernel.ps1`/`build_iso.ps1`→`tools\mk_ksrc_jlfs.ps1` 打 1.5 GiB `build/boot.jlfs`），
   再注入 gdb 树（`MSYS2_ARG_CONV_EXCL='*' python tools/jlfs_addtree.py build/boot.jlfs /edg30/gdb-4.7.LBL rootfs_overlay/usr/gdb-4.7.LBL`）。
   **注意**：仓库已跟踪 `rootfs_overlay/usr/shared-source-cli-2.0-master/` 下已补丁 SSCLI 文件
   （其中部分手改只在文件里、未并回补丁脚本）；解压桌面 `shared-source-cli-2.0-master.zip`
   时不要覆盖这些已有文件（或解压后 `git checkout -- bsd45/rootfs_overlay/usr/shared-source-cli-2.0-master` 还原），
   再按需跑幂等脚本 `patch_sscli_hdrs.py`→`patch_vm_asm.py`→`strip_asm_comments.py`→`prep_guest_asm.py`。
   客机内 `sh /mnt/edg30/run_w99.sh` 全量重建 `/mnt/tmp/runtime_wks`（`csc_wks`/`hello.exe` 另按
   `build_wave3.sh`/`link_csc.sh`/`test_csc.sh`），之后每次改 stub/CLR 用 `sh /mnt/edg30/relink_rt.sh`
   （改了 `jitinterface`/`vm/i386`/`stublinkerx86`/FJIT/more 时用 `bsd45/build/rebuild_abi_new.sh` 重建 ABI 相关对象）。
   复验：`powershell -File build_kernel.ps1` → `build_iso.ps1` → `build/vm_launch.ps1 -Script build/vm_boot.txt`
   → `build/vm_send.ps1 -Script build/vm_s577a.txt` 或 gdb 版 `build/vm_s577gdb.txt`。

5. **提交约定（必须）**：每阶段同时推 `origin main` 与 `alloc main`；本机推送可用
   `GIT_SSH_COMMAND="ssh -o StrictHostKeyChecking=accept-new -p 443 -o HostName=ssh.github.com" git push ...`；
   提交身份 `deepseekv4flash`。

> 生成物 `bsd45/build/`、`bsd45/out/`、`bsd45/hdd/BSD45.JLFS`、`BSD45.FFS`、
> `*.iso`、`*.img`、`rootfs_overlay\usr\shared-source-cli-2.0-master`（175 MB）
> 均不入库，克隆后由脚本/素材重建；不要提交它们。

### 一、当前状态（2026-12-28 最终验收）

- **全部任务已完成，无未完成任务**。最新里程碑 [S580](TASKDETAILS.md#s580)（2026-12-28）：
  从新机器重新构建环境，定位 g116 SIGSEGV 根因为内核 `NFD=16` 导致 `open(hello.exe)` 返回
  `EMFILE(24)`（PAL 映射为 `0x54f` → 抛 COMException → 默认域未初始化 → `_FusionStore==NULL`），
  将 `NFD`/`KPROC_NFD` 提至 64 并把每进程 fd 表移到独立窗口 `KVA_FD_TABLE=0xFD420000`（指针
  `uk_fds`），重建内核/ISO 后 `/mnt/tmp/runtime_wks /mnt/tmp/hello.exe` 打印
  `Hello from BSD45 C#` 且退出码 0；客机 gdb 命中 `InitializeDefaultDomain`/`InitializeDomainContext`；
  回归 `test_csc.sh` `H_RC=0`/`O_RC=0`。
- 2026-12-26 已完成 [S579](TASKDETAILS.md#s579)：`bsd45_dbg_verbose` 降噪、S577-9 `ptrace`
  读错误哨兵与 `libc.a` 重编、GC `gmallocHeap` sbrk 桩、FJIT/CLR cdecl ABI 批修、EH/Frame vtable
  适配、80 个已补丁 SSCLI 源文件与客机 gdb `g1..g68` 入库。
- 2026-12-24 已完成 [S578](TASKDETAILS.md#s578)：4.3-Reno `kdb` 移植为 BSD45 i386 内核调试器；
  [S577](TASKDETAILS.md#s577) 的 S577-1..19 正文与最终验收归档均在 `TASKDETAILS.md#s577`。
- 范围口径：客户机内编译内核、`mkfs.jlfs` 都已做；ISO 打包只在宿主侧做（`build_iso.ps1`；
  VMware 用数据盘 `build\boot.jlfs`，由 `build\boot.vmdk` 指向）。**硬约束：所有客机编译必须在
  BSD45 客机内完成**（宿主只负责构建内核/ISO/打包 JLFS 盘与驱动 VM）。

### 二、下一步

- **无未完成任务**：`hello.exe` 已在 BSD45 客机打印 `Hello from BSD45 C#` 并退出 0（2026-12-28，
  最终验收结论见文末 `### ★ S577` 与 [`TASKDETAILS.md#s580`](TASKDETAILS.md#s580)）。
- 可选后续维护（非验收阻塞，见 [`TASKDETAILS.md#s580`](TASKDETAILS.md#s580) §E）：
  libc `fcntl` vararg 读取修复（`libc/src/libc_sys.c:351` 目前 arg 恒 0，`F_SETFD` 因内核忽略 arg 仍可用）；
  `run_host.c clean_path` 在 `opendir` 失败时补显式 unlink PAL 残留文件；把手工 SSCLI 改动并回补丁脚本；
  按需清理 CLR 诊断打印（`JITM`/`SEC`/`CTOR`）。复验命令见 §〇.4 与 §三。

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
- **本工作副本（2026-12-26 小时备份仓库）**：`origin` = `git@github.com:moccuishle/BSD45_temporary.git`，无 `alloc` 远端；在本副本内只推 `origin main`（用户 2026-12-26 明确“只上传到 BSD45_temporary.git”），正式合入主仓时再按上面双远端推送。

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

**近期（2026-12-15 ~ 2026-12-28）**

- [S580](TASKDETAILS.md#s580) — S577 续做与最终验收（2026-12-28）：新机器从 `4ecc04ac` 重建全环境；g125/g127 客机 gdb 定位根因——`open("/mnt/tmp/hello.exe")` 返回 `EMFILE(24)`（内核 `NFD=16` 仅 13 个可用槽，PAL 启动占用 13 个 fd）→ `FILEGetLastErrorFromErrno` 默认映射 `0x54f` → 抛 `COMException 0x8007054f` → 默认域 `SetupDomain` 未执行 → `_FusionStore==NULL` → SIGSEGV；修复内核 `NFD`/`KPROC_NFD` 16→64、`struct process.uk_fds` 改指针并新增 `KVA_FD_TABLE=0xFD420000`（1024×64×52 B=3.25 MB），重建内核/ISO；验收 `/mnt/tmp/runtime_wks /mnt/tmp/hello.exe` 打印 `Hello from BSD45 C#` 且 `EXIT=0`，gdb 命中 `InitializeDefaultDomain`/`InitializeDomainContext`，`test_csc.sh` `H_RC=0`/`O_RC=0`（2026-12-28）
- [S579](TASKDETAILS.md#s579) — S577 续做（2026-12-26 备份点）：内核/libc 串口诊断统一 `bsd45_dbg_verbose`（默认 0）、S577-9 `ptrace` 读错误 `0x7FF00xxx` 哨兵并重编 `libc.a`、GC `gmallocHeap` sbrk 桩、FJIT/CLR cdecl ABI 批修与 `excep.cpp`/`frames.cpp` 适配、80 个已补丁 SSCLI 源文件与客机 gdb `g1..g68` 调试脚本入库；`hello.exe` 仍未打印目标输出（2026-12-26）
- [S578](TASKDETAILS.md#s578) — 4.3-Reno `kdb` 移植为 BSD45 i386 内核调试器（`kernel/kdb/` 9 文件 + `arch/i386/kdb_machdep.c` + `tools/gen_kdb_syms.py` 内嵌 1475 符号；scratch/zcomp 窗口挪到 `0xFE400000`/`0xFE470000`；QEMU 串口实测进入/断点命中/寄存器/栈回溯/表达式/符号解析全通过；2026-12-24）
- [S577](TASKDETAILS.md#s577) — 在 BSD45 客机内运行 `hello.exe`（托管运行时）：S577-1..19（2026-12-20 ~ 2026-12-24）以及 2026-12-26/12-28 续做（[S579](#s579)、[S580](#s580)）；**2026-12-28 最终验收通过**：客机 `runtime_wks /mnt/tmp/hello.exe` 打印 `Hello from BSD45 C#` 并退出 0，根因/修复/日志与旧现场归档全文见 `TASKDETAILS.md#s577` 与 `#s580`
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

---

### ★ S577（已完成 — 最终验收，2026-12-28）：在 BSD45 客机内运行 `hello.exe`（托管运行时）

**验收判据（已达成）**：在 BSD45 客机（VMware，6 vCPU，新内核）执行
`/mnt/tmp/runtime_wks /mnt/tmp/hello.exe`，stdout 打印 `Hello from BSD45 C#`，退出码 0；
不依赖宿主代跑。

**最终验收证据（2026-12-28）**
- 新内核构建：`BSD45_JOBS=6 powershell -File build_kernel.ps1` → `build/bsd45.elf`；
  `powershell -File build_iso.ps1` → `bsd45/out/BSD45-ELF-x86.iso`（143,796,224 B，kernel LBA 70000）。
- 引导日志 `bsd45/build/vm_boot10.log`：
  `usermode: 1024 proc slots at fb000000 (2808 KB)`、
  `usermode: fd table at fd420000 (64 fds/slot, 3328 KB)`、`usermode: fd slot locks at fd000000 (512 KB)`。
- 普通运行（fresh boot10，`bsd45/build/vm_s577a.txt` → `build/vm_s577a_run.log`）：
  `Hello from BSD45 C#`、`EXIT=0`。
- 客机 gdb 验证（fresh boot12，`bsd45/build/vm_s577gdb.txt` → `build/vm_s577gdb_run.log`）：
  断点 `0x080c8c34` 命中 `HIT_INITDEFAULTDOMAIN`、`0x080b58dc` 命中 `HIT_INITDOMAINCTX`，
  未命中 `0x08889140`（`HIT_ERRNO_MAP_FAIL`），随后 `Hello from BSD45 C#`，程序正常退出（`G577_STOP`/`G577DONE_OK`）。
- 回归：`bsd45/build/vm_testcsc.txt` → `build/vm_testcsc_run.log`，`H_RC=0`、`O_RC=0`、`CSC_T_DONE`；
  客机 shell / 文件 / 管道 / 线程路径均正常（`runtime_wks` 与 `csc_wks` 为多线程 CLR 程序）。

**根因链（2026-12-28 g125/g127）**
`open("/mnt/tmp/hello.exe")` 返回 `EMFILE(24)`：内核 `NFD=16`（槽 3..15 仅 13 个可用），CLR 启动期间
PAL 的 SHM/线程管道（每线程一个 blocking pipe）/mscorlib 句柄已占满全部槽位（mscorlib 用 fd 14）。
PAL `FILEGetLastErrorFromErrno()` 对未知 errno 24 走 default→`ERROR_INTERNAL_ERROR(0x54f)`，
`PEImage::GetFileHandle` → `ThrowLastError` → `ThrowWin32(0x54f)` → COMException `0x8007054f`，
使 `ExecuteMainMethod` 在 `InitializeDefaultDomain(FALSE)` 之前就异常退出；默认域 `_FusionStore`
一直为 NULL，抛异常查资源字符串时在 FJIT 代码 `0x4db30db2`（`ResourceManager::GetSatelliteAssembliesFromConfig+0x2a`，
`movsbl (%ecx),%eax`，ECX=0）SIGSEGV。

**修复（2026-12-28，内核）**
- `kernel/include/sys/kproc.h`：`KPROC_NFD` 16→64；`kernel/include/sys/um_private.h`：`NFD` 16→64，
  声明 `extern struct kfd *fd_table;`。
- `kernel/include/sys/kprocess.h`：`struct process` 的 `struct kfd uk_fds[KPROC_NFD]` 改为
  `struct kfd *uk_fds;`（指针），避免 1024 槽进程表随 NFD 膨胀（`sizeof(struct process)` 3640→2808 B）。
- `kernel/arch/i386/include/machine/kva.h`：新增 `KVA_FD_TABLE 0xFD420000u`；表大小
  `NPROC×NFD×sizeof(kfd)=1024×64×52=3,407,872 B=0x340000`，位于 `0xFD420000..0xFD760000`
  （紧接 `KVA_FREE_BITMAP` 0xFD400000..0xFD420000，止于 `KVA_JLFS_CG` 0xFD800000），复用
  `KVA_FREE_BITMAP` 已开的 4 MB PDE（`page_free_bitmap_init` 在 `glue.c:744` 先于 `proc_table_init` 的 907）。
- `kernel/sys/kern_proc.c`：`proc_table_init()` 用 `kern_table_alloc(KVA_FD_TABLE, ...)` 分配 `fd_table`
  并打印；`proc_alloc()` 在 `bzero` 进程槽后设置 `procs[i].uk_fds = &fd_table[i*NFD]` 并清零该 fd 槽位。
- `kernel/sys/kern_exec.c`：启动首个进程时 `bzero(procs, ...)` 后补 `cur->uk_fds = &fd_table[0];`。
- 其它 fd 使用点（`kern_syscall.c`/`vfs_fd.c`/`kern_fork.c`/`kern_exit.c`/`vfs_aio.c`/`vm_mmap.c`/
  `kern_lock.c`/`kern_exec.c`）沿用 `cur->uk_fds[...]` 语法无需改动。

**重建/复验命令**
```bash
cd bsd45
BSD45_JOBS=6 powershell -NoProfile -ExecutionPolicy Bypass -File build_kernel.ps1
powershell -NoProfile -ExecutionPolicy Bypass -File build_iso.ps1   # 先停 VM
powershell -NoProfile -ExecutionPolicy Bypass -File build/vm_launch.ps1 -Script build/vm_boot.txt -Done BOOTED_OK -Log build/vm_bootN.log -Timeout 180
powershell -NoProfile -ExecutionPolicy Bypass -File build/vm_send.ps1 -Script build/vm_s577a.txt -Done HELLO_DONE_OK -Log build/vm_s577a_run.log -Timeout 60 -StepDelay 0.05 -ByteDelay 0.012
# gdb 版（验证 InitializeDefaultDomain/InitializeDomainContext）：
#   build/vm_s577gdb.txt → Done G577DONE_OK
```

**正文全文 / 归档**
- 2026-12-28 重建、g116→g127 定位、内核修复与验收详情：[`TASKDETAILS.md#s580`](TASKDETAILS.md#s580)。
- S577-1..19 完成正文与 2026-12-26 续做：[`TASKDETAILS.md#s577`](TASKDETAILS.md#s577)、
  [`TASKDETAILS.md#s579`](TASKDETAILS.md#s579)；旧 `RESUME-TASK.md` 的 ★S577 现场/未完成清单/关键坑与约束
  已原样归档在 `TASKDETAILS.md#s577` 末尾。

**可选后续维护（非验收阻塞）**
- `bsd45/libc/src/libc_sys.c:351` `fcntl` 未读取 vararg（arg 恒 0；`F_SETFD` 因内核忽略 arg 仍工作，
  `F_GETFD`/`F_SETFL` 需读 vararg 才完整）。
- `run_host.c clean_path` 在 `opendir` 失败时目前只 unlink 路径本身，可补显式清理 PAL 残留文件。
- 把手工改动的 SSCLI 源文件并回 `tools/patch_sscli_hdrs.py` 等幂等脚本；按需移除 CLR 的
  `JITM`/`SEC`/`CTOR` 诊断打印。
- 45 分钟自动快照仍由 `autopush_temporary.ps1` 维护（`bsd45/build/progress_note.txt` 写手工备注）。

<!-- AUTO-SNAPSHOT:BEGIN -->
- 最后自动快照 2026-12-28 04:04：2026-12-28 重建环境完成（ISO/1.5GiB 盘/gdb 树），客机 run_w99.sh 全量重建进行中；g116 定位：SetupDomain/SetupFusionStore 未出现在 547 条 JITM 中，_FusionStore 疑似从未赋值（清单见 [TASKDETAILS.md#s580](TASKDETAILS.md#s580)）
  <!-- AUTO-SNAPSHOT:END -->
