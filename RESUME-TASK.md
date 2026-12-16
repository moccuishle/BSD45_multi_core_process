# BSD45 任务恢复文本（全项目唯一恢复入口）

> ## ★ 唯一恢复入口（2026-12-17 整理）
>
> 新机器只读本文件即可恢复。**当前未完成的任务只有文末 `### ★ S576` 一处入口**
> （2026-12-17 断点：阶段 D utilcode 批量翻译剩余失败项 + gcc 失败项）；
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

### 一、当前状态（2026-12-17 07:50）

- **唯一未完成任务：★ S576（见文末）**。今天已完成：SMP 4 核 `make -j4` 根因修复并
  实测通过、C3 `libedgrt.a` 35/35、C4 异常/模板/静态构造通过、多 TU `munch`、
  SSCLI 2.0 源码进 512 MiB 客机 JLFS 数据盘、PAL 58 对象 + `librotor_pal.a` +
  `fcntl(F_GETFL)` 修复、`makefile.clr` 用 EDG 3.0 批量翻译 CLR utilcode 57 个中
  36 个出 `.o`、剩余 15 个 cfe 失败分类诊断（见 §六 2026-12-17 条目）。
- 工作树在 `848ddae` 干净；bsd45 客机已 `vmrun stop hard`；VM 未运行。
- 范围口径：客户机内编译内核、mkfs.jlfs 都已做；ISO 打包只在宿主侧做
  （`build_iso.ps1`，内核固定 LBA 65536；VMware 用数据盘 `build\edg30s.jlfs`）。
  **硬约束：所有客机编译必须在 BSD45 客机内完成**（宿主只负责构建内核/ISO/打包
  JLFS 盘与驱动 VM）。

### 二、下一步

只做文末 `### ★ S576` 列出的未完成项（先修 15 个 cfe 失败分类与 6 个 gcc 失败，
再扩大 `makefile.clr` 的 `DIRS` 到 `clr/src/vm`、`bcl`，推进托管编译器构建）。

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

### ★ S576（进行中 —— 唯一恢复任务，2026-12-17 07:50 断点）：阶段 D utilcode 批量翻译收尾

> 硬约束：所有客机编译必须在 BSD45 客机内完成；不猜 bug、不引入新问题；
> **用户规则（2026-12-17）：编译 CLR `.cpp` 一律用 `makefile.clr` 调 `cfe` 批量翻译/编译
> （`TMPDIR=/mnt/tmp /bin/make -j4 -k -f makefile.clr`），不要逐个手工调用 `cfe`；
> 诊断单个失败文件也用 `make -f makefile.clr <目标>.int.c`。**
> 整体优先：先让 utilcode 大部分通过再扩 `DIRS`，不追求单文件 100% 完美。

#### A. 恢复环境与当前事实

- 客机为 VMware 4 vCPU：`build\vmware\bsd45\bsd45.vmx`；数据盘
  `build\edg30.vmdk` → `build\edg30s.jlfs`（512 MiB，ipg 16384；当前盘上
  `/edg30` + `/sscli` + `/sscli/pal-c89` + `/sscli/hdr`，是修复前打的盘）。
- 上次会话结束时 VM 已 `vmrun stop hard`，当前未运行；工作树在 `848ddae`。
- **未入库的前置素材（新机器需先补齐）**：
  1. `Desktop\shared-source-cli-2.0-master.zip` 解压到
     `bsd45\rootfs_overlay\usr\shared-source-cli-2.0-master`；
  2. 4.4BSD-Lite2 头文件树：`python tools\mk_hdr_lite2.py --tar
     C:/Users/Administrator/Desktop/4.4BSD-Lite2.tar.gz --libc libc/include
     --out build/sscli-hdr`（需 `4.4BSD-Lite2.tar.gz`）；
  3. PAL C89 副本：`powershell -File tools\port_pal_bsd45.ps1` → `build\pal-c89`；
  4. 客机产物 `build\guest_artifacts\{cfe,libedgrt.a,librotor_pal.a}`（保留在
     `build\extra-sscli.txt` 进盘；新机器需按 §六 S576-1/2/5 的命令在客机重编）；
  5. 打盘清单 `build\tree-sscli.txt`（sscli / pal-c89 / hdr）与
     `build\extra-sscli.txt`（/edg30 的 cfe、libedgrt.a、librotor_pal.a）在仓库里。
- 现有日志：`build\vmware\bsd45\lsclr2.log`（36/57 通过）；
  15 个失败的完整 cfe 日志已提取到 `build\guest_artifacts\diag\*.log`；
  诊断脚本 `build\vmware\bsd45\diag.txt`。

#### B. 未完成清单（按顺序做）

1. **修 15 个 cfe 失败分类**（日志 `build/guest_artifacts/diag/*.log`）：
   - **零长数组（4 个）**：`arraylist` → `clr/src/inc/arraylist.h:52
     void *m_array[0];`；`clrhost` / `memorypool` / `memoryreport` →
     `clr/src/inc/memorypool.h:70 Element elements[0];`。
     处理：写进 `tools/patch_sscli_hdrs.py`（`[0]` → `[1]`，`EDITS` 列表幂等补丁）。
   - **recordpool.h 连锁错误（4 个）**：`format1` / `prettyprintsig` / `sighelper`
     / `util` 报 `clr/src/md/inc/recordpool.h:169 ULONG m_cbRec; expected a
     declaration`，随后 `recordpool.h:19 #endif for this directive is missing`，
     再连带 `rwutil.h` 大量 `expected a declaration` 与 `metamodel.h` 警告。
     头文件括号与 #if 已确认平衡；根因待定位（先用最小复现：只含 `recordpool.h`
     的测试 cpp 逐个删成员/宏排查 EDG 方言，勿猜）。
   - **overrides（1 个）**：`overrides.cpp:67 REGUTIL::GetLong 无成员`、
     `HKEY_LOCAL_MACHINE` / `HKEY_POLICY_ROOT` 未定义——`PLATFORM_UNIX` 下
     regutil/PAL 缺 Win32 注册表常量与接口；补 PAL 兼容声明或按 Unix 分支裁剪。
   - **securitywrapper（1 个）**：`securitywrapper.h:35 PSID 未定义`（文件注释称
     Rotor 不应包含）；补前置 `#include`/Win32 类型或文件级排除。
   - **stgpool（1 个）**：`stgpool.cpp:374 _msize/_expand 未定义`；在 PAL 头/库补
     `_msize`/`_expand` 兼容垫片（或改走 PAL 堆接口）。
2. **重跑 4 个因串口丢字未跑到的文件**：`loaderheap` / `rangetree` / `sigparser`
   / `tls`。串口一次连发多行会丢字符（`tls` 的命令被截成 `ake -f ...`）：
   脚本每行之间加 `!wait 1`~`!wait 2`，或把命令写成客机脚本文件再执行；最后用
   `echo MARK_$(echo OK)` + `--done MARK_OK` 结束。
3. **改进 `makefile.clr` 每目标独立日志**（并行输出不再交错）：
   ```make
   $(BUILD)/%.int.c: $(CLR)/%.cpp $(BUILD)/.dirs
   	TMPDIR=/mnt/tmp $(CFE) $(CFLAGS) --gen_c_file_name=$@ $< > $@.clr.log 2>&1
   $(BUILD)/%.o: $(BUILD)/%.int.c
   	TMPDIR=/mnt/tmp $(CC) $(GCFLAGS) -c $< -o $@ > $@.gcc.log 2>&1
   ```
   日志在 `/mnt/tmp/clr/<dir>/<name>.int.c.clr.log` / `.o.gcc.log`，用
   `MSYS2_ARG_CONV_EXCL='*' python hdd/jlfs_extract.py build/edg30s.jlfs
   /tmp/clr/... build/guest_artifacts/diag/...` 提取。
4. **排查 6 个 gcc 阶段失败**（`.int.c` 已产出但 gcc 失败，错误日志未采集）：
   `dacutil`、`ex`、`perflog`、`posterror`、`sstring`、`utilmessagebox`；
   按第 3 步日志规则用 make 目标重跑定位（gcc 2.3.3 的 C89/内联头文件问题）。
5. **应用补丁并重打包数据盘**（先停 VM；改的是
   `rootfs_overlay/usr/shared-source-cli-2.0-master`）：
   ```powershell
   python tools\patch_sscli_hdrs.py
   powershell -NoProfile -ExecutionPolicy Bypass -File tools\mk_ksrc_jlfs.ps1 `
     -Src rootfs_overlay\usr\edg30 -Dest /edg30 `
     -TreeFile build\tree-sscli.txt -ExtraFile build\extra-sscli.txt `
     -Out build\edg30s.jlfs -Size 536870912 -Ipg 16384
   ```
   然后启动 VM 跑批量：
   ```
   cd /mnt/edg30
   mkdir -p /mnt/tmp
   TMPDIR=/mnt/tmp /bin/make -j4 -k -f makefile.clr
   echo CLRBATCH_$(echo DONE)
   ```
   验收：`ls /mnt/tmp/clr/utilcode/*.o` 数量逐轮上升，理想为 57/57（整体 80% 以上即可先推进）。
6. **扩大批量范围**：在 `makefile.clr` 里把 `DIRS` 扩到 `clr/src/vm`、`bcl`
   （注意 `-I` 与 `prebuilt/idl` 路径），继续编 `clr`/`bcl` → 托管编译器 →
   跑通 `hello.cs`（这步是对齐早期 S576 阶段 D 的总目标）。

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
