# BSD45 任务恢复文本（全项目唯一恢复入口）

> ## ★ 当前状态（2027-01-02）：S577–S582、S584（S583 第一阶段）、S585（S583 第二阶段）、S586（S583 第三阶段）、S587（S583 第四阶段）、S588/S589（S583 第五阶段）、S590（S583 第六阶段，干净版回归待补跑）已完成；唯一未完成任务是文末 `### ★ S583`
>
> **下一阶段任务 [S583（未完成）](TASKDETAILS.md#s583)**：SSCLI/CLR 核心闭环已验收（`hello.exe`/`bcltest.exe`/
> `csc_wks`/`mscorlib.dll`/100 轮压测），但尚未完整移植：只有 FJIT（无优化 JIT）、BCL 仅 `mscorlib.dll`、
> 网络/数学/POSIX 多桩、`dlopen`/P/Invoke 仅静态符号回退、`gmallocHeap` 固定 32 MiB arena、托管调试/SOS 缺失、
> 仅 i386、未系统级集成。完整任务卡与验收判据见文末 `### ★ S583` 与 [`TASKDETAILS.md#s583`](TASKDETAILS.md#s583)。
>
> **S582 已于 2026-12-29 验收通过**：修复 guest libc `malloc` 无锁导致的 CLR 多线程并发重复分配
> （worker 的 EDG 异常状态块与主线程 `MUTEX_HANDLE_OBJECT` 指向同一 `0x09001700` 块 → mutex 类型被覆盖成
> `HOBJ_PROCESS` → `WaitForSingleObject` 进入 `PROCGetProcessStatus` → `pthread_mutex_lock` 把代码首 dword
> 当锁自旋），同时修复 pipe `poll` 等待信用泄漏（TCB `t_piperw` 未归还导致 64 个管道槽耗尽）。
> 清理 `kthread_trace` 调试插桩后重建干净内核（436,276 B）/ISO（143,798,272 B）；客机最终验证：
> `hello.exe` 打印 `Hello from BSD45 C#`（`HELLO_RC=0`/`HELLO_OK`）、`bcltest.exe` `BCLTEST done fc=3`
> （`BCL_RC=0`/`BCL_OK`）、100/100 轮压力测试通过（`build/vm_s582_stress_final.log`）；traced 内核
> 100/100 轮验证通过（`build/vm_s582_stress_fix1.log`）。正文全文见 [`TASKDETAILS.md#s582`](TASKDETAILS.md#s582)。
>
> **S583 第一阶段已于 2026-12-30 完成并验收（记为 [S584](TASKDETAILS.md#s584)）**：
> ① GC 大对象堆：`LHEAP_ALLOC` 扩到 256MB，PAL/gmalloc arena 用 GC 基址/大小按需 `VirtualAlloc(MEM_COMMIT)`；
> ② PAL 文件创建：`CreateFileA(CREATE_ALWAYS)` 子目录遇 JLFS `rename()==EXDEV` 时回退 `open(O_CREAT|O_TRUNC)`；
> ③ PAL 线程唤醒：改为真实 `pipe()`，`thread.c` 维护读端→写端映射，`THREADWritePipe()` 唤醒；
> ④ 根因修复 `Monitor.Exit` 挂死：`jithelp.s` `MonExitRetry` 的 `cmpxchg %esi, 0(%ecx)` 写错对象头，改为 `0(%edx)`（`m_MonitorHeld`）；
> ⑤ `GetTickCount` 改为进程内基线（Win32 语义，不再因 1970 epoch 截断成负值）。
> 验证：`s583test.exe` **91/91 PASS**、`hello.exe`/`bcltest.exe` 通过、**100/100 轮压力测试通过**（含 10 轮完整 s583test）；
> 日志 `build/vm_s583_t116.log`、`build/vm_s583_stress.log`；产物已同步 `BSD45_clr.git`（提交 `53e8531`）。正文见 [`TASKDETAILS.md#s584`](TASKDETAILS.md#s584)。
>
> **S585 已于 2027-01-01 完成并验收（[S585](TASKDETAILS.md#s585)，S583 第二阶段）**：补齐桩/P/Invoke/时钟与托管回归——
> 真实 `setlocale`/`localeconv`/`gethostbyname`/`gethostbyaddr`（localhost 与数字 IPv4）/`GetFileInformationByHandle`，
> palrt `ND_*` 互操作与 `dlopen` 任意库占位 + ELF `.symtab` 回退；`GetTickCount` 改用内核 100Hz tick（10ms），
> 并覆写 PAL `GetSystemTimeAsFileTime` 提供 10ms 墙钟（解决 `Thread.Sleep`/`Join`/`Timer`/`DateTime.UtcNow` 整秒问题）；
> 新增 `s585test.cs` **81 项回归全通过**，`s583test.exe` 保持 **91/91**、`hello.exe`（RC=0）/`bcltest.exe`（RC=0）通过；
> 压力 `s585test` **12/12 轮**、`s583test` **4/4 轮**全通过（轮询 0.5/1.0/…/4.0 分钟）；产物已同步 `BSD45_clr.git`（`2c7203f`）。
> 正文见 [`TASKDETAILS.md#s585`](TASKDETAILS.md#s585)。
>
> **S586 已于 2027-01-02 完成并验收（[S586](TASKDETAILS.md#s586)，S583 第三阶段）**：修复 NDirect 通用桩栈清理——
> `asmhelpers.s` 三处调用后补 `add $12/$28/$36, %esp`，并用新增 `patch_cee_partial.py` 对 `/mnt/tmp/cee_partial.o`
> 三个符号二进制补丁 `ret`→`ret 12/28/36`（免客机重编 cee），重链 `runtime_wks`；BCL `Directory.GetFiles/GetDirectories/
> GetFileSystemEntries` 恢复。新增 `s586test.cs` **13 项全通过**（SafeHandle 类 P/Invoke + BCL Directory），
> `hello.exe`（RC=0）/`bcltest.exe`（RC=0）通过，重新编译的 `s585test.exe` **81/81**、`s583test.exe` **91/91** 无回归；
> 新机器从零重建内核/ISO/`boot.jlfs` 并用 `bsd45_clr` 预编译产物恢复；产物已同步 `BSD45_clr.git`（`1c9443d`）。
> 正文见 [`TASKDETAILS.md#s586`](TASKDETAILS.md#s586)。
>
> **S587 已于 2027-01-02 完成并验收（[S587](TASKDETAILS.md#s587)，S583 第四阶段）**：清理 FJIT `JITM` 诊断打印
> （`fjitcompiler.cpp` 删除打印块，客机内重编 `fjitcompiler.o` 并重链 `runtime_wks`，全部回归日志 `JITM=0`）；
> 恢复 `/sscli` 完整源码树到数据盘（桌面 zip 叠加仓库补丁 + `pal-c89`/`sscli-hdr`），使客机可重编 CLR/FJIT 对象；
> 新增 `s587test.cs` **75 项回归全通过**（泛型/反射/委托/线程/IO/Math 精度/异常/字符串/ENOSYS/GC）；
> `s586test` 13/13、`s585test` 81/81、`s583test` 91/91、`hello.exe`/`bcltest.exe` RC=0 无回归。
> **新发现限制**：运行时原生 helper/FCALL/BCL 内部抛出的异常（如 `int.Parse("abc")`→`FormatException`、数组越界、
> 空引用）无法被托管 `catch` 捕获而是进程退出 84；托管 IL `throw`（同方法/跨方法）与嵌套 `finally` 正常。
> 产物已同步 `BSD45_clr.git`（`1c9443d..3352e62`）。
> 正文见 [`TASKDETAILS.md#s587`](TASKDETAILS.md#s587)。
>
> **S588 已于 2027-01-02 完成并验收（[S588](TASKDETAILS.md#s588)，S583 第五阶段）**：接入 4.4BSD-Lite2 回环网络栈
> （lo0 127.0.0.1、socket syscalls 471..485、sock_wait 483、fd_poll/select 470；修复 `tcp_input.c` `sowwakeup` 唤醒与
> 单核无就绪线程 idle 等待）；客机 libc `socket_sys.c` + `nettest`/`netstress`（4 worker×6 轮 TCP 32KB+UDP 1500B）；
> ISO 内 netstress 改短为 `/bin/NETSTR.ELF` 后重跑压力测试，SMP/单核均 `NETSTRESS PASS`、`NETTEST PASS`；
> CLR 侧 `extra_stubs.c` 移除 ENOSYS socket 桩，`runtime_wks` 追加客机 libc `lc_socket.o` 重链，P/Invoke socket/select
> 走真实实现，新增 `s588test.cs` **20/20 PASS**，全套回归 `s586`13/13、`s587`75/75、`s585`81/81、`s583`91/91、
> `hello`/`bcltest` RC=0；产物同步 `BSD45_clr.git`（`6c13fda`）。正文见 [`TASKDETAILS.md#s588`](TASKDETAILS.md#s588)。
>
> **S590 已于 2027-01-02 实现并调试通过（[S590](TASKDETAILS.md#s590)，S583 第六阶段外部网络）**：新增 e1000 轮询驱动
> （PCI 探测/MMIO 非缓存映射/EEPROM MAC/RX+TX 环）、`et0` 配置 192.168.75.100/24 + 默认网关 192.168.75.2；
> 修复 `ac_ipaddr` 未写入和 `ether_input` 未 `ntohs(ether_type)` 两个 bug；VMware VMnet8 NAT 下新增 `nettest3`
> 覆盖网关 DNS、公网 DNS（NAT）、宿主 TCP echo、公网 TCP DNS/HTTP，调试版 `NETTEST3 PASS failures=0`；已去调试并重建干净版内核/ISO，干净版全量回归待补跑。正文见 [`TASKDETAILS.md#s590`](TASKDETAILS.md#s590)。
>
> **S589 已于 2027-01-02 完成并验收（[S589](TASKDETAILS.md#s589)，S583 第五阶段网络加固）**：内核新增多 fd 阻塞等待
> syscall 486（`net_sock_wait_multi`，按 TCB 组清理 waiter）与 `fd_poll`(470) 超时参数；客机 libc `socket_sys.c`
> 新增 `select()/poll()`（多 socket 真阻塞、pipe 回退）；`netstress` 加长为 6 worker × 10 轮逐轮进度；
> 新增 `nettest2.c`（34 项：多 fd select/poll、阻塞唤醒/超时、TCP select、非阻塞 connect+SO_ERROR、
> ECONNREFUSED、TIME_WAIT 复用、fd 上限）单核与 SMP 均 `NETTEST PASS`/`NETTEST2 PASS`/`NETSTRESS PASS`；
> 单核 CLR `S588TEST 20/20`，产物同步 `BSD45_clr.git`（`e3dcea7`）。正文见 [`TASKDETAILS.md#s589`](TASKDETAILS.md#s589)。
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
   只恢复任务而暂不构建时，读本文件 §〇.4 与文末 `★ S583`。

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

4. **从哪继续（S577–S582、S584、S585、S586、S587 已完成；唯一未完成任务是 S583）**：S583 的完整任务卡见文末 `### ★ S583` 与
   [`TASKDETAILS.md#s583`](TASKDETAILS.md#s583)；已完成项（含 S576-23/24、S579、S580、S581/S582）一行一个见 §六，
   已封板项见 §五，不要重做。12-29 的 S582 修复与最终验收见 [`TASKDETAILS.md#s582`](TASKDETAILS.md#s582)，
   S581 重建环境见 [`TASKDETAILS.md#s581`](TASKDETAILS.md#s581)。S577 的完整历史正文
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

### 一、当前状态（2027-01-02：S577–S582、S584、S585、S586、S587 已完成，S583 继续但仅剩外围缺口）

- **唯一未完成任务：[S583](TASKDETAILS.md#s583)（SSCLI/CLR 完整化与剩余缺口补齐）**，详见文末 `### ★ S583`；其余 S577–S582、S584、S585、S586、S587 已完成。
- 2027-01-02 完成 [S587](TASKDETAILS.md#s587)（S583 第四阶段）：移除 FJIT `JITM` 打印（客机重编 `fjitcompiler.o` + 重链）；
  恢复 `/sscli` 源码树并可重编；新增 `s587test.cs` 75 项全通过；全回归 `JITM=0`；
  新发现已知限制：原生 helper/FCALL/BCL 内部抛出的异常不能触发托管 `catch`（退出码 84）。
- 2027-01-02 完成 [S586](TASKDETAILS.md#s586)（S583 第三阶段）：修复 `asmhelpers.s` NDirect 通用桩栈清理（3 处 `add $12/$28/$36,%esp`）；
  新增 `patch_cee_partial.py` 对 `cee_partial.o` 三个 `_NDirectGenericStub*` 符号做 `ret 12/28/36` 二进制补丁并重链 `runtime_wks`；
  恢复 BCL `Directory.GetFiles/GetDirectories/GetFileSystemEntries`；新增 `s586test.cs` 13 项全通过；
  验证 `hello.exe`/`bcltest.exe` RC=0、`s585test` 81/81、`s583test` 91/91；新机器重建内核/ISO/数据盘并恢复 `bsd45_clr`；
  产物同步 `BSD45_clr.git` `1c9443d`。
- 2027-01-01 完成 [S585](TASKDETAILS.md#s585)（S583 第二阶段）：`dlopen` 任意库占位 + ELF `.symtab` P/Invoke 回退；
  `setlocale`/`localeconv`/`gethostbyname`/`gethostbyaddr`/`GetFileInformationByHandle` 真实实现；`ND_*` 互操作；
  `GetTickCount` 改 100Hz tick（10ms）+ PAL `GetSystemTimeAsFileTime` 10ms 墙钟覆写；`s585test.cs` 81 项回归；
  验证 `s583test` 91/91、`s585test` 81/81、`hello.exe`/`bcltest.exe` RC=0，`s585test` 12/12 轮、`s583test` 4/4 轮压力通过；
  产物同步 `BSD45_clr.git` `2c7203f`。
- 最新完成里程碑 [S582](TASKDETAILS.md#s582)（2026-12-29）：
  ① 修复 pipe `poll` 等待信用泄漏（TCB `t_piperw` 等待信用未归还，64 个管道槽耗尽后 `hello.exe` 启动失败）；
  ② 修复压力测试间歇 hang 根因——guest libc Caltech `malloc` 无锁，并发 `calloc`（worker EDG 异常状态）
  与 `malloc`（主线程 `MUTEX_HANDLE_OBJECT`）重复分配同一块 `0x09001700`，mutex 类型被覆盖成 `HOBJ_PROCESS`
  后 `WaitForSingleObject` 走到 `PROCGetProcessStatus`/`SYNCEnterCriticalSection`，把代码地址当
  `LockSemaphore` 在 `pthread_mutex_lock` 中永久自旋；给 `malloc/free/realloc` 加 `malloc_lock` 原子锁；
  ③ 清理 `kthread_trace` 调试插桩后重建干净内核（436,276 B）/ISO（143,798,272 B），客机最终验证
  `hello.exe`（`Hello from BSD45 C#`，`HELLO_RC=0`/`HELLO_OK`）、`bcltest.exe`（`BCLTEST done fc=3`，
  `BCL_RC=0`/`BCL_OK`）、100/100 轮压力测试通过（traced 内核亦 100/100 通过）。
- 2026-12-30 完成 [S584](TASKDETAILS.md#s584)（S583 第一阶段）：GC 大对象堆 256MB + PAL arena 按需 `MEM_COMMIT`；
  PAL 子目录 `CreateFileA` EXDEV 回退；PAL 真实 `pipe()` 线程唤醒；`jithelp.s` `MonExitRetry`
  `cmpxchg` 目标寄存器 `0(%ecx)`→`0(%edx)` 修复 `Monitor.Exit` 死循环；`GetTickCount` 进程基线。
  客机验证 `s583test.exe` 91/91 PASS、`hello.exe`/`bcltest.exe` PASS、100/100 轮压力测试通过；
  产物同步 `BSD45_clr.git` `53e8531`。
- 2026-12-29 已完成 [S581](TASKDETAILS.md#s581)：新机器仅用 P-cores 从零重建环境（host build + guest
  `run_w99.sh` 全量重建 runtime_wks），并验证 12-28 WIP 改动（eh_tls 栈修剪、JIT_EndCatch、fcntl vararg、
  run_host 符号回退、vm_send_file 节流），`hello.exe`/`bcltest.exe` 通过。
- 2026-12-28 已完成 [S580](TASKDETAILS.md#s580)：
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

### 二、下一步（唯一未完成任务：S583）

- **S583 — SSCLI/CLR 完整化与剩余缺口补齐**（完整任务卡见文末 `### ★ S583` 与 [`TASKDETAILS.md#s583`](TASKDETAILS.md#s583)）：
  1. JIT/BCL 覆盖：当前只有 FJIT、只产出 `mscorlib.dll`，补更多托管回归测试（泛型/反射/异常/线程/IO/Math），评估优化 JIT 是否移植；
  2. 替换桩：网络 socket/DNS、数学超越函数、POSIX/pthread 条件变量、等待/文件系统缺口；
  3. GC/内存：固定 32 MiB arena 已升级为 256MB + 按需 `MEM_COMMIT`（S584），后续补可增长/可回收与长期分配压测；
  4. 动态加载/P/Invoke：`dlopen`/`dlsym` 静态符号回退之外的任意本机 `.so` 加载能力；
  5. 托管调试/SOS、非 i386 架构（如需）、rootfs 系统级安装与打包；
  6. 验收：S583 回归集 `s583test.exe` 已 91/91 PASS（S584）；继续补反射/泛型/IO/Math/线程新测试，保持 `hello.exe`/`bcltest.exe`/100 轮压测无回归，文档与 `BSD45_clr` 产物同步。
- 可选清理（随 S583 一并做）：把手工 SSCLI 改动并回补丁脚本；按需移除 CLR 诊断打印（`JITM`/`SEC`/`CTOR`）；复验命令见 §〇.4 与 §三。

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


### 六、任务索引（已完成一行一个，格式同 S572 行；未完成唯一待办置顶）

**未完成（唯一待办）**

- [S583](TASKDETAILS.md#s583) — SSCLI/CLR 完整化与剩余缺口补齐（未完成，2026-12-29 盘点，2026-12-30 第一阶段 S584 已验收）：核心闭环已验收（EDG/PAL/CLR/FJIT/`csc_wks`/`mscorlib.dll`/`hello.exe`/`bcltest.exe`/100 轮压测）；S584 已修 GC 大对象堆 256MB 按需提交、PAL 文件创建、真实 pipe 线程唤醒、`Monitor.Exit` `jithelp` 死循环、`GetTickCount` 基线，`s583test.exe` 91/91 通过；尚差 FJITONLY 优化 JIT、BCL 仅 mscorlib 与外围程序集/工具、socket/数学/POSIX 桩、`dlopen`/P/Invoke 动态加载受限、`gmallocHeap` 可增长/回收、托管调试/SOS、仅 i386、系统级安装；完整任务卡与验收判据见文末 `★ S583`；第一阶段正文见 `TASKDETAILS.md#s584`

**近期已完成（2026-12-15 ~ 2027-01-02）**

- [S590](TASKDETAILS.md#s590) — S583 第六阶段外部网络（2027-01-02）：e1000 驱动 + ARP + VMware NAT；修复 `ac_ipaddr` 与 `ether_input` 字节序；`nettest3` 外部用例（网关/公网 DNS、宿主 TCP echo、公网 TCP DNS/HTTP）调试版 `NETTEST3 PASS failures=0`；已移除调试打印并重建内核/ISO，干净版回归待补跑
- [S589](TASKDETAILS.md#s589) — S583 第五阶段网络加固（2027-01-02）：内核多 fd 阻塞 syscall 486 + `fd_poll` 超时 + waiter 组清理；客机 libc `select()/poll()`；`netstress` 6 worker×10 轮逐轮进度；新增 `nettest2` 34 项（多 fd select/poll、阻塞唤醒/超时、非阻塞 connect+SO_ERROR、ECONNREFUSED、TIME_WAIT 复用、fd 上限）单核/SMP 全 PASS；CLR 新 `lc_socket.o` 重链 `runtime_wks` 且 `s588test` 20/20；产物 `BSD45_clr.git` `e3dcea7`
- [S588](TASKDETAILS.md#s588) — S583 第五阶段：回环网络栈接入 + CLR socket/select 打通（2027-01-02）：内核修复 `tcp_input` `sowwakeup` 唤醒、单核 idle、`net_sock_wait_ex`/`fd_poll`；客机 libc `socket_sys.c` + `nettest`/`netstress`；ISO 内 netstress 文件名改短为 `/bin/NETSTR.ELF` 后重跑 SMP/单核均 `NETSTRESS PASS`；CLR `extra_stubs.c` 删 ENOSYS socket 桩 + `runtime_wks` 追加 `lc_socket.o` 重链，新增 `s588test` 20/20，全回归 `s586`13/13、`s587`75/75、`s585`81/81、`s583`91/91、hello/bcltest RC=0；产物 `BSD45_clr.git` `6c13fda`
- [S587](TASKDETAILS.md#s587) — S583 第四阶段：移除 FJIT JITM 诊断打印 + 恢复 /sscli 源码树 + s587test 扩展回归（2027-01-02）：删除 `fjitcompiler.cpp` JITM 打印，客机重编 `fjitcompiler.o` 重链；新增 `s587test.cs` 75 项（泛型/反射/委托/线程/IO/Math/异常/字符串/GC）全通过；全回归 `s586`13/13、`s585`81/81、`s583`91/91、hello/bcltest RC=0 且 `JITM=0`；新发现限制：原生 helper/FCALL 异常无法被 catch（退出 84）
- [S586](TASKDETAILS.md#s586) — S583 第三阶段：NDirect 通用桩栈清理修复 + BCL Directory 恢复（2027-01-02）：`asmhelpers.s` 补 `add $12/$28/$36,%esp`；`patch_cee_partial.py` 二进制补丁 `cee_partial.o` 三符号 `ret`→`ret 12/28/36` 并重链 `runtime_wks`；新增 `s586test.cs` 13 项（SafeHandle P/Invoke + Directory）全通过；`hello`/`bcltest` RC=0、`s585test` 81/81、`s583test` 91/91；新机器全量重建 + `bsd45_clr` 恢复；产物 `BSD45_clr.git` `1c9443d`
- [S585](TASKDETAILS.md#s585) — S583 第二阶段：桩/PInvoke/时钟与 S585 回归集（2027-01-01）：`dlopen` 任意库占位 + ELF `.symtab` 回退；`setlocale`/`localeconv`/`gethostbyname`/`gethostbyaddr`/`GetFileInformationByHandle` 真实实现；`ND_*` 互操作；`GetTickCount` 100Hz tick（10ms）与 PAL `GetSystemTimeAsFileTime` 10ms 墙钟覆写（解决 Sleep/Join/Timer/DateTime 整秒分辨率）；新增 `s585test.cs` 81 项；验证 `s583test` 91/91、`s585test` 81/81、hello/bcltest RC=0、压力 S585 12/12 轮 + S583 4/4 轮（2027-01-01）
- [S584](TASKDETAILS.md#s584) — S583 第一阶段：PAL/CLR 同步与回归修复（2026-12-30）：GC `LHEAP_ALLOC` 256MB + PAL arena 按需 `VirtualAlloc(MEM_COMMIT)`；PAL `CreateFileA(CREATE_ALWAYS)` 子目录 EXDEV 回退 `open(O_CREAT|O_TRUNC)`；PAL 线程唤醒改真实 `pipe()` + `THREADWritePipe`；`jithelp.s` `MonExitRetry` `cmpxchg` 目标 `0(%ecx)`→`0(%edx)` 修复 `Monitor.Exit` 死循环；`time.c` `GetTickCount` 进程内基线；验证 `s583test.exe` 91/91 PASS、`hello.exe`/`bcltest.exe` PASS、100/100 轮压测通过，产物同步 `BSD45_clr.git` `53e8531`（2026-12-30）
- [S582](TASKDETAILS.md#s582) — CLR 多线程启动压力 hang 根因与 pipe poll 信用泄漏修复（2026-12-29）：`vfs_pipe.c` 新增 `pipe_tcb_wait_cancel()` 退还 TCB `rwait/wwait`、`pipe_wait_cancel()` 扫描全部 TCB、`thread_exit_current()` 调用；快照离线解析定位 `0x09001700` 同时被 worker EDG 异常状态 `calloc(1,0x10)` 与主线程 `MUTEX_HANDLE_OBJECT` 分配，根因是 guest libc Caltech `malloc` 无锁并发重复分配；`malloc.c` 新增 `malloc_lock` 原子 xchg 自旋锁（争用 `pthread_yield()`）并重编 `libc.a`/客机重链 `runtime_wks`；清理 `kthread_trace` 后重建干净内核 436,276 B/ISO 143,798,272 B；验证 `hello.exe` `Hello from BSD45 C#`（RC=0）、`bcltest.exe` `BCLTEST done fc=3`（RC=0）、traced 与干净内核各 100/100 轮压测通过（2026-12-29）
- [S581](TASKDETAILS.md#s581) — 新机器从零重建环境 + 12-28 WIP 改动验证（2026-12-29）：仅 P-cores（affinity `0xFFF`）跑 host `build_all_pcores.ps1 -Jobs 6`、guest `run_w99.sh`/`build_wave3.sh`/`link_csc.sh`/`test_csc.sh` 全量重建 `/mnt/tmp/runtime_wks`；验证 `eh_tls.c` 异常栈修剪、`JIT_EndCatch`、`libc_sys.c` `fcntl` vararg、`run_host.c` 符号回退、`vm_send_file.py` 节流；保存 `runtime_wks_s581`，`hello.exe`/`bcltest.exe` 通过（2026-12-29）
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


<a id="s583"></a>
### ★ S583（未完成 — 唯一未完成任务）：SSCLI/CLR 完整化与剩余缺口补齐

**背景（2026-12-29 盘点）**：S577–S582 已打通客机内 SSCLI 2.0 Rotor 核心闭环并通过验收：
EDG 3.0 `cfe` + `libedgrt.a` → PAL → CLR utilcode/vm/vm/i386 + wave2（md/fusion/classlibnative/xmlparser/debug）→ FJIT → C# 编译器 `csc_wks`；客机内 `runtime_wks hello.exe` 输出 `Hello from BSD45 C#`、`bcltest.exe` 输出 `BCLTEST done fc=3`、`csc_wks` 编出 `hello.exe`/`mscorlib.dll`（801 个 BCL `.cs`），100/100 轮压力测试通过；产物快照在 `BSD45_clr.git`（`14fb265`）。但严格来说还没有把 SSCLI 全部外围能力移植完整。

**已知缺口（按优先级）**
1. **JIT 与语言/运行时覆盖**
   - 当前只构建 FJIT（`makefile.clr`/`makefile.fjit` 使用 `-DFJITONLY -DFJIT`，对象为 `fjit.o/fjitcompiler.o/fjitencode.o/fjitverifier.o/x86fjitasm.o`）；SSCLI 优化 JIT 未移植。
   - 仅验证 `hello.cs`、`bcltest.cs`、mscorlib 编译；复杂泛型、反射、`Reflection.Emit`/动态方法、delegate/event、P/Invoke、COM interop 等未系统验证。
2. **BCL / 程序集 / 工具**
   - 只产出 `mscorlib.dll`（4,427,776 B）；其他类库/程序集与 SSCLI 工具（如 `System.Xml`/`System.Data`、`ildasm`/`ilasm`、SOS、`gacutil` 等）未构建/未验证；`bcltest.cs` 仅覆盖异常/finally、`StringBuilder`、`ArrayList`、字符串。
   - 需要补一套可重复的托管测试（至少覆盖 BCL 集合/字符串/IO/Math/泛型/反射/异常/线程/计时器/文件操作）并全部通过。
3. **网络与 POSIX/数学库桩**
   - `rootfs_overlay/usr/edg30/stubs/extra_stubs.c`：`socket/bind/listen/accept/connect/send/recv/sendto/recvfrom/getsockopt/setsockopt/shutdown/getsockname/getpeername` 返回 `-1`；`gethostname/gethostbyname/gethostbyaddr/inet_addr` 为占位；BSD45 客机 libc 没有网络 API。
   - 数学桩：`sin/cos/tan/sinh/cosh/tanh/log/log10/exp/pow/acos/asin/atan/atan2/fmod/modf` 返回 `0/1`；`sqrt/fabs` 仅为简化实现（`extra_stubs.c:298` 附近）。
   - POSIX/pthread 桩：`waitpid=-1`、`mkfifo=-1`、`putenv=-1`、`ptrace=-1`、`setlocale` 固定 `"C"`、`strtok_r=NULL`、`localtime_r/ctime_r` 占位、`pthread_cond_timedwait` 直接返回 0、`pthread_attr_*`/`pthread_getschedparam`/`pthread_setschedparam`/`pthread_suspend`/`pthread_continue`/`pthread_cleanup_*` 为简化实现。
   - 目标：逐项把桩替换为真实实现（若内核缺底层能力，先在 BSD45 内核/libc 补齐并测试；无法实现的在文档和测试中明确标注）。
4. **动态加载 / P/Invoke**
   - `stubs/run_host.c` 的 `dlopen` 只对 `librotor_pal.so`/`librotor_palrt.so`/`libsscoree.so` 返回占位句柄，`dlsym` 通过 `host_static_pal_lookup` 读取当前 `runtime_wks` 的 ELF `.symtab` 做静态符号回退；无法加载任意本机 `.so`。
   - 目标：至少打通对 BSD45 libc/静态导出符号的 P/Invoke 测试；评估实现真实 ELF 动态加载或在文档明确限制并给替代方案。
5. **GC / 内存管理**（2026-12-30 部分完成，见 [S584](TASKDETAILS.md#s584)）
   - 已做：`LHEAP_ALLOC` 扩到 256MB；PAL/gmalloc arena 用 GC 记录的基址/大小，按需 `VirtualAlloc(MEM_COMMIT)`；GC 前后静态对象引用正常，s583test 的 GC/分配用例通过。
   - 尚差：`gm_arenas` 固定映射仍非可增长/可回收，`gcleanup` 空实现；补可增长/回收与长期分配压测。
6. **多线程 / 异步**（2026-12-30 部分完成，见 [S584](TASKDETAILS.md#s584)）
   - 已做：PAL 线程 wakeup 改真实 `pipe()`（`thread.c` 读端→写端映射 + `THREADWritePipe()`）；`Monitor.Exit` 根因 `jithelp.s` `MonExitRetry` `cmpxchg` 错写对象头修复；`Monitor.Wait(o,150)` 超时后返回、进锁/退锁正常（`diag16.exe` 通过）；`s583test.exe` 线程/计时器/WaitHandle 等 91 项全通过；100 轮压力测试通过（含 10 轮完整 s583test）。
   - 尚差：`ThreadPool`/异步 I/O/条件变量超时等继续系统验证；部分 pthread 接口仍是桩。
7. **调试 / 架构 / 系统集成**
   - 原生层有客机 `gdb-4.7` 与内核 `kdb`；SSCLI 托管调试器/SOS 未移植。
   - 仅 i386 32-bit；无 amd64/ARM CLR 移植。
   - 产物目前在 `/mnt/tmp` 手工运行，尚未安装到标准 rootfs/ISO 路径或做成系统级包；新机器依赖 `BSD45_clr` 的 `scripts/restore_to_boot_jlfs.sh` 恢复，需把恢复与验证纳入正式构建流程。
   - 额外清理：把 85 个手工 SSCLI 改动并回补丁脚本（`patch_sscli_hdrs.py` 等）；按需移除 `JITM`/`SEC`/`CTOR` 诊断打印；保持 `fcntl` vararg 等已修项不回归。

**建议验收判据（完成时）**
- 新增托管回归测试集全部通过，且 `runtime_wks hello.exe`（`Hello from BSD45 C#`，RC=0）、`runtime_wks bcltest.exe`（`BCLTEST done fc=3`，RC=0）与 100/100 轮压力测试无回归。
- `csc_wks` 仍能编译 `hello.cs` 与 `mscorlib.dll`；新测试覆盖 BCL/泛型/异常/线程/IO/Math 等。
- `extra_stubs.c` 中列出的桩逐项有真实实现或明确“未支持”记录；网络/数学/POSIX/动态加载/GC/线程缺口状态与测试结果写入文档。
- 保持硬约束：CLR/`hello.exe` 用 BSD45 客机 gdb 调试，内核用 BSD45 `kdb`；双端多核（host P-cores affinity `0xFFF`、guest `make -j6`）；只走 Windows + PowerShell 构建路线；产物与 `BSD45_clr` 同步。
- 完成后把 S583 完成正文迁入 `TASKDETAILS.md#s583`，RESUME 只保留一行索引并恢复“全部完成”的唯一恢复入口。

**相关文件/命令**
- 桩与启动器：`bsd45/rootfs_overlay/usr/edg30/stubs/extra_stubs.c`、`run_host.c`、`csc_stubs.c`。
- 构建：`bsd45/rootfs_overlay/usr/edg30/makefile.clr`、`makefile.fjit`、`makefile.wave2`、`makefile.wave3`、`run_w99.sh`、`link_cee.sh`、`link_csc.sh`、`build_mscorlib.sh`。
- 客机测试：`bsd45/rootfs_overlay/usr/edg30/test_csc.sh`、`bsd45/build/BSD45_clr/tests/{bcltest.cs,etest.cs}`；S583 回归 `s583test.cs`（91 项）、`s583_diag.cs`、`s583_diag2.cs`（已入 `BSD45_clr/tests`）。
- 最终验收日志：`bsd45/build/vm_s582_final_tests.log`、`vm_s582_stress_final.log`；S583 第一阶段 `vm_s583_t116.log`（91/91 + hello + bcltest）、`vm_s583_stress.log`（100/100）；产物仓库 `https://github.com/moccuishle/BSD45_clr.git`（`53e8531`，S583 第一阶段 2026-12-30）。


<!-- AUTO-SNAPSHOT:BEGIN -->
- 最后自动快照 2026-12-30 07:05 ：S583（未完成，第一阶段 S584 已验收）：SSCLI/CLR 核心闭环 + S584 修复（GC 256MB、PAL 文件/pipe、`Monitor.Exit` jithelp、`GetTickCount`）已验收，`s583test.exe` 91/91 + 100/100 压测通过，产物 `BSD45_clr.git` `53e8531`；剩余缺口（FJITONLY/BCL/网络数学POSIX桩/动态加载/GC 可增长/托管调试/i386集成）作为唯一未完成任务（详见 [RESUME-TASK.md](RESUME-TASK.md) 文末 ★ S583 与 [TASKDETAILS.md#s584](TASKDETAILS.md#s584)）
  <!-- AUTO-SNAPSHOT:END -->
