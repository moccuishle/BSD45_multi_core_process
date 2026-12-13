# 阻塞/唤醒协议（S574，系统级约定）

> 这一页不是某个 bug 的记录，而是**内核里所有"进程睡下、别人叫醒它"的路径必须
> 遵守的同一条规则**。S574 的两处 wait4 故障（`got 7`、`rdstress` 挂死）都是
> 违反这条规则的两个不同半边；按规则改，比按症状打补丁可靠。
>
> 适用范围：wait4、vfork、管道读/写、aio、ipc recv、以及第 6 项的
> 地址空间延迟回收。新增任何阻塞点都必须按本页对照一遍。

## 一、状态模型（现状，不改）

- 进程级 `uk_state`：`P_RUN / P_BLOCKED / P_STOPPED / P_ZOMBIE / P_EXITING / P_FREE`。
- 线程级 `t_state`：`KT_RUNNING / KT_RUNNABLE / KT_BLOCK / KT_ZOMBIE`。
- 单线程进程阻塞时**进程和主 TCB 一起阻塞**（`kthread_block_tcb`：
  `uk_state = P_BLOCKED` + `sched_unrunnable(t, KT_BLOCK)`）。多线程进程只阻塞
  调用者的 TCB，进程保持 `P_RUN`。
- 阻塞系统调用在睡下之前把完整用户上下文存进 `uk_regs`；唤醒方**必须**把返回值
  写进 `tf_ret(&p->uk_regs)`，因为被唤醒的进程是直接 `resume_user(uk_regs)`
  回到用户态的，**不会**再从 `proc_sched()` 返回到系统调用里重扫。

由此得到两条硬结论：

1. **凡是被唤醒就必须带着结果**。没写 `tf_ret` 的唤醒 = 用户态拿到 `uk_regs`
   里那份旧 eax（保存时的**系统调用号**）。wait4 = 7，所以症状是"wait4 返回 7"。
2. **`P_BLOCKED` 是"睡了"，不是"在等孩子"**。它同时覆盖管道、aio、ipc、wait4，
   任何按 `P_BLOCKED` 泛扫所有进程的唤醒都会打错人。

## 二、规则（三条，缺一不可）

### R1 阻塞原因必须显式记录

唤醒方按"原因标记 + 目标匹配"选人，不按 `P_BLOCKED` 猜。现有标记：

| 阻塞点 | 标记 | 唤醒方 |
| --- | --- | --- |
| wait4 | `uk_wait4` + `uk_wait_pid/status/options` | `proc_exit`、`sig_stop` |
| vfork | `uk_vfork_wait` | `proc_exit` |
| 管道读 | `uk_pipeidx` + `uk_piperw`（`pp->rpid` 仅提示、`pp->rwait` 仅作开关） | `pipe_wake_reader_locked` |
| 管道写 | 同上，`uk_piperw == 2` | `pipe_wake_writer_locked`（读端腾出空间/关闭） |
| aio | aio 槽位 | aio 完成 |
| ipc recv | `uk_ipc_waiting` + `uk_ipc_port` | `ipc_deliver_waiter` |

`uk_wait4` 是 S574 新加的：在此之前 `proc_exit()` 只看 `P_BLOCKED`，会把 4 字节
退出状态写进一个正在读管道的父进程的 `uk_wait_status`（上一次 wait4 残留的
用户指针），再把它唤醒，让 `read()` 返回一个 pid。

**标记的生命周期必须闭合**：置位只在真正要睡的那一句之前，清除在**每一个**
离开阻塞状态的出口——自己返回（`do_wait4` 入口/回收成功）、唤醒方交接
（`wait4_hand_over`）、信号打断（`sig_send` 的 EINTR 分支）。漏一个出口，标记
就会跟着进程走到下一个阻塞点，把无关唤醒放进来。

### R2 先发布状态，再检查并唤醒（publish-then-wake）

子进程退出要让父进程看见，必须按这个顺序：

```
   (BKL 内)  把"可被回收"的状态写进进程槽（P_ZOMBIE）
   (BKL 内)  再查一次：有没有父进程阻塞在等这个 pid？有就写结果 + 唤醒
```

父进程那一侧是：

```
   (BKL 内)  扫描一遍（回收已发布的僵尸）
   (BKL 内)  置原因标记 → 发布 P_BLOCKED / KT_BLOCK
   (BKL 内)  再扫一遍（补齐"扫描之后、阻塞之前"发布的那个）
              命中就地解阻塞（见 R3），否则 proc_sched()
```

两段都在 BKL 里，所以"发布"和"扫描"不可能交错，必有且只有一方看见另一方。
缺任何半边就是一个永久睡眠：

- 只做"扫描后阻塞"（S434 之前）：子进程在扫描后发布僵尸 → 没人唤醒。
- 只做"唤醒在发布之前"（S574 之前的 `proc_exit`）：唤醒循环跑的时候自己还是
  `P_EXITING`，父进程扫描看不到僵尸、之后又睡下 → **`/bin/rdstress` 每跑必挂**
  （子进程几微秒就退完，父进程进 wait4 时最后一个孩子还在 `proc_exit` 里）。

### R3 撤销阻塞必须"就地"，不得重新入队

阻塞系统调用如果在 `proc_sched()` **之前**就拿到了结果（R2 的第二次扫描命中），
它必须**就地**回到运行态：

```c
	cur->uk_state = P_RUN;
	(void)sched_running(cur_thread, cpu_id());	/* 不入运行队列 */
```

不能用 `proc_wake(cur)`：那会把**本核正在执行**的 TCB 挂到运行队列上，而这个核
接下来还要照常 `iret` 回用户态——于是同一个 TCB 被两个核（或本核稍后）各恢复
一次，第二次带着 `uk_regs` 里那份旧 eax（系统调用号 7）返回。这就是
`oom wait4 0 FAIL got 7`：一个已经返回过的 wait4 又"返回"了一次。
留在队列里的幽灵节点同时会把运行队列链坏，表现为间歇性停滞。

### R4 "撤销武装"必须发生在确定能交接之后（arm-last, disarm-on-handover）

这条是 S574 第二遍审计时**被测试抓出来**的，不是推理出来的：12 个写者挤一条管道
的用例当场把全系统挂成 `[no runnable process]`。

唤醒方手里只有一次"撤销武装"的机会——摘掉等待者就意味着 `uk_piperw = 0`、
`rwait--`，此后**没有任何人再认得出它**。所以顺序只能是：

```
   先确认资源可用（读方：count > 0；写方：count < PIPESZ）
   再摘等待者并当场交接（拷数据 + tf_ret + proc_wake）
   资源用完就"只返回、不摘人"——留着的那个仍然武装着，下一次还会被找到
```

反例（会让全体永久睡眠）：先摘人、再发现没有数据 → `return`。那个进程已经
`P_BLOCKED` 却不再带标记，谁也不会来叫它；持有资源的对方以为"已经唤醒过了"。

多等待者的唤醒循环因此必须先判资源、后摘人：

```c
	for (guard = 0; guard <= NPROC; guard++) {
		if (pp->count == 0 && !eof)		/* 先看资源 */
			return;
		p = pipe_waiter(pp, 1);			/* 再摘人 */
		if (p == 0)
			return;
		pipe_waiter_done(pp, p, 1);
		...交接并 proc_wake(p)...
	}
```

`guard` 只是防"零长度请求"这类病态输入把循环拖成死循环；正常路径每次迭代都
唤醒一个人，所以最多 NPROC 次。

### R5 "武装"与"发布阻塞"必须连续完成（同一把互斥内，中途不得放锁）

R2 讲的是先后次序，R5 讲的是**原子性**：睡下的那一侧从"我记下原因"到
"P_BLOCKED 被别人看见"这两步之间，绝不能放开那把让唤醒方也能拿到的锁。
放开了就出现"我还没睡，你以为我睡了；我这就睡，再也看不到你"的缝。

两条已经封板的路径正好是这张表的两面：

| 路径 | 互斥 | arm → P_BLOCKED 之间放锁？ | 结论 |
| --- | --- | --- | --- |
| ipc recv | BKL | **没有**（`kern_syscall.c` 1749–1753 之间无 `smp_bkl_try_drop()`） | 天然原子，安全 |
| 管道读/写 | `pipe_lock` | 有（`kern_syscall.c:443/492` 在阻塞前放 BKL） | 靠 `pipe_lock` 覆盖 arm，安全 |

所以判据不是"有没有 BKL"，而是"arm 与发布之间那把锁，唤醒方也拿不到"。
`ipc_recv()` 的整段在 BKL 内、`ipc_send()` 也在 BKL 内，所以发送方只会看到两种
状态：完全没睡着（那它自己的入队发生在接收方检查队列之前，队列里看得见）或
完全睡着了（`P_BLOCKED` + `uk_ipc_waiting` 同时可见，直接投递）。中间态不存在。

**改动这一段时最容易犯的错**：在 `ipc_recv()` 返回 `-EAGAIN` 与
`kthread_block_tcb()` 之间加任何可能放 BKL 的调用（打印、地址空间操作、
`addrspace_quiesce`、甚至一次可能抢占的分配），就会重新打开这条缝。
真需要放锁，就必须按 R4 补"放锁后二次检查队列"。

## 三、当前实现位置

| 规则 | 位置 |
| --- | --- |
| R1 标记 | `kernel/include/sys/kprocess.h`（`uk_wait4` 等）、`kern_sig.c:sig_send/sig_stop`、`vfs_pipe.c:pipe_waiter/pipe_waiter_done` |
| R2 发布→唤醒 | `kern_exit.c:proc_exit()` 尾部 + `wait4_wake_parent()`；`do_wait4()` 的置位与二次扫描 |
| R3 就地解阻塞 | `kern_exit.c:do_wait4()` 二次扫描命中分支 |
| R4 先资源后摘人 | `vfs_pipe.c:pipe_wake_reader_locked` / `pipe_wake_writer_locked` 的循环头 |
| R5 arm 与发布连续 | `kern_syscall.c:ipc_recv` 的 1749–1753（无 BKL 释放）；`pipe_lock` 覆盖管道 arm |
| 状态交接 | `kern_exit.c:wait4_hand_over()`（状态 4 字节经 SCRATCH 窗口写入 + `tf_ret` + 撤标记 + `proc_wake`） |
| 武装撤销（非唤醒路径） | `kern_sig.c:sig_send` 的 EINTR 分支、`kern_exit.c:proc_exit()` 入口（都调 `pipe_wait_cancel`） |
| 管道表位置 | `vfs_pipe.c:pipe_table_init()` → `KVA_PIPE_TABLE`（见 §四 第 7 条的布局教训） |

## 四、还没按本页审计过的点（下一轮）

1. ~~**管道多读者**~~ **已完成（S574 第二遍）**：`pp->rpid` 只记一个阻塞读者，12 个
   读者挤一条管道时另外 11 个永远睡着（实测会让全系统 `[no runnable process]`）。
   现改为：等待者自己在 `uk_pipeidx`/`uk_piperw` 上记原因，唤醒方扫进程表（`pp->rpid`
   降级成快路径提示，`pp->rwait`/`pp->wwait` 只决定"要不要扫"）。
   用例：`/bin/vmlife pipemr`（12 读者 × 4 字节，全部必须拿满）。
2. ~~**管道写者**~~ **已完成（S574 第二遍）**：写法同上（`pipe_wake_writer_locked`
   循环交接、`uk_piperw == 2` 匹配）。用例：`/bin/vmlife pipemw`
   （12 写者 × 8192 字节，读者必须收满 98304 字节然后 EOF）。
3. ~~**aio 完成与进程退出**~~ **已审计（S574 第二遍），已是 R1/R2 合规**：
   `aio_proc_exit()` 在地址空间释放之前（`kern_exit.c:305`，在 `mmap_teardown`
   与 `free_address_space` 之前）把在途槽位标 `a_cancel` 并清 `a_proc`；
   完成方复查 token + `a_pd`/`a_pid` 才写回，属主已退出则只释放槽位。
   第 257–271 行还留着"token 属于某个进程但它不是 `P_BLOCKED`"的探针——
   千轮 soak（1000 次 aiotest）里该探针 **0 次命中**，说明 arm/发布顺序在
   实际负载下也是对的。本轮没有改动 aio。
4. ~~**ipc**~~ **已审计（S574 第二遍），安全且原因明确**：见上文 R5 ——
   `ipc_recv()` 从检查队列到 `kthread_block_tcb()` 之间没有
   `smp_bkl_try_drop()`，`ipc_send()` 也在 BKL 内，中间态不存在。
   `ipc_deliver_waiter()` / `ipc_fail_waiters()` 都按 `uk_ipc_waiting` +
   `uk_ipc_port` 扫（合 R1），`port_release()` 先置 `p_owner = 0` 再唤醒（合 R2）。
   **维护约束**：不要在这个窗口里加任何可能放 BKL 的调用。
5. **第 6 项（地址空间延迟回收）~~待做~~ 已实现（2026-12-14）**：
   `free_address_space()` 拆成 `free_as_now()`（同步 + 遍历，失败时一个 PTE、
   一个页引用都没动，可安全重试）与外层；外层在**每次释放**这个安全点上先
   `as_pending_drain()` 再释放，失败则 `as_pending_push()` 入队（`NASFREE 32`）
   并 `as_diag_deferred++`，队列满才 `as_diag_leak++`。`as_reclaim_busy` 防重入
   （失败会把条目放回队列，重入会递归）。这正是 R2 的形状：**先把"待回收"
   发布出去（入队），再在下一个安全点重试**，而不是"检查一次不行就永久放弃"。
   实测：`tlbfail 400` + 8 次 `pipemr` → `deferred 13 / reclaimed 13 / pending 0
   / leaked 0`；`tlbfail 30` → `deferred 1 / reclaimed 1`；OOM 2/2 与千轮 soak
   17/17 全程 `as-leaked 0`。**未验证**：队列满（32）的降级路径没被触发过——
   因为每次释放都顺带 drain，注入消耗得比堆积快；该路径退回旧行为并计数。
6. ~~**`sig_stop` 的停止状态交接**~~ **已审计（S574 第二遍），阻塞对偶安全**：
   `sig_stop()` 先置 `P_STOPPED` 再唤醒（R2），唤醒门是 `uk_wait4` +
   `WUNTRACED` + pid/`user_ok`（R1），唤醒前清标记。父侧不需要专门的
   "停止二次扫描"——`do_wait4()` 阻塞后那次重扫调的是同一个 `wait4_reap()`，
   它同时覆盖 `P_ZOMBIE` 与 `P_STOPPED`（`kern_exit.c:472` / `:481`），
   所以"子进程在本核扫描之后、阻塞之前停下"也被兜住。
   **遗留偏差（本轮不改，记录在案）**：`wait4_reap()` 报告停止状态后
   **不清"已报告"标记**，同一个 `P_STOPPED` 子进程会被反复返回。POSIX 要求
   一次停止只报告一次。`ash` 确实用 `WUNTRACED`
   （`userland/src/bin/sh/jobs.c:833`），所以一旦真的把子进程 SIGSTOP，
   `waitproc` 会拿着同一个 pid 空转。当前所有套件都没有真的 stop 过子进程，
   所以未触发。真要修需要加 `uk_p_stopreported`（在 `SIGCONT` 恢复处清），
   **必须与 `jobs.c` 的循环一起验证**，不要只改内核。
7. **镜像布局余量**（S574 第二遍的教训，不是阻塞问题但同一类"静默失效"）：内核镜像
   末尾、`atdevbase`（设备窗口基址随镜像末尾走）与 0xFE300000 的 scratch 组之间
   只有几页余量。本轮只加了一个结构体字段和一个函数就越界，S462 护栏直接 panic
   `device window ... overlaps scratch`。任何往内核里加静态量的改动都要先看这条：
   大一点的表一律用 `kern_table_alloc()` 放到固定 VA 窗口（`procs[]`、
   `fd_slot_locks`、`kthreads[]`、本轮新增的 `pipes[]` 都是这么做的）。

## 五、验证方式（本页规则的回归）

- `build/s574_soak_driver.ps1 -Loops 1000 -Smp 8 -Mem 1024`：17 个检查点，
  `wait4_fail` 必须是 0。rdstress 是"发布→唤醒"的最敏感探针（每圈都跑）。
- `tools/run_qemu_test.ps1 -Keys 'shell|/bin/vmlife oom|vmstat|ps|date'
  -MemMB 128 -CpuCount 8`：真实物理 OOM 下 12 个子进程按序回收。
- `/bin/vmlife pipemr` 与 `/bin/vmlife pipemw`：多读者/多写者（R1 的扫描、R4 的
  顺序）。这两个用例的价值在于**它们能抓到推理抓不到的错**：本轮 R4 就是被
  `pipemw` 在单 CPU 下挂成 `[no runnable process]` 当场抓出来的。
- 任何改动之后**两个都要跑**：只跑 OOM 会漏掉 rdstress 那条路径（子进程退得太快，
  父进程往往还没睡下），只跑 soak 不覆盖页耗尽。
