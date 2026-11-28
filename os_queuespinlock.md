# BSD45 queued spinlock（MCS 排队锁）改造清单

> 只读盘点，依据当前工作区代码（S433，已按本文清单执行完毕，见 §8）。
> 判据来源：`bsd45/kernel/include/sys/smp.h` 的 S433 设计注释。
> 本文只记录"改哪些、为什么改、改了有什么好处"；§8 是执行后的实际状态。

---

## 1. 背景：为什么要把朴素自旋锁换成排队锁

### 1.1 朴素自旋锁（test-and-set）的两个毛病

当前 `struct spinlock { volatile int locked; volatile int holder; }`（`smp.h:104`）是所有核共写同一个 `locked` 字。8 核争抢时：

- **缓存行弹跳（cache line bouncing）**：每次放锁，所有等待核手里的缓存副本同时失效，一起冲总线做原子操作。持有者是 0 号核，下一个拿锁的可能是 7 号核，那颗缓存行在核间反复迁移。
- **不公平 + 抖动**：谁运气好谁拿到锁，新来的核可能抢在等了很久的核前面（"刚放锁就被新来者偷走"），没有 FIFO 保证，理论上可以饿死。
- **放锁重开争抢**：unlock 只是把 `locked` 清零，所有等待者重新冲一次，每轮交接都是一次全核竞争。

在 8 核压测里，`fd_lock`、`vfs_lock`、`pmap_lock` 这类全局热锁正是缓存行弹跳最严重的地方。

### 1.2 MCS 排队锁的做法

MCS 换掉了排队模型，不是"更快的普通锁"：

- **每个等待者一个私有节点**：`struct qspin_node` 按 64 字节对齐（`QSPIN_LINE=64`），独占一条缓存行，节点放在 per-CPU 池里（每核 `QSPIN_NODE_PER_CPU=8` 个）。
- **只自旋自己的标志位**：等待者写 `qn_locked=1`，通过原子 `xchg` 把自己挂到 `ql_tail`，然后只在自己节点的 `qn_locked` 上自旋（`smp.c:632-660`）。自旋期间几乎不产生总线流量。
- **定向交接**：解锁时一次写清掉后继的 `qn_locked`，把锁直接交给队列下一位（`smp.c:713-718`），而不是放开门让所有人再抢一次。
- **先置标志再发布**：`qn_locked=1` 在 `xchg` 之前，`xchg` 自带全屏障，保证后继看到尾指针时也看到已置位的标志，交接写不会被覆盖。

### 1.3 换锁的好处（这是改造的目的）

| 好处 | 机制 | 在 BSD45 上的意义 |
|---|---|---|
| **消除缓存行弹跳** | 等待者各自旋自己的 cache line，不再共写一个字 | 8 核争抢同一把全局锁时，总线流量从 O(N) 降到 O(1)，扩展性实打实提升 |
| **FIFO 公平** | 队列按 `xchg` 顺序排队，先来先得 | 不会再有"等最久的线程被后进者反复插队"的饥饿和延迟抖动 |
| **定向交接、无重新争抢** | unlock 一次写点名下一位 | 交接延迟稳定，不会有放锁瞬间的争抢风暴 |
| **可量化验证** | `qspininfo` 输出 `qs_contended / qs_handoff / qs_waitsucc / qs_spins` 等计数 | 能证明"扩展性是否改善"，而不只是"没挂"；`soak` 只能证不挂，`fdbench` 才能证收益 |

一句话：朴素锁在 8 核上是"8 个核反复踹同一颗缓存行"，MCS 是"8 个核各等自己的号，前一个人点名叫号"。

---

## 2. 转换判据：三条硬约束（`smp.h:120-139`）

MCS 的节点从取锁活到放锁、且属于某一个核，所以不是所有锁都能换。转换前必须三条全满足：

1. **只在 syscall 路径取**。节点属于某个 CPU；若同核中断能在持锁期间打断持有者、且中断里也取同一把锁，会踩掉持有者的节点（朴素锁在这种情形下只是死锁，MCS 还会破坏节点）。实现里 `qspin_lock()` 先 `preempt_disable()`、`qspin_unlock()` 才 `preempt_enable()`（`smp.c:594,606`），关掉了同核抢占，但**关不掉硬中断**。
2. **不递归**。同核递归取同一把锁会耗尽该核节点池，触发 `qs_nofree` 报警并原地 `pause` 死等（`smp.c:598-611`）。注意 `struct qspinlock` 有 `ql_depth` 字段，但当前实现写死为 1（`smp.c:628`），递归语义尚未实现。
3. **临界区不能睡眠**。睡眠时节点还在队列里，持有者换核恢复或长时间不醒会破坏交接。

附加约束：**锁序不能变**。换锁只换类型，不改 `fd_lock → vfs_lock`、`pmap_lock → page_lock` 这类既有次序，否则会引入锁序反转死锁。

---

## 3. 当前状态（只读核对结果）

- A 类 1 把（`fd_lock`）、B 类 11 把、C 类 3 把（`pmap_lock`/`page_lock`/`zc_lock`）
  全部已是 `struct qspinlock`；D 类 4 把与 E 类内嵌锁按要求未动（见 §8）。
- MCS 实现在 `bsd45/kernel/arch/i386/smp.c`（约 282 行新增），声明在 `include/sys/smp.h:144-164`。
- monitor 命令已接好：`qspininfo`（统计）、`qspintest`（自检），见 `bsd45/kernel/sys/mon.c:381,412-415`。
- 基准测试已新增：`bsd45/libexec/fdbench.c`，覆盖 open/fstat/lseek/read/close 五条取 `fd_lock` / vnode 池锁的路径，文档给的 A/B 参数是 `8 × 20000`。
- 本轮改动已随提交 `S433: queued (MCS) spinlock for fd_lock, vfs_lock and pmap_lock`
  及其后续提交入库；§8 列出执行后的最终状态与验证数据。

---

## 4. 全树锁清单与分类（共 24 把）

### A. 已改为 qspinlock（1 把）

| 锁 | 位置 | 说明 |
|---|---|---|
| `fd_lock` | `usermode.c:3046` | 三条判据全满足：只在 syscall 路径、不递归、只扫描/拷贝 fd 数组不睡眠。对 `vfs_lock → fd_lock` 无反向路径。 |

### B. 可直接换类型（11 把）——优先改造对象

这 11 把三条判据全满足，只需把 `struct spinlock` 换成 `struct qspinlock`，并把 `spin_init/lock/unlock` 换成 `qspin_init/lock/unlock`；锁序原样保留。

| 锁 | 位置 | 保护对象 | 锁序 / 注意事项 |
|---|---|---|---|
| `vfs_lock` | `fs/vfs.c:45` | vnode 池槽位、引用计数、`v_id`、目录保留环 | `vfs_lock → nc_lock/pc_lock`；后端查找/读仍在 BKL 内，持锁不跨后端 |
| `nc_lock` | `fs/vfs_cache.c:64` | 名字缓存表项、哈希桶、LRU、计数 | `vfs_lock → nc_lock`；不跨后端调用 |
| `pc_lock` | `vm/pagecache.c:80` | 页缓存哈希桶、LRU、refs、命中计数 | `vfs_lock → pc_lock`、`pc_lock → page_lock`；`readraw()` 前放锁 |
| `bio_lock` | `fs/vfs_bio.c:86` | 缓冲缓存哈希链、LRU、`b_refcnt`、计数 | `bio_lock → page_lock`；PIO 传输期间放锁 |
| `tmpfs_lock` | `fs/tmpfs.c:78` | tmpfs 节点全部字段（含惰性数据页） | `tmpfs_lock → page_lock`；`pagecache_purge_vp()` 放到解锁后 |
| `devbuf_lock` | `usermode.c:199` | `/dev/ps`、`/dev/mounts`、`/dev/vmstat` 读缓冲 | 只保护缓冲与渲染/拷贝，不跨后端、不等 BKL |
| `proc_table_lock` | `usermode.c:361` | 进程表槽位分配 | 只串行 `proc_alloc()` 的槽位认领 |
| `aio_lock` | `usermode.c:2170` | aio 握手（检查+阻塞、检查+唤醒原子化） | `aio_lock → sc_rqlock`、`aio_lock → vfs_lock`；反向无路径 |
| `aio_q_lock` | `fs/aio.c:41` | aio worker 队列：条件判定与发布 `KT_BLOCK` 原子化 | 关闭"先判条件再阻塞"的丢唤醒窗口 |
| `pipe_lock` | `usermode.c:3349` | 8 槽管道表：槽位、读写计数、环位置、阻塞 pid | 持锁禁止调 `proc_sched()`/阻塞；`pipe_lock → sc_rqlock` |
| `kthread_alloc_lock` | `thread/kthread.c:124` | TCB 槽位分配与 `t_oncpu` 归属 | 只在 spawn/dispatch 路径取；`t_oncpu` 另用 cmpxchg |

**优先级**：前 5 把（`vfs_lock`、`nc_lock`、`pc_lock`、`bio_lock`、`tmpfs_lock`）是文件/缓存热路径，fdbench 已经覆盖它们的 open/close/read 路径，一轮 A/B 就能同时看到多把锁的收益，性价比最高。后 6 把争抢频率相对较低，可以随后逐个转换。

### C. 需特殊处理，不能直接换类型（4 把）

| 锁 | 位置 | 障碍 | 正确做法 |
|---|---|---|---|
| `pmap_lock` | `usermode.c:1119` | **持有 CPU 递归**：`pmap_lock → page_alloc → page_lock`，`pmap_owner/pmap_depth` 做 owner/depth 判定（`usermode.c:1124-1146`，COW 扫描见 `:2673`） | 保留 `pmap_owner/pmap_depth` 包装层，只把底层 `spin_lock/unlock` 换成 `qspin_lock/unlock`，并在递归分支同步推进 `ql_depth` |
| `page_lock` | `usermode.c:1083` | 被上述递归路径间接调用 | 随 `pmap_lock` 一起处理；确认递归路径不会拿第二个节点 |
| `zc_lock` | `vm/zcomp.c:46` | `zcomp_reclaim()` 可从任意 CPU 的缺页路径进入；`pmap_lock → zcomp` 锁序 | 需确认不与 `pmap_lock` 形成同核嵌套取锁；否则同样要 owner/depth |
| `smp_bkl_lock` | `usermode.c:4592` | BKL 本身，有 `smp_bkl_enter/exit/drop/held` 语义，持锁可嵌套、阻塞前必须放 | **不参与本改造**；它是 P2/P3 要逐步拆掉的对象 |

`struct qspinlock` 里的 `ql_depth`（`smp.h:156`）就是为 C 类预留的，但当前 `qspin_lock()` 把 `ql_depth` 写死为 1（`smp.c:628`），`qspin_unlock()` 无条件清零（`smp.c:699,717`）。**要改 C 类，必须先补出真正的递归语义**，否则跑 `qspintest` 会直接失败。

### D. 不该改 MCS（4 把）——运行时/中断路径会取锁

| 锁 | 位置 | 原因 |
|---|---|---|
| `sc_rqlock` | `usermode.c:420`（`struct sched_cpu` 字段） | 调度器路径取锁，`smp_resched_cpu()` 等跨核路径也会碰；MCS 节点会被同核打断踩掉 |
| `rq_lock` | `thread/kthread.c:254` | 内核线程全局运行队列，紧邻调度/唤醒路径；当前注释明确"普通自旋锁足够" |
| `defer_lock` | `thread/softirq.c:42` | `softirq_defer()` 从任意核调用，`softirq_dispatch()` 在软中断线程和 syscall 出口两处跑 |
| `console_lock` | `sys/glue.c:184` | `printf` 可从 panic / 中断上下文进入；需先做"无锁旁路"才谈得上换锁 |

这4把若强行换 MCS，最坏情况不是变慢，而是节点被踩导致队列错乱、永久挂死。

### E. 对象内嵌锁（4 把）——改造收益低

| 锁 | 位置 | 说明 |
|---|---|---|
| `p_lock` | `include/sys/kipc.h:77` | 随 kipc 对象分配，字段级保护 |
| `wq_lock` | `include/sys/sync.h:45` | 随 waitqueue 对象分配 |
| `m_lock` | `include/sys/sync.h:59` | 随 mutex 对象分配 |
| `s_lock` | `include/sys/sync.h:75` | 随 semaphore 对象分配 |

这些不是全局表锁，争抢范围小、持有期短，且跟着对象生命周期走；换 MCS 的收益不足以抵消节点管理的额外路径。

---

## 5. 建议实施顺序

1. **A：完成 fd_lock 的收口**（已做）——跑 `qspintest` 自检 + `qspininfo` 看争抢计数，再用 `fdbench` 做 8×20000 A/B，把数据记进 `RESUME-TASK.md` §7.7。
2. **B：一次换前 5 把热锁**（`vfs_lock`、`nc_lock`、`pc_lock`、`bio_lock`、`tmpfs_lock`）——它们在同一条 fdbench 路径上，一次改完一次测，避免逐把重跑；锁序注释原样保留。
3. **B：剩余 6 把**逐个转换，每次跑 `soak_p1.sh 200 8 3072 0` 确认不挂。
4. **C：给 `qspinlock` 补真正的 `ql_depth` 递归语义**，通过 `qspintest` 的递归用例后，再单独处理 `pmap_lock`/`page_lock`/`zc_lock`；这一步风险最高，建议独立提交、独立压测。
5. **D/E：不改**。若将来要给 `console_lock` 做无锁旁路，另立任务。

---

## 6. 验证方法

- `qspintest`：单核自检，覆盖快路径、嵌套（两把锁取不同节点）、尾指针归零、重新获取（`smp.c:735+`）；递归语义补齐后应增加递归用例。
- `qspininfo`：输出 `qs_acquire / qs_contended / qs_handoff / qs_waitsucc / qs_spins / qs_nofree / qs_migrated`。关键看 `qs_contended`（真发生排队的次数）和 `qs_handoff`（定向交接次数）——单核跑测不出收益，必须在多核争抢下对比。
- `fdbench`：N 个进程反复走 open/fstat/lseek/read/close，逐次校验读到的字节，错误会被判失败而不只是变慢。注释给的 A/B 参数是 `8 × 20000`，墙钟时间从 qdrive verbose 日志读。
- `soak_p1.sh 200 8 3072 0`：验证 8 核 3GB 混合负载不挂、0 TRAP、0 user fault；只能证正确性，不能证扩展性。

---

## 7. 一句话总结

**该改的是"全局、高频、只走 syscall、不递归、不睡眠"的表锁——`fd_lock` 已改，`vfs_lock`/`nc_lock`/`pc_lock`/`bio_lock`/`tmpfs_lock` 等 11 把可直接换；`pmap_lock`/`page_lock`/`zc_lock` 因递归要等 `ql_depth` 语义补齐；调度路径和中断路径的锁不该换。** 换锁的收益不是"锁本身更快"，而是"等待者不再共写一颗缓存行 + FIFO 交接"，这只有在多核真争抢时才显现。

---

## 8. 执行记录（2026-11-29）

按 §5 的顺序执行完毕，实际改动与本文清单的差异逐条记在这里。

### 8.1 已完成

| 类 | 锁 | 状态 |
|---|---|---|
| A | `fd_lock` | 已换，200 轮 soak 全绿 |
| B | `vfs_lock` `nc_lock` `pc_lock` `bio_lock` `tmpfs_lock` `devbuf_lock` `proc_table_lock` `aio_lock` `aio_q_lock` `pipe_lock` `kthread_alloc_lock` | 11 把全部已换，锁序原样保留 |
| C | `pmap_lock` | 已换；递归由**原有** `pmap_lock_enter/exit` 的 owner/depth 包装吸收，内层根本到不了 `qspin_lock`，因此没有多取节点 |
| C | `page_lock` `zc_lock` | 已换。两者自身不递归（`page_alloc` 的 reclaim 钩子在锁外），只是嵌套在 `pmap_lock` 之下（`pmap_lock → zc_lock → page_lock`，最深 3 层） |
| C | `smp_bkl_lock` | 按本文要求**不动**（BKL 要被拆掉，不是要被加强） |
| D | `sc_rqlock` `rq_lock` `defer_lock` `console_lock` | 未动 |
| E | `p_lock` `wq_lock` `m_lock` `s_lock` | 未动 |

### 8.2 `ql_depth` 递归语义已补齐（§4 C 类的前置条件）

`qspin_init_rec()` 显式声明可重入锁：属主重入只 `ql_depth++`、不取节点，
内层 `unlock` 只减深度。默认仍不可重入——悄悄放行递归会掩盖"结构只更新了
一半"这类错误。`qspintest` 增加了递归用例（取两次不占第二个节点、内层
unlock 不放锁、外层 unlock 后尾指针归零）。

节点池同时从每核 4 个提到 8 个：转换后最深的 qspin 嵌套链是
`fd_lock → vfs_lock → pc_lock/nc_lock`（4 层）与
`pmap_lock → zc_lock → page_lock`（3 层），留出余量。

### 8.3 验证

| 项目 | 结果 |
|---|---|
| `qspintest` | PASS（含新递归用例） |
| `soak_p1.sh 200 8 3072 0` | 200/200 轮，0 TRAP / 0 user fault / 0 转储 |
| 26 套验收 | 24 PASS + 2 已知失效（`test_subsys`/`test_ipl`），与基线一致 |
| 冒烟（cowtest/mmaptest/badptr/rdstress/fdbench/pthread/aiotest/pthpre/`cat /dev/ps`） | 全 PASS |

### 8.4 和本文预期不一样的地方：收益仍然测不出来

§1.3 预期"扩展性实打实提升"，实测不是这样，原因不在锁：

```
qspin: acquire <60 万级>  contended 0  handoff 0  waitsucc 0  spins 0
```

几十万次取锁、**0 次需要排队**。`fdbench` 也给出同样的结论：16 个子进程的
吞吐（8000 周期/s）和一个子进程同阶。根因是**用户工作不铺开**：`fork()` 的
子进程落在父进程所在核的运行队列，空闲 AP 停在 `halt` 等 IPI，没人叫醒它。

因此本改造当前只证明"正确、无回归"，性能收益要等 §7.7 第 1 条（入队时定向
唤醒空闲核）修完才谈得上。换锁不是瓶颈，唤醒/迁移才是。
