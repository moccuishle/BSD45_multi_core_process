# S574 进度看板（VM 生命周期与 OOM 剩余加固）

> 这一页是给人看的实时进度，**不是**任务文档。任务状态与验收口径仍以
> [`RESUME-TASK.md`](RESUME-TASK.md) 的 `★ S574` 节为准。
>
> 组织方式：S574 剩下的 5 项**各开一个子 agent**，每个在独立 `git worktree`
> （分支 `s574a`–`s574e`，基线 `f32d43a`）里改、编译、跑自己的 ISO，只在自己
> 的分支提交；主线（本工作区）由 Organizer 做 cherry-pick + 在主线重跑门禁。
> 本文件由 Organizer 维护，有实质进展就更新并推双远端，失败也写。
>
> 全局 QEMU 锁：`C:\Users\Administrator\Desktop\work-s574\qemu.lock`（worktree
> 各有各的 `build/`，所以锁放在仓库外的公共目录；单套件短测可并发，千轮 soak
> 与全量 26 套必须持锁串行）。

## 门禁口径

- 改动内核后，全量 26 套必须仍是 `SUMMARY pass 25 fail 0 skip 1`（`test_ipl`
  因 S519 移除 IPL 空间为 SKIP；新增套件另计）。
- 每项都要有：**针对性用户态用例**（能自己造出并发/边界形态）+ **OOM**
  （`/bin/vmlife oom` 真命中 `failures 0 -> N`）+ **千轮 soak**（17 个
  30–510 秒检查点，TRAP/userfault/wait4_fail/live_pd/tlb_timeout 全 0）。
- 找到 bug 不许靠猜；修的同时不许引入新问题；做不到稳定就如实降级为
  「用例 + 诊断计数 + 已知偏差」，不许放宽判据或改测试掩盖失败。

## 当前状态

| 项 | 子agent / worktree | 阶段 | 最近一条实测证据 | commit | 预计完成 |
|---|---|---|---|---|---|
| **A** `sig_stop` 重复报告停止 | `s_000m1y5JsKb` / `work-s574\a`（`s574a`） | 编码 | 内核「只报告一次」flag 与 `vmlife` 的 `sig_stop` 用例已写（worktree 内 4 个文件有改动）；正在查 userland 构建接线，尚无编译证据 | — | 冷构建 + 用例约 40–60 min |
| **B** 延迟回收队列满降级 | `s_000m1y5Jj2b` / `work-s574\b`（`s574b`） | 编码 | 一次性 `asnodrain` 开关、`as_diag_qfull` 计数与控制台日志在写（7 个文件有改动），未编译 | — | 冷构建 + 受控命中约 40–60 min |
| **C** 第 9 项 空闲位图/双重释放 | `s_000m1y5u0zF` / `work-s574\c`（`s574c`） | 探索与设计 | 尚在源码探索（定位 `page_free()`/空闲链表与位图挂点），worktree 干净 | — | 待定 |
| **D** pagecache 淘汰 + 退出排列 | `s_000m1y5u5Gt` / `work-s574\d`（`s574d`） | 探索与设计 | 尚在源码探索（cache 淘汰路径、父子退出排列的现有用例），worktree 干净 | — | 待定 |
| **E** 线程栈槽越界 + 堆压力 | `s_000m1y5u7xB` / `work-s574\e`（`s574e`） | 探索与设计 | 尚在源码探索（16 个栈槽的 guard 实现、`kmalloc` 压力点），worktree 干净 | — | 待定 |

## 时间线（只追加）

| 时间 | 事件 |
|---|---|
| 2026-12-14 07:36 | 主线全量 26 套回归跑完：`SUMMARY pass 25 fail 0 skip 1`（`build/s574b-regress.log`）。根因修复落地：`/test` 之前只由 `build_sh.ps1 -Target test` 产出，标准顺序漏建，`build_iso.ps1` 静默跳过 `TEST.ELF`，导致 S5/S6/S10.1/S10.2 全卡在 `no image for /test` |
| 2026-12-14 07:41 | 主线 HEAD `f32d43a` 提交并推双远端（`S574 triage: /test was never built - baseline 19/7 -> 25/0/1`），工作区干净 |
| 2026-12-14 07:44 | 从 `f32d43a` 切出 5 个独立 worktree：`work-s574\{a,b,c,d,e}` ↔ 分支 `s574a`–`s574e`；全局 QEMU 锁 `work-s574\qemu.lock` 就绪（含 40 分钟陈旧锁自动清理） |
| 2026-12-14 07:45 | A–E 五个子 agent 同时派出（不再串成队列）；约定：只在各自 worktree 改与提交、不 push、不碰主线，主线 cherry-pick 与门禁由 Organizer 负责 |
| 2026-12-14 07:47 | 快照：A 4 个文件改动、B 7 个文件改动（均在编码，尚无编译）；C/D/E 仍在探索，worktree 干净；无 QEMU 进程，锁空闲。五个 worktree 都还没有 `build/` 产物，即将进入首次冷构建 |

## 集成方式（主线）

1. 每项在自己的分支提交（签名两行固定）。
2. Organizer 按 A→E 顺序 `git cherry-pick` 到 `main`；冲突由 Organizer 人工合并，
   不改写子 agent 的语义。
3. 主线重跑：全量 26 套（`SUMMARY pass 25 …`）+ 千轮 soak（17/17 检查点）
   + 每项的定向用例，全部在最终 ISO 上。
4. 通过后统一更新 `RESUME-TASK.md` 的 `★ S574` 节，再推双远端。
