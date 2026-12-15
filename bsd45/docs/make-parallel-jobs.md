# BSD45 make 并行作业调度（`-j N`）

## 1. 背景与改动范围

客机自带的 `make` 此前只解析 `-j` 参数，实际仍按基线串行方式逐个执行目标。
本次把 `-j N` 改成真正的并行作业调度：同一时刻最多 N 个目标在跑，依赖就绪即
派发；前置失败正确传播；退出码与报错格式保持现状。

**改动文件**

- 源码：`rootfs_overlay/usr/make/make.c`（打包后客机内路径 `/usr/src/make/make.c`，
  纯 C89、纯 ASCII）。
- 文档：`rootfs_overlay/usr/make/README.md`；本报告 `docs/make-parallel-jobs.md`。
- 测试夹具：`rootfs_overlay/usr/src/make/test/`（`hello.c`、`util.c`、`makefile`、
  `oo.mk`）。

**未触碰**：`userland/src/bin/sh/**`、`libc/**`；未执行 git commit/push。

## 2. 设计

### 2.1 两阶段执行

调度分成两个清晰的阶段：

1. **图构建 `build_graph()`**：同步递归遍历依赖树，此阶段不执行任何命令。每个目标
   建立一个 `Job` 节点；共享依赖只建一次，被多个父节点引用；循环依赖按基线行为
   丢弃并打印告警。
2. **调度器 `scheduler()`**：在已经建好的 DAG 上做状态机调度，就绪即派发，并发
   上限为 `opt_jobs`。

### 2.2 Job 结构与状态机

每个 `Job` 记录：目标名、规则（`Rule *`，空规则表示文件已存在、无需处理）、模式
规则 stem、普通依赖名、order-only 依赖名、指向前置依赖 Job 的边、文件存在性、
mtime、当前状态、子进程 pid、退出码。

状态枚举：

| 状态 | 含义 |
| --- | --- |
| `J_PENDING` | 已创建，前置依赖尚未全部结束 |
| `J_RUNNING` | 已 fork recipe 子进程，仍在运行 |
| `J_DONE` | 成功结束（或无需处理） |
| `J_FAILED` | recipe 非忽略地失败 |
| `J_SKIPPED` | 某个前置依赖失败/被跳过，本目标不得执行 recipe |

`job_ready()` 判定一个 PENDING 作业：

- 任一前置依赖 `FAILED`/`SKIPPED` → 返回 `-1`（被阻塞）；
- 前置依赖未全部 `DONE` → 返回 `0`（等待）；
- 全部前置 `DONE` → 返回 `1`（就绪）。

### 2.3 派发与回收循环

调度器外层循环每轮扫描全部 PENDING 作业：

- 被阻塞（`-1`）的作业标记 `J_SKIPPED`，本轮推进；
- 无源规则的已存在文件作业直接标记 `J_DONE`；
- 规则存在但无需重建（`job_needs()` 比较目标与依赖 mtime，`.PHONY`/`-B` 视为
  需要重建）→ 标记 `J_DONE`；
- `-n` 干跑：在父进程内回显命令，不 fork 子进程；
- 否则在并发未满（`running < opt_jobs`）时 `fork()` 派发，子进程内跑
  `run_recipe_job()`。

内层循环用 `wait4(-1, &status, 0, NULL)` 回收一个已结束的子进程：

- `WIFEXITED` 且退出码 0 → `J_DONE`；
- 否则 → `J_FAILED`，记录退出码；被信号杀死时记 `128 + WTERMSIG`。

外层用 `progressed` 标志跟踪本轮是否有状态推进：只有在本轮无任何推进、且没有
在跑作业时才退出。这样可以避免"无源 recipe 的源文件"被标记 DONE 后，第一轮因
`running == 0` 直接跳出、导致后续依赖它们的目标永远不被解锁（早期版本曾因此
误报 `Nothing to be done`）。

### 2.4 失败策略

- **不加 `-k`**：任一非忽略失败即置 `g_abort`，调度器停止派发新作业；已经在跑的
  子进程继续由 `wait4` 收尾回收，不留僵尸；依赖失败或被跳过的后续作业标记
  `J_SKIPPED`，不执行其 recipe。
- **加 `-k`**：不置 `g_abort`，其它独立分支继续构建；失败作业仍计入 `g_errs`。
- **退出码**：`g_errs` 非 0 时 `make_exit(2)`；成功返回 0。
- **报错格式**：保留基线的 `make: *** [target] Error n` 文案；`-i`/命令前导 `-`
  忽略错误的原有语义不变。

### 2.5 recipe 内串行与自动变量

- 并行粒度是**目标**，不是 recipe 内的单行命令。一个目标的 recipe 仍逐行串行，
  一行出错即停。
- 每个作业在 fork 出的子进程内执行 `run_recipe_job()`；自动变量
  `$@ $< $^ $? $*` 在子进程内私有，不同作业之间互不串扰。
- 增量判定在图构建完成、派发之前做（`job_needs()` 读取目标与依赖 mtime），与基线
  一致；"依赖可能刚生成文件"的场景保留。

### 2.6 客机 libc 约束遵守

- 不使用 `popen`/`system`（客机 libc 子集没有这两个函数）；沿用
  `fork()` + `execve("/bin/sh","-c",…)` + `wait4`。
- 不使用 `exit()`：客机 `libc.a` 中 `lc_exit.o` 引用 `__atexit`、
  `lc_atexit.o` 定义 `___atexit`，符号命名分裂，拉进 `exit()` 会链接失败。
  退出统一走 `fflush(stdout)` + `fflush(stderr)` + `_exit(code)`。

## 3. `-j` 语义与默认值

| 写法 | 行为 |
| --- | --- |
| 不给 `-j` | 串行，`opt_jobs = 1`；行为与输出顺序和基线一致 |
| `-j 1` | 等同串行 |
| `-j N` | 同时最多 N 个目标的 recipe 运行；N 钳制到 `[1, 64]` |
| 裸 `-j`（不带数字） | 不限数量，内部上限 `MAXJOBS = 64` |

解析同时兼容 `-jN` 与 `-j N` 两种写法；`N <= 0` 或越界时按上限处理。

## 4. 验证记录

**环境**：4.4BSD-Lite2/i386 单 CPU QEMU（`smp: 1 CPU`），live ISO 的 `/` 只读，
产物写 `/tmp`；客机自带 gcc 2.3.3、`/usr/include`、`/usr/lib/libc.a`。

**构建**：

- `tools/build_make.ps1`：交叉编译 `make.c`，链接 119 个 libc 对象，安装到
  `rootfs_overlay/bin/make`。
- `build_iso.ps1 -KernelLba 70000`：复用现有内核 ELF 重新打包 ISO。本仓库 ISO 负载
  已超过默认内核 LBA 65536 扇区，追加内核使用 LBA 70000（偏移 143,360,000 字节），
  打包后校验 LBA 处 ELF 魔数 `7F 45 4C 46`。

### 4.1 自测工程 `-j4`：并发编译、链接成功

存档日志：`build/par-j4-selftest.log`。

两条对象编译的命令回显连续出现，串口日志中两个 gcc/cpp/cc1/as 进程交错存活，
两个 `.o` 都完成后才派发链接：

```
/usr/bin/gcc -O -c /usr/src/make/test/hello.c -o /tmp/t-hello.o
/usr/bin/gcc -O -c /usr/src/make/test/util.c -o /tmp/t-util.o
... 两个编译链交错（cpp → cc1 → as）...
/usr/bin/gcc /tmp/t-hello.o /tmp/t-util.o -o /tmp/t-app
link: /tmp/t-app from 2 object(s)
```

### 4.2 自测工程 `-j1`：串行顺序与基线一致

存档日志：`build/par-j1-selftest.log`。

`hello.o` 的完整编译链（cpp → cc1 → as）结束后，才开始编译 `util.o`；顺序严格为
`hello.o → util.o → link`，与基线串行路径一致：

```
/usr/bin/gcc -O -c /usr/src/make/test/hello.c -o /tmp/t-hello.o
... hello.o 链完成 ...
/usr/bin/gcc -O -c /usr/src/make/test/util.c -o /tmp/t-util.o
... util.o 链完成 ...
/usr/bin/gcc /tmp/t-hello.o /tmp/t-util.o -o /tmp/t-app
link: /tmp/t-app from 2 object(s)
```

### 4.3 失败传播

夹具 `fail.mk`：`bad` 跑 `false`，`ok` 依赖 `bad`。实测：

```
false
make: *** [bad] Error 1
...
ls: /tmp/fail-ok: No such file or directory
```

- `bad` 失败后，依赖它的 `ok` 未执行（`/tmp/fail-ok` 不存在），`all` 被阻塞；
- 退出码非 0（`g_errs` → `make_exit(2)`）；
- 报错行格式 `make: *** [bad] Error 1` 与基线一致。

### 4.4 `-k`：独立分支继续

夹具 `k.mk`：`all` 同时依赖 `ok` 和 `bad`。加 `-k` 运行时，`bad` 报错，独立的
`ok` 分支仍执行，`/tmp/k-ok` 被写出：

```
echo ok > /tmp/k-ok
false
make: *** [bad] Error 1
...
ls: /tmp/k-ok
/tmp/k-ok
```

### 4.5 `-n` 干跑不 fork

`make -n -f /usr/src/make/test/makefile` 只回显三条命令，日志中没有
`/usr/bin/gcc`、`/usr/bin/cc1`、`/usr/bin/as`、`/usr/bin/ld` 子进程：

```
/usr/bin/gcc -O -c /usr/src/make/test/hello.c -o /tmp/t-hello.o
/usr/bin/gcc -O -c /usr/src/make/test/util.c -o /tmp/t-util.o
/usr/bin/gcc /tmp/t-hello.o /tmp/t-util.o -o /tmp/t-app
```

### 4.6 order-only 依赖

夹具 `oo.mk`：`all: b | c`。`c` 是 `all` 的顺序依赖（order-only），`b` 与 `c`
可并行，`all` 等两者完成后再结束；顺序依赖同样被纳入前置边判定，不被调度器
跳过。

### 4.7 无僵尸进程

存档日志中每个 fork 出的 sh/sleep/gcc 子进程都有对应的 `proc_exit` 回收记录；
调度器通过 `wait4` 回收全部子进程，进程异常退出/信号打断路径上不挂死。

## 5. 已知限制

- **单 CPU 收益有限**：客机是单 CPU，并行收益来自阻塞重叠（sleep、IO 等待），
  CPU-bound 的编译不会线性提速；本报告不以编译墙钟作为并行提速证据。
- **并行粒度为目标**：recipe 内部命令仍逐行串行，不做单行命令级并行调度。
- **不做 recipe 间 I/O 冲突分析**：不同 recipe 写同一文件的冲突不做额外序列化。
- **并发上限 64**；图规模受现有 `MAXDEPTH`/`MAXDEPS`/`MAXGOALS` 约束。
- 本次只实现调度行为，未引入新的 make 语法；错误诊断文案与基线保持一致。

## 6. 产物与存档

| 路径 | 说明 |
| --- | --- |
| `rootfs_overlay/usr/make/make.c` | 并行调度器实现 |
| `rootfs_overlay/usr/make/README.md` | `-j` 语义与并行语义小节 |
| `rootfs_overlay/usr/src/make/test/` | 自测与顺序依赖夹具 |
| `build/par-j4-selftest.log` | `-j4` 自测串口存档（剥离调试输出后的干净版本） |
| `build/par-j1-selftest.log` | `-j1` 自测串口存档（串行基线对照） |
| `build/make-baseline.elf` | 改动前旧 make 二进制备份（只读存档） |
| `out/BSD45-ELF-x86.iso` | 打包产物，内核位于 LBA 70000 |
