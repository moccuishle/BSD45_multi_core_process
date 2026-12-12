# 客户机内编译 BSD45 内核（脚本与流程）

> 目标：在 QEMU 里跑的 BSD45 客机中，用客机自带的 1993 年工具链
> （gcc 2.3.3 + gas 1.38 + ld 1.38）编出 BSD45 内核，并让这个内核**真的能启动**。
> Windows(PowerShell) 与 Ubuntu(bash) 两条链路一一对应，脚本全部入库。

---

## 1. 脚本清单

| 文件 | 跑在哪 | 作用 |
|---|---|---|
| `bsd45/tools/mk_ksrc_jlfs.ps1` / `.sh` | 宿主 | 把 `kernel/` 打成一个 JLFS 源码盘（镜像内 `/usr/src/sys`），`-Extra` 可捎带客机构建脚本 |
| `bsd45/build_kernel_guest.sh` | **客机** | `/bin/sh` 脚本；按 `build_kernel.*` 的对象清单编译并链接，产物写 `/mnt/build/bsd45.elf` |
| `bsd45/tools/run_qemu_test.ps1` / `.sh` | 宿主 | 启动 QEMU；`-Disk` 挂 ATA 盘（JLFS），`-Keys` 逐条敲客机控制台命令，`-WaitFor` 等输出 |
| `bsd45/hdd/jlfs_extract.py` | 宿主 | 从 JLFS 镜像里取出一个文件（把客机编出的内核取回来） |
| `bsd45/build_iso.ps1 -Kernel` / `bsd45/build_iso.sh <kernel>` | 宿主 | 把内核打到 ISO 的 LBA 65536，生成可启动镜像 |
| `bsd45/hdd/mkjlfs.ps1` / `.sh` / `.py` | 宿主 | 被 `mk_ksrc_jlfs` 调用的 JLFS 生成器 |

---

## 2. 流程（五步）

以 Windows 为例；括号内是 Ubuntu 上的等价命令。所有命令都在 `bsd45/` 目录下执行。

### 第 1 步：宿主打包源码盘

```powershell
powershell -NoProfile -File tools\mk_ksrc_jlfs.ps1 `
    -Out build\ksrc.jlfs `
    -Extra "/usr/src/build_kernel_guest.sh=build_kernel_guest.sh"
```

```bash
bash tools/mk_ksrc_jlfs.sh -Out build/ksrc.jlfs \
    -Extra /usr/src/build_kernel_guest.sh=build_kernel_guest.sh
```

默认 64 MiB / ipg 2048；`kernel/` 映射到镜像内 `/usr/src/sys`，客机构建脚本
`build_kernel_guest.sh` 不在 `kernel/` 下，所以要靠 `-Extra` 捎进去。

### 第 2 步：宿主启动客机（源码盘 + ISO）

```powershell
powershell -NoProfile -File tools\run_qemu_test.ps1 -Disk build\ksrc.jlfs `
    -Keys "shell","PATH=/bin:/usr/bin; export PATH","ls /mnt/usr/src/sys","exit 0"
```

```bash
bash tools/run_qemu_test.sh -Disk build/ksrc.jlfs \
    -Keys "shell|PATH=/bin:/usr/bin; export PATH|ls /mnt/usr/src/sys|exit 0" \
    -TimeoutSec 120 -BootTimeoutSec 180
```

`-Disk` 把 JLFS 挂成 ide0 主盘，内核启动后把它 graft 到 `/mnt`（重启后内容还在）。

### 第 3 步：客机内编译 + 链接

```powershell
powershell -NoProfile -File tools\run_qemu_test.ps1 -Disk build\ksrc.jlfs `
    -Keys "shell","PATH=/bin:/usr/bin; export PATH","sh /mnt/usr/src/build_kernel_guest.sh" `
    -WaitFor "BUILD DONE" -TimeoutSec 2400 -BootTimeoutSec 180
```

```bash
bash tools/run_qemu_test.sh -Disk build/ksrc.jlfs \
    -Keys "shell|PATH=/bin:/usr/bin; export PATH|sh /mnt/usr/src/build_kernel_guest.sh" \
    -WaitFor "BUILD DONE" -TimeoutSec 2400 -BootTimeoutSec 180
```

输出是每个文件一行 `ok <路径>` 或 `FAIL <路径> rc=N`，最后 `LINKING` /
`LINK-RC=…` / `BUILD DONE`。单文件重编（只编不链接）：

```sh
OBJ=/mnt/build/obj only=vfs.c sh /mnt/usr/src/build_kernel_guest.sh
```

### 第 4 步：宿主把内核取回来

客机的 `/mnt` 就是镜像根，所以 `/mnt/build/bsd45.elf` 在镜像里是 `/build/bsd45.elf`：

```powershell
python hdd\jlfs_extract.py build\ksrc.jlfs /build/bsd45.elf out\kernel-guest.elf
```

```bash
python3 hdd/jlfs_extract.py build/ksrc.jlfs /build/bsd45.elf out/kernel-guest.elf
```

### 第 5 步：宿主打成 ISO 并启动验证

```powershell
powershell -NoProfile -File build_iso.ps1 -Kernel out\kernel-guest.elf
powershell -NoProfile -File tools\run_qemu_test.ps1 -Keys "usermode","ls /mnt"
```

```bash
bash build_iso.sh out/kernel-guest.elf
bash tools/run_qemu_test.sh -Keys "shell|ls /mnt|exit 0"
```

串口上应看到 `4.5BSD-Lite2 ELF kernel` → `BSD/386 monitor` → `init: starting /bin/sh`。

---

## 3. 为什么源码走 JLFS 而不是 ISO

`build_iso.*` 用 `mkisofs -iso-level 1` 出盘：名字截到 8.3、层级也有上限。内核树
1128 个文件里 143 个基名超过 8 字符，`/usr/src/sys` 再加 5 层直接超深。所以源码放在
**可写的 ATA 盘（JLFS）** 上，客机挂到 `/mnt`，编译产物也落在同一块盘上，重启不丢。

---

## 4. 客机工具链的约束（都是实测踩出来的）

- gcc 2.3.3 的选项表很小（`toplev.c f_options`、`config/i386.h TARGET_SWITCHES`），
  不认识的 `-f/-m` 是**硬错误** `cc1: Invalid option`，不是警告。所以
  `build_kernel_guest.sh` 只传它认识的开关，缺的能力用 `kernel/include/sys/cdefs.h`
  里的源码级 shim 补。
- gcc 2.3.3 在 `STANDARD_EXEC_PREFIX` 找 `cc1/as/ld`，脚本里
  `GCC_EXEC_PREFIX=/usr/bin/`；`TMPDIR` 指到磁盘，别落在 64 KB/node 的 tmpfs 上。
- 没有 `-ffunction-sections/-fdata-sections`，Lite2 残留代码（引用本移植没实现的
  `cdevsw`、`kmem_alloc` 等）只能让 `ld -noinhibit-exec` 照样写出来，所以
  **`LINK-RC=1` 是预期值**，不是失败。
- 链接顺序必须跟 `build_kernel.*` 的清单一致（`locore.o` 在最前），不能拿
  `obj/*.o` 的字母序。
- 慢盘：`kernel/driver/pc/ata.c` 的轮询上限已放宽到 `ATA_POLLS=4000000`，超时走
  `ata_recover()`，否则「虚拟机里的虚拟机」一次慢写就把整块盘弄死（S567）。
- 客机里 ISO 的 8.3 名只以小写可见（`ls /bin` 显示 `yacc.elf`），`/bin/YACC.ELF`
  查不到，这是 `kernel/fs/isofs.c` 的既有行为。

---

## 5. 已验证的数字（2026-12-13）

- `mk_ksrc_jlfs.sh`：1129 个文件（1128 个内核源 + 客机构建脚本）、7,275,415 字节、
  1246/2048 inode。
- 客机内编译：**73 ok / 0 FAIL**，`LINK-RC=1`，产物 `/mnt/build/bsd45.elf`
  237,044 字节。
- 取回后打 ISO 启动：`4.5BSD-Lite2 ELF kernel` → `BSD/386 monitor` →
  `init: starting /bin/sh`，`usermode` / `shell` / `ls /mnt` 均正常。
- `hdd/jlfs_extract.py` 取回的文件与宿主原文件逐字节相同（用它自测
  `/usr/src/build_kernel_guest.sh`：SHA256 一致）。

---

## 6. 相关记录

过程、每个 bug 的现场与修法都在仓库根的 `RESUME-TASK.md`：
S558（客机构建脚本 + 源码盘）、S561（脚本能力：test/[ 内建、mkdir -p、rm -f）、
S562（execve 透传环境）、S563（73/73 编译通过）、S564（ld 链接跑通）、
S565（客机产出的内核可启动）、S566（客机内 mkfs.jlfs）、S567（Ubuntu/bash 链路）。
