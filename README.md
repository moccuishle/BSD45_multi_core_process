# BSD45 — 4.5BSD-Lite2 多核 / 多架构内核

基于 4.5BSD-Lite2 `sys/i386` 的可启动 i386 内核：交叉编译生成 **ELF32 (Intel 80386)**
内核，封装成 **El Torito 无仿真引导** 的 ISO，可从光盘启动，也可从 ISO 安装到
VMware 虚拟磁盘后直接从磁盘启动。内核已按 `kernel/arch/<port>/` 分层，同一份通用
C 代码同时服务 **i386（可链接可启动）** 与 **ARM / MIPS（可编译到目标文件）**。

> **当前模型（S28 起，延续至 S509）**：内核态进程 / 线程模型（KLT）——
> 只有 `struct process`（进程 = 地址空间 / 资源容器）和 `struct kthread`
> （线程 = 唯一调度单位、独立内核栈），**没有 `struct uproc`**；
> 用户态不持有任何进程 / 线程模型，`pthread_*` 只是 syscall 包装。
> 20 级优先级（`NPRIO 20`，0 最低、19 最高，见 `thread/kthread.h`）+ 抢占 +
> 优先级继承 + estcpu/nice 交互性评估。

![BSD45 启动到 BSD /bin/sh：ls /bin、/tmp 读写与管道](screenshot.png)

> 截图是 QEMU 串口里的实际会话（S9 验收场景）：`init` 启动 `/bin/sh`、
> `ls /bin`、`echo vfs-ok > /tmp/a`、`cat /tmp/a`、`echo hi-vfs | cat`、`exit 0`。

## 项目速览

| 指标 | 数值 |
|---|---|
| 代码基线（最后功能提交） | `aac778d`（S509：把 pmap 内省移出可移植 C，P3 第一步） |
| 分支 / 远端 | `main`，`origin/main` 同步，工作区干净 |
| 受版本控制文件 | 2782 个（`.c` 766、`.h` 691、汇编 360、`.md` 179、`Makefile/config.mk` 125） |
| 内核构建判据 | i386 链接出 `bsd45/out/BSD45.ELF`（最近一次 272,020 B） |
| ISO 判据 | `bsd45/out/BSD45-ELF-x86.iso`（最近一次 16.3 MiB，约 16 MB） |
| 架构端口 | `kernel/arch/` 下 8 个目录：i386 + 7 个 BSD45 端口（arm、mips 可编译） |
| x86 耦合门禁 | `check-x86-coupling.sh` **9 项全 PASS**（纯静态检查，不编译） |

> 两个体积数字取自本机最近一次构建产物；`bsd45/build/`、`bsd45/out/` 均在
> `.gitignore` 中，不随仓库分发，重新构建后数值会有小幅变化。

## 从哪看起

| 内容 | 位置 |
|---|---|
| 工程主目录（构建脚本、boot、kernel、libc、vms） | [`bsd45/`](bsd45/) |
| 工程说明（构建链、boot 链、工具链细节） | [`bsd45/README.md`](bsd45/README.md) |
| **任务恢复文档（最重要，先读这个）** | [`RESUME-TASK.md`](RESUME-TASK.md) |
| **任务详细记录（每个任务的完整正文）** | [`TASKDETAILS.md`](TASKDETAILS.md) |
| 多架构分层：每端口 `config.mk`、真实 `<machine/*.h>`、分发 shim | [`bsd45/kernel/arch/README.md`](bsd45/kernel/arch/README.md) |
| 抢占层移植指南（HAL 边界、必须实现的钩子） | [`docs/porting-guide.md`](docs/porting-guide.md) |
| KLT 手动测试指南 | [`bsd45/vms/README-KLT-TEST.md`](bsd45/vms/README-KLT-TEST.md) |
| ISO→虚拟磁盘安装指南 | [`bsd45/vms/README-INSTALL.md`](bsd45/vms/README-INSTALL.md) |
| 缓存 / mmap / 地址空间设计 | [`docs/cache-mmap.md`](docs/cache-mmap.md)、[`os_vm.md`](osmd/os_vm.md) |
| 调度 / 优先级实现 | [`docs/kernel-preemption.md`](docs/kernel-preemption.md)、[`os_sched.md`](osmd/os_sched.md) |
| SMP / 多核适配（拓扑、AP、每核 TSS、多核调度、IPI） | [`os_smp.md`](osmd/os_smp.md) |
| 文件系统实现清单（ISO9660/FFS/JLFS/tmpfs/sysfs） | [`os_fs.md`](osmd/os_fs.md) |
| 进程与线程实现（proc/TCB、fork/exec、KLT） | [`os_thread-process.md`](osmd/os_thread-process.md) |
| 内核调试器（kdb）与 VMware 调试 | [`os_kdb.md`](osmd/os_kdb.md)、[`os_vmware_debug.md`](osmd/os_vmware_debug.md) |
| 设计与路线（历史规划） | [`docs/object-kernel.md`](docs/object-kernel.md)、[`os.md`](os.md) |
| Windows 环境安装记录（MSYS2 + qemu） | [`ai_install_gccenv.md`](ai_install_gccenv.md)、[`hole_trap.md`](hole_trap.md) |

> 注：`docs/object-kernel.md` 是早期的**对象内核设计规划**，描述的目标
> （对象管理器、统一命名空间、API personality 等）**尚未在内核中实现**，
> 不代表当前代码状态。`docs/tla/` 下的 `cow.tla`、`ipl.tla` 是 TLC 可校验的
> 形式化模型，`tools/check_tla_model.py` 负责跑模型，不是内核代码。

## 主要完成节点

按时间倒序列出主要已完成节点。完整正文在 [`TASKDETAILS.md`](TASKDETAILS.md)，
恢复入口与当前任务在 [`RESUME-TASK.md`](RESUME-TASK.md)。

| 节点 | 主要交付 | 详情 |
|---|---|---|
| S568（2026-12-13） | 客机构建流程文档 `docs/in-guest-kernel-build.md` + `hdd/jlfs_extract.py` 入库 | [文档](docs/in-guest-kernel-build.md) |
| S567（2026-12-13） | Ubuntu/bash 构建链与 Windows ps1 对齐；`build_sh.sh` 增加 `-t` 目标（sh/test/yacc/flex/pcc）；客机内构建全链路跑通 | [S567](TASKDETAILS.md#s567) |
| S566（2026-12-13） | 客户机内 `mkfs.jlfs`（`/dev/wd0c` 原始盘伪设备），产物与宿主逐字节相同 | [S566](TASKDETAILS.md#s566) |
| S565（2026-12-13） | 客户机内编译 + 链接的内核能启动到 `BSD/386 monitor` / `bsd45>` | [S565](TASKDETAILS.md#s565) |
| S563 / S564（2026-12-13） | 客户机内 gcc 2.3.3 编译内核 73/73 通过；修掉 JLFS 目录三处真 bug | [S563](TASKDETAILS.md#s563) · [S564](TASKDETAILS.md#s564) |
| S561 / S562（2026-12-13） | guest 脚本能力（`test`/`[` 内建、`mkdir -p`、`rm -f`）；`execve` 透传用户环境 | [S561](TASKDETAILS.md#s561) · [S562](TASKDETAILS.md#s562) |
| S557（2026-12-12） | Windows 全量重建 + P1 压测 17 检查点；修 `cd_map()` 窗口游标回退漏页 | [S557](TASKDETAILS.md#s557) |
| S548 ~ S556（2026-12-11） | pcc i386 后端、yacc/flex/ccom 的 guest ELF、libc 三目录收敛、cfront 1.0/1.2.1/2.0 入库 | [S548](TASKDETAILS.md#s548) · [S549](TASKDETAILS.md#s549) · [S550](TASKDETAILS.md#s550) · [S551](TASKDETAILS.md#s551) · [S552](TASKDETAILS.md#s552) · [S553](TASKDETAILS.md#s553) · [S554](TASKDETAILS.md#s554) · [S556](TASKDETAILS.md#s556) |
| S506 ~ S547（2026-12-07 ~ 12-11） | 多架构解耦 P1–P3、amd64 长模式 + 用户态实跑、ARM/MIPS 启动到 monitor、JLFS 双间接与大镜像、i386 真 rootfs 安装 | [当前状态快照](TASKDETAILS.md#status) |
| S0 ~ S505（2026-11-14 ~ 12-07） | 内核 KLT 调度与抢占、SMP 多核、VFS/缓存、ISO→磁盘安装、26 套验收体系 | [历史归档](TASKDETAILS.md#archive) |

> 客户机（guest）内自举链的完整流程见
> [`docs/in-guest-kernel-build.md`](docs/in-guest-kernel-build.md)。

## 已实现的模块（当前代码）

按子系统列出**已在源码中存在并参与构建 / 验证**的模块；未实现或已删除的见下一节。

### 进程 / 线程 / 调度（内核态 KLT）

- `struct process`（`kernel/include/sys/kprocess.h`）：内核态进程对象，持有地址空间
  `uk_pd`、fd 表、信号、mmap、线程链表 `uk_p_threads`；BSD 原字段保留以兼容
  genassym/machdep。
- `struct kthread`（`kernel/thread/kthread.{c,h}`）：内核线程 = 唯一调度单位；
  每线程独立 16 KiB 内核栈（`KSTACK_VA` 窗口 16 MB / 1024 槽 × 16 KB）、
  2 MiB 用户栈，TCB 含上下文 / 状态 / 优先级；线程数与堆 / mmap 由启动内存规划
  按总内存动态推导（S411）。
- 显式 run queue（TCB 入 / 出队）、`proc_sched()` / `sched_tick()` 调度器。
- 20 级优先级（0 最低 / 19 最高）：高优先级抢占低优先级；优先级继承
  （`prio_inherit` / `prio_restore`，含传递链，join 场景接入，释放后恢复）。
- BSD 交互性评估：`estcpu`（进程 CPU 记账 + 衰减）+ `p_nice` 参与优先级；
  I/O 唤醒提升、饥饿提升；差异化时间片（CPU 密集 8 / I/O 2 / 基准 4 tick）。
- 禁抢占语义：`preempt_disable/enable` + `t_preempt_cnt`；用户态可抢占、
  内核临界区不可抢占、抢占发生在回用户态安全点；自旋锁接入禁抢占。
- syscall 446/447 = `sched_setprio` / `sched_getprio`。
- `kernel/include/sys/kproc.h`、`sys/platform.h`（struct sysregs 与平台钩子）。
- `kernel/thread/sync.c`、`kernel/thread/softirq.c`（延迟中断）、`kernel/thread/kipc.c`。

### 内存管理

- `kernel/arch/i386/isa/pmap.c`：Mach pmap、页表、COW 地址空间克隆。
- `kernel/vm/pagecache.c`：4K 文件页缓存。
- `kernel/vm/zcomp.c`：内存压缩池（无 swap 设备时的回收层）。
- `kernel/vm/mem_plan.c`：启动期内存规划（TCB 数、内核栈窗口由此推导）。
- `user_page_fault()`：demand-zero 缺页、COW 写时复制、zcomp 压缩页换入。
- PTE 探测与 `IdlePTD` / `pm_pdir` 调试读已由 S509 收进 arch 接口
  （`hal_pmap_*`），可移植 C 里不再直接摸页表。

### 文件系统 / IO

- `kernel/fs/vfs.c` + `vnodeops`：统一 VFS 层（ISO9660、tmpfs、FFS 共用）。
- `kernel/fs/isofs.c`（ATAPI CD 只读）、`kernel/fs/tmpfs.c`（可写 `/tmp`）、
  `kernel/fs/sysfs/`（内核对象导出）。
- 缓存系统：`fs/vfs_bio.c`（2K buffer cache + 预读）、`fs/vfs_cache.c`（name cache）、
  `vm/pagecache.c`（页缓存）；`mmap/munmap/mprotect/msync`。
- `kernel/fs/ffs/ffs.c`：只读 FFS (UFS1) 解析器，用于从磁盘启动。
- `kernel/fs/ffs/install.c`：板载 `install` 命令，把 ISO 内 FFS/内核写进虚拟磁盘。
- `kernel/fs/jlfs/`、`kernel/fs/ufs/`、`kernel/fs/miscfs/`、`kernel/fs/nfs/`：BSD 树内其余文件系统实现。
- `kernel/fs/aio.c` + `uring.h`：异步 IO。
- `kernel/driver/atapi.c`、`ata.c`（PIO ATA 磁盘，含写）、`pc/pccon.c`（VGA+COM1）。
- `/dev/null|zero|tty|mounts|ps|vmstat` 等设备。

### 中断 / 时钟 / HAL

- 8259 PIC + IDT，`clock.c` 对齐的 PIT 100 Hz 时钟（`arch/i386/timer.c`）。
- `arch/i386/io.h` + `system.asm`：端口 I/O 与 CPU 控制（原 `hal.h` 内容）。
- `arch/i386/ctx.c`：上下文切换钩子（TSS esp0、`kswitch`、地址空间、系统调用门）。
- `arch/io.h`、`arch/atomic.h`、`arch/cons.h`：按 `-DARCH_<name>` 选头的分发 shim，
  通用代码不再写死 `arch/i386/...`。

### SMP（S413：每核上下文 + TSS + TCB 归属 + AP 调度）

- `kernel/include/sys/smp.h`、`kernel/arch/i386/smp.c`：CPUID 动态拓扑
  （逻辑 CPU / 物理核 / SMT / HTT）、`MAXCPU=16`（编译期上限，在线核数由 CPUID 决定）、
  每 CPU TSS、Local APIC、INIT-SIPI-SIPI、IPI/TLB shootdown 统计。CPU 身份由
  `str`（TSS 选择子）解码，没有「当前 CPU」全局变量。
- `kernel/arch/i386/ap_tramp.s`：独立链接在物理 0x7000 的实模式 trampoline；
  `kernel/arch/i386/smp_ipi.s`：IPI 中断 stub。
- 调度器：`cur/cur_thread/cur_pd/need_resched` 全部 per-CPU；TCB 用
  `t_oncpu` 原子归属，一个 TCB 只在一个核上跑；AP 调 `proc_sched()`，
  用户进程 / 线程可并行跑在多个核上。内核态用一把大内核锁（BKL）串行化，
  用户态无锁并行；TCB 槽位延迟回收，内核栈带溢出金丝雀。
- 开关：`smpon`（AP 上线）+ `smpuser`（AP 是否参与用户调度，默认关；
  `os_smp.md` §5.2 记录了仍存在的 TRAP 12 与排查方向）。
- monitor：`cpuinfo` / `smpon` / `smpuser` / `smpping` / `smpinfo` /
  `memplan`。详见 [`os_smp.md`](osmd/os_smp.md)。

### 用户态 / 工具链 / 安装

- `libc/arch/bsd/`：4.5BSD `/bin/sh` 及 libc 子集。
- `libexec/`：echo/ls/cat/mkdir/rm/cp/mv/… 用户态工具；pthread/schedtest/
  pthpreempt/spin/cowtest 等测试程序。
- `hdd/` 三个 Python 工具各有等价 PowerShell / Bash 版（`mkffs`/`mkdisk`/
  `make_install_ffs` 的 `.py`/`.ps1`/`.sh`），**构建不依赖 Python**。
- 构建脚本双份：`*.ps1`（Windows：gcc→PE→COFF→objcopy→ELF）与 `*.sh`
  （Ubuntu：`ld -m elf_i386` 直链 ELF）。
- 交叉编译：`tools/build_cross.ps1` / `tools/build_cross.sh <arch>`
  （S508 起 Windows PowerShell 也能构建 ARM / MIPS）。
- ISO→VMware 虚拟磁盘安装：`vms/BSD45-install.vmx`（挂载 ISO + 空盘）、
  `vms/BSD45-diskboot.vmx`（从已装好的盘启动）。

## 多架构状态（S506 起）

内核从 x86 里抽出来分三步走，当前进度：

| 阶段 | 内容 | 状态 |
|---|---|---|
| P1（S506，`2712d34`） | 构建不再生成头 / 源；`<machine/*.h>`、`assym.s`、`vector.s`、`embed.c` 都是各端口签入的真实文件，构建只做存在性检查 | 完成 |
| P2（S507，`628603e`） | x86 trap 入口下沉到 `arch/{i386,arm,mips}/trap.c`；ARM/MIPS 的 `param.h`、`vmparam.h`、`trap.h`、`psl.h`、`reg.h` 换成真实 ARMv7-A / MIPS32 定义；`KERNBASE` 与 `boot/<port>/kernel.ld` 的 `KBOFF` 对齐 | 完成 |
| P3（S509 起，`aac778d`） | pmap 内省移出可移植 C（第一步已完成）；下一步 `usermode.c` 页表管理下沉，再补 `frame.h`/`pmap.h`/`pte.h`/`cpu.h`/`pcb.h`/`kva.h` | 进行中 |

端口能力对照：

| 端口 | 目录 | 构建结论 | 说明 |
|---|---|---|---|
| i386 | `kernel/arch/i386/`、`boot/i386/` | ELF 可链接、ISO 可启动 | 唯一可完整运行的目标 |
| arm | `kernel/arch/arm/`、`boot/arm/` | 目标文件可编译（默认 `--no-link`） | ARMv7-A 短描述符，真实 `param/vmparam/trap/psl/reg` |
| mips | `kernel/arch/mips/`、`boot/mips/` | 目标文件可编译（默认 `--no-link`） | MIPS32 + TLB，`tools/mipsel-clang` 包装器过滤 clang 不认的 GCC flag |
| amd64 / riscv / sparc / tahoe / vax | 同名目录 | 占位 | 镜像 i386 的文件集与 `struct sysregs` ABI，尚未接真实指令集 |

`sysregs.h` 保持 16 字跨端口 syscall ABI（`usermode_asm.s` 依赖），这是**有意设计**，
不是"未改"。耦合门禁 `tools/check-x86-coupling.sh` 用 9 条静态规则锁住
"可移植 C 里不得出现 x86 专有物"的既有水位，只拒绝回退，不评判新代码。

## 已删除 / 未实现的模块（不要在这找）

| 名称 | 状态 | 说明 |
|---|---|---|
| `struct uproc` | **已删除** | 进程模型统一到内核态 `struct process` |
| `kernel/hal/`（IPL/抢占层） | **已删除** | 能力移至 `io.h`/`ctx.c`/`timer.c`，软中断改为延迟队列 |
| `kernel/arch/i386/hal/` | **已删除** | 同上 |
| `kernel/subsys/`（unix/posix/linux/win32 personality） | **已删除** | syscall 直连 `bsd45_syscall()`；`test_subsys.ps1` 已失效 |
| 对象管理器 / 统一命名空间 `\` / 句柄表 / 注册表 | **未实现** | 仅 `docs/object-kernel.md` 的规划，无代码 |
| 16 级 IPL (`kernel/hal/ipl.c`) | **已删除** | 由 20 级优先级调度取代 |
| `kernel/obj/`、`kernel/other/` | **已删除/合并** | 内容并入 `lib/`、`sys/` |
| `bsd45/src/`（原始 tarball 解包树） | **已删除** | 已合并进 kernel/libc，构建不需要 tarball |
| 完整 SMP | **部分实现** | AP 上线 / 每核 TSS / 多核用户调度已可用；`smpuser` 默认关，见 `os_smp.md` §5.2 |
| ARM / MIPS 可启动 | **未实现** | 目前只到"目标文件编译通过"，未链接、无 ISO |

## 快速构建

```powershell
cd bsd45
$env:HTTPS_PROXY=""; $env:https_proxy=""; $env:HTTP_PROXY=""; $env:http_proxy=""
powershell -NoProfile -ExecutionPolicy Bypass -File .\build_all.ps1
powershell -NoProfile -ExecutionPolicy Bypass -File .\tools\test_s9.ps1
```

```bash
cd bsd45
bash build_all.sh
bash tools/test_s9.sh
```

> Windows 构建前需清空代理变量，否则 `Start-Process` 因大小写重复键抛异常。

产物：`bsd45/out/BSD45-ELF-x86.iso`（El Torito 引导）和
`bsd45/build/bsd45.elf`。

交叉编译与门禁：

```powershell
# Windows：ARM / MIPS 只编目标文件（默认 --no-link）
powershell -NoProfile -ExecutionPolicy Bypass -File .\tools\build_cross.ps1 -Arch arm
powershell -NoProfile -ExecutionPolicy Bypass -File .\tools\build_cross.ps1 -Arch mips
```

```bash
# 门禁：必须 9 项 PASS，末行输出 coupling gate: OK
bash tools/check-x86-coupling.sh
# Ubuntu VM：MIPS（需要 binutils-mipsel-linux-gnu + clang）
bash tools/build_cross.sh mips
```

启动：

```powershell
& "C:\msys64\ucrt64\bin\qemu-system-i386.exe" `
  -cdrom bsd45\out\BSD45-ELF-x86.iso -boot d -m 64 -serial stdio
```

## 目录结构（顶层）

```
bsd45/
  boot/            i386/（stage1、stage2、kernel.ld 可启动）+ arm/ mips/ amd64/ riscv/ sparc/ tahoe/ vax/
  kernel/          4.5BSD sys 树 + 本项目 VFS/驱动/进程线程/调度代码
    arch/          i386/（可运行）+ arm/ mips/（可编译）+ 5 个占位端口；io.h/atomic.h/cons.h 分发 shim
    fs/            VFS、isofs、tmpfs、sysfs、ffs（含 install）、jlfs、ufs、nfs、aio、缓存
    vm/            pagecache、zcomp、mem_plan、Mach VM、swap/vnode pager
    thread/        kthread（KLT 调度主体）、sync、softirq、kipc
    driver/        ata、atapi、pc/（pccon）dev
    include/sys/   kprocess.h / kproc.h / platform.h / smp.h 等
  libc/            用户态 C 库 + libc/arch/bsd/（4.5BSD 用户态源码）
  libexec/         用户态工具与测试程序
  hdd/             FFS/磁盘镜像工具（.py/.ps1/.sh 三份）
  rootfs_overlay/  ISO 根目录覆盖层
  tools/           测试、交叉构建与静态门禁（test_*.ps1/.sh、build_cross.*、check-*.sh）
  vms/             VMware 配置与安装/测试指南
docs/              设计文档（cache-mmap、kernel-preemption、porting-guide、object-kernel…）
RESUME-TASK.md     全项目唯一恢复入口（新机器只读顶部那一节）
TASKDETAILS.md     任务完整正文 + 历史归档（RESUME-TASK.md 的节点指向这里）
sync_task_docs.py  任务收尾同步脚本（RESUME 里写 `### Sxxx：标题` → 自动搬进 TASKDETAILS）
os.md              项目设计与路线（历史规划，保留在根目录）
osmd/              各子系统实现笔记（os_*.md：smp / sched / vm / fs / kdb / 多核同步…）
```

## 验收

Windows 与 Ubuntu（26.04）双平台跑同一套 `*.ps1`/`*.sh`：
`test_s3`（shell）、`test_s9`（VFS/tmpfs/管道）、`test_pthread`、
`test_sched`（20 级优先级 + 继承 + 禁抢占）、`test_proc`(S5)、
`test_s10*`、`test_kthread`(S21)、`test_cache`(S17) 等均 PASSED。
手动 KLT 抢占交错测试见 `vms/README-KLT-TEST.md`。

多架构验收判据（与内核功能验收分开）：

- i386：`build_kernel` 输出 `built .../bsd45.elf`，exit 0。
- ARM / MIPS：`build_cross` 输出 `objects built`，exit 0（默认不链接）。
- 门禁：`check-x86-coupling.sh` 末行 `coupling gate: OK`。

## 待做项目（Future Work）

### P3：把 x86 页表管理彻底下沉（进行中）

1. ~~`sys/mon.c` 的 `cmd_pte`、`vm/pagecache.c` 的 PTE 探测、`sys/glue.c` 的
   `IdlePTD/pm_pdir` 调试读移到 `hal_pmap_*`~~（S509 已完成）。
2. `sys/usermode.c` 的 x86 页表管理下沉到 `arch/i386` 或抽象 pmap 接口——
   这是最大的一块，该文件是 x86 页目录 / PTE 管理器（约 120 处 `pm_pdir`/`PG_*`）。
3. 写真实 `frame.h`、`pmap.h`、`pte.h`、`cpu.h`、`pcb.h`、`kva.h`
   （ARMv7-A 短描述符 / MIPS32 TLB），以及 `specialreg.h`、`types.h` 等剩余头。
4. ARM / MIPS 从"可编译"推进到"可链接、可启动"。

### turnstile 优先级传播（`os_sched.md` 问题五机制 4）

当前优先级继承是直接挂在 TCB 字段上（`t_inherit_prio` / `t_blocked_on`），
已支持"一步到位提级、多等待者取 max、链式传播、join 场景接入"，
但**没有独立的 turnstile 数据结构，也没有每把锁的 donor 队列**。
这够用于现状（内核无可睡眠锁对象、无锁嵌套、无多线程争同一把锁），
但若要升级到完整 BSD 级优先级传播，需要满足以下前提才值得上 turnstile：

1. **有真正的可睡眠锁对象**（`struct lock` / mutex，竞争时会睡眠）——
   自旋锁等者不睡眠，按 BSD 规则不使用 turnstile。
2. **存在多个线程等同一把锁**——donor 队列才有意义。
3. **存在锁嵌套**（如线程 A 持锁 1 又等锁 2）——需要链式传播 +
   逐层恢复（释放一把锁后降到"剩余等待者中的最高优先级"）。
4. **有实时性要求**（反转必须严格有界、可预测）——类似 `os_sched.md`
   提到的 Mars Pathfinder 复位事故那类场景。

只有同时具备这些条件，turnstile 的链表维护 / donor 排序 / 嵌套恢复
开销才划算；否则当前 O(1) 的 TCB 标量继承更合适。
（相关讨论见 [`os_sched.md`](osmd/os_sched.md) 问题三、问题五。）

## 恢复 / 重建

仓库自带合并后的源码与全部脚本，构建不需要任何 tarball 或外部源码树；
产物 ISO / ELF 在 `.gitignore` 中，重新构建即可生成，不重新编译也能按脚本复现。

新机器恢复只读 [`RESUME-TASK.md`](RESUME-TASK.md) 顶部的「唯一恢复入口」一节，
其余小节是历史记录，冲突时以顶部一节为准。

## 仓库与提交约定

- 主仓：`git@github.com:moccuishle/BSD45_multi_core_process.git`（远端名 `origin`）
- 镜像仓：`git@github.com:moccuishle/BSD45_multiprocess_allocation.git`

本仓库的 `origin` 只配置了主仓 URL，因此 `git push origin main` 只更新主仓；
要同时更新镜像仓，给 origin 增加第二个 pushurl，或单独 `git push <镜像远端> main`：

```bash
git remote set-url --add --push origin git@github.com:moccuishle/BSD45_multiprocess_allocation.git
```

提交注释必须带签名两行：

```
(Handled and submitted by the deepseekv4flash
\本条目由 deepseekv4flash模型处理提交)
```

## 许可

`bsd45/kernel/` 与 `bsd45/libc/arch/bsd/` 中的 4.5BSD 代码遵循其原始 BSD 版权
许可与 UC Berkeley advertising 条款；本项目新增的脚本、引导器与 glue 代码
可视为同一 BSD 风格许可。

## 压力测试与开发约定

压力测试的时候，每隔 /0.5/1/1.5/2/2.5/3/3.5/4/4.5/5/5.5/6/6.5/7/7.5/8/8.5 分钟
主动查询一次结果；找到 bug 不要靠猜，解决老问题 bug 不要引入新问题 bug；
每完成一个阶段的任务之后，就上传一次到 GitHub（SSH 已初始化），并更新
[`RESUME-TASK.md`](RESUME-TASK.md)（概要节点）与 [`TASKDETAILS.md`](TASKDETAILS.md)（完整正文）。
只写 `RESUME-TASK.md` 里的 `### Sxxx：标题（日期）` 小节，然后运行
`python sync_task_docs.py`，正文会自动搬进 `TASKDETAILS.md` 并在 RESUME 生成跳转节点。
