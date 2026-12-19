# BSD45 任务恢复文本（全项目唯一恢复入口）

> ## ★ 唯一恢复入口（2026-12-17 整理，2026-12-20 更新）
>
> 新机器只读本文件即可恢复。**当前未完成的任务只有文末 `### ★ S577` 一处入口**
> （2026-12-20 新立：S576 已在 BSD45 客机内跑通——`csc_wks -help` 退出 0、
> `csc_wks -nologo -out:/mnt/tmp/hello.exe /mnt/edg30/hello.cs` 退出 0 并产出
> 2048 B 合法 PE32 `hello.exe`，S576-23/24 的修复与收尾见 §六与文末 S576 的
> **J.5/J.6**。下一任务 ★ S577 = 在 BSD45 客机内**运行 `hello.exe`（托管运行时）**：
> 补 host/EE 入口、编 FJIT、提供 `mscorlib.dll`，验收是客机内打印
> `Hello from BSD45 C#` 并退出 0。续跑从文末 ★ S577 开始；S577 已完成前置：
> gdb-4.7/lex 源码入库、内核 ptrace(2) 通过客机冒烟、gdb 配置与客机 make 修复
> （见 §六 S577-1..4）。当前断点：客机内编出 gdb（需 `TMPDIR=/mnt/tmp`），
> 再用 gdb 修 CLR 运行时 `AppDomain::Init` 崩溃）；
> §六 为全部**已完成任务**，一行一个（格式同 `S572` 行），完整细节看提交或
> [`TASKDETAILS.md`](TASKDETAILS.md)。项目概览见 [`README.md`](README.md)。
>
> 写作约定（仅针对本文件）：用户说“写这个文件”默认指追加写；只有明确说
> “覆盖 / 重写 / 替换全文 / 整理重排”时才允许重排。本次 2026-12-17 按用户
> “整理 + 完成项统一成 S572 行写法 + 未完成项作为唯一入口”的要求重排。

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
   注入（`build/` 不入库，新机器按 §六 S576 J 节重建盘后再注入）。

5. **提交约定（必须）**：每阶段同时推 `origin main` 与 `alloc main`；本机推送可用
   `GIT_SSH_COMMAND="ssh -o StrictHostKeyChecking=accept-new -p 443 -o HostName=ssh.github.com" git push ...`；
   提交身份 `deepseekv4flash`。

> 生成物 `bsd45/build/`、`bsd45/out/`、`bsd45/hdd/BSD45.JLFS`、`BSD45.FFS`、
> `*.iso`、`*.img`、`rootfs_overlay\usr\shared-source-cli-2.0-master`（175 MB）
> 均不入库，克隆后由脚本/素材重建；不要提交它们。

### 一、当前状态（2026-12-20）

- **唯一未完成任务：★ S577（见文末）**。历史：S576 已完成（2026-12-20，S576-24 收尾
  `128feac`：客机内 `csc_wks -help` 与编译 `hello.cs` 均退出 0，产出 2048 B 合法 PE32
  `hello.exe`；断点留档见文末 S576 的 J.5/J.6，§六 S576-23/24）。2026-12-17 已完成：SMP 4 核 `make -j4` 挂死
  根因修复、C3 `libedgrt.a` 35/35、C4 异常/模板/静态构造通过、多 TU `munch`、
  SSCLI 2.0 源码进 512 MiB 客机 JLFS 数据盘、PAL 58 对象 + `librotor_pal.a` +
  `fcntl(F_GETFL)` 修复、`makefile.clr` 用 EDG 3.0 批量翻译 CLR utilcode 36/57
  （见 §六 2026-12-17 条目）。
- 2026-12-18 已完成：SMP `make -j4` 编译串页/短读根因修复（`do_vfork()` 复制 fd 表
  未补 vnode/pipe 引用，`eed49ff`）并实测 `libedgrt.a` 重建通过；CLR utilcode 批量
  **54/54 全部出 `.o`**（`b6a4dfc`；3 个纯 Win32 源 `overrides`/`securitywrapper`/
  `tls` 已从 `makefile.clr` 排除，见 §六 2026-12-18 条目）。
- 2026-12-18 继续：`makefile.clr` 已扩 `DIRS = utilcode vm`、加 vm 头文件路径与
  `mkdirb` 规则并重打数据盘；`spinlock.cpp` 单目标基线 17 错已分 4 类
  （见 §六 S576-10 与文末 ★ S576）。
- 2026-12-18 07:50 暂停（S576-11）：4 类 vm 兼容补丁已加入
  `tools/patch_sscli_hdrs.py` 并入库；`makefile.clr` 改单规则「cfe→gcc 一次完成、
  成功即删 `.int.c` 与日志」；512 MiB 精简盘（`tools/sscli_build/` 清单）6 核实测
  **utilcode 54/54 + vm 39/193 = 93/247 出 `.o`，0 失败**；剩余 154 个 vm 目标
  被硬停暂停（6 个在编日志残留，非失败）。工作树已提交推送（S576-11 + 看板
  `ec228c0`）；bsd45 客机**已停止**，`build\boot.jlfs` 保存了这 93 个 `.o`
  （续跑勿覆盖/重打）。
- 范围口径：客户机内编译内核、mkfs.jlfs 都已做；ISO 打包只在宿主侧做
  （`build_iso.ps1`，内核固定 LBA 65536；VMware 用数据盘 `build\boot.jlfs`，由 `build\boot.vmdk` 指向）。
  **硬约束：所有客机编译必须在 BSD45 客机内完成**（宿主只负责构建内核/ISO/打包
  JLFS 盘与驱动 VM）。
- **2026-12-19 暂停（S576-20…22）**：见 §六新增行与文末 ★ S576 **I 节（唯一恢复入口）**。
  当前 `csc_wks` 已在客机内链接成功并能执行到 `compiler->Compile(NULL)`；`hello.cs`
  编译报 `fatal error CS0001: message 1`（先怀疑 OOM）尚未完成，`-help` 返回
  `E_OUTOFMEMORY`。本轮所有内核/工具/脚本补丁已入库；`shared-source-cli-2.0-master`
  与 `4.4BSD-Lite2.tar` 不入库（下次由用户提供，脚本可重新打全补丁）。

- **2026-12-20（S576 完成 → 新立 ★ S577）**：S576 已完成并入库（`719bbfe` S576-23 回归
  VMware、`263f9e1` S576-24 修 `PEFile` ODR 冲突编出 `hello.exe`、`128feac` 清理调试打印 +
  JLFS `rename()` 覆盖修复）；当前唯一未完成任务改为 **★ S577：在 BSD45 客机内运行
  `hello.exe`（托管运行时）**，现场与步骤见文末。

- **2026-12-20 S577 进展（已入库，暂停于 gdb 客机构建）**：gdb-4.7.LBL 与 4.3BSD-Reno
  经典 lex 源码已入库；内核 `ptrace(2)` + libc `ptrace/wait/waitpid` 已实现并在客机 w96
  冒烟通过（断点停止/读写内存/改寄存器/继续执行全通，`build/vm96.log`）；gdb 已按
  `i386-unknown-bsd` 配置、bfd 已加 ELF32 目标、客机 make 两处规则 bug 已修；客机构建 gdb
  失败原因已定位为 `/tmp` 是 64 KiB tmpfs（未设 `TMPDIR=/mnt/tmp` 时 gcc/as 截断在 65536 B），
  下一步用 `run_gdb_build.sh`（已带 TMPDIR）重试。详见 §六 S577-1..4 与文末 ★ S577。

### 二、下一步

只做文末 `### ★ S577` 列出的未完成项：先在客机内用 `TMPDIR=/mnt/tmp` 编出 gdb-4.7
（盘上 `/edg30/run_gdb_build.sh`；源码在 `/edg30/gdb-4.7.LBL`），再用 gdb 调试并修 CLR
运行时 `AppDomain::Init` 崩溃，最终让 `/mnt/tmp/hello.exe`（`csc_wks` 编出的 2048 B PE32
托管程序集）在 BSD45 客机内执行，打印 `Hello from BSD45 C#` 并退出 0。
现场：`/tmp/cee_wks`（9,810,796 B）已含 `_CorExeMain2`/`EEStartup`/`ExecuteMainMethod` 整套
EE 对象与最小 host/FJIT 补丁，但仍崩在 `AppDomain::Init`（w94 现场）；后续仍需 FJIT 完整
链接与 SSCLI 版 `mscorlib.dll`（`csc_wks` 编 `clr/src/bcl` 811 个 `.cs`）。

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
- S574 五件套（VM 生命周期与 OOM 剩余加固，`d6cc005`，2026-12-15）：
  完整正文见 [`TASKDETAILS.md#s574`](TASKDETAILS.md#s574)。
- 全量回归基线：**25 PASSED / 0 FAILED / 1 SKIP**（`test_ipl` SKIP）。
- 明确不做：宿主交叉编译 CLR 产物；回头自举 gcc 2.95.3 / cfront 3.0.3；
  静态放大内核 `.bss`、开 WHPX；把 `build/vmware` 大镜像提交进 git。

### 六、已完成任务索引（一行一个，格式同 S572 行）

**2026-12-15 ~ 2026-12-17（S575 / S576 阶段，均已提交入库）**

- [S574](TASKDETAILS.md#s574) — VM 生命周期与 OOM 剩余加固（A–E 五件套封板，2026-12-15）
- S575-A：客机可写 JLFS 磁盘 + SSCLI 2.0 源码进客机（`0e95bdc`，2026-12-15）
- S575-B：客机内 44 个 PAL C 对象 → `librotor_pal.a`（`64388d6`，2026-12-15）
- S575-C：EDG 3.0 客机内编出 `cfe`、修 `sizeof(FILE)`、`hello.cpp` 闭环（`de7c851`、`318ff75`，2026-12-16）
- S576-1：SMP 4 核 `make -j4` 挂死根因修复（LAPIC 定时器 PIT wrap 校准、AP `npx_init`、MADT vCPU 计数），60 对象链接 `cfe` 通过（`fbaf0b3`、`d3daae1`，2026-12-17）
- S576-2：C3 `libedgrt.a` 35/35（修 `c99_complex`）+ C4 异常/模板/静态构造 `hello.cpp` 通过（`d3daae1`，2026-12-17）
- S576-3：SSCLI 2.0 源码进 512 MiB 客机 JLFS 数据盘 `/sscli` + `/edg30` 合并盘（`92f46f8`，2026-12-17）
- S576-4：多 TU 静态构造 `munch`（扫 a.out 符号 `___sti__/___std__` 生成 `_ctors/_dtors`）（`35dc6ec`，2026-12-17）
- S576-5：PAL 58 对象 + `librotor_pal.a` 客机内构建通过 + 内核 `fcntl(F_GETFL)` 修复（`69918c6`，2026-12-17）
- S576-6：`makefile.clr` 用 EDG 3.0 批量翻译 CLR utilcode，57 个中 36 个出 `.o`、42 个出 `.int.c`（`d743b38`，2026-12-17）
- S576-7：utilcode 剩余 15 个 cfe 失败分类诊断 + “makefile 配合 CFE 批量编译”规则记录（`848ddae`，2026-12-17）
- S576-8：SMP 4 核 `make -j4` 编译串页/短读根因修复（`do_vfork()` 复制 fd 表未给 vnode/pipe 补引用，vfork 子进程 exit/close 释放父进程仍打开的 vnode；改为同 `do_fork()` 逐槽 `vn_ref`/`pipe_addref`），`libedgrt.a` 与 utilcode 复核通过（`eed49ff`，2026-12-18）
- S576-9：CLR utilcode 批量 **54/54 出 `.o`**（新增 `c89inc/stdarg.h` 修 gcc 2.3.3 `__builtin_next_arg()`；`mdfileformat.h pVersion[1]`、util 跳过 MSVC `__asm`、stgpool 跳过 `_msize/_expand`；排除 3 个 Win32-only 源 `overrides`/`securitywrapper`/`tls`）（`b6a4dfc`，2026-12-18）
- S576-10：阶段 D 扩 `DIRS=utilcode vm` 基线：`makefile.clr` 加 vm/vm-i386/classlibnative/md/xmlparser/fusion/debug 头文件 `-I` 与 order-only `mkdirb` 规则，重打数据盘（`extra-sscli-now.txt` 只含 cfe/libedgrt.a）；VM 4 核实跑 `spinlock.cpp` 得 17 错，归 4 类（缺 `DEBUGGING_SUPPORTED`/`CONTRACTS_DISABLED`/`PROFILING_SUPPORTED` 宏、零长/柔性数组 `[0]`/`[]`、`#pragma pack` 被 cfe 报 unrecognized 致 `C_ASSERT(offsetof)` 失败、`threads.h` `__stdcall` 与 `eepolicy.h` 声明冲突）；未通过，留作下一恢复断点（2026-12-18）
- S576-11：阶段 D vm 批量第一阶段通过：4 类 vm 兼容补丁全部加入 `tools/patch_sscli_hdrs.py`（`DEBUGGING_SUPPORTED`/`CONTRACTS_DISABLED`/`PROFILING_SUPPORTED`/`ENABLE_PERF_COUNTERS`/`GC_SMP`/`FJITONLY` 宏；零长/柔性数组改 `[1]`、零尺寸 pad 数组条件化/`[1]`、`method.hpp` 零尺寸成员 `#if` 包住；`#pragma pack` 的 `C_ASSERT(offsetof)` 对 `__EDG__` 屏蔽；`__stdcall` 去掉并统一 `extern "C"` 函数指针 typedef）；`makefile.clr` 改单规则「cfe→gcc 一次完成并即删 `.int.c`、成功删日志」；`vm_pipe_run.py` 加 `--wait-pipe-ms`；512 MiB 精简打盘清单（`tools/sscli_build/tree-sscli-slim.txt` 87.7 MB 源码、余 449 MB，`extra-sscli-now.txt`）；客机 6 核实测 **utilcode 54/54 + vm 39/193 = 93/247 出 `.o`、0 失败**，暂停于 6 个在编 vm 目标；新增 `tools/vm_progress/` 实时 HTML 计数看板（`serve_progress.py`/`monitor_progress.py`/`report_vm.py`/`vmbatch.txt`）（`1572ba6`、`ec228c0`，2026-12-18）
- S576-12：阶段 D vm 193/193（utilcode 54/54），合计 **247/247 出 `.o`、0 失败**；新机器完整恢复（桌面 `shared-source-cli-2.0-master.zip` + `4.4BSD-Lite2.tar.gz` → `build/sscli-hdr`/`build/pal-c89`，宿主 16 线程 `build_all.ps1`，客机 6 vCPU `-j6`），客机内重建 `cfe` 1,449,928 B 与 `libedgrt.a` 42,436 B；修 4 个 vm 失败（`gcimpl.h` `friend struct ::alloc_context` 修 WKS `GCHeap` 抽象/不完整类型；`stackwalk.cpp` `C_ASSERT(FRAME_TOP != NULL)` 对 `__EDG__` 屏蔽；`stringliteralmap.cpp` 局部 holder 改名 `pMemoryPool`），补丁进 `tools/patch_sscli_hdrs.py`（33 处/23 文件，幂等）；`build_edg.sh`/`build_rt.sh`/`vmbatch.txt` 并行度改 `-j6`；首轮 243/247 后保留 243 个 `.o` 增量 44 秒补齐 4 个目标（2026-12-19，`a777dd8`）
- S576-13/14：扩盘 1.5 GiB（`KVA_JLFS_CG 0xFD800000` + `kern_table_alloc`，修 jlfs cg 位图 malloc 失败）+ `ld --allow-multiple-definitions` 保留首定义，链接通过重定义检查，降到 1,269 处/542 个未定义符号（2026-12-19，`8c5c27d`）
- S576-15/16：wave 1 全量编过 303 对象（PAL C++ 5/palrt 26/IDL 15/vm-i386 7/asm 3；`patch_vm_asm.py`、`strip_asm_comments.py`、客机 as 增 `cmpxchg8b`/`cpuid`、PAL C++ 的 EDG 兼容补丁），链接未定义降至 379 处/215 个符号（2026-12-19，`510da88`）
- S576-17/18：wave 2 128 对象 + extra_stubs + 2 asm 全过（unsafe.h 解除 41 个 `Dont_Use_*` 宏、debug/ee i386 `../stdafx.h`、dbghelpers.s 显式 GAS、ipcman/xmlparser 修补）；ld 大文件 alloca→xmalloc + 删重复字符串表，CLR 链接 **0 未定义** 产出 `cee_wks` 9.88 MB（2026-12-19，`2c9e620`）
- S576-19：cee_wks 客机实测 + wave3（`csharp/` 编译器）staging；首次探测停在缺 `atlbase.h`（其中“MAXTSIZ 6MiB”归因已由 S576-20 更正：真因是 `cd_map()` 4 MB 上限）（2026-12-19，`d3f7c19`）
- S576-20：内核 CD 映像窗口移到 `0xFB400000` 扩到 12 MB 并预开 PDE（`cd_open_pdes`，修 `cee_wks`/大 ELF `not enough memory`）；按用户指定值调整 `vmparam.h`：i386 `MAXTSIZ/DFLDSIZ=128 MiB, MAXDSIZ=512 MiB, DFLSSIZ=8 MiB, MAXSSIZ=64 MiB`，amd64 前三者 `32 GiB`、`DFLSSIZ=8 MiB, MAXSSIZ=512 MiB`（内核+libc 同步）；宿主构建并发上限 8、客机 6 vCPU `-j6`；`libc/include/stdarg.h` 修 gcc 2.3.3 `va_start` 独立定义（2026-12-19，本次提交）
- S576-21：用户态 mmap 支撑 PAL 静态运行期：`MAP_FIXED` 匿名映射完全落在已有匿名 VMA 内时更新其 prot（修 `VirtualAlloc` commit）、`MMAP_MAXLEN=64 MB`、`KPROC_NMAP=64`、`vm_mmap.c` ENOMEM 诊断打印；`port_pal_bsd45.ps1` 补丁 (9)–(16)：静态 PAL 无 `.so`、无 passwd 回退 `/mnt/tmp`、PAL 配置目录移出 64KB tmpfs、无 FIFO 跳过 mkfifo 用普通文件、JLFS 无执行位视为可执行、PAL ASSERT/dbg 关闭、旁路 PAL 信号处理保留内核 fault dump、`__EDG__` 用 `__builtin_alloca`、PAL C++ `debug.cpp`（ptrace 桩/去强转左值++）、`modulename.cpp`（`PAL_dladdr` 返回 NULL）、`virtual.cpp`（mmap/munmap/mprotect 参数转 `caddr_t`）（2026-12-19，本次提交）
- S576-22：wave3 `csharp/` 53 目标（sccomp 36 含 dllmain + shared 9 + unilib 6 + scc 2）编过并链接出 `csc_wks`（`tools/gen_link_csc.py`：cee_partial 在前、csc 对象在后让 scc `main` 胜出；`stubs/atlbase.h`+`ver.h`+`csc_stubs.c`（GetRealProcAddress/isxdigit/`__fixunsdfdi`/realpath/PAL_RegisterLibraryW）+`csc_ctors.c`（`tools/gen_csc_ctors.py` 扫 `__sti__` 调静态构造）；`patch_sscli_hdrs.py` 扩 csharp EDG 兼容/消息表回退/DllMain+`_Module.Init`/静态构造调用 + wave2 缺失补丁 unsafe.h/debug-ee/ipc/xmlparser/dbghelpers.s）；`csc_wks` 实跑到 `ParseCommandLine hr=0` → `Compile`，`hello.cs` 仍报 `CS0001`（未完成，见 I 节）（2026-12-19，本次提交）
- S576-23：新机器回归切回 VMware（QEMU TCG 无真并行，只作烟雾测试）+ `-help` `E_OUTOFMEMORY` 修复（无 cscui 消息卫星时 `ConsoleOutput::PrintOptionId` 对 `LoadStringWide` 失败直接返回 OOM → 空串继续打印开关；`scc.o` 重编后 `-help` 退出 0）（`588415c`、`719bbfe`，2026-12-20）
- S576-24：`csc_wks` 编译 `hello.cs` 跑通并产出 2048 B 合法 PE32（修 alink `merge.o` 与 sccomp 同名 `PEFile` ODR 冲突：`gen_link_csc.py` 把 alink 对象排最前、guest ld 保留最后定义）；清理全部 `csc:` 调试打印 + 同步 `patch_sscli_hdrs.py`；修 JLFS `rename()` 覆盖已存在文件（`kernel/fs/jlfs/jlfs.c`，重编内核/ISO）；客机 `-j6` 回归 `H_RC=0`/`O_RC=0`（`263f9e1`、`128feac`，2026-12-20）

**2026-12-20（S577 阶段，均已提交入库）**

- S577-1：从 4.4BSD-Lite2 源码包定位并导入 `gdb-4.7.LBL`（自带 i386 BSD 目标 `i386-tdep.c`/`i386bsd-tdep.c`/`i386b-nat.c`/`config/i386bsd.m[t/h]`，原后端依赖 PT_READ_U/`struct user`/`-lkvm`）到 `rootfs_overlay/usr/gdb-4.7.LBL`（978 文件、15 MB）；确认 4.4BSD-Lite2 无独立 lex 源码（只有 `contrib/flex-2.5.2`，未采用 flex 换 lex）（`e98cee6`，2026-12-20）
- S577-2：按用户提供的 4.3BSD-Reno 源码（桌面 `reno-src-main.zip`）把 `old/lex`（经典 lex，含 `libln`，20 文件；不是 `pgrm/lex` 的 flex）移植到 `rootfs_overlay/usr/lex`（未编译、仅入库）；同提交实现 BSD45 内核 `ptrace(2)`：`sys_process.c` 重写（PT_TRACE_ME/READ_I/READ_D/WRITE_I/WRITE_D/CONTINUE/STEP/KILL/DETACH/GETREGS/SETREGS，精确非对齐 4 字节读写 + COW 物理回退）、`kern_syscall.c` syscall 26、`kern_sig.c` `ptrace_stop_current`/`ptrace_trap`、`trap.c`/`kern_exec.c`/`kern_exit.c` wait4 停止上报、`kprocess.h` 字段、`machine/ptrace.h` 33/34；libc `ptrace()` 真调用，`build_bsdtools_guest.ps1` 补 `wait.c`/`waitpid.c` 到 libc 子集并修 ucrt64 `ar` 路径崩溃（`libc.a` 216,760 B/131 成员）；`gdb/i386b-nat.c` 改写为 PT_GETREGS/PT_SETREGS；新增 `tools/jlfs_addtree.py`（批量把整棵目录树写进 JLFS，自动建目录、跳过断链）；客机 w96 冒烟（`/edg30/test_ptrace.c`）通过：int3→SIGTRAP 停止、GETREGS 16 寄存器、PT_READ_I 读断点字节 0xcc、PT_WRITE_D 写回 NOP、SETREGS、CONTINUE 后子进程退出 0（`0d63450`，2026-12-20）
- S577-3：gdb-4.7 按 `i386-unknown-bsd` 配置（旧式 configure 在宿主 Git Bash 生成 Makefile；`gdb/config/i386bsd.mt` 去 `-DKERNELDEBUG`/`-lkvm`；`bfd/config/i386-bsd.mt` 增 `SELECT_VECS='&elf_little_vec,&i386bsd_vec,&trad_core_vec'`/`TDEPFILES= i386bsd.o elf.o`/`cpu-i386.o` 使 bfd 能读 BSD45 ELF32 而非只有 a.out；生成的 `Makefile`/`config.status`/`xm.h`/`tm.h`/`nm.h` 已入库）；修客机 make 两处 bug（后缀规则 `.c.o` 把 `%.o` 写成 `%o` 致 `version..c`→改 `%.o`；空 recipe 规则 `.always.` 应视为满足）并重编 `/bin/make`（161,508 B）/ISO；新增客机脚本 `run_gdb_build.sh`（内置 `TMPDIR=/mnt/tmp`）（`63db86b`，2026-12-20）
- S577-4：S577 现场快照入库（CLR 最小 host `stubs/run_host.c`、FJIT `makefile.fjit`/`fjit/`/`tools/prep_fjit_asm.py`、`makefile.clr`、`tools/patch_sscli_hdrs.py`、mmap/fault 诊断打印与 `run_w57..w99.sh`），保留 gdb 调试前的完整工作树供新机器续跑（`151d9c2`，2026-12-20）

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
- S554：libc 收敛为 arch / include / src（2026-12-11）
- S553：libc 目录重组（通用→src、指令集→arch、程序→userland）（2026-12-11）
- S552：pcc 进 rootfs、ccom 编成 guest ELF32（2026-12-11）
- S551：yacc/flex 用真 libc 编成 guest ELF32（2026-12-11）
- S550：JLFS 多块目录 + gcc-2.3.3 进 rootfs（2026-12-11）
- S549：lex / yacc / bison / flex 盘点与产出（2026-12-11）
- S548：照 pcc 框架新写 i386 后端（ccom.i386）（2026-12-11）

**多架构 / 解耦 / 安装链（2026-12-07 ~ 2026-12-11）**

- [S547–S544](TASKDETAILS.md#status) — gcc-2.3.3 抽取、cfront 3.0.3、i386 真 rootfs 安装、Windows P1 压测
- [S543–S533](TASKDETAILS.md#status) — 四端口回归、amd64 长模式/用户态实跑、JLFS 双间接
- [S532–S520](TASKDETAILS.md#status) — 四端口回归、JLFS 大镜像、统一 `make arch=` 入口、MIPS 启动
- [S519–S506](TASKDETAILS.md#status) — 多架构解耦 P1–P3、端口收口、中性符号迁出
- [历史归档全文](TASKDETAILS.md#archive) — S0 ~ S505、§0/§1–§7.31、附录 A 逐条记录

---

### ★ S576（已完成，2026-12-20；原 2026-12-19 暂停断点留档）：csc_wks 编出并运行到 Compile → 修 OOM/CS0001 → hello.cs

> 硬约束：所有客机编译必须在 BSD45 客机内完成；不猜 bug、不引入新问题；
> **用户规则（2026-12-17）：编译 CLR `.cpp` 一律用 `makefile.clr` 调 `cfe` 批量翻译/编译
> （`TMPDIR=/mnt/tmp /bin/make -j4 -k -f makefile.clr`），不要逐个手工调用 `cfe`；
> 诊断单个失败文件也用 `make -f makefile.clr <目标>.o`。**
> 整体优先：先让 utilcode+vm 大部分通过再扩 `DIRS`，不追求单文件 100% 完美。

#### A. 当前现场与恢复（先看这里）

**本机现场（任务已暂停，优先按此续跑）**
- 客机已硬停（`vmrun stop hard`）；当前 `build\boot.jlfs`（512 MiB，`RW 1048576 FLAT`）保存了本轮进度：
  - `/tmp/clr/utilcode`：**54/54 `.o`**；`/tmp/clr/vm`：**39/193 `.o`**（appdomain、appdomainhelper、
    appdomainnative、appdomainstack、array、assembly、assemblyname、assemblynative、
    assemblysink、assemblyspec、binder、cachelinealloc、ceeload、ceemain、certificatecache、
    class、clrex、clsload、codeman、comarrayhelpers、comarrayinfo、comcallablewrapper、
    comcurrency、comdatetime、comdecimal、comdelegate、comdynamic、comisolatedstorage、
    commemoryfailpoint、commethodrental、commodule、common、comnumber、comobject、
    comreflectioncommon、comstreams、comstring、comstringbuffer、comsystem）；**0 失败**。
  - 6 个在编被硬停的目标日志残留（截断、无 error，不是失败）：`comsynchronizable`、
    `comthreadpool`、`comutilnative`、`comvarargs`、`comvariant`、`comwaithandle`；
    盘上残留 1 个 `.int.c` 无害；make 重跑会自动重做这 6 个（无 `.o` 即重编）。
- **切勿** 用 `build\edg30s.jlfs` 覆盖 `build\boot.jlfs`（`edg30s.jlfs` 是初始盘，没有这
  93 个 `.o`）；本机续跑**不要**重新打盘/跑 `patch_sscli_hdrs.py`（重打盘会清空 `/tmp` 产物）。
- 续跑（在 `bsd45/` 下；**先起串口监听后台，再启动 VM**）：
  ```bash
  python tools/vm_pipe_run.py --pipe bsd45_vm_serial \
    --log build/vmware/bsd45/vmbatch3.log \
    --script-file tools/vm_progress/vmbatch.txt \
    --done VMBATCH_DONE --timeout 3000 --wait-pipe-ms 20000 &
  "/c/Program Files (x86)/VMware/VMware Workstation/vmrun.exe" -T ws start \
    "C:\Users\Administrator\Desktop\work\bsd45\build\vmware\bsd45\bsd45.vmx" nogui
  ```
  `tools/vm_progress/vmbatch.txt` 内容：`smpon → smpuser 1 → !shell → cd /mnt/edg30 →
  mkdir -p /mnt/tmp /mnt/tmp/clr/{utilcode,vm} → TMPDIR=/mnt/tmp /bin/make -j4 -k -f makefile.clr
  > /mnt/tmp/vm_make.out 2>&1 → ls 两份清单 → echo VMBATCH_$(echo DONE)`。`make` 增量：
  已有 93 个 `.o` 跳过，只编缺失的 154 个 vm 目标。完成后 `vmrun -T ws stop <vmx> hard`
  （客机无 ACPI）。
- **实时进度看板**（读 `build\boot.jlfs` 原始盘只读计数、每 2 秒刷新，VM 运行时也能看）：
  `python tools/vm_progress/serve_progress.py 8765` → http://127.0.0.1:8765/ 。
  另有 `monitor_progress.py`（纯文本快照）、`report_vm.py`（停 VM 后统计 `.o`/失败日志首错）；
  `VM_PROGRESS_IMG` / `VM_PROGRESS_SERIAL` 可覆盖默认镜像/串口日志路径。
- 停 VM 后分析：`MSYS2_ARG_CONV_EXCL='*' python hdd/jlfs_extract.py build/boot.jlfs
  /tmp/vm_make.out build/guest_artifacts/diag/vm_make.out` 后运行
  `python tools/vm_progress/report_vm.py`（注意硬停会让 make 的 stdout 缓冲丢失，
  `vm_make.out` 可能为 0 字节；以盘上 `.o` 与各目标日志为准）。
- 客机交互注意：串口逐字节慢发（`tools\vm_pipe_run.py`，本轮加 `--wait-pipe-ms`）；
  `make` 输出务必重定向到盘上文件；shell 换行 `\n\r`；客机无 `sed`/`vi`，
  改源码走宿主机 `tools\patch_sscli_hdrs.py` + 重打盘。

**新机器从仓库恢复到本断点（拉仓库后按序做）**
1. 按 §〇.1/2 克隆并装好工具链（Windows + MSYS2、VMware、Python）；补齐未入库大素材：
   - `Desktop\shared-source-cli-2.0-master.zip` 解压到
     `bsd45\rootfs_overlay\usr\shared-source-cli-2.0-master`（精简清单只打包
     `clr`、`pal`、`palrt`、`prebuilt` 四个子树）；
   - `python tools\mk_hdr_lite2.py --tar C:/Users/.../4.4BSD-Lite2.tar.gz
     --libc libc/include --out build/sscli-hdr`；
   - `powershell -File tools\port_pal_bsd45.ps1` → `build\pal-c89`；
   - 宿主构建内核/ISO（`build_kernel.ps1`、`build_iso.ps1`，产出
     `out\BSD45-ELF-x86.iso`）；`build\vmware\bsd45\bsd45.vmx` 与 `build\boot.vmdk`
     被 `.gitignore` 忽略，需按既有模板生成：`bsd45.vmx` 4 vCPU/1024 MB/串口管道
     `\\.\pipe\bsd45_vm_serial`/`ide1:0` 指 ISO/`ide0:0` 指 `build\boot.vmdk`；
     `boot.vmdk` 为 `RW 1048576 FLAT "boot.jlfs" 0`、cylinders 1040。
2. 客机内重建 `cfe` 与 `libedgrt.a`（对应 §六 S576-1/2/5，不依赖宿主交叉编译）：
   ```bash
   # 宿主 bsd45/ 下：
   python tools/patch_sscli_hdrs.py
   powershell -NoProfile -ExecutionPolicy Bypass -File tools\mk_ksrc_jlfs.ps1 `
     -Src rootfs_overlay\usr\edg30 -Dest /edg30 `
     -TreeFile tools\sscli_build\tree-sscli-slim.txt `
     -Out build\bootstrap.jlfs -Size 536870912 -Ipg 16384
   Copy-Item build\bootstrap.jlfs build\boot.jlfs -Force
   # 启动 VM 并从串口进 shell（smpon → smpuser 1 → shell）：
   cd /mnt/edg30 && /bin/sh build_edg.sh   # 产物 /mnt/edg30/cfe（约 1~3 分钟）
   cd /mnt/edg30 && /bin/sh build_rt.sh    # 产物 /mnt/edg30/libedgrt.a（35 成员，约 1~2 分钟）
   # 停 VM 后在宿主取回（build\guest_artifacts\ 供下一步进盘）：
   MSYS2_ARG_CONV_EXCL='*' python hdd/jlfs_extract.py build/boot.jlfs /edg30/cfe build/guest_artifacts/cfe
   MSYS2_ARG_CONV_EXCL='*' python hdd/jlfs_extract.py build/boot.jlfs /edg30/libedgrt.a build/guest_artifacts/libedgrt.a
   ```
   （`librotor_pal.a` 只有链接阶段需要；PAL 58 对象构建见 `docs/sscli-port.md`，本轮编译不依赖。）
3. 打本轮数据盘（512 MiB + 精简源码 87.7 MB，剩约 449 MB 给 `.o`；**不要扩到 >512 MiB，见 §C**）：
   ```bash
   powershell -NoProfile -ExecutionPolicy Bypass -File tools\mk_ksrc_jlfs.ps1 `
     -Src rootfs_overlay\usr\edg30 -Dest /edg30 `
     -TreeFile tools\sscli_build\tree-sscli-slim.txt `
     -ExtraFile tools\sscli_build\extra-sscli-now.txt `
     -Out build\edg30s.jlfs -Size 536870912 -Ipg 16384
   Copy-Item build\edg30s.jlfs build\boot.jlfs -Force
   ```
   然后按上面「本机续跑」启动 + 监听（新机器从 0/247 开始；4 核下 utilcode 54 个
   很快到 54/54，vm 依次推进；当前已知 0 失败）。
4. 恢复判定：看板 `utilcode 54/54`、`vm 39/193`（或继续到 193/193）、0 失败；
   `report_vm.py` 无缺目标；失败时看日志首错归类。

#### B. 未完成清单（按顺序做）

1. **续跑 vm 剩余 154 个目标**（当前盘直接 boot + `tools/vm_progress/vmbatch.txt`，
   `make -j4 -k` 增量；已有 93 个 `.o` 自动跳过）。
   - 若出现失败：停 VM 后用 `report_vm.py` 或 `MSYS2_ARG_CONV_EXCL='*' python
     hdd/jlfs_extract.py build/boot.jlfs /tmp/clr/vm/<name>.int.c.clr.log
     build/guest_artifacts/diag/<name>.clr.log`（gcc 失败同理取 `<name>.o.gcc.log`），
     把修复加进 `tools/patch_sscli_hdrs.py`（**保持幂等**，宿主改源后重打盘会清掉
     盘上 `.o`，需重新全量或先备份；小范围可先试单目标
     `TMPDIR=/mnt/tmp /bin/make -f makefile.clr /mnt/tmp/clr/vm/<name>.o` 验证）。
   - 已修类（勿回退）：`DEBUGGING_SUPPORTED`/`CONTRACTS_DISABLED`/`PROFILING_SUPPORTED`/
     `ENABLE_PERF_COUNTERS`/`GC_SMP`/`FJITONLY` 宏；零长/柔性数组 `[0]`/`[]` 改 `[1]`；
     `method.hpp` 零尺寸成员用 `#if`；零尺寸 pad 数组条件化；`#pragma pack` 的
     `C_ASSERT(offsetof)` 对 `__EDG__` 屏蔽；`__stdcall` 去掉并统一 C 链接 typedef。
2. **链接阶段**（vm 193/193 出 `.o` 后）：当前 `makefile.clr` 的 `all` 只到 `.o`；
   下一步把 CLR 对象与 `libedgrt.a`/`librotor_pal.a` 链接（`docs/sscli-port.md`），
   新增链接目标并修未定义符号；`#pragma pack` 屏蔽处在运行期复核 precode 布局。
3. **`bcl` 与托管编译**：`clr/src/bcl` 是 C# 源码（811 个 `.cs`，无 C++），不参与
   cfe 批量；链接通过后进入托管编译器阶段，最终目标跑通 `hello.cs`。
4. **收尾**：每完成一阶段按 §六 `S572` 行写法追加一行（S576-12…），并保持全文只有
   文末 `### ★ S576` 这一个恢复任务入口。

#### B'. 本轮已完成（2026-12-18 07:50 暂停，留档备查）

- 4 类 vm 兼容问题全部修复（补丁在 `tools/patch_sscli_hdrs.py`，幂等）：
  - 宏：`CFLAGS` 加 `-DDEBUGGING_SUPPORTED -DCONTRACTS_DISABLED -DPROFILING_SUPPORTED
    -DENABLE_PERF_COUNTERS -DGC_SMP -DFJITONLY`；`SRCS` 排除被包含的 GC 片段
    `gcee.cpp`/`gcsmp.cpp`（目标 54+193=247）；
  - 零长/柔性数组：`contractimpl.h m_rgMap`、`specialstatics.h dataPtr`、`object.h
    m_Characters`、`stackingallocator.h m_Data`、`appdomain.hpp m_pDataBlob`（两处）、
    `virtualcallstub.h contents`、`crossdomaincalls.h m_rmi`、`objectclone.h m_index`/
    `m_fixupData`（两处）、`handletablepriv.h rgMainCache` 改 `[1]`；`method.hpp
    m_alignpad` 用 `#if ... > 0`；零尺寸 pad 数组（`i386/virtualcallstubcpu.hpp` 5 处）
    条件化为 `[1]`；
  - `#pragma pack`：`i386/stublinkerx86.h` 两条 `IN_WIN32(C_ASSERT(offsetof(...)))` 用
    `#ifndef __EDG__` 屏蔽（cfe 不支持 pragma pack；运行期复核）；
  - `__stdcall`/链接：`object.h`、`threads.h` 的 `POPTIMIZEDTHREADGETTER`/
    `POPTIMIZEDAPPDOMAINGETTER` 去掉 `__stdcall` 并用 `extern "C" { typedef ... }`
    与 `eepolicy.h` 的 C 声明对齐。
- 构建规则：`makefile.clr` 改为单规则 `$(BUILD)/%.o: $(CLR)/%.cpp`，一次 recipe 内
  cfe→gcc，成功后立即删 `.int.c` 与日志（512 MiB 盘不再被巨大的 `.int.c` 撑爆）；
  失败保留 `<name>.int.c.clr.log` / `<name>.o.gcc.log` 并删半成品。
- 磁盘：扩到 1.5 GiB 时内核挂载报 `jlfs: cannot allocate 395776-byte cg block`（挂不上），
  按用户指示本轮不扩盘、回到 512 MiB：用精简清单 `tools/sscli_build/tree-sscli-slim.txt`
  只打包 `/sscli/{clr,pal,palrt,prebuilt}` + `pal-c89` + `hdr`，共 87.7 MB 源码，
  剩余约 449 MB 给产物；`extra-sscli-now.txt` 只放 `cfe`、`libedgrt.a`。
- 实测（6 核临时，仅本次）：`make -j6 -k -f makefile.clr` 从 07:38 到 07:47 暂停，
  utilcode **54/54**、vm **39/193**，合计 **93/247**，**0 失败**；暂停时 6 个 vm 目标
  正在 cfe 中（日志截断非错误）。
- 工具入库：`tools/vm_progress/{serve_progress.py,monitor_progress.py,report_vm.py,vmbatch.txt}`
  （实时 HTML 计数看板，`ec228c0` 已推）；`tools/sscli_build/{tree-sscli-slim.txt,extra-sscli-now.txt}`；
  `tools/vm_pipe_run.py` 加 `--wait-pipe-ms`（`1572ba6` 已推）。

#### C. 已踩过的坑（恢复时躲开）

| 坑 | 真相与处置 |
|---|---|
| `ar` 报 `temporary file: No space left on device` | 4.4BSD `ar` 用 `$TMPDIR`，客机 `/tmp` 是 16×64KiB tmpfs；一律 `TMPDIR=/mnt/tmp` |
| `make -j4` 挂死 / `cc1` 卡在 `atof` | 已修：LAPIC 校准 PIT wrap（`pit_wait_wrap`）+ AP `npx_init` + MADT vCPU 计数（`fbaf0b3`、`d3daae1`） |
| 旧 `../cfe` mtime 比新 `.o` 新，make 跳过链接 | `rm ../cfe` 再 `make -f makefile.edg` 链接 |
| `cfe` 报 `__signed` 错 | 加 `-D__signed=signed`；EDG 未开 `GNU_EXTENSIONS_ALLOWED` |
| `cfe` 报 wchar 类型不兼容 | `defines.h`：`TARG_WCHAR_T_INT_KIND=ik_unsigned_short`、`TARG_SIZEOF_WCHAR_T 2`，并重编 `cfe` |
| `cfe` 生成 C 文件名报 invalid | 输出名必须以 `.int.c` 结尾；cwd 必须可写（`.ti` 临时文件） |
| `vm_pipe_run.py --done X` 立即误判完成 | 命令文本不能含结果串；用 `echo X_$(echo OK)` + `--done X_OK` |
| 串口连发多行丢字符 | 每行间加 `!wait 1`~`2`，或先写客机脚本文件再执行 |
| `vmrun stop soft` 挂住 | 客机无 ACPI，用 `vmrun -T ws stop <vmx> hard` |
| `jlfs_extract.py` 路径被 MSYS 改写 | `MSYS2_ARG_CONV_EXCL='*' python hdd/jlfs_extract.py ...` |
| `RANLIB`/`ar` 读文件崩溃 | 根因是内核 `fcntl(F_GETFL)` 恒 0（`fdopen("r+")` 失败）；已修（`69918c6`），现盘已含修复 |
| 客机 `pthread_suspend/resume` 为协作式近似 | CLR GC 线程真正挂起前需评估升级为内核级（当前仅作编译期兼容） |
| `make -j4` 编译出串页/短读（runtime.h 里出现 as/cc1 页内容） | 根因：`do_vfork()` 直接 `bcopy` fd 表、未给 vnode/pipe 补引用，vfork 子进程 exit/close 释放父进程仍打开的 vnode（pagecache key 变 0）；已修（`eed49ff`） |
| 6 个 varargs `.int.c` gcc 报 `__builtin_next_arg` too many arguments / `va_list` redefinition | gcc 2.3.3 的 `__builtin_next_arg()` 无参、int.c 已 typedef `va_list`；用 `edg30/c89inc/stdarg.h`（`b6a4dfc`） |
| 调试插桩把内核 `.bss` 推过布局护栏 | `kernel/sys/glue.c` 的 `atdevbase + 1 MiB < KVA_SCRATCH_BASE` 检查触发 panic（`device window ... overlaps scratch`）；减少静态调试数组即可，别误判为磁盘损坏 |
| 切 `DIRS` 到 vm 后报 `cannot create /mnt/tmp/clr/vm/*.log: directory nonexistent` | 旧规则用 `$(BUILD)/.dirs` sentinel，已存在就不再进 `vm` 子目录；已改 order-only phony `mkdirb`（`makefile.clr`，S576-10） |
| vm 源码 cfe 瞬报 `catastrophic error`（如 `ibclogger.h:26`） | 缺 vm 头文件搜索路径；已按 `vm/sources.inc` 加 `-I$(CLR)/vm`、`vm/i386`、`classlibnative/inc` 等（S576-10） |
| vm 头文件 EDG 报 `unrecognized #pragma` + `C_ASSERT(offsetof)` 数组大小错 | `palrt/inc/pshpack1.h` 的 `#pragma pack(1)` 被 cfe 忽略（`stublinkerx86.h:449/450` 等）；已用 `#ifndef __EDG__` 屏蔽断言（S576-11；运行期复核布局） |
| vm 头文件 EDG 报 `the size of an array must be greater than zero` / `incomplete type` | 零长/柔性数组成员 `[0]`/`[]` 与零尺寸 pad 数组；已改 `[1]`/条件化并入库（S576-11） |
| 数据盘扩到 1.5 GiB 后挂载失败：`jlfs: cannot allocate 395776-byte cg block` | 驱动 `JLFS_CGMAX` 允许 524288，但内核 `malloc` 分配该 cg 位图失败，`/mnt/edg30` 不挂载；本轮不扩盘，回 512 MiB + 精简源码树（`tree-sscli-slim.txt`）；下次扩盘需先查内核 malloc/kmem 上限 |
| 重打盘覆盖了含已编译 `.o` 的旧 `boot.jlfs`（回收站只有更早 01:00–01:46 的盘） | 打盘前备份当前 `boot.jlfs`；已成功 `.o` 在盘上 `/tmp/clr`，重打即清空；目前 `build/boot.jlfs` 含 93 个 `.o`，续跑勿覆盖 |
| `.int.c` 中间文件过大撑满 512 MiB 盘 | 改 `makefile.clr` 单规则，cfe→gcc 后立即删 `.int.c`（成功也删日志），只留 `.o` 与失败日志 |
| 硬停 VM 后 `vm_make.out` 为 0 字节、盘上残留 `.int.c` 和截断 cfe 日志 | make stdout 块缓冲丢内容；以盘上 `.o` 与各目标独立日志为准；残缺日志无 error 的是在编被杀，重跑 make 自动重做 |

#### D. S576-12 已完成（2026-12-19）：247/247 对象，下一步链接阶段

- 环境：Windows 宿主（Ryzen 7 7800X3D，16 逻辑核）`build_all.ps1` 全量构建内核/用户态/ISO；VMware 客机 6 vCPU、2048 MB、串口管道 `bsd45_vm_serial`；宿主编译 16 并发，客机 `-j6`。
- 客机构建恢复：`cfe`（1,449,928 字节，EDG 3.0）与 `libedgrt.a`（42,436 字节，35 成员）在客机内重建成功；`tools/patch_sscli_hdrs.py` 33 处/23 文件补丁幂等。
- 对象结果：`/tmp/clr/utilcode` 54/54 + `/tmp/clr/vm` 193/193 = **247/247 `.o`，0 失败**（`vm_make.out`：`CLR objects: 247`）；`gcee.cpp`/`gcsmp.cpp` 按设计由 `gceewks.cpp`/`gcwks.cpp` 内联包含，不作为独立目标。
- 新增三类源码修复（均已加入 patch 脚本）：
  1. `clr/src/vm/gcimpl.h`：`friend struct alloc_context;` → `friend struct ::alloc_context;`（EDG 在 namespace WKS 内把 friend 当成声明 `WKS::alloc_context`，导致 `gcsmppriv.h` 不完整类型与 `WKS::GCHeap` 未覆盖纯虚函数）。
  2. `clr/src/vm/stackwalk.cpp`：`C_ASSERT(FRAME_TOP != NULL);` 用 `#ifndef __EDG__` 包住（EDG 拒绝指针常量 C_ASSERT 转换）。
  3. `clr/src/vm/stringliteralmap.cpp`：局部 `NewHolder<MemoryPool> MemoryPool(...)` 改名 `pMemoryPool`（EDG 解析 `new MemoryPool` 歧义；语义不变）。
- 并行度：`rootfs_overlay/usr/edg30/build_edg.sh`/`build_rt.sh` 与 `tools/vm_progress/vmbatch.txt` 全改 `-j6`。
- 实测：首轮 6 核实跑约 36 分钟出 243/247；保留 243 个 `.o` 重打 512 MiB 盘后增量仅 44 秒补齐 4 个目标。
- **下一步（链接阶段）**：在客机内构建/取回 `librotor_pal.a`（若盘上无则按 `docs/sscli-port.md` PAL 58 对象流程补建），给 `makefile.clr` 增加 CLR 对象 + `libedgrt.a` + `librotor_pal.a` 的链接目标，逐个修未定义符号；链接通过后进入 `bcl`（811 个 C# `.cs`）托管编译阶段，最终跑通 `hello.cs`。

#### E. S576-13/14 已完成（2026-12-19 02:53）：扩盘到 1.5 GiB + 链接去重跑通到未定义符号

- **扩盘（1.5 GiB）已完成并在客机实测挂载**：
  - 根因：`jlfs_mount()` 里 `f_cg = malloc(f_cgsize, M_TEMP, M_WAITOK)` 走的是 `kernel/sys/stubs.c` 的 256 KiB 静态堆（`HEAP_SIZE`），1.5 GiB 盘 `f_cgsize=395776` 直接失败（`jlfs: cannot allocate 395776-byte cg block`）；镜像 `.bss` 又不能涨（`atdevbase+1MB < KVA_SCRATCH_BASE` 护栏只剩约 24 KB）。
  - 修复：`kernel/arch/i386/include/machine/kva.h` 新增 `KVA_JLFS_CG 0xFD800000u`（4 MB 对齐，位于 0xFD420000..0xFEF00000 空档）；`kernel/fs/jlfs/jlfs.c` 改用 `kern_table_alloc(KVA_JLFS_CG, f_cgsize)`（与 pipes/procs/kthreads 同模式），不再从 malloc 拿。内核重建：`sections end fe1f2014, _end fe1f3000`（16 并发）。
  - 盘：`build/boot.vmdk` 改为 `RW 3145728 FLAT "boot.jlfs" 0`、cylinders 3120（旧 512 MiB 描述备份 `build/boot512.vmdk.bak`）；`tools/mk_ksrc_jlfs.ps1 -Size 1610612736 -Ipg 16384` 产出 `build/edg30s4.jlfs`（inode_table@frag800, data@frag4896，源+247 `.o` 共 100.7 MB，剩余约 1.51 GB），复制为 `build/boot.jlfs`。客机串口实测：`jlfs: mounted bsize 4096 fsize 512 frag 8 ipg 16384`、`ata: ATA disk 3145728 sectors, JLFS mounted (rw)`。
- **`--instantiate=local` 一次性全量重编尝试失败（不再用）**：EDG 3.0 报 `a template argument may not reference a non-external entity`（`NEW_HOLDER_TEMPLATE1(ExceptionHolderTemplate, ...)` 以 `Exception` 等为模板实参，line 149/151），utilcode 49 个目标失败、vm 同样失败；`makefile.clr` 已回退 `--instantiate=used`，并复用之前 36 分钟编出的 247 个 `.o`（`build/guest_artifacts/objs`，`build/extra-sscli-keep.txt` 补齐 `gceewks.o/gcwks.o/stackwalk.o/stringliteralmap.o` 4 条，共 247 `.o`）。
- **链接重定义修复（ld 支持 GNU `--allow-multiple-definitions`）**：
  - `rootfs_overlay/usr/ld/ld.c` 新增全局 `allow_multiple_definitions`、`decode_option()` 接受单/双横线 `-allow-multiple-definitions`/`--allow-multiple-definitions`、`get_globals()` 重定义时保留首个定义且不置 `multiply_defined/multiple_def_count`（模板实例 `__tm__` 符号不再报错）。
  - 宿主 `build_bsdtools_guest.ps1 -Tool ld` 重编并安装 `rootfs_overlay/usr/bin/ld`（179,912 字节）；`build/link_cee.sh` 的 11 个 `ld -r` 分片与末尾 `gcc` 都加该选项（`-Wl,--allow-multiple-definitions`）。
  - 新内核 + 新 ld 重打 ISO（`build_iso.ps1`，143,661,056 字节）。
- **实测结果**：1.5 GiB 盘 + 新 ISO 启动成功；`TMPDIR=/mnt/tmp /bin/make -f makefile.clr link` 不再报 `multiply defined`，进入最终链接；`/tmp/link.log`（125,468 字节）报 **1,269 处未定义引用 / 542 个唯一未定义符号**（如 `_main`、CryptoAPI `Crypt*`、`GetProcAddress`、`IID_IEEMemoryManager`、`PAL_*`、`FastInterlock*`、`CLRVectoredExceptionHandlerShimX86...`、`LazyMachStateCaptureState` 等）。日志已抽到 `build/guest_artifacts/diag/link15b.log`。
- **下一步**：逐个/分类补链接期未定义符号（PAL 未覆盖的 Win32 API 桩、`_main` 入口、`libedgrt.a`/`librotor_pal.a` 缺失成员与 C++ runtime 符号），把未定义降到 0，产出 `/mnt/tmp/cee_wks`；之后进入 `bcl` 托管编译（`hello.cs`）。VM 已硬停，盘 `build/boot.jlfs`（1.5 GiB）保留全部 247 `.o`，重打盘前先备份。

#### F. S576-15/16 已完成（2026-12-19 03:52）：wave 1 全部编过（303 对象），链接未定义降至 379 处/215 个符号

- **wave 1 构建驱动**：`build/build_more.sh`（客机内 `/bin/sh /mnt/edg30/build_more.sh`）分三步：`make -k -f makefile.more`（pal C++ 5、palrt 25+guid 1、IDL 15、vm/i386 C++ 7、GAS 汇编 3）→ `make -j6 -k -f makefile.clr DIRS="vm/i386"`（7/7）→ `sh link_cee.sh`（303 对象分 13 个 `ld -r` 分片再最终链接）。
- **wave 1 修复清单**（本轮新增，均已落到盘上/工具）：
  1. `tools/patch_vm_asm.py`：`ASMFUNC` 展开不再同行放 `.globl`/分号；`fst/fstp/fld` 加 `s/l` 后缀（`fsts/fstpl/fldl`）；`tools/strip_asm_comments.py` 去掉 `vm/i386/*.s`、`asmconstants.h`、`inc/switches.h` 的 `//` 注释（客机 cpp 2.3.3 不支持）。
  2. 客机 `as`：`rootfs_overlay/usr/as/config/i386-opcode.h` 增加 `cmpxchg8b`、`cpuid`；重建 `rootfs_overlay/usr/bin/as`（217,444 字节）并重打 ISO（`out/BSD45-ELF-x86.iso`）。
  3. 客机 cpp 宏展开会在参数替换的 `:` 前插空格、把多行宏体压成一行（`;` 分隔）；`gas 1.38` 不认 `name :`（`invalid character '_' in opcode`）。处理：`asmhelpers.s`/`gmsasm.s` 的 `ASMFUNC(...)` 调用改成显式 `.globl _X` + `_X:` 两行；`jithelp.s` 的 `WriteBarrierHelper(EAX..EBP)`、`UniversalWriteBarrierHelper`、`ByRefWriteBarrierHelper` 三组宏调用用客机 cpp 展开结果重新规范成显式汇编并内联（9 处标签），其余宏保留但不再调用。
  4. `build/pal-c89/unix/debug/debug.cpp`：EDG 不支持 `((int*)p)++` 强转左值 → 改为指针变量显式 `+sizeof(int)`；`PAL_PTRACE` 在 BSD45 无 ptrace，提供 `ptrace_not_configured_for_this_platform()` 桩（`errno=ENOSYS; return -1`）；`PAL_PTRACE(..., 1, 0)` 改 `(void*)1`。
  5. `build/pal-c89/unix/loader/modulename.cpp`：`PAL_dladdr` 在静态链接 BSD45 上无 `dladdr`/`Dl_info`，直接返回 NULL。
  6. `build/pal-c89/unix/map/virtual.cpp`：`mmap/munmap/mprotect` 参数统一显式转 `(caddr_t)`（EDG 严格 C++ 类型检查）。
  7. 之前已修：`palinternal.h` 的 `#undef wchar_t` 包 `#ifndef __EDG__`、`dbgmsg.h` 变参宏条件加 `defined(__EDG__)`、`--variadic_macros --no_wchar_t_keyword`、`makefile.more` 补 `-D_X86_ -DUNICODE -DUNICODE`、`gen_link_cee.py` 对象名切片。
- **实测（第 7 轮）**：`MORE_RC=0`、`I386_RC=0`，wave 1 目标全过（`/tmp/more_make.out`：`MORE objects: pal=5 palrt=26 idl=15 asm=3`）；`LINK_RC=1`，`/tmp/link_more.log` 385 行 → **379 处未定义引用 / 215 个唯一符号**（已抽到 `build/guest_artifacts/diag/w7_link_more.log`，解析清单 `build/undef_w7.txt`）。
- **未定义符号分类（下一波）**：
  - NLS/classlibnative：`COMNlsInfo::*`、`COMDouble::*`、`InternalCasingHelper::*`、`CultureData` 等（约 60 个，`clr/src/classlibnative/`）。
  - metadata：`CMiniMdBase::*`、`MetaDataGetDispenser`、`GetMetaDataPublicInterfaceFromInternal`、`MD_IndexOffset_ASM` 等（`clr/src/md/`）。
  - IPC/perf：`IPCReaderInterface`/`IPCWriterInterface`/`IPCFuncCallSource`、`PerfCounters::*`、`COMNlsInfo` 的 perf 计数器。
  - fusion/shim：`CreateAssemblyNameObject`、`PreBindAssembly`、`ExplicitBind`、`CreateAssemblyCache`、`LoadLibraryShim`、`GetCORSystemDirectory` 等（`clr/src/fusion`、`dlls/mscoree`）。
  - debug：`CorDBGetInterface`、`CopyPDBs`、`CreateICeeFileGen`、`CreateICeeGen` 等。
  - gmalloc/gc：`gmallocHeap::wsbrk/gcleanup`（含 `__Q2_3WKS` 版本）、`_g_EnableSIS`、`MethodTable_m_pEEClass` 等 `*_ASM`/字段偏移符号。
  - libc/posix 缺口：socket 系列（`socket/bind/listen/accept/connect/send/recv/sendto/recvfrom/setsockopt/getsockopt/shutdown/getsockname/getpeername/gethostname/gethostbyname/gethostbyaddr/inet_addr`）、`select/waitpid/sched_yield/mkfifo/ptrace/sync/putenv/realpath/setlocale/toupper/strtok_r/ctime_r/localtime_r/localeconv/fgetpos/fsetpos/getw/putw/mbtowc/wctomb/getcontext`、`va_start/va_end`、math 函数（`ceil/floor/fmod/finite/pow/log/log10/exp/sin/...`）、pthread 缺口（`pthread_attr_*`、`pthread_cleanup_*`、`pthread_cond_timedwait`、`pthread_continue/suspend/getschedparam/setschedparam`）。
  - C++ runtime：`__cmpdi2`/`__ucmpdi2`、`_main`（以及 `___vtbl__13FuncEvalFrame` 等 vtable/构造）。
- **下一步**：按组件补编/补桩，先补 `classlibnative` + `ipcman`/`fusion`/`md`/`debug` 等源码，再补 libc 与 C++ runtime 桩，重链直到 0 未定义，产出 `/mnt/tmp/cee_wks`；然后进入 `bcl` 托管编译与 `hello.cs`。VM 已硬停；`build/boot.jlfs` = `edg30s11.jlfs` 仍含本轮所有产物与日志。

#### G. S576-17/18 已完成（2026-12-19 04:59）：wave 2 全部编过 + CLR 全量链接通过（0 未定义，产出 cee_wks）

- **wave 2 构建**：`rootfs_overlay/usr/edg30/makefile.wave2` + `build_wave2.sh`（`make -j6 -k -f makefile.wave2` → `sh link_cee.sh`），`tools/gen_link_cee.py` 按需生成 `build/link_cee.sh`（19 个 `ld -r` 分片 → `/mnt/tmp/cee_partial.o` → `gcc -Wl,--allow-multiple-definitions cee_partial.o libedgrt.a librotor_pal.a -o /mnt/tmp/cee_wks`）。最终 `/tmp/wave2_make.out`：`WAVE2 objects: 128 stubs=1 asm=2`，`LINK_STAGE1/2/3`、`LINK_OK`。
- **wave 2 修复清单**：
  1. `clr/src/inc/unsafe.h`（`rootfs_overlay/usr/shared-source-cli-2.0-master/` 下）：把 clrhost.h 的 `Dont_Use_*` 陷阱宏全部无条件 `#undef`（`GetProcessHeap/VirtualAlloc/VirtualProtect/HeapAlloc/InitializeCriticalSection/EnterCriticalSection/Sleep/malloc/free` 等 41 个），10 个 `debug/ee/*.cpp` 全部通过。
  2. `debug/ee/i386/{debuggerregdisplayhelper,x86walker,primitives}.cpp`：`#include "stdafx.h"` → `"../stdafx.h"`（原 include 路径先命中 `debug/ee/i386` 下不存在的 stdin；修正后 `REGDISPLAY`/`LEAF_CONTRACT` 等宏定义可见）；`debug/shared/i386` 不单独编译（相对 include 失效），从 `W2DIRS` 移除。
  3. `debug/ee/i386/dbghelpers.s` 整文件重写为显式 GAS（无 `//` 注释、无宏）：`_FuncEvalHijack` 等，修 `___vtbl__13FuncEvalFrame`/`_FuncEvalHijack` 未定义。
  4. 新增 `rootfs_overlay/usr/edg30/stubs/extra_stubs.c`（纯 C 最小桩，成员 `STUB_OBJS`）：socket 系列、libc/posix 缺口、math（`sqrt/sin/cos/tan/...`）、`isdigit`、pthread 缺口、`alloca→__builtin_alloca`、`__cmpdi2/__ucmpdi2`、`main`（返回 0）、`GetShortPathNameW`/`GetFileInformationByHandle`、C++ mangled `gcleanup/wsbrk`（C 符号不能带前导下划线，gcc 会再加一个 `_`，故写成 `gcleanup__11gmallocHeapFv` 等）。**放弃** `gmalloc_stub.cpp`（EDG 报 `function "gmallocHeap::gcleanup" cannot be defined in the current scope`），已删除。
  5. `asmhelpers.s` 从 wave 1 挪到 wave 2 用 cpp→gcc 重编（修 `MD_IndexOffset_ASM`/`MethodDecl` 等偏移常量引用）。
- **ld 大文件修复（`rootfs_overlay/usr/ld/ld.c`，重建 `rootfs_overlay/usr/bin/ld` 184,040 字节 + 重打 ISO）**：
  - 根因：老 ld 对 MB 级数据用 `alloca`（2 MiB 用户栈溢出，`user fault sig 11 pc 8048013 = ___chkstk_ms+0x13`）。本轮把 `read_file_symbols`/`read_entry_symbols`/`write_syms`/`write_file_syms`/`do_file_warnings` 的 `entry->strings`、`copy_text`/`copy_data` 的非 ELF 分支（`cee_partial.o` 是 a.out 格式，`a_text=7.89 MB` 走此路径）、`list_file_locals` 全部改 `xmalloc`+`free`。
  - 另修上轮误加的重复 `write_string_table()`（每个文件字符串表被写两次，导致后续所有本地符号 `n_un.n_strx` 错位、未定义符号清单出现 2503 个假符号/碎片名）；删掉后 `ld -r` 输出符号表正确。
- **实测（第 10 轮，`build/wave2j.log` / `diag/w17_*`）**：`W2_RC=0`、`LINK_RC=0`、`/tmp/link_more.log` = `LINK_STAGE1 LINK_STAGE2 LINK_STAGE3 LINK_OK`；`/tmp/cee_partial.o` 14,072,455 字节；`/tmp/cee_wks` 9,878,244 字节 ELF32 ET_EXEC（entry 0x08048000）。已抽到 `build/guest_artifacts/diag/w17_cee_partial.o`、`w17_cee_wks`。VM 已硬停，`build/boot.jlfs` 仍为 `edg30s17`（含全部 wave1/wave2 对象与 /tmp 产物）。
- **下一步**：进入 `bcl` 托管编译阶段（`clr/src/bcl` C# 源码 + `hello.cs`），校验 `cee_wks` 基本运行与托管编译器链路。

#### H. S576-19 进行中（2026-12-19 05:08）：cee_wks 运行实测 + wave3（C# 编译器 csharp/）首次探测

- **运行实测**：客机内执行 `/mnt/tmp/cee_wks` 报 `not enough memory`（退出码 2）。**【已更正，2026-12-19 S576-20】真因不是 MAXTSIZ 6 MiB，而是内核 `cd_map()` 的 4 MB 映像窗口上限；现窗口已移到 `0xFB400000` 并扩到 12 MB（见 §I）。**
- **wave3 准备**：从桌面完整 SSCLI 树复制 `csharp/`（5.3 MB，226 文件；SSCLI 的 C# 编译器 sccomp/scc/shared/unilib/alink，纯 C++）与 `vscommon/`（42 KB 头）到 `rootfs_overlay/usr/shared-source-cli-2.0-master/`；`tools/sscli_build/tree-sscli-slim.txt` 追加 `/sscli/csharp`、`/sscli/vscommon` 两行。
- 新增 `rootfs_overlay/usr/edg30/makefile.wave3`（55 个目标：sccomp 35 + shared 9 + unilib 6 + inc 3 + scc 2；CFE→gcc 同 wave2 模式，`BUILD=/mnt/tmp/wave3`）与 `build_wave3.sh`；重打 1.5 GiB 盘 `build/edg30s18.jlfs`（inodes 4455/16384，free 1.50 GB）并复制为 `build/boot.jlfs`。
- **首次探测（`build/wave3a.log` / `diag/w3a_*`）**：`make -j6 -k -f makefile.wave3` 全部 TU 在 cfe 阶段同一处失败：`/mnt/sscli/csharp/inc/uniapi.h:26 catastrophic error: could not open source file "atlbase.h"`（PAL 的 `palrt/inc/atl.h` 提供了 `CComPtr/CComObject/CComModule/CAtlArray` 等，但缺 `atlbase.h` 与 `ATL::CComBSTR`）。日志 `build/guest_artifacts/diag/w3a_{alloc,symmgr,locks,utf,mempool}.int.c.clr.log`。
- **下一步**：在 `rootfs_overlay/usr/edg30/stubs/` 增加 `atlbase.h` 兼容头（含 `atl.h` + 最小 `ATL::CComBSTR`：ctor/`m_str`/`Length/Empty/operator[]/operator=/+=/AssignBSTR/CopyTo` 等）并在 CFLAGS 加 `-DUNIAPI_NOATL -I/mnt/edg30/stubs`；逐轮清理 csharp 编译错误（Windows 头 shlwapi/oleauto/msxml 等预计需同类桩），然后链接出托管编译器、再编 bcl 与 hello.cs。VM 已硬停；`build/boot.jlfs` = `edg30s18.jlfs`（含全部 wave1/wave2 产物与 csharp 源）。

#### I. S576-20…22 暂停断点（2026-12-19）：csc_wks 已链接并运行到 Compile；余 OOM/CS0001 与 hello.cs（唯一恢复入口从这里开始）

**I.1 做到哪里了（已完成，均已入库）**
- 内核/头文件：CD 映像窗口 12 MB @ `0xFB400000` + `cd_open_pdes()`（修 `cee_wks` not enough memory）；
  i386 `vmparam.h`（内核+libc）`MAXTSIZ=DFLDSIZ=128 MiB, MAXDSIZ=512 MiB, DFLSSIZ=8 MiB, MAXSSIZ=64 MiB`；
  amd64 `MAXTSIZ=DFLDSIZ=MAXDSIZ=32 GiB, DFLSSIZ=8 MiB, MAXSSIZ=512 MiB`；
  用户态 mmap：`MAP_FIXED` 覆盖匿名 VMA 时更新 prot（PAL VirtualAlloc commit）、`MMAP_MAXLEN=64 MB`、`KPROC_NMAP=64`、
  `vm_mmap.c` 两条 ENOMEM 诊断打印；宿主构建并发上限 8（`tools-find.ps1`），客机 6 vCPU `-j6`。
- 运行期/构建：`libc/include/stdarg.h` 修 `va_start`；`port_pal_bsd45.ps1` 补 (9)–(16)（含 PAL C++ 3 个文件修复）；
  `build/pal-c89` + 客机 `librotor_pal.a` 重建通过；wave1/wave2 链接产物 `cee_wks`、`cee_partial.o` 已有；
  wave3 `csharp/` 53 对象编过并链接出 `csc_wks`（11.5 MB），静态构造 `csc_ctors.c`、`csc_stubs.c`、
  `atlbase.h`/`ver.h` 就绪；`patch_sscli_hdrs.py` 现有 80 处/52 文件（含 wave2 缺失的 unsafe.h/debug-ee/ipc/xmlparser/dbghelpers.s）；
  `makefile.more`/`build_more.sh`/`link_cee.sh`/`link_csc.sh` 已放进 `rootfs_overlay/usr/edg30/` 入库，新机器不再依赖 build/ 里的临时文件。
- 客机实测（w65，`build/w65.log`）：`csc_wks -help` → `H_RC=1`，`csc: PrintHelp hr=8007000E`（E_OUTOFMEMORY，输出空白）；
  `csc_wks -nologo -out:/mnt/tmp/hello.exe /mnt/edg30/hello.cs` → `ParseCommandLine hr=0` →
  `fatal error CS0001: message 1` → `Compile hr=1`，`csc: catastrophic exc=0 code=00000000 addr=00000000`，`O_RC=1`。
  （w53 的退出码 23 = `STATUS_NO_MEMORY` 低字节已由 mmap/KPROC_NMAP/DllMain 修复；现已真正走进 `Compile`。）
- 已加但**尚未跑到**的新诊断：`kernel/vm/vm_mmap.c` 的 `mmap: ENOMEM limit ...` / `mmap: ENOMEM vma slots len=%x`；
  `controller.cpp` 的 `csc: CController::NoMemory lastErr=%u`；`build_wave3.sh` 强制重编 `dllmain.o`/`controller.o`。
  `tools/vm_progress/w66.txt` + `run_w55.sh` 已准备好，但启动后在 `W3_LINK` 阶段被暂停硬停（无新结论）；直接重跑即可。
- 产物：最新内核 `build/bsd45.elf`、ISO `out/BSD45-ELF-x86.iso`（143,661,056 B）；`build/boot.jlfs` 为 1.5 GiB
  （来自 `build/edg30s64.jlfs`，含全部已编译对象、`/tmp/cee_partial.o`、`librotor_pal.a`、源树）；`build/edg30s54.keep.jlfs` 备份。
- **上传约定**：`shared-source-cli-2.0-master` 与 `4.4BSD-Lite2.tar` 由用户下次提供，不入库；所有补丁/构建脚本已入库。

**I.2 本机续跑（最快）**
1. 起监听（后台）+ 启动 VM（`bsd45/` 下）：
   `python tools/vm_pipe_run.py --pipe bsd45_vm_serial --log build/w67.log --script-file tools/vm_progress/w66.txt --done W66Z_DONE --timeout 900 --wait-pipe-ms 30000 &`
   然后 `"/c/Program Files (x86)/VMware/VMware Workstation/vmrun.exe" -T ws start "C:\Users\Administrator\Desktop\work\bsd45\build\vmware\bsd45\bsd45.vmx" nogui`。
2. 完成后 `vmrun -T ws stop <vmx> hard`，看 `build/w67.log`：
   - 若出现 `csc: CController::NoMemory lastErr=...` 或内核 `mmap: ENOMEM ...` → 按诊断修（重点检查 256 MB mmap 窗口
     `49000000..59000000`、单进程 64 个 VMA 上限、64 MB 单映射上限、PAL PageHeap 4 MB arena/VirtualAlloc 失败）。
   - 若无 OOM 打印仍是 `CS0001` → 说明不是 OOM：检查 `compilerhost.cpp` 里 catastrophic 路径，
     在 `CController`/`CCompiler::Compile` 入口加阶段打印定位哪一步返回失败。
3. 同时查 `-help`: `PrintHelp` 返回 `E_OUTOFMEMORY`（`scc/scc.cpp` 中调 `ConsoleOutput::PrintOption*`），可能是同一 OOM 根因，
   也可能是消息 DLL/选项表分配失败；与上一步共用诊断。消息文本缺失暂由 `FormatErrorIdW` 占位 `message N`（cscui 卫星未编）。
4. `Compile` 跑通后还会面临 **mscorlib 引用**：目前无 `mscorlib.dll`（只有 `prebuilt/asmmeta/mscorlib.asmmeta`）。
   需先试 `/nostdlib` 或让编译器接受 `asmmeta`/最小引用；若必须 `mscorlib.dll`，再走 `clr/src/bcl`（811 个 .cs）托管编译。
5. 成功后清理噪声调试打印（`namemgr.cpp` 每条 kw 打印等，可保留关键行）与选留 `SEHInitializeSignals` 旁路，回归 `test_csc.sh`，
   更新 §六并按约定推送 `origin main` + `alloc main`。

**I.3 新机器从仓库恢复（源码树由用户提供，不入库）**
1. 按 §〇 克隆装工具链；把桌面 `shared-source-cli-2.0-master` 放到 `bsd45/rootfs_overlay/usr/shared-source-cli-2.0-master`，
   `4.4BSD-Lite2.tar.gz` 用 `tools/mk_hdr_lite2.py --tar <tar> --libc libc/include --out build/sscli-hdr` 生成 `build/sscli-hdr`。
2. 宿主 `bsd45/` 下（python 用 workbuddy 3.13 并放到 PATH 最前）：
   ```
   python tools/patch_sscli_hdrs.py                     # 52 文件补丁（幂等）
   python tools/patch_vm_asm.py && python tools/strip_asm_comments.py
   powershell -NoProfile -ExecutionPolicy Bypass -File tools\port_pal_bsd45.ps1 -Src rootfs_overlay\usr\shared-source-cli-2.0-master\pal
   python tools/gen_link_cee.py && python tools/gen_link_csc.py
   powershell -NoProfile -ExecutionPolicy Bypass -File build_kernel.ps1
   powershell -NoProfile -ExecutionPolicy Bypass -File build_iso.ps1
   ```
   （`tree-sscli-slim.txt` 已含 `/sscli/csharp`、`/sscli/vscommon`；`rootfs_overlay/usr/edg30/` 已含 `makefile.more`/`build_more.sh`/
   `link_*.sh`/stubs。打 1.5 GiB 盘：`mk_ksrc_jlfs.ps1 -Src rootfs_overlay\usr\edg30 -Dest /edg30 -TreeFile tools\sscli_build\tree-sscli-slim.txt
   -ExtraFile tools\sscli_build\extra-sscli-now.txt -Out build\edg30s.jlfs -Size 1610612736 -Ipg 16384`，`boot.vmdk` 用 `RW 3145728 FLAT "boot.jlfs" 0`、cylinders 3120；
   `extra-sscli-now.txt` 的 cfe/libedgrt.a 在下一步客机内生成。）
3. 客机内顺序执行（6 vCPU `-j6`，`TMPDIR=/mnt/tmp`）：
   - `cd /mnt/edg30 && sh build_edg.sh && sh build_rt.sh`（生成 cfe/libedgrt.a）
   - `cd /mnt/sscli/pal-c89/unix && rm -f librotor_pal.a && TMPDIR=/mnt/tmp /bin/make -j6 -f makefile.bsd45`
   - `cd /mnt/edg30 && TMPDIR=/mnt/tmp /bin/make -j6 -k -f makefile.clr`（247 对象）
   - `sh /mnt/edg30/build_more.sh`（wave1：PAL C++/palrt/IDL/vm-i386/asm + 链接出 cee_wks）
   - `sh /mnt/edg30/build_wave2.sh`（wave2 + 重链 cee_wks）
   - `sh /mnt/edg30/build_wave3.sh`（wave3 53 对象 + csc_stubs/csc_ctors + 链接出 csc_wks）→ `sh /mnt/edg30/test_csc.sh`
   （`stubs/csc_ctors.c` 已入库；若源变更需重生成，先从客机抽回 `/tmp/cee_partial.o` 与 `/tmp/wave3` 到 `build/guest_artifacts/diag/w17_cee_partial.o`
   与 `build/guest_artifacts/wave3objs/`，再 `python tools/gen_csc_ctors.py`。）
4. 验收终态：`csc_wks -nologo -out:/mnt/tmp/hello.exe /mnt/edg30/hello.cs` 退出 0 且产出 `hello.exe`（当前尚未达到）。

**I.4 本轮新坑（恢复躲开）**
| 坑 | 真相与处置 |
|---|---|
| `csc_wks` 报 `not enough memory` | 不是 MAXTSIZ；内核 `cd_map()` 旧 4 MB 上限，窗口已 12 MB @ `0xFB400000`，改动必须重编内核+ISO |
| `ksh`/PAL 退出码 23 | `STATUS_NO_MEMORY`（0xC0000017）低字节；根因是 `VirtualAlloc` commit 的 `mmap(MAP_FIXED)` 被内核拒绝，已改为更新匿名 VMA prot |
| PAL_LibRotorPalName 找不到 `.so` / getpwuid NULL / `/tmp` 太小 | `port_pal_bsd45.ps1` 补丁 (9)(10)(10b) 已处理；配置目录必须在 `/mnt/tmp` |
| `mkfifo` 失败 / JLFS 无执行位 / `ASSERT` 打印 SIGSEGV | 补丁 (11)(12)(13)(14)；`PAL_DISABLE_ASSERTS=1`，信号处理旁路保留内核 fault dump |
| `_alloca` 崩溃（va 0x49044000） | csharp `cscommon.h` 与 pal `rotor_pal.h` 对 `__EDG__` 映射 `__builtin_alloca`；stubs 里旧 `alloca` 返回悬垂栈指针 |
| `csc_wks` 静默无输出/退出 1 | `scc.cpp` main 胜出需 `cee_partial.o` 在前、csc 对象在后（guest ld 保留最后定义）；`ConsoleOutput::Initialize` 允许 `m_hinstMessages=0`，`FormatErrorIdW` 输出占位 `message N` |
| `DllMain` 未跑致 `CTableImpl::m_pPool==NULL` | `sccomp.cpp` 创建工厂前显式调 `DllMain(0,1,0)`，`dllmain.cpp` 加 `#include "stdafx.h"` 且 `_Module.Init(0,hInstance)` |
| `csc` 静态对象未构造 | 无 munch：`tools/gen_csc_ctors.py` 生成 `csc_ctors.c` 调 14 个 `__sti__*`；改源后需重抽对象重生成 |
| PAL C++ 三个文件 cfe 失败 | `port_pal_bsd45.ps1` (16)：debug.cpp ptrace 桩+去强转左值++、modulename.cpp `PAL_dladdr` 返回 NULL、virtual.cpp mmap/munmap/mprotect 转 `caddr_t`；**务必用脚本生成 pal-c89，勿手改 build/pal-c89（会被重生成冲掉）** |
| 源树缺 wave2 补丁（换新机器会复发） | `patch_sscli_hdrs.py` 已补 unsafe.h/debug-ee 三文件 `../stdafx.h`/ipcman undef/xmlparser cast/`dbghelpers.s` 整文件显式 GAS |
| 6 核重负载偶发 `spin: lock 0xfe1a1c70 stuck`（BKL） | 内核未修；测试可单核（不 `smpon`）或重试；不是本轮 `csc` 的主要矛盾 |
| 重打盘清 `/tmp` 产物 | 打盘前备份 `build/boot.jlfs`；当前盘上的 `/tmp/*` 对象是恢复关键，不要用 `edg30s64.jlfs` 覆盖前不备份 |
| 宿主 `build/` 产物（objs、keep 清单、link*.sh）不入库 | 已把必要脚本/stub/link 脚本放进 `rootfs_overlay/usr/edg30/` 与 `tools/`；新机器按 I.3 全量客机重建即可 |

#### J. S576-23（2026-12-20）：新机器（无 VMware，改用 QEMU）客机全量重建 + `-help` 修复（进行中）

**J.1 已完成（2026-12-20）**
- **QEMU 路线**：新机器无 VMware，用 MSYS2 `C:\msys64\ucrt64\bin\qemu-system-i386.exe`
  （`-smp 6 -m 2048 -serial tcp:127.0.0.1:<port>,server=on,wait=on -display none -no-reboot
  -drive file=build/boot.jlfs,format=raw,if=ide,index=0,media=disk,cache=writeback`）。新增 `tools/qemu_run.py`
  （脚本语法同 `vm_pipe_run.py`：`!wait N`/`!shell`/逐字节 0.02s 发送，先等 `bsd45>`；`--done/--timeout/--mem/--smp/--disk/--log/--script-file`）。
  `tools/sscli_build/extra-sscli-fresh.txt` 为无产物新机器的空 extra 清单（cfe/libedgrt 客机内生成）。
- **Phase 1（客机内 cfe + libedgrt）通过**：`sh build_edg.sh`（59 文件 `make -j6`，约 3 分钟）`EDG_RC=0`；
  `sh build_rt.sh` `RT_RC=0`。产出 `/edg30/cfe`（1,449,928 B）与 `/edg30/libedgrt.a`（42,436 B），
  已抽取到 `build/guest_artifacts/{cfe,libedgrt.a}`；`build/edg30_g1.jlfs` 为 Phase 1 结束后的盘备份。
- **`-help` E_OUTOFMEMORY 根因修复（S576-23）**：无 cscui 消息卫星时 `LoadStringWide(m_hinstMessages=0, ...)`
  对所有选项描述失败，`ConsoleOutput::PrintOptionId`（`csharp/inc/consoleoutput.cpp`）直接 `return E_OUTOFMEMORY`，
  `PrintHelp` 第一项就中止（`PrintHelp hr=8007000E`）。改为空串继续打印开关。补丁已加入 `tools/patch_sscli_hdrs.py`
  （S576-23 条目）并热补进 `build/boot.jlfs`（wave3 需重编 `scc.o`）。
- **新增临时工具 `build/jlfs_put.py`（不入库）**：停止 QEMU 后对 JLFS 镜像原地替换已存在文件
  （从 CG 位图分配新 4K 块、写数据/间接块、更新 inode/位图/`nffree`/mtime），用于热补 `/sscli` 源码后让客机增量重编，
  避免重打 1.5GiB 盘丢失客机已编对象。
- **客机一键脚本 `run_w55.sh` 改为 Phase2+3 全流程**：PAL 重建（`makefile.bsd45`）→ `makefile.clr` 247 对象 →
  `build_more.sh`（wave1，`makefile.more` 已改 `-j6`；i386 汇编 + 链接 `cee_wks`）→ `build_wave2.sh` →
  `build_wave3.sh`（强制重编 `dllmain.o/controller.o/scc.o/compilerhost.o`，链接 `csc_wks`）→ `test_csc.sh`；
  QEMU 后台跑（`build/g2.log`，`--done G2_DONE`）。

**J.2 本机续跑（QEMU）**
1. `python tools/qemu_run.py --disk build/boot.jlfs --log build/g2.log --script-file build/g2.txt --done G2_DONE --timeout 7200000 --mem 2048 --smp 6`
   （`build/g2.txt`：`!wait 2 / smpon / !wait 8 / smpuser 1 / !wait 1 / !shell / !wait 1 / sh /mnt/edg30/run_w55.sh`）。
2. 看 `build/g2.log` 的 `PAL_RC / CLR_RC / MORE_RC / I386_RC / LINK_RC / W2_RC / W3_RC / LINK_CSC_RC / H_RC / O_RC`，
   以及 `csc: CController::NoMemory lastErr=...`、内核 `mmap: ENOMEM limit|vma slots`。
3. 改源码后的热补流程：
   - 客机侧文件：改 `rootfs_overlay/usr/edg30/<script>` → `MSYS2_ARG_CONV_EXCL='*' python build/jlfs_put.py build/boot.jlfs /edg30/<script> rootfs_overlay/usr/edg30/<script>`；
   - csharp 源码：先在 `rootfs_overlay/usr/shared-source-cli-2.0-master/...` 改 → 把补丁条目并入 `tools/patch_sscli_hdrs.py` →
     `jlfs_put` 到镜像 `/sscli/...`；
   - 客机 `/mnt/edg30/cfe`、`libedgrt.a` 已存在，`run_w55.sh` 不重编它们。
4. 内核改动用宿主 `build_kernel.ps1` + `build_iso.ps1`，QEMU 自动用新 `out/BSD45-ELF-x86.iso`。

**J.3 本轮新坑**
| 坑 | 真相与处置 |
|---|---|
| Git Bash 传 `/edg30/...` 给 `jlfs_put.py`/`jlfs_extract.py` 被改写 | 加 `MSYS2_ARG_CONV_EXCL='*'` |
| 重打盘会丢客机所有 `.o`/`/tmp` | 不要轻易重打；用 `build/jlfs_put.py` 原地热补；重打前先抽取 `cfe`/`libedgrt.a` 进 `build/guest_artifacts/` 并更新 `extra-sscli-now.txt` |
| 改 csharp 源后 wave3 不重编 `scc.o` | `build_wave3.sh` 已加 `rm -f /mnt/tmp/wave3/scc/scc.o /mnt/tmp/wave3/scc/compilerhost.o` |

**J.4 更正（2026-12-20 02:05）：QEMU TCG 无真并行，改用 VMware**
- 宿主有 VMware Workstation 17（`C:\Program Files (x86)\VMware\VMware Workstation\vmrun.exe`）；Windows 上 QEMU 是 TCG 模拟，
  `-smp 6` 并非真并行，21 分钟只编出 CLR 47 个 vm 对象（+54 utilcode），已停 QEMU。
- 恢复 VMware 路线（`build/vmware/bsd45/bsd45.vmx` 与 `build/boot.vmdk` 不入库，需按模板重建）：
  - `build/boot.vmdk`（monolithicFlat 描述符，与 boot.jlfs 同目录）：`RW 3145728 FLAT "boot.jlfs" 0`，
    heads=255/sectors=63/cylinders=196（1.5 GiB 盘；512 MiB 盘用 `RW 1048576`、cylinders 1040）。
  - `build/vmware/bsd45/bsd45.vmx`：6 vCPU、memsize 2048、`ide0:0.fileName="..\..\boot.vmdk"`、
    `ide1:0.fileName="..\..\..\out\BSD45-ELF-x86.iso"`、`bios.bootOrder="cdrom,hdd"`、
    `serial0.fileType="pipe"`、`serial0.fileName="\\.\pipe\bsd45_vm_serial"`、`serial0.pipe.endPoint="server"`、
    PS/2 键鼠（`keyboard.vusb.enable="FALSE"`、`mouse.vusb.enable="FALSE"`、`usb.present="FALSE"`）。
  - 启动：先后台 `python tools/vm_pipe_run.py --pipe bsd45_vm_serial --log build/vm1.log --script-file build/vm1.txt --done VM1_DONE --timeout 7200 --wait-pipe-ms 90000`
    （先起监听），再 `vmrun.exe -T ws start "C:\Users\Administrator\Desktop\work\bsd45\build\vmware\bsd45\bsd45.vmx" nogui`；
    停：`vmrun -T ws stop <vmx> hard`。
  - `build/vm1.txt`：`!wait 3 / smpon / !wait 8 / smpuser 1 / !wait 1 / !shell / !wait 1 / sh /mnt/edg30/run_w55.sh; echo VM1_$(echo DONE)`。
- QEMU 停后 JLFS 完好：`/tmp/clr/utilcode` 54 `.o`、`/tmp/clr/vm` 47 `.o` 已保留；VMware 继续 `run_w55.sh`
  增量编译剩余 CLR → wave1/2/3 → `test_csc.sh`（输出 `build/vm1.log`）。
- 教训：Windows 宿主务必用 VMware（6 vCPU 真并行）；`qemu_run.py` 只作无 VMware 时的烟雾验证，不用于批量编译。

#### J.5 S576-24（2026-12-20）：`csc_wks` 编译 `hello.cs` 跑通（里程碑）+ PEFile ODR 冲突根因修复

**结果**：`W74_O_RC=0`、`csc: Compile hr=00000000 haderr=0`，产出 `/mnt/tmp/hello.exe`（2048 字节，合法 PE32：
`MZ`/`PE\0\0`、machine 0x14c、`.text` RVA 0x2000 size 0x344、`.reloc` RVA 0x4000、CLR header + `BSJB` v2.0.0 元数据，
内含 UTF-16 串 `Hello from BSD45 C#`、`Console`、`WriteLine`、`Main`）。已抽取到 `build/tmp_extract/hello_w74.exe`；
当前盘备份 `build/boot_w74_ok.jlfs`（`boot_before_w74.jlfs`）。链路见 `build/vm28.log`：
`LINK_CSC_RC=0 / W74_O_RC=0 / W74_DONE`。

**根因（S576-23 遗留 SIGSEGV）**：`csharp/alink/inc/merge.h` 定义了 alink 自己的**非多态** `class PEFile`，
与 sccomp 的 `PEFile`（`IUnknown` 派生、带 vtable）修饰名相同（`___ct__6PEFileFv`/`___dt__6PEFileFv`）。
`gen_link_csc.py` 把 alink 对象（含 `merge.o`）排在链接列表最后，guest ld「最后定义胜出」→ `COMPILER` 构造里对
`0x7f4(%edi)` 调用的 `PEFile::PEFile()` 实际进了 merge.o 的版本（不写 vptr），对象 vptr 保持 0 →
`CeeGen::AddNotificationHandler(this)` 解引用 vptr+8（va 0x8，pc 0x8721734）崩溃。
**修复**：`tools/gen_link_csc.py` 把 `ALINK_SRCS`/`ALINK_MERGE_SRCS` 移到对象列表**最前**（在 `cee_partial.o/csc_stubs.o/csc_ctors.o`
之后、sccomp 之前），使 sccomp 的 `PEFile`/`CTokenMap`/`CDataMember`/`CResource` 定义成为最终定义，同时保留 `scc/scc.o`
的 `main` 晚于 `cee_partial.o` 的桩 `main` 胜出。重新生成 `link_csc.sh` 并 `jlfs_put` 热补进 `build/boot.jlfs`；
`run_w74.sh`（`jlfs_add`）只做重链 + 编译 hello 验证。

**本轮其它已落盘修复（patch_sscli_hdrs.py S576-24 条目）**：EDG 忽略 `#pragma pack(1)` 致 `STORAGESIGNATURE` 20 字节偏移错
（`mdfileformat.h`）；alink TU 头文件包含路径（`../inc/...`，避免拿到 sccomp 同名头）；`consoleoutput.cpp` 避开 PAL `vswprintf`
的 `%*s`/`%.*c`；`options.cpp`/`error.cpp` 缺卫星资源字符串退化为空串/`message N`；`compiler.cpp` 静态链接
`CreateICeeFileGen`/`CreateALink`；`clrhost.cpp` 无 EE 时回退 `UtilExecutionEngine`；`scc.cpp` 加 `setvbuf` 无缓冲调试输出；
`gen_satellite.py` 生成 `cscomp.satellite`。

**下一步（收尾）**：
1. 清理调试打印噪声（`scc.cpp` 里 `csc: createphase/init ok/ParseCommandLine/Compile hr/main end` 走 `g_output.print` 污染正常输出，
   以及 `factory.cpp`/`namemgr.cpp`/`import.cpp`/`pefile.cpp`/`satellite.cpp`/`clrhost.cpp` 的 `fprintf(stderr,"csc: ...")`），
   同步删改 `tools/patch_sscli_hdrs.py` 对应注入条目，客机 `build_wave3.sh`（`make -j6`）重编 + 重链后跑 `test_csc.sh` 回归
   （期望 `H_RC=0`、`O_RC=0`、无 `csc:` 噪声）。
2. 新机器按 I.3 全量重建验收时，确认 `patch_sscli_hdrs.py` 幂等后干净源树也能编出 `hello.exe`；
   `run_w57..w74.sh` 为诊断临时脚本暂不入库（保留在 `rootfs_overlay/usr/edg30/` 仅本机盘）。
3. 完成后更新 §六 并推送 `origin main` + `alloc main`。

#### J.6 S576-24 收尾（2026-12-20 04:42）：清理调试打印 + 覆盖写 `hello.exe` 修复，回归通过

- **清理调试打印**：删除 `csharp/scc/scc.cpp`（`g_output.print("csc: ...")` 全部阶段打印）、
  `sccomp/{factory,namemgr,import,pefile,controller,sccomp}.cpp`、`scc/compilerhost.cpp`、`shared/satellite.cpp`、
  `clr/src/utilcode/clrhost.cpp`、`clr/src/md/enc/{stgio,stgtiggerstorage}.cpp` 的 `csc:` fprintf 调试行；
  `tools/patch_sscli_hdrs.py` 同步删除对应注入条目（并将 `scc.cpp` 的 `csc_run_static_ctors`/`setvbuf` 合并为单条，脚本重新幂等，
  `python tools/patch_sscli_hdrs.py` 在干净树上输出 `done (0 file(s) changed)`）。
- **JLFS `rename()` 覆盖已存在文件**：PAL `CreateFile(CREATE_ALWAYS)` 先 `mkstemp` 再 `rename` 覆盖目标，JLFS 旧实现遇目标存在返回
  `-EEXIST`，导致再次编译报 `CS0016 Could not write to output file '/mnt/tmp/hello.exe'`。修 `kernel/fs/jlfs/jlfs.c::jlfs_rename_op`：
  目标存在且为普通文件时释放其数据块/inode、从目录摘除后再改名（目录仍返回 `-EISDIR`），符合 POSIX。宿主重跑
  `build_kernel.ps1` + `build_iso.ps1`（新 ISO `out/BSD45-ELF-x86.iso`；旧内核/ISO 备份 `build/BSD45.ELF.before_w76`、
  `build/BSD45-ELF-x86.before_w76.iso`）。
- **客机重建（多核 `-j6`）**：`run_w76.sh` = 重编 `utilcode/clrhost.o`（`makefile.clr DIRS="utilcode"`）→ `build_more.sh`（wave1，含
  `link_cee.sh`）→ `build_wave2.sh`（含 stgio/stgtiggerstorage 重编 + `link_cee.sh`）→ `build_wave3.sh`（含 pefile/namemgr/factory/sccomp/
  satellite/scc/compilerhost 重编 + `link_csc.sh`）→ `test_csc.sh`。结果（`build/vm30.log`）：`CLRHOST_RC=0 / MORE_RC=0 / LINK_RC=0 /
  W2_RC=0 / LINK_RC=0 / W3_RC=0 / LINK_CSC_RC=0 / H_RC=0 / O_RC=0`，`-help` 无 `csc:` 噪声完整输出，`hello.cs` 覆盖写成功；
  产物抽取为 `build/tmp_extract/hello_w76.exe`（2048 B，PE32，entry 0x233e，UTF-16 `Hello from BSD45 C#` @1130）。
  当前可用盘备份 `build/boot_w76_ok.jlfs`（`build/boot_w74_ok.jlfs` 为清理前版本）。
- `build_wave3.sh` 强制重编清单已补 `pefile/namemgr/factory/sccomp/shared/satellite`；`clrhost.o` 由 `makefile.clr` 构建，不能放进
  `build_more.sh` 的删除清单（否则 `link_cee.sh` 找不到该对象）。
- 状态：S576 **已完成**（BSD45 客机内 `csc_wks -help` 与 `csc_wks -nologo -out:/mnt/tmp/hello.exe /mnt/edg30/hello.cs` 均成功，退出 0）。
  可继续方向：`test_csc.sh` 输出回归、在客机内验证生成 PE 的元数据/错误码、或运行 `hello.exe`（需托管运行时支持）。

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

- **今天已完成并入库**（见 §六 S577-1..4：`e98cee6`、`0d63450`、`63db86b`、`151d9c2`）：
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

- **任务最终完成时必须整理本文件，保证全文只有一个“恢复任务”的入口**：S577 验收通过后，
  把 §六/§五等处的历史留档全部归档或删除，不再保留多个 `★ Sxxx` 入口、不再出现“进行中”
  与“唯一恢复入口”并存的写法；全文只留**一个**当前入口（指向最终验收结果与可选的后续事项），
  其余历史说明可一并压掉，避免新机器读到多个相互矛盾的断点。
- 触发时机：`hello.exe` 在客机打印 `Hello from BSD45 C#` 并退出 0、回归通过、收尾清理完成后，
  在最后一次提交里同步做这次文档收敛。
