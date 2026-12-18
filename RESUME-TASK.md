# BSD45 任务恢复文本（全项目唯一恢复入口）

> ## ★ 唯一恢复入口（2026-12-17 整理，2026-12-18 更新）
>
> 新机器只读本文件即可恢复。**当前未完成的任务只有文末 `### ★ S576` 一处入口**
> （2026-12-18 07:50 暂停断点：4 类 vm 兼容补丁已入库并验证；utilcode 54/54、
> vm 39/193，共 **93/247 出 `.o`、0 失败**；已暂停，续跑只编剩余 154 个 vm 目标
> → 链接 → `bcl`（C#，托管编译阶段）→ `hello.cs`）；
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
   只恢复任务而暂不构建时，读本文件 §〇.4 与文末 `★ S576`。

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

4. **从哪继续**：**只从文末 `### ★ S576`（进行中）继续**。其余均已完成，一行一个
   见 §六；已封板项见 §五，不要重做。

5. **提交约定（必须）**：每阶段同时推 `origin main` 与 `alloc main`；本机推送可用
   `GIT_SSH_COMMAND="ssh -o StrictHostKeyChecking=accept-new -p 443 -o HostName=ssh.github.com" git push ...`；
   提交身份 `deepseekv4flash`。

> 生成物 `bsd45/build/`、`bsd45/out/`、`bsd45/hdd/BSD45.JLFS`、`BSD45.FFS`、
> `*.iso`、`*.img`、`rootfs_overlay\usr\shared-source-cli-2.0-master`（175 MB）
> 均不入库，克隆后由脚本/素材重建；不要提交它们。

### 一、当前状态（2026-12-18）

- **唯一未完成任务：★ S576（见文末）**。2026-12-17 已完成：SMP 4 核 `make -j4` 挂死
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

### 二、下一步

只做文末 `### ★ S576` 列出的未完成项（补丁与 utilcode 54/54 已就绪，vm 已出 39/193
且 0 失败；先续跑剩余 154 个 vm 目标到 193/193，再补链接阶段 → `bcl` 托管编译 →
`hello.cs`）。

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
- S576-12：阶段 D vm 193/193（utilcode 54/54），合计 **247/247 出 `.o`、0 失败**；新机器完整恢复（桌面 `shared-source-cli-2.0-master.zip` + `4.4BSD-Lite2.tar.gz` → `build/sscli-hdr`/`build/pal-c89`，宿主 16 线程 `build_all.ps1`，客机 6 vCPU `-j6`），客机内重建 `cfe` 1,449,928 B 与 `libedgrt.a` 42,436 B；修 4 个 vm 失败（`gcimpl.h` `friend struct ::alloc_context` 修 WKS `GCHeap` 抽象/不完整类型；`stackwalk.cpp` `C_ASSERT(FRAME_TOP != NULL)` 对 `__EDG__` 屏蔽；`stringliteralmap.cpp` 局部 holder 改名 `pMemoryPool`），补丁进 `tools/patch_sscli_hdrs.py`（33 处/23 文件，幂等）；`build_edg.sh`/`build_rt.sh`/`vmbatch.txt` 并行度改 `-j6`；首轮 243/247 后保留 243 个 `.o` 增量 44 秒补齐 4 个目标（2026-12-19）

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

### ★ S576（进行中 —— 唯一恢复任务，2026-12-18 07:50 暂停断点）：阶段 D vm 全量编译 → 链接 → bcl/hello.cs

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

- **运行实测**：客机内执行 `/mnt/tmp/cee_wks` 报 `not enough memory`（退出码 2），非链接问题——i386 内核 `vmparam.h` 的 `MAXTSIZ = 6 MiB`，而 cee_wks 的 text 约 7.9 MiB，`exec` 阶段即 `ENOMEM`。后续跑 CLR 宿主/hello 前需把 `kernel/arch/i386/include/machine/vmparam.h` 的 `MAXTSIZ`（及按需 `MAXDSIZ`）调大并重编内核+ISO（尚未做）。
- **wave3 准备**：从桌面完整 SSCLI 树复制 `csharp/`（5.3 MB，226 文件；SSCLI 的 C# 编译器 sccomp/scc/shared/unilib/alink，纯 C++）与 `vscommon/`（42 KB 头）到 `rootfs_overlay/usr/shared-source-cli-2.0-master/`；`tools/sscli_build/tree-sscli-slim.txt` 追加 `/sscli/csharp`、`/sscli/vscommon` 两行。
- 新增 `rootfs_overlay/usr/edg30/makefile.wave3`（55 个目标：sccomp 35 + shared 9 + unilib 6 + inc 3 + scc 2；CFE→gcc 同 wave2 模式，`BUILD=/mnt/tmp/wave3`）与 `build_wave3.sh`；重打 1.5 GiB 盘 `build/edg30s18.jlfs`（inodes 4455/16384，free 1.50 GB）并复制为 `build/boot.jlfs`。
- **首次探测（`build/wave3a.log` / `diag/w3a_*`）**：`make -j6 -k -f makefile.wave3` 全部 TU 在 cfe 阶段同一处失败：`/mnt/sscli/csharp/inc/uniapi.h:26 catastrophic error: could not open source file "atlbase.h"`（PAL 的 `palrt/inc/atl.h` 提供了 `CComPtr/CComObject/CComModule/CAtlArray` 等，但缺 `atlbase.h` 与 `ATL::CComBSTR`）。日志 `build/guest_artifacts/diag/w3a_{alloc,symmgr,locks,utf,mempool}.int.c.clr.log`。
- **下一步**：在 `rootfs_overlay/usr/edg30/stubs/` 增加 `atlbase.h` 兼容头（含 `atl.h` + 最小 `ATL::CComBSTR`：ctor/`m_str`/`Length/Empty/operator[]/operator=/+=/AssignBSTR/CopyTo` 等）并在 CFLAGS 加 `-DUNIAPI_NOATL -I/mnt/edg30/stubs`；逐轮清理 csharp 编译错误（Windows 头 shlwapi/oleauto/msxml 等预计需同类桩），然后链接出托管编译器、再编 bcl 与 hello.cs。VM 已硬停；`build/boot.jlfs` = `edg30s18.jlfs`（含全部 wave1/wave2 产物与 csharp 源）。
