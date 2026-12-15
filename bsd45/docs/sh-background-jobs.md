# BSD45 sh 后台作业（`&` / `jobs` / `wait` / `kill %n`）修复记录

> 范围：只改 `userland`/用户态 shell；不动 `kernel/**`，不 commit/push。
> 验收基线：4.4BSD-Lite2/i386 单 CPU live ISO，QEMU 串口实测。

## 1. 结论

本轮把 `bin/sh` 的后台作业主线做通并逐条实测通过：

| 验收项 | 结果 | 说明 |
| --- | --- | --- |
| `cmd &` 立即返回，`$!` 为最后一个后台进程 pid | ✅ | 基线已基本可用，本轮未改动这条路径 |
| 非交互 `sh -c 'sleep 1 & sleep 1; wait; echo ok'` 语义正确 | ✅ | 实测打印 `ok` / `w=0` |
| `jobs` 列出运行中/已结束作业，完成通知行保留 | ✅ | 通知形如 `[1] 2 Exit 0  sleep 1` |
| `wait` / `wait <pid>` / `wait %n`；后台回收不污染前台 `$?` | ✅ | `st=0`、`w=0`、`code=7`（退出码不被覆盖） |
| `kill %1`、`kill -9 %1` 可用；作业槽不泄漏 | ✅ | 20 个后台作业 `wait` 后 `leaked 0`，pt 页全释放 |
| 后台 stdout/stderr 到达控制台；`&` 后退出不留孤儿、不改退出码 | ✅ | 退出前对仍在运行的后台作业发 SIGHUP；退出码原样透传 |
| 不回归：前台行为、`sh -c` 单命令、现有验收脚本 | ✅ | `test_s10_3.ps1`、`test_sig.ps1` 均 PASSED |
| `fg` / `bg` / `^Z`（真作业控制） | ❌ 未做 | 内核/tty 前台进程组语义未闭合，本轮只做后台层，缺口见 §7 |

## 2. 源码位置（与任务描述路径的对应）

任务书写作 `bsd45\userland\src\bin\sh\`，但本仓库实际 staged 路径是
`bsd45\libexec\bin\sh\`（`build_sh.ps1` 里 `$shsrc = ...\libexec\bin\sh`，构建时再
铺到 `build\shgen\` 编译）。本轮修改的文件全部在该目录下：

- `libexec/bin/sh/builtins.def`
- `libexec/bin/sh/miscbltin.c`
- `libexec/bin/sh/jobs.c`
- `libexec/bin/sh/jobs.h`
- `libexec/bin/sh/trap.c`

`libc/**` 本轮**未改动**。

## 3. 基线复现结果（未改代码前的客机原始输出）

先在现有 ISO 上复现基线，确认哪些成立、哪些不成立：

- `sleep 2 &` 之后立即回到提示符；`echo $!` 打印 `pid=2`；`wait` 等到结束后打印
  `[1] 2 Exit 0  sleep 1`。**最简 `&` 异步路径本身是通的。**
- `jobs` 能列出作业；随后 `ps` 在本轮多次复测中都能正常输出（`PID PPID PGRP STAT COMM`
  表头 + 进程行），没有复现到"ps 挂死、不回提示符"。
- **`kill %1` 不可用（实测确认的真实缺陷）**：基线里 `kill` 落到外部 `/bin/kill`，
  字面量 `%1` 被 `atoi` 解析成 0，等价于 `kill(0, SIGTERM)`。内核 `kill(0, …)` 按"同
  进程组"匹配，而后台子进程自成进程组，于是信号既没打到后台作业，也差点打到 shell
  自己。实测后台 `while true; do :; done &` 在 `kill %1` 之后 `ps` 里仍然存活。
- `wait %1` 对一个已经被回收、作业槽已释放的作业会报 `wait: No such job: %1`，
  退出码为 2（基线缺陷）。
- `$?`：基线 `false; sleep 1 & sleep 1; echo $?` 实测为 `0`，后台回收没有覆盖前台状态；
  本轮保留了这个语义，并补了"后台作业比前台活得久"的用例。

> 关于"ps 挂死"：当前基线与本轮修改后均未复现。历史上同类"shell 卡住不回提示符"
> 在内核侧的根因是 wait4 的"扫描→阻塞→发布僵尸"竞态（见 `docs/block-wake-protocol.md`
> R2），S574 已在内核侧按 publish-then-wake 修过（`kern_exit.c:proc_exit` 尾部 +
> `wait4_wake_parent` + `do_wait4` 二次扫描）。本轮用户态不依赖那条旧路径，复测 `jobs`
> 紧跟 `ps` 不再挂起。

## 4. 根因分析与改动

### 4.1 `kill %n` 为什么坏（主要缺陷）

4.4BSD-Lite2 的 `sh` 原生带一个 shell 函数 `kill()`（`funcs/kill`）：先用内建 `jobid`
把 `%n` 翻译成 pid，再 exec `/bin/kill`。本端口里：

- `funcs/` 目录**没有**被编进 `init.c`（`mkinit` 只处理 builtins），`PATH=/bin:/sbin` 也
  没有 `%func` 入口，这个函数在客机里从未被定义；
- 于是 `kill %1` 直接 exec 到外部 `/bin/kill`，`atoi("%1") == 0`，走到内核"同组信号"
  语义。

**修复**：在 shell 里新增真正的 `kill` 内建，本地解析作业号/ pid，不再把 `%1` 透传给
外部程序。

- `builtins.def`：注册 `killcmd  kill`（mkbuiltins 据此生成 `builtins.c`/`builtins.h`，
  既有内建编号顺移，不影响按名引用）。
- `miscbltin.c`：
  - `killcmd()`：默认信号 `SIGTERM`；支持 `-<信号号>`、`-<信号名>`（可带可不带 `SIG`
    前缀，`-TERM`/`-KILL`/`-9` 均可）、`-l` 列信号；目标可以是数字 pid，也可以是
    `%n` / `%%` / `%+` / `%<命令前缀>`。
  - `kill_sigparse()`：信号名 → 信号号的本地小表（避免依赖未链进 shobj 的
    `sys_signame`）。
  - `-l` 输出格式对齐外部 `/bin/kill`（`NAME NUM`，如 `TERM 15`、`KILL 9`），保证
    现有 `test_sig.ps1` 的检查点不变。
- `jobs.c`：把原来 `STATIC getjob()` 重构为 `lookupjob(name, complain)`，并保留
  `getjob()`（找不到即报错，供 `jobid`/`fg`/`bg` 用）；新增对外包装 `job_getjob()`
  供 `killcmd` 解析作业。

### 4.2 `wait` 对已回收作业的容错

`waitcmd()` 原先用会抛错的 `getjob(argv[1])`。交互式 shell 在每个提示符前由
`showjobs(1)` 释放已完成的作业槽，所以 `wait %1` 落在"作业已结束、槽已回收"上时会报
`No such job`。

**修复**：`waitcmd` 改用 `lookupjob(argv[1], 0)` 宽容查找；找不到（已被回收）时按
"已完成"返回 0，而不是报错。仍在运行的作业照常阻塞到结束并返回其真实退出状态。

### 4.3 退出时的孤儿清理

原 `exitshell()` 不主动通知仍在运行的后台作业；子进程被 init 收养后继续残留。

**修复**：`jobs.c` 新增 `jobs_hup()`，遍历作业表，对仍在运行（`state == 0`）的作业
逐个 `kill(pid, SIGHUP)`；`trap.c` 的 `exitshell()` 在 `_exit()` 前调用它。退出状态
本身不改（`exitstatus` 原样透传）。SIGHUP 在父 shell 侧保持默认 disposition，子进程
继承默认动作，能被正常终止。

### 4.4 `$?` 为什么没有被后台回收污染（复核结论）

复核 `eval.c` / `jobs.c`：

- 每条命令进入 `evalcommand` 时先 `oexitstatus = exitstatus; exitstatus = 0;`，
  `$?` 展开读的是 `oexitstatus`（上一条已完成命令的状态）；
- 前台命令结束后 `exitstatus = waitforjob(jp)` 只取**前台作业**的状态；
- `dowait()` 回收后台僵尸时只写对应 `procstat.status`，不改 `exitstatus`。

因此后台子进程退出不会覆盖前台 `$?`。本轮没有改这条路径，实测用例见 §5。

### 4.5 作业槽泄漏复核

`freejob()` 释放 `cmd` 与 `ps[]` 并标记 `used = 0`；`makejob()` 优先复用空槽（不够时
按 4 个扩容）。交互式 `showjobs(1)` 释放完成作业，`waitforjob`/`wait` 结束后也释放。
实测连发 20 个 `sleep 1 &` 再 `wait`，内核报告 `pt pages alloc 169 freed 169`、
`leaked 0`，未见槽位/进程槽泄漏。

## 5. 客机实测摘录

> 串口日志：`build/qemu-serial-<PID>.log`（每次运行自动分配端口、覆盖旧日志）。
> 下列输出取自本轮 QEMU 会话的原始串口回显。

### 5.1 `&` / `$!` / `jobs` / `ps` / `wait`

```
# sleep 1 &
# echo pid=$!
pid=2
# jobs
[1] 2                         sleep 1
# ps
PID PPID PGRP STAT COMM
1 0 1 RUN sh
3 1 3 RUN ps
[1] 2 Exit 0                  sleep 1
# wait
# echo after=$?
after=0
# exit 0
[user exit 0]
```

`ps` 在 `jobs` 之后正常返回，未挂起；完成通知行保留。

### 5.2 `$?` 不被后台回收污染（含非交互）

```
# false
# echo A=$?
A=1
# sleep 1 &
# sleep 1
# echo B=$?
B=0
# sh -c 'false; sleep 1 & sleep 1; echo st=$?'
st=0
# sh -c 'sleep 1 & sleep 1; wait; echo w=$?'
w=0
# sh -c 'false; exit 7'
# echo code=$?
code=7
```

- `A=1`：`false` 状态正确；`B=0`、`st=0`：前台 `sleep 1` 的状态，没被 `false` 的 1
  或后台作业覆盖；`code=7`：`sh -c` 退出码原样透传给外层 shell。

### 5.3 `kill %1` / `kill -9 %1` / `kill -TERM %1`

```
# while true; do :; done &
# echo pid=$!
pid=2
# kill -9 %1
# ps
PID PPID PGRP STAT COMM
1 0 1 RUN sh
3 1 3 RUN ps
[1] 2 SIGKILL                 while true; do :; done

# while true; do :; done &
# kill -TERM %1
# ps
PID PPID PGRP STAT COMM
1 0 1 RUN sh
5 1 5 RUN ps
[1] 4 SIGTERM                 while true; do :; done
# exit 0
[user exit 0]
```

被信号杀掉的后台作业在 `ps` 里不再出现；通知行标注 `SIGKILL` / `SIGTERM`。

### 5.4 作业槽不泄漏（连发 20 个后台作业）

```
# sh -c 'for i in 1 2 ... 20; do sleep 1 & done; wait; echo leak-ok'
leak-ok
[mem: ... pt pages alloc 169 freed 169 ... leaked 0 ...]
```

### 5.5 后台输出到达控制台

```
# echo bg-line &
# sh -c 'false; exit 7'
bg-line
[1] 2 Exit 0                  echo bg-line
```

后台作业的 stdout 仍到控制台（随调度延迟一帧显示，内容不丢）。

### 5.6 非交互脚本 / 退出码

```
# sh -c 'sleep 1 & sleep 1; wait; echo ok'
ok
```

## 6. 回归测试

| 脚本 | 结果 |
| --- | --- |
| `tools/test_s10_3.ps1`（rm/cp/mv/wc/grep + rename(2) + 只读 ISO） | **PASSED**：cp/cat、wc、grep、mv、rm(EROFS)、mkdir/rm(`st=1`)、exit 全部 `ok` |
| `tools/test_sig.ps1`（信号投递 + 控制台作业控制） | **PASSED**：handler/ignore/mask/default/ctrlc(`st=130`)/jobs/`kill -l`(`TERM 15`、`KILL 9`) 全部 `ok` |

顺带确认 `make` 基本可用：`/bin/make` 可启动（`BSD45 make - build engine for the SSCLI port`），
对一个最小 `all: ; echo hello-make` 的 Makefile 能 fork `/bin/sh` 跑规则并打印
`hello-make`。make 自身的新特性由并行的另一个 agent 负责，本轮未触碰 `rootfs_overlay/usr/src/make/**`。

## 7. 已知限制 / 内核缺口（本轮不改内核）

### 7.1 `fg` / `bg` / `^Z` 真作业控制未做

任务书允许本轮只做 `& + jobs + wait + kill %n` 这层。`fgcmd`/`bgcmd` 在 `jobs.c` 里
存在，但本轮没有接通/实测。要做真正的作业控制，需要内核与 tty 闭合以下语义（目前缺失或
为桩）：

- **前台进程组（tty foreground pgrp）**：`libc` 的 `tcgetpgrp/tcsetpgrp` 目前是桩
  （返回 1 / 空操作，见 `libc/src/libc_sys.c`）；内核虽有 `TIOCGPGRP/TIOCSPGRP`，但
  缺少"终端访问发给后台 pgrp"的完整投递链。
- **`^Z`（SIGTSTP）**：终端驱动需要在 Ctrl-Z 时向前台 pgrp 发 `SIGTSTP`；停止后 shell
  要记录 stopped 作业，`fg` 用 `tcsetpgrp` 把作业放回前台并 `SIGCONT`。
- **后台终端访问信号**：后台作业读终端 → `SIGTTIN`、写终端/改终端参数 → `SIGTTOU`，
  内核有定义与 stop 处理，但与前台 pgrp 联动的闭环未验证。
- **停止状态重复上报**：`docs/block-wake-protocol.md` §四.6 记录的内核遗留偏差——
  `wait4_reap()` 报告 `P_STOPPED` 后不清"已报告"标记，同一个停止子进程会被反复返回。
  真要接 `fg/bg/^Z` 时，需要同时加 `uk_p_stopreported` 并与 `jobs.c` 循环一起验证，
  不能只改内核。

本轮 shell 侧相关行为：后台作业在 `forkshell` 里忽略 `SIGINT/SIGQUIT`；不触发停止状态，
所以不依赖上面未闭合的链路。

### 7.2 其他遗留

- 作业号会随槽位回收复用：先后两个后台作业可能都是 `%1`（空槽被复用）。`%%`/`%+` 指
  当前作业，`%-` 目前回退到当前作业（未维护历史链表）。
- `wait <pid>` 若该 pid 已不在作业表（已回收），按已完成返回 0；这与"等一个仍在运行的
  同名 pid"是两条路径，未做进一步区分。
- 后台作业的 stderr 与 stdout 共用继承的 fd 1/fd 2，未做独立重定向。

## 8. 构建 / 复现步骤

```powershell
# 1) 编 shell（同时铺 libc 头文件视图、编 shobj 子集，产物 out/userland/sh.elf）
powershell -NoProfile -ExecutionPolicy Bypass -File bsd45\build_sh.ps1 -Target sh

# 2) 出 ISO（复用已有 build\bsd45.elf 内核，不重建内核）
#    注意：当前 ISO 暂存内容已超过默认 KernelLBA 65536 的容量，本轮用 70000 出镜像：
powershell -NoProfile -ExecutionPolicy Bypass -File bsd45\build_iso.ps1 -KernelLba 70000

# 3) 客机跑场景（监视器提示符 bsd45>，shell 进 /bin/sh，exit 0 退出）
powershell -NoProfile -ExecutionPolicy Bypass -File bsd45\tools\run_qemu_test.ps1 `
  -Keys 'shell|sleep 1 &|echo $!|jobs|ps|wait|exit 0' -WaitFor 'user exit'

# 回归
powershell -NoProfile -ExecutionPolicy Bypass -File bsd45\tools\test_s10_3.ps1
powershell -NoProfile -ExecutionPolicy Bypass -File bsd45\tools\test_sig.ps1
```

并发协作：`build_sh.ps1` / `build_iso.ps1` 用 `build\.build.lock` 目录锁互斥；QEMU 实测
本身不需要锁。当前默认 LBA 下 ISO 暂存体积超限（`ISO already larger than kernel LBA`），
这是镜像布局余量问题，与本轮 shell 改动无关；正式修复应在 `build_iso.ps1` 里把默认
`KernelLba` 上调（或削减 `usr/` 编译器源码树的进镜内容），本轮未改该脚本默认值。

## 9. 本轮未触碰

- `kernel/**`：未改任何内核源码。
- `libc/**`：未改；信号/进程组相关调用复用现有封装。
- `rootfs_overlay/usr/src/make/**`：并行 agent 的工作区，未触碰。
- 未执行 git commit/push。
