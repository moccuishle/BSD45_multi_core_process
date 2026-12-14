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

4. **从哪继续**：**当前唯一恢复任务是“VM 生命周期与 OOM 剩余加固”，
   见本节下方 “★ S574（进行中——唯一恢复任务）”。** 该节开头有一张
   「▶ 新机器从这里开始」表，列出剩下 A–E 五项各自在哪个草稿分支、写了什么、
   还缺什么；后面才是 1–9 项的历史状态与验收判据。**不要另找入口。** 最近交付一行一个（完整正文见 TASKDETAILS）：

   - **S574 第 A 项：`sig_stop` 重复报告**（`uk_p_stopreported`；恢复/强杀/新停止
     清位），`/bin/vmlife sigstop` + shell `jobs` 联调 + OOM 2/2 + 千轮 soak 17/17
     + 26 套 25/0/1，已合入 main `cb8257f`（2026-12-15）
   - [S574 阻塞/唤醒协议](bsd45/docs/block-wake-protocol.md) — 四条规则
     R1/R2/R3/R4；wait4 幻影返回 + rdstress 唤醒早于发布 + 管道多读者/多写者；
     千轮 soak 17/17、OOM、`pipemr`/`pipemw`（2026-12-14 两遍）
   - S574 第 6 项：地址空间延迟回收（`free_as_now` + `as_pending[]` 安全点重试），
     `tlbfail` 注入 `deferred 13 / reclaimed 13 / leaked 0`；OOM 2/2、千轮 soak
     17/17（`as-leaked 0` 全程）、全量 26 套 19/7 无回归（2026-12-14）
   - S574 第三遍：全量 26 套 triage 结案，`/test` 漏建是 4 套失败的共同根因
     （`-Target sh` 现在一并建 `test.elf`，ISO 缺它直接报错）；基线升到
     **25 PASSED / 0 FAILED / 1 SKIP**（2026-12-14）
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

### ★ S574（进行中 —— 唯一恢复任务）：VM 生命周期与 OOM 剩余加固

> 本节点是当前唯一开工入口。历史任务只作参考，不再保留多个“进行中”入口。
> 本轮只做 Windows 构建与 QEMU，不做 Ubuntu 运行验证。
> 硬约束：`kernel/arch/` 之外只能是架构无关的通用 C；不得新增汇编、内联汇编、
> x86 PTE 位、寄存器或端口操作。需要这些能力时扩展 `pmap_as` 等通用接口，
> 由 `arch/<port>/` 实现。方案以整体可靠达到约 80% 为先，不为局部极端边界
> 无限重构；每修一项必须带针对性回归。

**▶ 新机器从这里开始（2026-12-15 收工状态）**

**A–E 五件套全部封板并合入 `main`（`d6cc005`）**，内核
`build\bsd45.elf` sha256 `9DAA473…E673`，合并树上重跑全量 26 套
**25 PASSED / 0 FAILED / 1 SKIP**，OOM 2/2、千轮 soak 17/17 也都在合并树上复验过。

| 项 | 分支 | 状态 | 关键证据 |
|---|---|---|---|
| A `sig_stop` 重复报告停止 | `s574a` | 合入 `cb8257f` | `vmlife sigstop` PASS；shell `kill -STOP` 后 `jobs` 不空转 |
| B 延迟回收队列满降级 | `s574b` | 合入 `ff7826f` | `asfill 40` → `pending 32 leaked 8 qfull 8` 且 8 行 `as-qfull:`；恢复后 `reclaimed 32` |
| C 第 9 项双重释放位图 | `s574c` | 合入 `abc4dbf` | 启动打印 `free bitmap 32735 pages at fd400000`；`bmdtest: PASS`（正例+负例） |
| D pagecache 淘汰 + 父子退出排列 | `s574d` | 合入 `5cd46b4` | `pglife:` 全项 PASS（evict-clean/dirty、6 轮 refs 1113、3 轮 shared 1129、4 个退出排列） |
| E 工作线程槽越界 + 堆压力 | `s574e` | 合入 `d6cc005` | `thrslot PASS (SIGSEGV 11, neighbour stacks intact)`；`kmallocstress PASS (used 0->0, high 259056, exhaust NULL 65)` |

**S574 五件套到此结束。** 下一轮如果还要继续压这一块，建议从“页表页与 PD 的
双重释放注入”“`kmalloc` 64–128 KiB 区间的碎片长期行为”“pagecache 在高负载下的
淘汰顺序”这三条里挑，别回头重做已经封板的项。

**下次开工的动作（按顺序，别跳）**

1. `git fetch` 两个远端，确认 `main` = `d6cc005`；分支 `s574a`–`s574e` 保留作历史。
2. 新项一律 `git worktree add ..\wt-x -b <新分支> origin/main`，不要复用旧 worktree。
3. 每项验收仍是四件套：**针对性用例 + OOM 2/2 + 千轮 soak + 全量 26 套**，
   门禁口径 `SUMMARY pass 25 fail 0 skip 1`。soak 要排队跑。
4. **构建必须看退出码 + 内核 sha256 变了没有**（见下面“踩过的坑”），
   `build_iso.ps1` 只打包，不保证内核新。
5. 本地测试脚手架不入库，需要时从旧 worktree 复制：`build\drive.ps1`（按命令
   逐条带延时驱动串口，适合交互 shell / monitor 注入）、`build\regress.ps1`
   （串行 26 套，打印 `SUMMARY pass X fail Y skip Z`）。soak 用
   `tools\soak_p1.ps1 -Loops 1000 -Smp 8 -Mem 1024`，python 用
   `C:\Users\Administrator\.workbuddy\binaries\python\versions\3.13.12`。

**踩过的坑（2026-12-15，务必记住）**

- **cherry-pick 会静默丢补丁**：`s574c`/`s574b` 都基于旧基线，`git cherry-pick`
  只把冲突块装进树，干净可应用的 hunk 反而丢了，于是 `build_kernel.ps1` 报
  `FAIL xxx.o`，但 `bsd45.elf` 还是旧的、`build_iso.ps1` 照常出 ISO —— 门禁会
  在旧内核上“通过”。正确做法：用 `git merge --no-ff` 做真三方合并，合完逐文件
  `git diff <分支> -- <文件>` 必须为空（或只差别的项的改动），并且**启动日志里
  必须看到本项的痕迹**（`free bitmap` / `as-qfull` / `pglife:` / `thrslot`）。
- **`tlbfail N` 的注入次数要大于 `NASFREE`（32）**，否则后面的释放当场成功、
  根本走不到队列满（第一次用 30 就得到 `qfull 0` 的假阴性）。
- 四个 agent 同机抢 16 核会把千轮 soak 的 `noprompt`/计数拖停（B 和 E 各吃过
  一次），soak 一律串行跑。

**S574 第 A 项：`sig_stop` 重复报告（2026-12-15 封板，已合入 main）**

- **问题**：`wait4_reap()` 的 WUNTRACED 扫描每次都把同一个 `P_STOPPED` 子进程
  再报一次，于是带 WUNTRACED 的父进程拿不到阻塞语义、一直拿到同一个 pid；
  ash 的非阻塞回收循环（`showjobs()` 里的 `dowait(0)`）在一个停止的后台作业上空转。
- **改法**：`kprocess.h` 新增 `uk_p_stopreported`（槽位由 `proc_alloc()` 清零）；
  `wait4_reap()` 交出停止状态时置位、再次扫描到就 `continue`；`sig_send()` 的
  SIGCONT/SIGKILL、`sig_deliver()` 恢复路径、`sig_stop()` 每次新停止都清位，
  所以“同一个进程以后再停一次”仍能再报一次。`libexec/vmlife.c` 新增 `sigstop`
  用例（pipe 阻塞子进程 → SIGSTOP → WUNTRACED 只取到一次 → `WUNTRACED|WNOHANG`
  必须 0 → SIGCONT + 喂管道 → 干净收尸）。
- **证据 1（用例）**：`/bin/vmlife sigstop` → `sigstop PASS (one stop report, clean exit)`。
- **证据 2（shell 联调）**：交互 sh 里 `/bin/sleep 30 &` 后 `kill -STOP 2`，
  `jobs` 每次只打一行 `SIGSTOP`、提示符立刻回来、随后 `/bin/date` 正常执行
  （旧代码这里会空转）。
- **证据 3（OOM 2/2）**：`vm: first runtime OOM allocation failure`，
  `failures 0 -> 9`、`0 -> 8`，12 个子进程按序回收，shell 存活并跑通 `ps`/`vmstat`/`date`。
- **证据 4（千轮 soak）**：8 核 / 1024 MB、586 s、5184 条命令，
  `pthread 1000/1000`、`aiotest 1000/1000`、**17/17 检查点（30–510 s）**、
  `TRAP=0 user_fault=0 triple_fault=0 STACK OVERFLOW=0 no prompt=0`、
  17 次 `vmstat` 全 `as-leaked 0 as-deferred 0 reclaimed 0 pending 0`、`[user exit 0]`。
  日志 `wt-a/bsd45/build/s574a-soak-20261215-015042.{log,checks}`（未入库）。
- **证据 5（全量 26 套）**：25 PASSED / 0 FAILED / 1 SKIP（`test_ipl` 是 SKIP）；
  cherry-pick 到 `main` 后重建，内核 sha256 与分支逐字节相同
  （`4D3BE92F4146EA0355773EB503603B83338EDAE29B04C61F2345BB17850CAD84`），
  门禁在 `main` 上重跑一致。
- 改动文件：`kernel/include/sys/kprocess.h`、`kernel/sys/kern_exit.c`、
  `kernel/sys/kern_sig.c`、`libexec/vmlife.c`。
- **顺带记下的既有事实（不是本轮引入）**：后台子进程要等父进程阻塞/让出才第一次
  被调度（`/bin/sleep 30 &` 的 `execve` 行会晚到，直到 shell 去等下一个前台命令）；
  `init` 是 `exec` 成 sh 的，所以 sh 的 pid 是 1、第一个子进程是 2。

**截至 S573 的九项状态**

1. **fork 后 mmap 继承：主路径完成并实测。** fork/vfork 继承 VMA 与 mmap
   游标；复杂 VMA 拆分、全部退出顺序仍可补测试，但不阻塞主流程。
2. **zcomp 生命周期：部分完成，运行期组合路径未命中。** 已有 fork 前物化、
   munmap/exit 槽释放和 `map_if_absent` 防覆盖；soak 中 compressed 始终为 0，
   不能声称已验证“真实压缩页 → fork/munmap/exit”。
3. **munmap/地址空间拆除的跨核 TLB 完成屏障：已完成（S574）。**
   `pmap_as_unmap()` 只刷新本核；不能把 zcomp/COW 的局部广播当成 munmap
   完成屏障。复用 `sys/ipi.c` 的 ack/timeout；超时不得释放可能仍被旧 TLB
   使用的页——票据/批量屏障已实现并通过正常路径与 `tlbfail` 注入，超时改为
   延迟回收（见第 6 项），不再点名释放。
4. **pagecache/物理页/VMA 所有权：部分完成。** 已测父子共享映射、父先
   munmap/退出、子进程读后 msync/munmap；cache 淘汰、多轮 refs 基线和
   子先退出/父后退出的完整排列仍未测。
5. **运行期 OOM 可恢复：最小传播已完成，不是全部路径。** `page_alloc()`
   在 `page_runtime_ready` 后返回 0，不再到物理上限立即 panic。
   已盘点：`vm_fault.c` 至少涉及匿名 mmap、私有文件页、zcomp refill、
   demand-zero、COW 五处；`kern_exec.c`、页表增长和 `phy_page_alloc()` 也有
   调用。先区分启动期与运行期，再逐个补失败回滚；不能只让分配返回 NULL。
   验收：小内存/页耗尽测试后，肇事进程收到 ENOMEM 或 SIGSEGV，shell 仍能
   执行 `ps`、`vmstat`、`date`。
6. **pinned 地址空间延迟回收：已完成（最小版本，2026-12-14）。**
   `free_address_space()` 拆成 `free_as_now()`（原同步+遍历，失败时一个 PTE/
   页引用都没动，可安全重试）与外层；外层先 `as_pending_drain()` 再释放，
   `EBUSY` 则入队（`NASFREE 32`）+ `as_diag_deferred++`，下次释放时重试，
   队列满才 `as_diag_leak++`。**没有**恢复上次回退的 pending AS/softirq/TCB
   状态机——延迟回收只在"释放地址空间"这一个安全点做，不引入新的调度状态。
   未验证边界：队列满（32 深度）的降级路径未被任何测试触发过（见下）。
7. **内核 malloc/free：基础版本完成并实测。** 256 KiB 块分配器，16 字节对齐、
   释放、相邻块合并、重复/越界 free 检查，耗尽返回 NULL；`kmalloctest` PASS。
   剩余是高碎片/长期压力、所有 `M_WAITOK` 调用点和分配失败 NULL 检查。
8. **用户栈增长边界：基础版本完成并实测。** 主栈及 16 个固定线程栈槽的最低
   一页不再 demand-zero；自定义栈不受此分配器保护。该机制只阻止未映射页的
   自动增长，不是预先撤销已映射页的完整 guard page，也不拦截跨过整个槽的
   大跨度访问。工作线程槽的越界正例和自定义栈仍待补。
9. **重复/非法页释放：部分完成。** `page_put()` 检查 PA 范围、0 引用和原子
   竞争；`page_free()` 拒绝越界 PA。S573 又把“引用表是否覆盖”改为直接检查
   `page_ref == 0 || (pa >> 12) >= page_ref_pages`，不再用索引 0 判断，避免
   高物理地址端口误判。**直接 `page_free()` 的重复释放和空闲页二次入链仍未
   被空闲位图识别。**

**S574 本轮实测状态（2026-12-14，Windows/QEMU）**

- **[2026-12-14 续] wait4 阻塞/唤醒协议已修完并通过重复验证，这是本轮唯一的主线结论。**
  两条故障是同一条规则的两个半边，规则本身写成独立文档
  [`bsd45/docs/block-wake-protocol.md`](bsd45/docs/block-wake-protocol.md)
  （R1 阻塞原因显式记录 / R2 先发布状态再检查唤醒 / R3 撤销阻塞必须就地）。
  - **`got 7`（幻影返回）**：`do_wait4()` 二次扫描命中后用 `proc_wake(cur)` 撤销
    阻塞，把**本核正在执行**的 TCB 挂上运行队列；该 TCB 还在照常 `iret` 回用户态，
    于是同一 TCB 被恢复两次，第二次带着 `uk_regs` 里保存的旧 eax（wait4 的系统
    调用号 7）返回。改为就地解阻塞：`uk_state = P_RUN` +
    `sched_running(cur_thread, cpu_id())`，绝不入队；并加有界探针
    `wait4: pid N reaped M after block (in place)`。
  - **`rdstress` 每跑必挂（唤醒早于发布）**：`proc_exit()` 的唤醒循环跑在子进程
    还是 `P_EXITING` 的时候，父进程若在那之后"扫描→置标记→阻塞"，既看不到僵尸、
    又已经扫过该槽位，永远等不到唤醒。`/bin/rdstress` 的子进程几微秒就退完，父
    进程进 wait4 时最后一个孩子还在 `proc_exit` 里，所以每圈必挂（上一版 soak 在
    第 ~500 圈、`/bin/rdstress` 处静默停止，QEMU 仍在空转）。修法：在发布
    `P_ZOMBIE` **之后**再查一次（`wait4_wake_parent()`），两段都在 BKL 里，
    必有且只有一方看见另一方；命中则槽位直接 `P_FREE`。
  - **阻塞原因门（防打错人）**：新增 `kprocess.h: uk_wait4`。`proc_exit()`/
    `sig_stop()` 只唤醒**阻塞在 wait4 里**的父进程；`sig_send()` 的 EINTR 分支和
    `do_wait4()` 入口/所有返回路径都清标记（标记生命周期必须闭合）。此前只看
    `P_BLOCKED`，子进程退出会把 4 字节状态写进一个正在读管道的父进程的
    `uk_wait_status`（上一次 wait4 残留的用户指针），并让 `read()` 返回一个 pid。
  - 改动文件：`kernel/include/sys/kprocess.h`、`kernel/sys/kern_exit.c`
    （`wait4_hand_over()` / `wait4_wake_parent()` 交接函数）、`kernel/sys/kern_sig.c`；
    `libexec/vmlife.c`。
- **OOM 用例已做到确定性命中物理上限（判据没有放松）。** 12 个子进程顺序 fork
  时，前面的先退出放页，峰值压不到上限，用例会报 `physical OOM NOT REACHED`；
  曾试过管道屏障，但本端口 `NPIPE 8` / `NFD 16`，12 个子进程各持一条通道不可能，
  且单管道多读者只有 `pp->rpid` 一个槽位（11 个读者会永睡，已记入协议文档 §四）。
  最终改为把需求量定死：每个子进程 16 MB 映射 + 48 MB demand-zero 堆 = 64 MB，
  两个子进程即超过 128 MB。
- **OOM 重复验收：7/7 通过。** 8 核、128 MB、`/bin/vmlife oom` 连续 6 次 PASS，
  加上改前进解阻塞之前的 1 次 PASS；每次都命中 `vm: first runtime OOM allocation
  failure`（`failures 0 -> 11`），12 个子进程按序回收（`status b` = SIGSEGV 或
  `900`），父进程再次 fork/wait 成功，随后 `vmstat`/`ps`/`date` 正常。
- **千轮 soak 通过（最终 ISO）。** 8 核、1024 MB、1000 圈：5184 条命令、
  pthread 1000/1000、aiotest 1000/1000、**17/17 检查点（30–510 秒）**、543 秒；
  `trap=0 user_fault=0 triple_fault=0 stack_overflow=0 **wait4_fail=0
  live_pd=0 tlb_timeout=0`，`[user exit 0]` 正常。日志
  `build/s574-soak-20261214-055052.*`（未入库）。
- **全量 26 套：19 PASSED / 7 FAILED，本轮改动没有引入新失败（有 A/B 证据）。**
  对 `test_s4(1)`、`test_proc(8)`、`test_tty(4)`、`test_s10(4)`、`test_sig(8)`
  用 `git stash` 暂存本轮改动、重建基线 ISO 后逐项对比，**失败计数完全一致**，
  即它们在 S574 代码上本来就失败，与本次 wait4 改造无关。加上既有的
  `test_subsys(3)`、`test_ipl(9)`，共 7 项。`test_s4` 已定位为**过期判据**：
  它找的 `execve /bin/sh: via vnode` 字样现在打的是 `execve /bin/sh: entry ...`
  （行为仍是从 CD 装载，判据没跟上输出）。**旧的“24 PASSED / 2 FAILED”基线
  不再适用于 S574 代码，不得再引用。**
- **第 3 项主体已实现并通过正常路径/故障注入。** `ipi.c` 为每个 CPU/action
  发精确票据，接收方在刷新完成后发布完成值；`ipi_tlb_sync_all(50)` 对所有
  目标共用总截止时间并轮询未完成票据。`munmap`/`mmap_teardown` 每批最多
  32 个 present 页，先清 PTE，屏障成功后才 `page_put()` 或释放 cache pin；
  失败则不释放该批并增加 `page_diag_tlb_pin`。zcomp 项无硬件 present TLB，
  仍直接释放压缩槽。`free_address_space()` 开头也做屏障，失败返回 `EBUSY`
  且尚未遍历释放。monitor 新增 `tlbfail N`。
- **第 5 项只完成“最小传播”，不能称全部 OOM 路径完成。** `page_alloc()`
  在 `page_runtime_ready` 后返回 0，不再到物理上限立即 panic；匿名/私有
  文件页、zcomp refill、demand-zero、COW、PD/用户页表、exec 映像/参数页及
  `cd_map()` 已补 NULL/错误检查。`map_if_absent()` 的 `-1` 现在表示页表分配
  失败，与 `0` 的竞争失败区分。exec/fork 半成品 AS 选择隔离泄漏并计数，
  没有完整逐页回滚；其它直接 `phy_page_alloc()`/内核窗口路径也未全部审计。
- **第 6 项（地址空间延迟回收）已实现并通过注入 + OOM + 千轮 soak + 全量回归。**
  旧代码 `free_address_space()` 里 `ipi_tlb_sync_all(50) != 0` 就 `as_diag_leak++`
  返回 `EBUSY`，而两个调用方（`kern_exit.c`、`kern_exec.c`）都忽略返回值，
  于是一次 IPI ack 超时就永久泄漏整个地址空间——上一轮 soak 的 `as-leaked 1`
  就是这么来的（同一次启动本就有 7–36 次 `ipi: tlb ... timeout`）。
  - 改法（R2 形状）：`free_as_now()` 只做"同步 + 遍历释放"，失败路径**一个 PTE、
    一个页引用都没动**，所以可重试；外壳 `free_address_space()` 先
    `as_pending_drain()`（安全点），再 `free_as_now()`，失败则 `as_pending_push()`
    入队并 `as_diag_deferred++`；队列满 `NASFREE 32` 才 `as_diag_leak++`。
    `as_reclaim_busy` 防重入（失败会把条目放回队列，重入会递归）。
  - **证据 1（注入，`tlbfail 30`）**：`as-leaked 0 as-deferred 1 reclaimed 1
    pending 0`，日志里出现 `free_address_space 56e000 tag deferred`，说明确实是
    下一个安全点把推迟的地址空间真释放了，不是丢弃。
  - **证据 2（注入，`tlbfail 400` + 8 次 `/bin/vmlife pipemr`）**：`as-deferred 13
    reclaimed 13 pending 0 leaked 0`。队列从未被填满——因为每次释放都顺带 drain，
    注入被消耗得比堆积快，这是想要的性质；代价是**队列满的降级路径仍未实测**，
    只有代码审读（会 `as_diag_leak++` 并返回 EBUSY，即退回旧行为）。
  - **证据 3（OOM 2/2）**：`failures 0 -> 10`、`10 -> 17`，`pages alloc 234236
    freed 233171 inuse 1065`（与改前一致），`as-leaked 0 pending 0`。
  - **证据 4（千轮 soak，8 核 / 1024 MB，最终 ISO）**：536.1 s、5184 命令、
    17/17 检查点、`pthread_pass=1000`、`aiotest_pass=1000`、
    `trap=0 user_fault=0 triple_fault=0 stack_overflow=0 wait4_fail=0 live_pd=0
    tlb_timeout=0`；17 次 `vmstat` 全是 `as-leaked 0 as-deferred 0 reclaimed 0
    pending 0`，`pages inuse 1206` 恒定（无泄漏）。日志
    `build/s574-soak-20261214-065714.*`（未入库）。
  - **证据 5（全量 26 套）**：19 PASSED / 7 FAILED，7 项与改前逐项同计数
    （s4=1、proc=8、tty=4、s10=4、sig=8、subsys=3、ipl=9），无回归。
  - 改动文件：`kernel/vm/vm_map.c`（`free_as_now`/`as_pending_*`/`as_pending_count`）、
    `kernel/vm/vm_map.h`、`kernel/fs/vfs.c`（vmstat 行尾加
    ` as-deferred N reclaimed M pending N`，`as-leaked N` 保持原位供 grep）。

- **全量 26 套的 7 项失败已 triage 完（2026-12-14 第三遍），新基线 25 PASSED / 0 FAILED
  / 1 SKIP。** 结论：**没有一项是内核缺陷**，其中 4 项是构建链没建 `/test`，1 项判据
  过期，2 项测的是 S519 已移除的机制。
  - **根因（4 项，S5/S6/S10.1/S10.2）**：`mon.c` 的 `test` 命令加载 `/test`，而
    `/test` 的源码是 `libexec\t_libc.c`，只有 `build_sh.ps1 -Target test` 会产出
    `out\userland\test.elf`；标准构建顺序（`-Target sh`）从没建它，`build_iso.ps1`
    又只是 `if (Test-Path $test)` 静默跳过 → ISO 里没有 `TEST.ELF`，四个套件全部停在
    `no image for /test`。实测修复前 `test` 命令的输出就是这一行。
    修法：`build_sh.ps1 -Target sh` 把 `t_libc.c` 当又一个内置工具建出来（与
    `$tools` 同一套链接/objcopy 分支，产出 `out\userland\test.elf`）；`build_iso.ps1`
    在"userland 有 `sh.elf` 却没有 `test.elf`"时直接 `throw`，不再默默出 ISO。
    修后 S5/S6/S10.1/S10.2 全部 PASSED，且耗时从 150 s 级掉到 5–13 s（不再等超时）。
  - **`test_s4` 判据过期**：它找 `execve /bin/sh: via vnode`，现在加载器打的是
    `execve /bin/sh: entry <va> esp <sp> pd <pd> argc <n>`（`via vnode` 字样只剩在
    `exec /sbin/init: via vnode (N bytes)` 那一行）。这条真正要断言的是"sh 不是从
    内嵌 ramfs 来的"，下面的否定匹配本来就覆盖，改判据后 PASSED。
  - **`test_subsys`：内核侧三条检查退役**。`subsystest`/`subsys` 两个 monitor 命令
    随 S519 的 subsys/ 人格层一起删掉了（`kernel/sys/glue.c:888` 有原文），user 侧
    `/bin/subtest` 的四套 ABI 调用仍然全过 → 套件现在 PASSED，只退役内核侧三条。
  - **`test_ipl`：整套 SKIP**。IPL 0–15 空间、pending 位图、线程 base_ipl/继承都是
    S519 移除的（PIT 只是 plain tick source），`ipl`/`ipltest`/`ipltrace` 命令与
    `itrace:` 记录一起消失，`kernel/thread/kthread.c:1455` 只剩一行死掉的 `ipltest:`
    打印。套件保留成"若恢复 IPL 层要满足什么"的规格，改为报 SKIP；回归脚本新增
    SKIP 列（`SUMMARY pass X fail Y skip Z`），这样 `fail` 才继续等于"真缺陷"。
  - **教训（写进恢复流程）**：套件长期变红而没有 triage，等于把 7 个未知数当成
    噪声；一次"缺一个用户态程序"就能让 4 个套件红几个月。以后构建链任何"静默跳过"
    都要改成硬报错。
- **常规回归（本轮最终 ISO，8 核 / 1024 MB）。** `vmlife`、`vmlife stackguard`
  在 26 套里分别由 `test_s4`/`test_mmap` 之外的单脚本覆盖；`test_mmap`、
  `test_cow`、`test_fault`、`test_preempt`、`test_cache`、`test_pthread`、
  `test_kthread`、`test_badptr` 全绿。`/bin/rdstress` 连跑两次 PASS（改前必挂）。
- **环境注意。** 本机无可用 Python/py launcher，`soak_p1.ps1` 不能直接运行。
  本轮用 `build/s574_soak_driver.ps1` 完成等价串口负载和 17 点查询，用
  `build/s574b-regress.ps1` 串行跑 26 套（四个 SM 敏感套件走
  `build/s574-test-*-run.ps1` 的 `-CpuCount 8` 版本）；两者都在 `build/`，
  未入库。完整 userland 构建顺序必须是
  `build_userland.ps1` → `build_sh.ps1 -Target sh` → `build_kernel.ps1` →
  `build_iso.ps1`，否则可能缺 `/sbin/init` 或退回 tiny sh。
  **S574 第三遍起 `-Target sh` 会一并产出 `out\userland\test.elf`（`/test`）**，
  `build_iso.ps1` 在"有 `sh.elf` 无 `test.elf`"时直接报错——此前漏这一步会让
  S5/S6/S10.1/S10.2 四套全部停在 `no image for /test`。
  `run_qemu_test.ps1` 新增 `-CpuCount`，需要 8 核时必须显式传 `-CpuCount 8`；
  不传仍是 1 CPU。**内核内存规划是写死的 128 MB 规模**（kheap 48/uheap 64/
  mmap 16），`-MemMB 64` 会在启动后跑到规划之外并反复 SIGSEGV，不要用小内存
  做 OOM 验收，用 128 MB + 放大后的子进程需求量。

**下次恢复顺序（唯一路径，不要再找别的入口）**

0. 先读本节开头的「▶ 新机器从这里开始」表：**A–E 已全部封板合入 `main`
   （`d6cc005`）**，那张表同时是“这轮做完了什么”的记录。要继续压这一块，从
   表下面给的三个候选方向（页表页/PD 双重释放注入、`kmalloc` 64–128 KiB 碎片、
   pagecache 高负载淘汰顺序）里挑一项，别回头重做已封板的项。
1. 新项一律从 `main` 开新分支：`git worktree add ..\wt-x -b <新分支> origin/main`。
2. 每项都要走完四件套才算完成：**编过 → 针对性用户态用例 → OOM 2/2 → 千轮 soak
   → 全量 26 套**（`SUMMARY pass 25 fail 0 skip 1`，新增套件另计）。
3. 用例必须能自己造出并发/竞态形态（`pipemr`/`pipemw`/`sigstop`/`pglife`/
   `thrslot`/`asfill` 就是模板）——规则 R4 是被这种用例当场抓出来的，纯推理没抓到。
4. **第 6 项与 B 项已封板**，不要改回“超时就泄漏”、也不要把 `as-qfull:` 的降级
   悄悄去掉。往 `as_pending[]` 加任何状态都要重跑注入 + OOM + 千轮 soak。
5. 基线口径：**25 PASSED / 0 FAILED / 1 SKIP**（`test_ipl` 是 SKIP，别当成 PASS，
   也别再引用 19/7 或 24/2）。
6. 合并与验证的红线见本节前面“踩过的坑”：真三方合并 + 逐文件 diff + 构建退出码
   + 内核 sha256 + 启动日志痕迹，缺一条就可能拿旧内核的绿灯当证据。

**Windows 恢复命令**

```powershell
cd C:\Users\Administrator\Desktop\work\bsd45
powershell -NoProfile -ExecutionPolicy Bypass -File build_kernel.ps1
powershell -NoProfile -ExecutionPolicy Bypass -File build_sh.ps1 -Target sh
powershell -NoProfile -ExecutionPolicy Bypass -File build_iso.ps1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\test_mmap.ps1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\test_cow.ps1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\test_fault.ps1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\test_pthread.ps1
# 预期：越界子进程 SIGSEGV，父进程打印 stack-guard PASS，随后 shell 存活
powershell -NoProfile -ExecutionPolicy Bypass -File tools\run_qemu_test.ps1 `
  -Keys 'shell|/bin/vmlife stackguard|/bin/vmlife|/bin/pthread|ps|vmstat' `
  -WaitFor 'pthreadtest: PASS' -TimeoutSec 150
```

每阶段结束：只编辑 RESUME，把完成内容写成 `### Sxxx：标题（YYYY-MM-DD）`，
运行仓库根 `python sync_task_docs.py` 归档到 TASKDETAILS；唯一进行中的
`★ S574` 不匹配同步规则，继续留在 RESUME。然后提交并推
`origin main`、`alloc main`，核对两个远端 SHA。

**取草稿分支（2026-12-14 停下的 A–D）**

```powershell
cd C:\Users\Administrator\Desktop\work
$env:Path = "C:\Users\Administrator\.workbuddy\binaries\PortableGit\versions\1.3.0\cmd;" + $env:Path
$env:GIT_SSH_COMMAND = '"C:/Users/Administrator/.workbuddy/binaries/PortableGit/versions/1.3.0/usr/bin/ssh.exe" -i C:/Users/Administrator/.ssh/id_rsa -o StrictHostKeyChecking=no'
git fetch ssh://git@ssh.github.com:443/moccuishle/BSD45_multi_core_process.git "refs/heads/s574*:refs/remotes/origin/s574*"
git worktree add ..\wt-a -b s574a origin/s574a    # A: sig_stop 重复报告（最接近完成）
git worktree add ..\wt-b -b s574b origin/s574b    # B: 延迟回收队列满降级
git worktree add ..\wt-c -b s574c origin/s574c    # C: 第 9 项双重释放位图
git worktree add ..\wt-d -b s574d origin/s574d    # D: pagecache + 父子退出排列
# E 没有草稿，从 main 直接开新分支
```

每个 worktree 里先 `build_kernel.ps1`；编过之后再跑用户态用例——
**这些草稿一行都没验证过**，别把里面的注释当成已完成的事实。

### 一、当前状态（2026-12-15）

- **SSCLI 2.0 移植（S575，进行中）**：在客机内编译，不用宿主交叉编译。
  阶段 A（客机可写盘 + 源码入客机）已完成并验证：源码打成 512 MiB JLFS
  镜像挂为主通道主盘，客机里是 `/mnt/sscli`（8266 文件 / 122 MB，可读可写），
  52 字符文件名能打开，`/bin/make` 在同一镜像里仍正常。同时修掉三个真问题：
  单段名字上限 48→`VFS_NAMELEN 96`、JLFS 位图改内核堆分配（静态 512 KiB 会
  顶穿 `atdevbase` 触发布局 panic）、`mkjlfs.ps1` 的 inode 表不再钉死在 frag 64。
  全量 26 套仍是 25 PASSED / 0 FAILED / 1 SKIP。详见
  [`bsd45/docs/sscli-port.md`](bsd45/docs/sscli-port.md)。
  下一步：客机内先编 PAL（C，gcc 2.3.3 能吃），再客机内自举 gcc 2.95.3 拿 C++ 前端。
- 客户机构建链：S561 → S567 连续七步打通（脚本能力、`execve` 透传环境、
  编译 73/73、JLFS 目录三处 bug、链接、启动、`mkfs.jlfs`、Ubuntu/bash 对齐）；
  流程文档见 [`docs/in-guest-kernel-build.md`](docs/in-guest-kernel-build.md)。
- 当前唯一恢复任务：上方 “★ S574” 节。**A–E 五件套 2026-12-15 全部封板并合入
  `main` `d6cc005`**：第 3 项票据/批量屏障、第 5 项主要缺页/页表/exec/CD 窗口、
  第 6 项延迟回收、`sig_stop` 重复报告、延迟回收队列满降级、第 9 项双重释放
  位图、pagecache 淘汰与父子退出排列、工作线程槽越界与内核堆压力。
- 合并树状态：内核 `build\bsd45.elf` sha256 `9DAA473…E673`，全量 26 套
  **25 PASSED / 0 FAILED / 1 SKIP**（`test_ipl` 恒 SKIP），OOM 2/2
  （`failures 0->8`、`0->9`，`as-leaked 0`），千轮 soak 17/17。
- 分支 `s574a`–`s574e` 保留作历史与复现；worktree `wt-a`–`wt-e` 在
  `C:\Users\Administrator\Desktop\` 下（不可搬机器，新机器忽略）。
- **阻塞/唤醒协议已封板（2026-12-14）**：wait4 的幻影返回（`got 7`）与
  rdstress 挂死是同一条规则的两个半边，规则写成
  [`bsd45/docs/block-wake-protocol.md`](bsd45/docs/block-wake-protocol.md)。
  真实物理 OOM 已确定性命中并通过 7/7 重复；最终 ISO 千轮 soak 17/17、
  `wait4_fail=0`；当时全量 26 套 19 PASSED / 7 FAILED（5 项有 A/B 证据证明是
  本轮之前就失败），第三遍 triage 后已升到 **25 PASSED / 0 FAILED / 1 SKIP**。
- **管道多读者/多写者已封板（2026-12-14 第二遍）**：协议 §四 第 1、2 项完成。
  `pp->rpid`/`pp->wpid` 单槽改为"等待者自己记原因（`uk_pipeidx`+`uk_piperw`）+
  唤醒方扫进程表"，单槽字段降级成快路径提示、`rwait`/`wwait` 只当扫描开关。
  本轮同时被测试抓出**规则 R4**（撤销武装必须在确定能交接之后），已写进协议。
  验证：`/bin/vmlife pipemr`（12 读者）、`pipemw`（12 写者 × 8192 B）单核与
  真 8 核（`smpon`+`smpuser 1`）各跑多轮全 PASS；OOM 2/2 PASS；千轮 soak
  17/17、`pthread/aiotest` 各 1000/1000、`wait4_fail=0`、`[user exit 0]`；
  全量 26 套在当时是 **19 PASSED / 7 FAILED**，7 项与改前逐项同计数
  （s4=1、proc=8、tty=4、s10=4、sig=8、subsys=3、ipl=9），无回归；这 7 项已在
  第三遍 triage 全部结案（4 项是缺 `/test`、1 项判据过期、2 项测已移除机制）。
  同一轮把 `pipes[]` 移出 `.bss` 放到 `KVA_PIPE_TABLE`——本轮只加一个字段就把
  镜像末尾顶过 `atdevbase` 的余量，S462 护栏 panic 过一次（详见协议 §四 第 7 条）。
  **已 triage 完成**：第 6 项延迟回收已实现并验证（`as-leaked` 由 IPI ack
  超时驱动，现在超时只推迟不泄漏；本轮千轮 soak 17 次 vmstat 全 0）。
- **aio / ipc 审计结论（2026-12-14 第二遍，无代码改动）**：两者都已是 R1/R2
  合规，结论与证据写进协议 §四 第 3、4 条。ipc 的安全性依赖一条新写下的硬约束
  **R5**（arm 与 `P_BLOCKED` 发布必须连续，中途不得放 BKL）——
  `ipc_recv()` 1749–1753 之间确实没有 `smp_bkl_try_drop()`，而管道读/写
  （`kern_syscall.c:443/492`）会放 BKL，所以管道必须自己用 `pipe_lock` 覆盖 arm。
  aio 的"token 属于某进程但它不是 P_BLOCKED"探针在千轮 soak 里 0 次命中。
  S558 自举历史已由 S563/S565 覆盖，不再是待办。
- 宿主 / 虚拟机双平台构建脚本已对齐：`build_*.ps1`、`build_*.sh`、`make arch=x86|arm|amd64|mips`。
- 更早的提交流水（S557 → S547）已归档到
  [TASKDETAILS 当前状态快照](TASKDETAILS.md#status)；逐任务概要节点见 §六。

### 二、下一步

0. **SSCLI 移植（当前活跃）**：阶段 A 已封板，阶段 B 是在客机内编 PAL——
   `powershell -File tools\mk_sscli_jlfs.ps1` 出盘、`tools\boot_disk.ps1 -Hda build\sscli.jlfs`
   进客机、`cd /mnt/sscli/pal/unix && /bin/make`。风险与判据见
   [`bsd45/docs/sscli-port.md`](bsd45/docs/sscli-port.md)。
1. 按上方 “★ S574” 节继续（**唯一入口，开头有草稿分支表**）：wait4、管道、
   aio/ipc/`sig_stop` 审计、第 6 项延迟回收都已封板并通过 OOM + 千轮 soak +
   全量 26 套（**现基线 25 PASSED / 0 FAILED / 1 SKIP**）。剩下 A–E 五项在
   `s574a`–`s574d` 分支 + E 未开始，按 A→B→C→D→E 顺序一项一项验收合并。
   客户机内自举流程文档仅作历史参考：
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
- [S573](TASKDETAILS.md#s573) — 栈增长边界、页引用覆盖修正与 17 时点 soak（2026-12-13）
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

