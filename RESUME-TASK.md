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

4. **从哪继续**：**当前唯一恢复任务是“VM 九项加固的剩余部分”，
   见本节下方 “★ S573（进行中——唯一恢复任务）”。** 该节逐项标明 1–9 的真实
   状态、未验证边界和恢复命令。最近交付一行一个（完整正文见 TASKDETAILS）：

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

### ★ S573（进行中 —— 唯一恢复任务）：VM 九项加固的剩余部分

> 本节点是当前唯一开工入口。S558 的客户机内编译/链接已由 S563、S565 覆盖，
> 不再作为待办；历史细节查 [TASKDETAILS](TASKDETAILS.md)。
> 本轮只做 Windows 构建与 QEMU，不做 Ubuntu 运行验证。
> 硬约束：`kernel/arch/` 之外只能是架构无关的通用 C；不得新增汇编、内联汇编、
> x86 PTE 位、寄存器或端口操作。需要这些能力时扩展 `pmap_as` 等通用接口，
> 由 `arch/<port>/` 实现。

**S572 阶段 A 已完成并实测的部分**

- commit `907c19c`：fork/vfork 继承 `uk_p_vma[]` 与 mmap 游标；共享文件 VMA
  在 COW 克隆后撤销子进程的物理页引用，子进程首次访问经 VMA 重新取得
  pagecache 引用；`munmap`/exit 统一处理 present、zcomp、shared-cache 页。
- fork 前 `vm_prepare_fork()` 尝试物化压缩页；`map_if_absent` 不再把
  `PG_ZCOMP` 当成空 PTE。**这是保守实现，不代表压缩页组合路径已实测命中。**
- 新增 `libexec/vmlife.c`，已进入 `build_sh.ps1` 和 ISO 的 `/bin/vmlife.elf`。
- 2026-12-13 07:00 前 Windows/QEMU 实测：`vmlife` 的 anon-fork、shared-fork、
  zcomp-fork/data 三项 PASS；`test_mmap`、`test_cow`、`test_fault`、
  `test_pthread` 全部 PASSED，未见 double put/bad put/invalid free 误报。
- `/dev/vmstat` 新增 zcomp compressed/decompressed/rejected/full 计数。

**九项真实状态（不要把“编译通过”当成“运行验证过”）**

1. **fork 后 mmap 继承：已完成并通过针对性实测。** 尚未覆盖所有复杂 VMA
   拆分场景，但主路径可用。
2. **zcomp 生命周期：部分完成。** 已补 fork 前物化、munmap/exit 槽释放和
   `map_if_absent` 防覆盖；多次负载后 `/dev/vmstat` 仍为 compressed 0，
   所以“已压缩页 → fork/munmap/exit”的运行期路径**尚未命中验证**。
3. **munmap/地址空间拆除的跨核 TLB 完成屏障：未完成。** 现有
   `pmap_as_unmap()` 只刷新本核；`zcomp_reclaim()`/COW 已有广播，不能当作
   munmap 屏障。下一步复用 `sys/ipi.c` 的 ack/timeout，超时不得释放可能仍被
   旧 TLB 使用的页。
4. **pagecache/物理页/VMA 所有权：部分完成。** 已测父子共享映射、父先
   munmap/退出、子进程读后 msync/munmap；完整 cache 淘汰、多轮 refs 基线和
   “子先退出/父后退出”全部排列尚未测。
5. **运行期 OOM 可恢复：未完成。** `page_alloc()` 到顶仍 panic；
   `phy_page_alloc()`、页表增长、fault/fork/exec 的失败回滚仍需审查。
   早期启动分配可保留 panic，运行期用户分配必须返回 ENOMEM 或终止肇事进程。
6. **pinned 地址空间延迟回收：未完成。** `addrspace_quiesce()` 超时仍设置
   `uk_pd_pinned` 并永久保留；需要最小 pending 队列和安全点重试，超时继续隔离。
7. **内核 malloc/free：基础版本已完成并实测。** `kernel/sys/stubs.c` 现为
   256 KiB 块分配器，支持 16 字节对齐、释放、相邻块合并、重复/越界 free 检查，
   耗尽返回 NULL；监控器 `kmalloctest` PASS（释放后 used 回基线、4 KiB 可复用）。
   尚未做长时间高碎片压力和所有 `M_WAITOK` 调用点审查，不能等同完整 BSD kmem。
8. **用户线程栈 guard：未完成。** 自动栈按 tid 分槽，但 fault 只检查整个
   32 MiB 窗口，没有 tid 归属/guard；需防止落入相邻线程栈，勿误伤主线程和
   自定义栈。
9. **重复/非法页释放：部分完成。** 已加 `page_put()` 的 PA 范围、0 引用和
   原子竞争保护，以及 `page_free()` 的越界 PA 拒绝/计数；**直接 `page_free()`
   的重复释放、空闲页二次入链尚未被空闲位图识别**，不能称完整解决。

**下次恢复顺序（整体优先，单项做到安全可用即可）**

1. 先做第 3、6 项：跨核 TLB ack/timeout 与 pinned AS 延迟回收；再补第 4 项
   的多轮 cache refs/退出顺序测试。每步跑 `vmlife`、`test_pthread`、
   `test_preempt`、`test_cow`。
2. 再做第 5 项 OOM 错误传播和第 9 项剩余的重复 `page_free` 检测；小内存测试后
   shell 必须仍能执行 `ps`、`vmstat`、`date`。
3. 第 7 项已有基础可用版本；随后做第 8 项栈 guard，并给内核堆补高碎片/长期
   分配释放压力和关键调用点 NULL 检查。
4. 最后才跑全量 26 套验收和 8 核 soak。历史基线为 24 PASSED / 2 FAILED；
   两个失败是已删除功能的 `test_subsys`/`test_ipl`，不得通过删测试转绿。
5. 压力采样：`tools/soak_p1.ps1`，在 30、60、90……510 秒共 17 个时点主动查询
   `ps`/`vmstat`/`date`。本轮按 7:40 阶段上传截止收口，**尚未执行最终全量和
   8.5 分钟压力，不得宣称已通过**。

**Windows 恢复命令**

```powershell
cd C:\Users\Administrator\Desktop\work\bsd45
powershell -NoProfile -ExecutionPolicy Bypass -File build_kernel.ps1
powershell -NoProfile -ExecutionPolicy Bypass -File build_sh.ps1 -Target sh
powershell -NoProfile -ExecutionPolicy Bypass -File build_iso.ps1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\test_mmap.ps1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\test_cow.ps1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\test_pthread.ps1
# vmlife：自动进 shell 并执行 /bin/vmlife，等待最终 PASS
powershell -NoProfile -ExecutionPolicy Bypass -File tools\run_qemu_test.ps1 `
  -Keys 'shell|/bin/vmlife|exit 0' -WaitFor 'vmlife: PASS' -TimeoutSec 100
```

每阶段结束：更新本文件（已完成任务用 `### Sxxx：...` 交给
`python sync_task_docs.py` 归档；唯一进行中的 `★ S573` 不匹配同步规则，继续留
在 RESUME），然后提交并推 `origin main`、`alloc main`。

### 一、当前状态（2026-12-13）

- 客户机构建链：S561 → S567 连续七步打通（脚本能力、`execve` 透传环境、
  编译 73/73、JLFS 目录三处 bug、链接、启动、`mkfs.jlfs`、Ubuntu/bash 对齐）；
  流程文档见 [`docs/in-guest-kernel-build.md`](docs/in-guest-kernel-build.md)。
- 当前唯一恢复任务：上方 “★ S573” 节。VM 九项中第 1 项已实测完成，第 7 项
  基础堆复用已实测，第 2/4/9 项为部分完成，第 3/5/6/8 项未完成；最终全量与
  8.5 分钟压力尚未执行。S558 自举历史已由 S563/S565 覆盖，不再是待办。
- 宿主 / 虚拟机双平台构建脚本已对齐：`build_*.ps1`、`build_*.sh`、`make arch=x86|arm|amd64|mips`。
- 更早的提交流水（S557 → S547）已归档到
  [TASKDETAILS 当前状态快照](TASKDETAILS.md#status)；逐任务概要节点见 §六。

### 二、下一步

1. 按上方 “★ S573” 节继续 VM 加固：优先跨核 TLB/延迟回收、OOM 回滚，
   再做栈 guard、完整回归和 17 时点压力。客户机内自举流程文档仅作历史参考：
   [`docs/in-guest-kernel-build.md`](docs/in-guest-kernel-build.md)。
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

