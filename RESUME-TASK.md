# BSD45 任务恢复文本（全项目唯一恢复入口）

> ## ★ 唯一恢复入口（2026-12-13 文档重构）
>
> 新机器只读本文件即可恢复。本文件只保留：恢复步骤、当前唯一任务、当前状态、
> 构建/验收判据、提交约定、已封板清单，以及**已完成任务的概要节点索引**。
>
> - 每个任务的完整正文 → [`TASKDETAILS.md`](TASKDETAILS.md)（本文件的节点逐个链接过去）
> - 项目概览与主要完成节点 → [`README.md`](README.md)
>
> 标“历史/归档”的内容只用于查细节，不得作为开工依据；与本节冲突时以本文件为准。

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

4. **从哪继续**：**当前唯一恢复任务是“客户机内用 gcc 2.3.3 编译 BSD45 内核”，
   见本节下方 “★ S558（进行中——唯一恢复任务）”。** 该节写明了做完的、没做完的
   和恢复命令。最近交付一行一个（完整正文见 TASKDETAILS）：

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

   **范围口径（2026-12-13 更新）：客户机内编译内核、客户机内 `mkfs.jlfs`
   都已做；客户机内的 ISO 打包不做，仍只在宿主侧做（宿主 `build_iso.ps1`
   + `mkisofs`，内核固定落 LBA 65536）。完整流程见
   [`docs/in-guest-kernel-build.md`](docs/in-guest-kernel-build.md)。**

5. **提交约定（必须）**：每阶段同时推 `origin main` 与 `alloc main`；
   commit 签名固定两行：
   ```
   (Handled and submitted by the deepseekv4flash
   \本条目由 deepseekv4flash模型处理提交)
   ```

> 生成物 `bsd45/build/`、`bsd45/out/`、`bsd45/hdd/BSD45.JLFS`、`BSD45.FFS`、
> `*.iso`、`*.img` 均不入库，克隆后由脚本重建；不要提交它们。

### ★ S558（进行中 —— 唯一恢复任务）：客户机内用 gcc 2.3.3 编译 BSD45 内核

> 用户要求（原话）：在 QEMU / VMware 的 bsd45 虚拟机 `/usr/bin` 下，执行
> `rootfs_overlay\usr\bin` 里那套 1993 年工具链（gcc 2.3.3 驱动 + cpp + cc1 +
> as 1.38 + ld 1.38），**编译 BSD45 内核本身**，产物写到可写盘上。
> 不是交叉编译，也不是宿主编好塞进去——是 guest 自举。

**推进顺序（① ② 已收口，③ 进行中，④ 未开工）**

1. ✅ ld 布局验证（S557 之前，commit `52a3d0c`）：guest ld 已能按内核式布局
   （`-T` 页对齐起点 + image base `0xfe100000`、`.text` 从 `0xfe101000`）落位。
2. ✅ 可写盘（commit `dd09b5f`）：主 ATA 主盘 JLFS 挂 `/mnt`（rw），live CD 仍是根；
   `tools/run_qemu_test.ps1 -Disk build\ksrc.jlfs`。guest 实测 `cp` 1.2 MB 到
   `/mnt/work/cc1`、`wc` 回 1215772，重启后仍在。
3. 🔄 **gcc 2.3.3 兼容改造（本节，未完成）**。
4. ⬜ 客户机内全量构建 + guest ld 链接出内核 ELF，回宿主验证启动。

**③ 已完成的部分**

- 内核源码进盘（commit `b8be48c`）：`tools/mk_ksrc_jlfs.ps1` 把 `kernel/`（去掉
  `legacy/`）按相对路径打进 JLFS 的 `/usr/src/sys`，1128 文件 7.26 MB；
  镜像 `build\ksrc.jlfs`（64 MiB、ipg 2048、1245 inode，剩 ~57 MiB 给产物）。
  ISO 走不通：`mkisofs -iso-level 1` 会截成 8.3、超 6 层丢弃。
- **gcc 2.3.3 的选项边界（实测 + 源码核对，别重复踩）**：
  - 选项表在 `rootfs_overlay/usr/gcc-2.3.3/toplev.c`（`f_options` 第 460 行、
    `lang_options` 第 501 行）、`config/i386.h` 的 `TARGET_SWITCHES`（第 99 行）。
  - cc1 遇到未知选项是 **`error()`，直接失败**（不是警告）：`-m32`、`-march=i386`、
    `-ffreestanding`、`-ffunction-sections`、`-fdata-sections`、
    `-fno-stack-protector` 全部报 `cc1: Invalid option` 且不产出汇编。
  - 驱动 `gcc` 只对 `-std=gnu89` 报 `unrecognized option` 后丢弃（非致命）。
  - 可用：`-O2`、`-m386`（= `-march=i386`）、`-fno-builtin`、`-fno-pic`/
    `-fcommon`（表里有条目）、`-nostdinc`、`-I`、`-D`、`-isystem`、`-B`。
  - 不需要的：`-fno-stack-protector`（当年没有）、`-ffunction-sections`/
    `-fdata-sections`（a.out 无此概念）、`-mno-sse/-mmmx`。
- **源码兼容性核查（结论：基本不用改源码）**：gcc 2.3.3 支持 `long long`
  （`c-lex.c:975`）、`inline`/`__inline__`（`c-lex.c:173-197`）、`__typeof__`、
  `__attribute__`（`c-parse.y:116`）；`decl_attributes()`（`c-common.c:195`）
  只处理 `packed`/`mode`/`aligned`/`format`，**未知属性静默忽略、不报错**。
- guest 编译链路已通：`GCC_EXEC_PREFIX=/usr/bin/; export GCC_EXEC_PREFIX` 后
  `gcc -c -o /mnt/t.o /mnt/t.c` 正常跑完 cpp→cc1→as（驱动默认找
  `/usr/libexec/gcc2/`，镜像里没有该目录，必须设这个环境变量）。
- guest 内构建脚本（本次入库）：`bsd45/build_kernel_guest.sh` —— 与
  `build_kernel.sh` 同一份 i386 源清单（73 项，含 asm），但只用 2.3.3 认识的选项，
  产物进 `/mnt/build/obj`，`TMPDIR=/mnt/build/tmp`（`/tmp` 是 tmpfs，单文件 64 KB，
  cc1 的 `.s` 会撑爆）。支持 `only=vfs.c sh ...` 单文件编译。
- 镜像打包支持（本次入库）：`tools/mk_ksrc_jlfs.ps1 -Extra "/guest/path=host\file"`，
  把 guest 构建脚本一起打进 `/usr/src/build_kernel_guest.sh`。

**③ 未完成（下次从这里开始）**

- [ ] 客户机内跑全量编译，收集 gcc 2.3.3 的真实报错清单（73 文件，一条都还没跑）。
- [ ] 按报错分类改造；预计仍需补的是：`kernel/include/sys/cdefs.h` 里的
      `__unused`/`__dead`/`__printflike` 兜底（2.3.3 不认识的那部分属性可以留空），
      以及可能出现的 `#warning`/`restrict`/`//` 注释之外的新语法点。
- [ ] guest ld 1.38 到底能不能产 ELF 未验证（stage2 只吃 ELF）。若只产 a.out，
      需要另找 ELF 落地路径（这也是第 ④ 步的前置风险）。
- [ ] 链接 + 回宿主启动验证。

**恢复命令（宿主，Windows）**

```powershell
cd bsd45
# 重打镜像（会重建 build\ksrc.jlfs，guest 里已有产物会丢）
powershell -NoProfile -ExecutionPolicy Bypass -File tools\mk_ksrc_jlfs.ps1 `
    -Extra "/usr/src/build_kernel_guest.sh=build_kernel_guest.sh"
# 客户机内全量编译（前台会长时间无返回，建议 run_in_background + 落日志）
.\tools\run_qemu_test.ps1 -Disk build\ksrc.jlfs `
    -Keys 'shell|PATH=/bin:/usr/bin; export PATH|sh /mnt/usr/src/build_kernel_guest.sh' `
    -WaitFor "BUILD DONE" -BootTimeoutSec 90 -TimeoutSec 1800
```

guest 侧只认三件事：`PATH=/bin:/usr/bin; export PATH`、`GCC_EXEC_PREFIX=/usr/bin/`
（脚本里已设）、`TMPDIR` 落到 JLFS（脚本里已设）。`-Keys` 用 `|` 分隔、每个 key
是一条串口命令行；第一个 key 必须是 `shell`。

### 一、当前状态（2026-12-13）

- 客户机构建链：S561 → S567 连续七步打通（脚本能力、`execve` 透传环境、
  编译 73/73、JLFS 目录三处 bug、链接、启动、`mkfs.jlfs`、Ubuntu/bash 对齐）；
  流程文档见 [`docs/in-guest-kernel-build.md`](docs/in-guest-kernel-build.md)。
- 当前唯一恢复任务：上方 “★ S558” 节；其第 ③/④ 步的实测结果已由
  [S563](TASKDETAILS.md#s563)（编译 73/73）与 [S565](TASKDETAILS.md#s565)（链接并启动）覆盖。
- 宿主 / 虚拟机双平台构建脚本已对齐：`build_*.ps1`、`build_*.sh`、`make arch=x86|arm|amd64|mips`。
- 更早的提交流水（S557 → S547）已归档到
  [TASKDETAILS 当前状态快照](TASKDETAILS.md#status)；逐任务概要节点见 §六。

### 二、下一步

1. 按上方 “★ S558” 节 + [`docs/in-guest-kernel-build.md`](docs/in-guest-kernel-build.md)
   继续客户机内自举链（全量构建收尾、回宿主启动验证）。
2. 历史遗留待办（libc.a 归档、pcc ANSI 前端、ISO 深目录、JLFS 目录上限等）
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

### 六、已完成任务索引（概要节点 → TASKDETAILS.md）

<!-- SYNC:INDEX:BEGIN -->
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

