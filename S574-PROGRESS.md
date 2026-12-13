# S574 进度看板（VM 生命周期与 OOM 剩余加固）

> **本文件是历史快照，不是任务入口。** 恢复任务只读
> [`RESUME-TASK.md`](RESUME-TASK.md) 的 `★ S574` 节开头那张
> 「▶ 新机器从这里开始」表。子 agent 已按要求关闭，本页只记录关停瞬间的形态
> 与这半程的时间线。

## 门禁口径

- 改动内核后，全量 26 套必须仍是 `SUMMARY pass 25 fail 0 skip 1`（`test_ipl`
  因 S519 移除 IPL 空间为 SKIP；新增套件另计）。
- 每项都要有：**针对性用户态用例**（能自己造出并发/边界形态）+ **OOM**
  （`/bin/vmlife oom` 真命中 `failures 0 -> N`）+ **千轮 soak**（17 个
  30–510 秒检查点，TRAP/userfault/wait4_fail/live_pd/tlb_timeout 全 0）。
- 找到 bug 不许靠猜；修的同时不许引入新问题；做不到稳定就如实降级为
  「用例 + 诊断计数 + 已知偏差」，不许放宽判据或改测试掩盖失败。

## 当前状态（2026-12-14 收工：已停止，草稿留在分支上）

| 项 | 分支 | 草稿 commit | 状态 |
|---|---|---|---|
| **A** `sig_stop` 重复报告停止 | `s574a` | `5ac816f` | 内核 `uk_p_stopreported` + `vmlife sig_stop` 用例已写，**未编译** |
| **B** 延迟回收队列满降级 | `s574b` | `ec60284` | `asnodrain` 开关 + `as_diag_qfull` + 控制台日志已写，**未编译** |
| **C** 第 9 项 空闲位图/双重释放 | `s574c` | `98f3251` | `page_free_bm` 位图 + `page_diag_df` + `KVA` 窗口骨架，**未编译、设计未完** |
| **D** pagecache 淘汰 + 退出排列 | `s574d` | `90cda78` | `libexec/pglife.c` 探针（到 `test_evict_clean`）+ 构建/ISO 接线，**未编译、用例没跑通** |
| **E** 线程栈槽越界 + 堆压力 | — | — | 完全没开始 |

四个草稿分支都已推 `origin` 与 `alloc`，新机器 `git fetch` 即可取；worktree 在
旧机器 `C:\Users\Administrator\Desktop\work-s574\{a,b,c,d,e}`（不可搬）。

## 时间线（只追加）

| 时间 | 事件 |
|---|---|
| 2026-12-14 07:36 | 主线全量 26 套回归跑完：`SUMMARY pass 25 fail 0 skip 1`（`build/s574b-regress.log`）。根因修复落地：`/test` 之前只由 `build_sh.ps1 -Target test` 产出，标准顺序漏建，`build_iso.ps1` 静默跳过 `TEST.ELF`，导致 S5/S6/S10.1/S10.2 全卡在 `no image for /test` |
| 2026-12-14 07:41 | 主线 HEAD `f32d43a` 提交并推双远端（`S574 triage: /test was never built - baseline 19/7 -> 25/0/1`），工作区干净 |
| 2026-12-14 07:44 | 从 `f32d43a` 切出 5 个独立 worktree：`work-s574\{a,b,c,d,e}` ↔ 分支 `s574a`–`s574e`；全局 QEMU 锁 `work-s574\qemu.lock` 就绪（含 40 分钟陈旧锁自动清理） |
| 2026-12-14 07:45 | A–E 五个子 agent 同时派出（不再串成队列）；约定：只在各自 worktree 改与提交、不 push、不碰主线，主线 cherry-pick 与门禁由 Organizer 负责 |
| 2026-12-14 07:47 | 快照：A 4 个文件改动、B 7 个文件改动（均在编码，尚无编译）；C/D/E 仍在探索，worktree 干净；无 QEMU 进程，锁空闲 |
| 2026-12-14 08:20 | 用户要求关停。停止时**没有任何一项走到编译**，五份草稿全停在源码阶段——本轮最大的教训：并行铺 5 项，不如先把 A 编过一次 |
| 2026-12-14 08:24 | 四份草稿在各自分支提交（`5ac816f`/`ec60284`/`98f3251`/`90cda78`）并推 `origin`+`alloc`，`s574a`–`s574d` 新分支上线；E 为空分支 |
| 2026-12-14 08:26 | 主线把「▶ 新机器从这里开始」表写进 `RESUME-TASK.md` 的 `★ S574` 开头，作为唯一入口；本文件降级为历史快照 |

## 集成方式（恢复时按这个做）

1. 每项先在自己的分支编译，编过再谈行为。
2. 按 A→B→C→D→E 顺序 `git cherry-pick` 到 `main`，一次只合一项。
3. 主线重跑：定向用例 + OOM 2/2 + 千轮 soak（17/17 检查点）+ 全量 26 套
   （`SUMMARY pass 25 fail 0 skip 1`），全部在最终 ISO 上。
4. 通过后更新 `RESUME-TASK.md` 的 `★ S574` 节，再推双远端。
