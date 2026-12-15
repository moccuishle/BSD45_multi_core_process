# 项目约定（给 AI 代理 / 新机器恢复时先读）

## RESUME-TASK.md 的写入方式（用户要求，2026-12-16）

- **仅针对 `RESUME-TASK.md` 这一个文件**：用户每次说“写 `RESUME-TASK.md`”或“更新恢复文件”，
  一律指**追加写**（append）——在文件末尾或相应章节后面追加新内容，**不得覆盖写、不得整篇重写**。
- 只有用户明确说“覆盖 / 重写 / 替换全文 / 用某个版本覆盖”时，才允许覆盖该文件。
- 历史教训：2026-12-15 的 `9696bd8` 把 667 行配对标版本整篇重写为 145 行单文件版，
  丢掉了 `TASKDETAILS.md` 的 44 处索引和节点同步机制；以后默认只追加。
- 任务收尾仍按 2026-12-13 的配对机制：完成的 `### Sxxx：标题（YYYY-MM-DD）` 写进
  `RESUME-TASK.md` 后运行 `python sync_task_docs.py` 归档到 `TASKDETAILS.md` 并生成索引节点；
  未完成入口用 `### ★ Sxxx`（不匹配同步规则，留在 RESUME）。
- 本约定同步写在 `RESUME-TASK.md` 顶部的“写作约定”引用块里。

## 其他既有约定

- 每阶段完成：更新 `RESUME-TASK.md`（追加）、提交，并同时推 `origin main` 与
  `alloc main`（两者内容一致）。提交签名使用 `deepseekv4flash` 两行固定签名。
- 构建产物（`bsd45/build/`、`bsd45/out/`、`*.iso`、`*.jlfs`、`*.vmem` 等）不入库。
- 当前唯一活跃任务：SSCLI 2.0 → BSD45 移植（`★ S575`，客机内编译），详见 `RESUME-TASK.md`。
