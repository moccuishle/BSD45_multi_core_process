# SSCLI 2.0 移植到 BSD45（在客机内编译）

目标：把 `shared-source-cli-2.0`（微软 SSCLI/Rotor 2.0）移植到 BSD45。
硬约束：**编译发生在 QEMU 客机内**，不在 Windows 宿主交叉编译；客机工具链是
`rootfs_overlay/usr/bin` 那套 gcc 2.3.3；客机没有 make，用自实现的
`/bin/make`（见 [`guest-c-toolchain.md`](guest-c-toolchain.md)）。

本文件按阶段记录：已完成的阶段给证据，未完成的给方案与判据。

---

## 阶段 A：客机可写盘 + 源码进客机（已完成，S575-A）

### 为什么必须解决"可写盘"

live CD 的 `/` 是 iso9660 只读，`/tmp` 是 tmpfs（掉电即失），客机原本没有任何
持久可写空间。而源码走 ISO 也不行：`mkisofs -iso-level 1` 会把名字全部转小写、
8.3 截断、超过 6 层丢弃，SSCLI 有 8266 个文件、最长文件名 52 字符、最长相对路径
98 字符，进 CD 就被打烂。

做法：宿主侧把源码打成一块 **JLFS（可写 4.4BSD FFS）磁盘镜像**，作为 QEMU
主通道主盘挂给客机；内核启动时探测 ATA 主盘并把 JLFS 挂到 `/mnt`
（`kernel/sys/glue.c` 里的既有逻辑），于是源码在客机里就是 `/mnt/sscli`，
且整块盘可读可写。

```powershell
powershell -NoProfile -File tools\mk_sscli_jlfs.ps1          # -> build\sscli.jlfs (512 MiB)
powershell -NoProfile -File tools\boot_disk.ps1 -Hda build\sscli.jlfs -Keys 'ls /mnt/sscli'
```

### 阶段 A 修掉的三个真问题

1. **单段名字上限 48 字节**（`kernel/fs/vfs.c`、`vfs_cache.c`、`vfs.h`）
   SSCLI 的文件名最长 52 字符（如
   `applicationdirectorymembershipcondition.cs`），旧内核在 `vfs_namei()` 里
   遇到 `n >= sizeof(name)` 直接回 `-ENOENT`，这些文件根本打不开。
   修法：新增 `VFS_NAMELEN 96`，`vfs_namei()`/`vfs_create()`/`vfs_remove()`/
   `vfs_rename()`/`vfs_lookup_parent()` 的每段缓冲统一用它，名字缓存
   `NC_NAMELEN` 改为 `VFS_NAMELEN + 8`（放不下的名字不缓存，安全）。
   整条路径仍受 256 字节 `kstr` 缓冲约束，文件系统侧没有新增限制
   （JLFS/FFS 的 `d_namlen` 是 u16）。

2. **JLFS 位图缓冲把镜像卡在 64 MiB**（`kernel/fs/jlfs/jlfs.c`）
   位图大小是 `64 + ipg/8 + fs_size/4096`，旧的静态数组只有 17,920 字节，
   于是一个 512 MiB 的源码盘在挂载时被 `jlfs: cg too large` 拒绝。
   第一次尝试把它静态改成 512 KiB，**下一次启动就 panic**：
   `panic: device window .. overlaps scratch ..`。
   根因不是猜测出来的——`jlfs.c` 自己的注释就写着内核 `.bss` 决定
   `atdevbase`，而 `glue.c` 的布局护栏在 1 MB 设备窗口顶到
   `KVA_SCRATCH_BASE`（0xFE300000）时立即 panic，余量只有几十 KB；
   这次启动日志里 `VM: virtual_avail fe267000` 正好证明余量约 612 KB，
   512 KB 的静态数组必然顶穿。
   最终修法：位图改为**挂载时从内核堆分配**（`malloc(f_cgsize, M_TEMP,
   M_WAITOK)`），`JLFS_CGMAX`（512 KiB）只作为接受的最大几何（≈2 GiB 镜像）的
   上界，`.bss` 不再增长；`cg_flush()` 增加 `f_cg == 0` 保护。

3. **镜像布局把 inode 表钉在 frag 64**（`hdd/mkjlfs.ps1`）
   CG 块原来必须塞在 `csaddr`(frag 24) 与 inode 表(frag 64) 之间，即
   ≤20,480 字节，于是碎片位图上限 ~18 KB → 镜像上限 ~75 MB。
   修法：`iblkno` 改为"紧跟 CG 块之后"算出（`ceil((csaddr*512 + cgSize)/4096)*8`）。
   64 MiB 老镜像算出来仍是 frag 64，与旧布局逐字节一致（向后兼容）。

### 阶段 A 的证据（客机实测，8 次启动取样）

```
jlfs: mounted bsize 4096 fsize 512 frag 8 ipg 16384
ata: ATA disk 1048576 sectors, JLFS mounted (rw)
/mnt jlfs rw                                  # df 三段：/ iso9660 ro，/tmp tmpfs rw，/mnt jlfs rw
sscli                                         # ls /mnt
bcl classlibnative dacupdatedll debug ...     # ls /mnt/sscli/clr/src
// ==++==                                     # cat 52 字符名文件成功（旧内核此处 ENOENT）
wtest2.sh                                     # cp /mnt/sscli/env.sh /mnt/wtest2.sh 成功后可见
hello from a makefile: 20 + 22 = 42 (argc=1)  # 同一次启动里 /bin/make 仍正常（无回归）
```

回归门禁：全量 26 套 **25 PASSED / 0 FAILED / 1 SKIP**（`test_ipl` 恒 SKIP）。
`tools/test_hdd_install.ps1` 的 phase 2 报 `DISK BOOT FAILED`，用**基线内核**
（`git stash` 掉本轮改动、sha256 `6BAADF0B…`）跑同一脚本得到逐字相同的输出——
它断言的是 `root: FFS on ATA disk`，而安装写出的是 JLFS，属于脚本判据过期，
不是本轮回归。

镜像内容：8266 个文件 / 121,934,980 字节，inode 8,804/16,384，剩余
414,935,932 字节给构建产物。

---

## 阶段 B：客机内构建 PAL（下一步）

`pal/unix` 是 C 源码，是整棵 SSCLI 里唯一能直接用客机 gcc 2.3.3 编译的部分，
也是验证"make + gcc 能处理真实工程规模"的最小闭环。

判据：
- 客机内 `cd /mnt/sscli/pal/unix && /bin/make`（先按客机现实改 makefile）；
- 产出 `librotor_pal.a`，`ar t` 能列出目标文件；
- 全程无宿主参与，日志留在 `build/`。

已知风险：1993 年的 gcc 2.3.3 不支持 C99（`//` 注释、声明与语句混排、
`inline`、`long long`、变长数组），PAL 里 2005 年的代码会撞上；处理办法是
逐条改成 C89，而不是放宽工具链。

## 阶段 C：客机内拿到 C++ 前端（决定 CLR 能否编译）

`clr/` 是 C++，用了 namespace / 异常 / 模板；客机只有 cfront 1.0/1.2/2.0
（前标准 C++，这些全不支持），也没有 `cc1plus`。所以 CLR 本体在此之前的
任何"编译成功"都不可信。

唯一可行路线：**客机内自举 gcc 2.95.3**（SSCLI 官方 FreeBSD 4.x 组合）——
它的 C++ 前端 `cp/*.c` 还是用 C 写的，可以用客机的 gcc 2.3.3 + `/bin/make`
编译出来。需要数小时 QEMU 机时和数百 MB 盘（512 MiB 盘现在有 415 MB 余量，
必要时把 `-Size` 提到 1 GiB，内核已支持）。

## 阶段 D：构建 CLR 与 mscorlib

`clr/src` 的 C++ 编译 + `bcl` 的 C# 用刚编出的 `csc` 自举。多轮，预计 8–12
小时机时，含至少两轮失败重试。

## 明确不做

- 宿主 Windows 交叉编译 C#/CLR 产物再塞进 overlay（违背"客机内编译"这条硬约束）。
- 把 116 MB 源码整树放进 `rootfs_overlay/usr/src`：JLFS 镜像体积固定
  64 MiB（`payload 193728512 + reserve 4194304 exceeds image 67108864`）。
- 客机内的 ISO 打包工具（用户原话"不方便就算了"）：源码走 JLFS 盘，不需要它。