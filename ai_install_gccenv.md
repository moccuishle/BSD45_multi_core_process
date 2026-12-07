# Windows 开发环境安装指南（MSYS2 + gcc + qemu）

> 来源：2026-11-13 在本机的实战记录。新机器装环境时，按本文顺序执行即可，文末附踩坑记录。

## 环境清单

| 组件 | 版本参考 | 路径 | 仓库 |
|------|---------|------|------|
| MSYS2 | 最新版 | `C:\msys64` | — |
| GCC | 16.x | `C:\msys64\ucrt64\bin\gcc.exe` | ucrt64 |
| QEMU | 11.x | `C:\msys64\ucrt64\bin\qemu-system-x86_64.exe` | ucrt64 |
| binutils（objcopy/ld/ar/as/nm/objdump 等） | 2.47 | 随 gcc 自动作为依赖安装 | ucrt64 |
| bison | 3.8.2 | `C:\msys64\usr\bin\bison.exe` | msys |
| flex | 2.6.4 | `C:\msys64\usr\bin\flex.exe` | msys |
| xorriso | 1.5.8 | `C:\msys64\usr\bin\xorriso.exe` | msys |

## 一键复现步骤

### 1. 下载并安装 MSYS2（静默安装）

```bash
# 下载（约 81MB，国内推荐 TUNA）
curl -L -o "$USERPROFILE/Downloads/msys2-x86_64-latest.exe" \
  https://mirrors.tuna.tsinghua.edu.cn/msys2/distrib/msys2-x86_64-latest.exe

# 静默安装到 C:\msys64
"$USERPROFILE/Downloads/msys2-x86_64-latest.exe" install --root C:/msys64 --confirm-command
```

⚠️ 安装器可能会在最后初始化阶段卡住或被中断，**先验证**再继续：

```bash
# 验证核心文件存在
ls C:/msys64/usr/bin/pacman.exe C:/msys64/usr/bin/bash.exe
```

文件在就算安装成功，初始化问题后面有绕过办法。

### 2. 配置镜像源（清华 TUNA，实测完整可靠）

编辑 `C:\msys64\etc\pacman.d\mirrorlist.mingw`：

```
Server = https://mirrors.tuna.tsinghua.edu.cn/msys2/mingw/ucrt64/
```

编辑 `C:\msys64\etc\pacman.d\mirrorlist.msys`：

```
Server = https://mirrors.tuna.tsinghua.edu.cn/msys2/msys/x86_64/
```

### 3. 绕过签名校验（关键！）

编辑 `C:\msys64\etc\pacman.conf`，找到 `SigLevel`，改为：

```
#SigLevel    = Required
SigLevel    = Never
```

同时把用不到的仓库注释掉，只保留（本环境实测可行）：

```
[ucrt64]
Include = /etc/pacman.d/mirrorlist.mingw

[msys]
Include = /etc/pacman.d/mirrorlist.msys
```

### 4. 同步数据库并安装 gcc + qemu

```bash
C:/msys64/usr/bin/pacman.exe -Sy
C:/msys64/usr/bin/pacman.exe -S --noconfirm --needed \
  mingw-w64-ucrt-x86_64-gcc \
  mingw-w64-ucrt-x86_64-qemu
```

约 2~3 分钟（含依赖共数百 MB）。binutils（objcopy、ld 等）会自动装上，无需单独装。

### 5. 验证

```bash
C:/msys64/ucrt64/bin/gcc.exe --version
C:/msys64/ucrt64/bin/qemu-system-x86_64.exe --version
C:/msys64/ucrt64/bin/objcopy.exe --version
C:/msys64/ucrt64/bin/ld.exe --version
```

### 6. 最终任务：一次性安装 gcc / qemu / flex / bison / xorriso

前面第 4 步只装了 gcc + qemu。要一次装齐全部五个工具，用下面这条命令（gcc/qemu 是 ucrt64 包，bison/flex/xorriso 是 msys 包，pacman 可一次混合安装）：

```bash
C:/msys64/usr/bin/pacman.exe -S --noconfirm --needed \
  mingw-w64-ucrt-x86_64-gcc \
  mingw-w64-ucrt-x86_64-qemu \
  bison flex xorriso
```

- `--needed` 保证已装且是最新版的包会跳过，重复执行安全（幂等）
- binutils（objcopy/ld/ar/as/nm/objdump）随 gcc 自动装上，无需单独装；m4 随 bison 自动装上
- bison / flex / xorriso 是 **msys 版**，可执行文件在 `C:\msys64\usr\bin\`，不在 `ucrt64\bin`（见坑 5）

验证五个工具（前四个在 ucrt64\bin，后三个在 usr\bin）：

```bash
C:/msys64/ucrt64/bin/gcc.exe --version
C:/msys64/ucrt64/bin/qemu-system-x86_64.exe --version
C:/msys64/usr/bin/bison.exe --version
C:/msys64/usr/bin/flex.exe --version
C:/msys64/usr/bin/xorriso.exe --version
```

本机实测结果（2026-11-19，均已安装）：gcc 16.2.0、qemu 11.1.3、binutils 2.47、bison 3.8.2、flex 2.6.4、xorriso 1.5.8.pl02。

## 日常使用

- 打开 `C:\msys64\ucrt64.exe` 终端直接用 `gcc` / `qemu-system-x86_64` / `objcopy`
- 或把 `C:\msys64\ucrt64\bin` 加入系统 PATH，任意终端可用
- 装其它工具：`pacman -S --noconfirm mingw-w64-ucrt-x86_64-<包名>`（如 gdb、make、ninja）

### 7. 可选：安装 mingw32（i686）工具链

BSD45 内核需要 32 位工具链。默认装的 ucrt64 是 x86_64（gcc 靠 `-m32` 兼容），若要一套**原生 i686** 的 gcc/binutils，装 `mingw-w64-i686-gcc`（含 binutils 2.47，装在 `C:\msys64\mingw32\bin`）。MSYS2 的构建脚本 `tools-find.ps1` 会按 `mingw32 → ucrt64 → mingw64` 顺序找 gcc，装好后会自动优先用它。

⚠️ **装这个包默认会失败**（`target not found` 或同步时报 404），因为 `pacman.conf` 里 `[mingw32]` 仓库默认是**注释掉**的，且现有的 `mirrorlist.mingw` 里只有 ucrt64 的 URL。按下面三步配好源再装：

```bash
# 1) 给 mingw32 建独立的镜像清单。TUNA 的 i686 路径实测 404，
#    因此官方源放第一优先，TUNA 仅作备选。
cat > C:/msys64/etc/pacman.d/mirrorlist.mingw32 <<'EOF'
Server = https://repo.msys2.org/mingw/i686/
Server = https://mirrors.tuna.tsinghua.edu.cn/msys2/mingw/i686/
EOF

# 2) 编辑 C:\msys64\etc\pacman.conf，把这两行的注释去掉/改成：
#    [mingw32]
#    Include = /etc/pacman.d/mirrorlist.mingw32

# 3) 强制刷新数据库并安装
C:/msys64/usr/bin/pacman.exe -Syy
C:/msys64/usr/bin/pacman.exe -S --noconfirm --needed mingw-w64-i686-gcc
```

验证：

```bash
C:/msys64/mingw32/bin/gcc.exe --version
C:/msys64/mingw32/bin/objcopy.exe --version   # GNU Binutils 2.47
```

> **重要结论（避坑）**：装了 i686 工具链后，BSD45 内核仍是 ~572 KB（`.bss` 仍只有 9 KB），与用 ucrt64 编译的结果一样。根因不是 CPU 位数，而是 **MinGW 的 PE target 与 Linux ELF target 对 `static buf[N]` 这类数组的段处理不同**——MinGW（无论 i686 还是 x86_64）都把大数组放进 `.data`（占磁盘），Linux ELF 工具链放进 `.bss`（不占磁盘）。所以**靠换 mingw32 解决不了"PE 内核过大导致虚拟机里 install 卡住"的问题**；要产出自举可用的内核 ISO，得用 Linux ELF 交叉工具链（Ubuntu 上 `i686-w64-mingw32-*` + `objcopy -O elf32-i386` 已实测可生成 123 KB 的精简内核）。 mingw32 工具链只是备着，日常 ucrt64 够用。

---

## 踩坑记录（新机器遇到同样问题时直接对号入座）

> 环境安装类问题在本文；**内核尺寸异常、install 报 FAILED 这类构建期问题**已移到 `hole_trap.md`（原坑 10、坑 11）。

### 坑 1：pacman 报 "Public keyring not found" 后卡住
- **原因**：安装器最后一步 bash 初始化被中断，`pacman-key --init` 没跑过
- **对策**：不要尝试修 keyring，直接按上面第 3 步设 `SigLevel = Never` 绕过

### 坑 2：pacman-key --init 死循环刷 "removing stale lockfile"
- **原因**：gpg 在本机环境生成主密钥会卡死（bash -lc、msys2.exe 两种方式都复现）
- **对策**：同上，`SigLevel = Never`。这是选择绕过的根本原因，**不要再浪费时间试 pacman-key**

### 坑 3：南大镜像（mirror.nju.edu.cn/msys2）大量 404
- **现象**：.db 和部分包文件 404；它家 mingw 仓库还不支持 `$arch` 变量（要用固定路径）
- **对策**：直接用 TUNA 镜像（实测完整）。备选：官方 `repo.msys2.org` 也验证过可用；中科大 403 不可用
- **排查手法**：用 curl 直接探测具体包文件 URL（返回 200 才算有），不要信镜像名气

### 坑 4：长任务用 shell `&` 放后台会随命令结束被杀
- **对策**：用持久后台任务机制跑 pacman，输出保留下来便于检查

### 坑 5：bison / flex 装完在 `ucrt64\bin` 里找不到
- **现象**：`C:\msys64\ucrt64\bin\bison.exe`、`flex.exe` 不存在，`pacman -S mingw-w64-ucrt-x86_64-bison ...` 报找不到包
- **原因**：官方仓库根本没有 bison / flex 的 ucrt64 变体（ucrt64 下只有 `flexdll`，那是另一个东西），bison / flex 只提供 msys 版
- **对策**：直接装 msys 版 `pacman -S --noconfirm --needed bison flex`，可执行文件在 `C:\msys64\usr\bin\`（bison 3.8.2、flex 2.6.4，m4 作为依赖自动装）。在 `C:\msys64\ucrt64.exe` 终端里 `/usr/bin` 已在 PATH 中，可直接调用；不要在 `ucrt64\bin` 里白找

### 坑 6：普通 PowerShell/cmd 里直接调 gcc.exe 编译静默失败
- **现象**：`gcc.exe --version` 正常，但真编译 hello.c 时退出码 1、无任何输出，像是 gcc 坏了
- **原因**：`cc1.exe` 找不到依赖 DLL（`libgmp-10.dll`、`libisl-23.dll`、`libmpc-3.dll`、`libmpfr-6.dll`、`libz-1.dll` 等，文件都齐全，只是不在 DLL 搜索路径）；`--version` 不走 cc1，所以不受影响，极具迷惑性
- **对策**：日常直接用 `C:\msys64\ucrt64.exe` 终端操作（PATH 已配好，最省事）；若必须在普通终端调 gcc，先 `$env:PATH = 'C:\msys64\ucrt64\bin;' + $env:PATH` 把该目录加到 PATH 最前面再编译

> **补充（2026-11-19 实测，另一条独立原因，症状一样）**：`gcc -c` 静默失败也可能是**汇编器 `as.exe` 起不来**，而不是 `cc1`。
> `as.exe` 依赖 `zlib1.dll`，本机 `C:\Windows\SysWOW64\zlib1.dll`（65,840 字节，某个软件装进去的旧版）会被优先加载，
> `as` 以 `0xC0000139`（ENTRYPOINT_NOT_FOUND）或 `0xC0000135`（DLL 找不到）秒退，`gcc` 只返回 1、不打印任何东西。
>
> - **关键判别**：`gcc -E`、`gcc -S` 都成功，只有 `gcc -c` 失败 ⇒ 问题在 `as`，不在 `cc1`（`-E/-S` 只调 cc1）。
>   直接跑 `as --version` 有输出、`gcc -v -c` 打印完 as 命令行就没了，也是这个特征。
> - **对策**：给 gcc 加 `-B C:\msys64\mingw32\bin`，让汇编器落在自带 DLL 的目录里。
>   `build_kernel.ps1` / `build_iso.ps1` 本来就全程 `-B $ccb`，所以**脚本能编、手敲命令不能编**。
> - **注意**：这种情况把 `mingw32\bin` 加到 PATH **没用**——Windows 先搜系统目录，SysWOW64 里的旧 `zlib1.dll` 会先命中。

### 坑 7：PowerShell 5.1 跑 build_all.ps1 在 genassym 步骤崩溃
- **现象**：构建到 genassym 时 `Start-Process` 抛 `ArgumentException: 字典中已存在键 http_proxy / HTTP_PROXY`，随后 `genassym run failed`，`BUILD_ALL_EXIT=1`
- **原因**：PowerShell 5.1 的 `Start-Process` 会把进程环境当字典传递，环境里同时存在仅大小写不同的 `http_proxy` 与 `HTTP_PROXY`（以及 `https_proxy`/`HTTPS_PROXY`）时会因重复键报错。这与项目代码无关，是 Windows 环境的通病
- **对策**：运行构建前先删掉小写那组，再用 `powershell` 启动脚本（子进程继承干净环境）：

```powershell
foreach ($n in @('http_proxy','https_proxy','no_proxy')) { Remove-Item "env:$n" -ErrorAction SilentlyContinue }
& powershell -NoProfile -ExecutionPolicy Bypass -File ".\build_all.ps1"
```

- 实测这样处理后 `build_all.ps1` 全链路通过，产出 `out\BSD45-ELF-x86.iso`（xorriso 打包）。ld 的 `section below image base` 是 PE 链接的无害警告，可忽略

### 坑 8：装 i686 工具链报 `target not found: mingw-w64-i686-gcc`
- **现象**：直接 `pacman -S mingw-w64-i686-gcc` 报 target not found；`-Ssq` 搜不到包；`-Sy` 同步时只下载 ucrt64/msys，没有 mingw32
- **原因**：`C:\msys64\etc\pacman.conf` 里 `[mingw32]` 段整段被注释（`#` 开头），且共享的 `mirrorlist.mingw` 里只有 ucrt64 一行 URL，没有 i686 源。本机当初配环境只启用了 ucrt64 + msys 两个仓库
- **对策**：见上面「7. 安装 mingw32」的三步——建独立 `mirrorlist.mingw32`、在 pacman.conf 取消 `[mingw32]` 注释并指过去、`-Syy` 强制刷新后再装。**注意改完要 `-Syy`（两个 y）**，只 `-Sy` 不会重新拉数据库

### 坑 9：TUNA 的 i686 镜像路径 404
- **现象**：给 `mirrorlist.mingw32` 只写 `https://mirrors.tuna.tsinghua.edu.cn/msys2/mingw/i686/` 后，`-Syy` 报 `failed retrieving file 'mingw32.db' ... 404`
- **原因**：TUNA 该路径下没有 i686 仓库（本文档第 2 步配的 TUNA 只覆盖 ucrt64 和 msys）
- **对策**：改用官方 `https://repo.msys2.org/mingw/i686/` 作第一源（实测可下载安装成功），TUNA 留作备选。不要因为前面 TUNA 对 ucrt64 好用就默认它对 i686 也好使——**每个仓库路径要单独验**

## 排查卡住命令的通用流程

1. **输出落盘**：`命令 > log 2>&1 &`，然后 `tail` 看它在等什么
2. **限时换路**：一个方法卡超过 1 分钟就换（先想"能不能绕过"，再想"怎么修"）
3. **直接验证**：curl 探文件、`--debug` 看实际 URL、`pacman -Q` 查已装包
4. **横向对比**：一个源坏了同时测多个备选，选实测能用的

---

## 2026-11-21 新机实测补充：mingw32 下载的坑

> 首次在新机器（全新安装 MSYS2）上执行第 7 步时踩到的新坑，上面坑 8/9 的记录是"当时装成功后的复盘"，但本次实战发现官方源在国内的连接表现与文档描述有出入，补充如下。

### 坑 10：官方源 i686 包 302 跳转 + 极慢，pacman 长时间"无输出"像卡死
- **现象**：按坑 9 配好 `mirrorlist.mingw32`（官方源第一）后 `-Syy` 正常，`-S --noconfirm --needed mingw-w64-i686-gcc` 也能解析出 19 个包 / 71.43 MiB，但进入 `:: Retrieving packages...` 后**十几分钟没有任何新行输出**，看起来像卡死。
- **原因**：`repo.msys2.org/mingw/i686/` 对包文件的请求返回 **302 跳转到境外 CDN**，国内直连速度只有几 KB/s ~ 三十几 KB/s。数据库 `.db` 能下（302 前的小文件），但到几十 MB 的 gcc 包就慢到触发 pacman 的 `Operation too slow. Less than 1 bytes/sec` 而失败。这与坑 9 "官方源实测可下载安装成功"并不矛盾——能成功，但在国内可能非常慢甚至反复失败。
- **判别（别急着杀进程）**：看 `C:\msys64\var\cache\pacman\pkg\*.part` 文件大小是否在增长：
  ```bash
  ls -l --time-style=+%H:%M:%S /c/msys64/var/cache/pacman/pkg/*i686*.part
  sleep 3
  ls -l --time-style=+%H:%M:%S /c/msys64/var/cache/pacman/pkg/*i686*.part
  ```
  只要 `.part` 在变大，说明**没卡死，只是在慢速下载**；若大小不变且随后报 `stream reset by server` / `too slow`，就是源的问题，必须换源。

- **✅ 实测成功的对策（按优先级）**：
  1. **换用 `mirror.msys2.org` 官方 CDN 前端（关键！）**。它和 `repo.msys2.org` 是同一套官方仓库，但包文件直接返回 200 不跳转，实测 **~560 KB/s，比 repo 快约 15 倍**。把 `mirrorlist.mingw32` 第一行换成：
     ```
     Server = https://mirror.msys2.org/mingw/i686/
     Server = https://repo.msys2.org/mingw/i686/
     ```
  2. **把 `pacman.conf` 的 `ParallelDownloads` 从 5 改成 1**。并发下载 i686 包时 `mirror.msys2.org` 会返回 **503**（限流），串行下载即可稳定通过：
     ```ini
     ParallelDownloads = 1
     ```
  3. **失败后重跑前先清残留**：`rm -f /c/msys64/var/cache/pacman/pkg/*i686*.part`。已完整下载的包会留在缓存里，重跑只补下缺的几个（本次第一次失败后已下 8/19，第二次只补 2.76 MiB 就装成了）。
  4. 用持久后台任务跑（坑 4），避免被命令结束杀掉。
  5. 若网络允许，配代理可进一步提速。
- **重要更正（横向实测 2026-11-21）**：本次把常见镜像的 i686 包路径逐个用 curl 探测，结果与坑 9 一致且更彻底——**国内主流镜像的 i686 路径全部不可用**：
  | 镜像 | i686 包路径返回 |
  |------|----------------|
  | `mirrors.tuna.tsinghua.edu.cn`（TUNA） | 404 |
  | `mirrors.bfsu.edu.cn`（北外） | 404 |
  | `mirrors.aliyun.com`（阿里云） | 404 |
  | `mirrors.cloud.tencent.com`（腾讯云） | 404 |
  | `mirrors.ustc.edu.cn`（中科大） | 403 |
  | `mirror.nju.edu.cn`（南大） | 404 |
  | `mirrors.sjtug.sjtu.edu.cn`（上海交大） | 404 |
  | `repo.msys2.org`（官方主域） | 200/302，慢（~37 KB/s） |
  | `mirror.msys2.org`（官方 CDN 前端） | **200，快（~560 KB/s）✅ 推荐** |
  
  结论：**i686 工具链只能从官方源下**，国内镜像这条路走不通（逐个 curl 实测，非推测）。但官方有两个域名——`mirror.msys2.org` 是 CDN 前端，速度远好于 `repo.msys2.org`，**优先用它**即可解决问题，不必干等。`mirrorlist.mingw32` 里 TUNA 那行留着也会 404，可删可留（pacman 会自动尝试下一个）。

### 坑 11：`mingw-w64-i686-gcc` 的安装体积远大于直觉
- **现象**：`pacman -S mingw-w64-i686-gcc` 显示 `Total Download Size: 71.43 MiB`、`Total Installed Size: 461.14 MiB`，19 个包。只是装一套 gcc + binutils，却比 ucrt64 那次（含 qemu，安装 2978 MiB）之外的独立工具链大不少。
- **原因**：i686 工具链的 binutils/crt/headers/libstdc++ 等全套依赖都是独立的一套（`mingw-w64-i686-*` 前缀），不与 ucrt64 共享，因此需要单独下载 71 MB。
- **对策**：属正常现象，磁盘空间充足（C 盘 >= 135 GB 空闲）就直接装，无需干预。若磁盘紧张，注意这套会再占约 461 MB。

### 本次完整安装验证结果（2026-11-21）
- ucrt64/bin：`gcc 16.2.0`、`qemu-system-x86_64 11.1.3`、`objcopy/ld 2.47`
- usr/bin（msys 版）：`bison 3.8.2`、`flex 2.6.4`、`xorriso 1.5.8.pl02`
- mingw32/bin：`gcc 16.2.0`、`objcopy 2.47`、`ld 2.47`（均已验证）
- 全流程避坑要点已在上文覆盖：**SigLevel=Never（坑1/2）、TUNA 仅用于 ucrt64/msys（坑3）、持久后台任务（坑4）、msys 装 bison/flex（坑5）、mingw32 独立源 + mirror.msys2.org 优先 + 并发降 1 + -Syy（坑8/9/10/11）**。
- mingw32 安装最终结果：**成功**，19 个包全部装齐（经 3 次尝试：官方主域太慢→换 CDN 前端→并发降 1 解决 503）。

---

## 2026-12-08 新机实测补充：ARM / MIPS 工具链

> 前面 1~7 步是 x86_64 与 i686 的标配。本文补充**按需选装**的 ARM 与 MIPS 目标：ARM 有现成包，一条 pacman 即可；MIPS 在 MSYS2 仓库里没有任何现成包，只能自建或走 clang。两者互不干扰，装不装都不影响前面的环境。

### 8. 可选：安装 ARM 工具链（arm-none-eabi，裸机 ELF）

BSD45 之类内核的 ARM 端口要的是**裸机** `arm-none-eabi`（不带 OS 的 ELF），不是 Windows-on-ARM 的 `aarch64-w64-mingw32`。MSYS2 的 ucrt64 仓库直接有包：

```bash
C:/msys64/usr/bin/pacman.exe -S --noconfirm --needed \
  mingw-w64-ucrt-x86_64-arm-none-eabi-gcc \
  mingw-w64-ucrt-x86_64-arm-none-eabi-binutils \
  mingw-w64-ucrt-x86_64-arm-none-eabi-newlib
```

实测版本（2026-12-08）：`arm-none-eabi-gcc 16.2.0`、binutils 2.47、newlib 4.6.0，可执行文件在 `C:\msys64\ucrt64\bin\arm-none-eabi-*.exe`。

验证（注意 PATH 必须先加 `C:\msys64\ucrt64\bin`，原因见坑 12）：

```powershell
$env:PATH = 'C:\msys64\ucrt64\bin;' + $env:PATH
arm-none-eabi-gcc -c -O2 -mcpu=cortex-a9 -marm -ffreestanding k.c -o k.o
arm-none-eabi-objdump -f k.o      # 应显示 file format elf32-littlearm / architecture: armv7
arm-none-eabi-objcopy -O binary k.o k.bin
```

想查还有哪些 ARM 相关包：`pacman -Ssq arm`（会列出 `arm-none-eabi-*` 与 `mingw-w64-cross-mingwarm64-*`，后者是 Windows-on-ARM 的 PE 交叉工具链，和裸机 ELF 不是一回事）。

### 9. 可选：安装 MIPS 工具链

**先说结论：MSYS2 仓库里没有任何 MIPS 包**（`pacman -Ssq mips` 无结果、退出码 1），`mingw-w64-cross-mips-*` 这种名字不存在。所以只有两条路：

| 路线 | 组成 | 现状 |
|------|------|------|
| A. clang 编译 + GNU binutils 汇编链接 | `clang`（多目标）+ 自建 `mips-elf` binutils | ✅ 实测可用，推荐 |
| B. 完整 GNU `mips-elf-gcc` | 自建 binutils + gcc | ⚠️ 本机未收敛，见坑 16/17，建议在 Linux 上编 |

#### 9.1 装 clang（MIPS 的 C 编译器）

`clang` 已内置 MIPS 目标，不需要任何交叉编译构建：

```bash
C:/msys64/usr/bin/pacman.exe -S --noconfirm --needed \
  mingw-w64-ucrt-x86_64-clang mingw-w64-ucrt-x86_64-lld
C:/msys64/ucrt64/bin/clang.exe -print-targets      # 确认列里有 mips / mipsel / mips64 / mips64el
```

实测 clang 23.1.6 支持 `mips`（大端 32 位）、`mipsel`（小端 32 位）、`mips64`、`mips64el` 四个目标。

#### 9.2 自建 GNU `mips-elf` binutils（as / ld / objcopy / objdump）

想要 GNU 风格的 `mips-elf-as`、`mips-elf-ld`、`mips-elf-objcopy` 就得自己编。本机已编好并装在 `C:\msys64\opt\mips-elf\bin`（源码与构建树在 `C:\msys64\opt\src`）。复现步骤：

```bash
# 0) 构建依赖（texinfo 提供 makeinfo，缺了会在 bfd 的 info 目标上失败，见坑 14）
C:/msys64/usr/bin/pacman.exe -S --noconfirm --needed make diffutils texinfo

# 1) 下载源码（TUNA 的 gnu 镜像实测可用）
curl -L -o /opt/src/binutils-2.47.tar.xz \
  https://mirrors.tuna.tsinghua.edu.cn/gnu/binutils/binutils-2.47.tar.xz
cd /opt/src && tar xf binutils-2.47.tar.xz && mkdir -p build-binutils && cd build-binutils

# 2) configure（宿主用 ucrt64 的 gcc，产出原生 Windows 程序）
export MSYSTEM=UCRT64
../binutils-2.47/configure --target=mips-elf --prefix=/opt/mips-elf \
  --disable-nls --disable-werror --disable-multilib --enable-targets=mips-elf

# 3) 不要用顶层 make（坑 15），按依赖顺序逐个编（libsframe 必须早于 bfd）
for d in libiberty zlib opcodes libsframe bfd libctf binutils gas ld etc; do
  make -C $d -j8 || break
  make -C $d install || break
done
```

`mips-elf` 这个 target 同时支持大端和小端，**不需要装两套**：`mips-elf-as -EL` 出小端，不加 `-EL` 出大端。

验证：

```powershell
$env:PATH = 'C:\msys64\opt\mips-elf\bin;' + $env:PATH
'  .set noreorder
   .text
   .globl _start
_start:
   li $t0, 0x1234
   j _start
   nop' | Set-Content -Encoding ASCII m.s
mips-elf-as       m.s -o m_be.o   # file format elf32-bigmips
mips-elf-as -EL   m.s -o m_le.o   # file format elf32-littlemips
mips-elf-objcopy -O binary m_be.o m_be.bin
```

#### 9.3 MIPS 的 C 编译（clang 驱动）

```powershell
$env:PATH = 'C:\msys64\opt\mips-elf\bin;C:\msys64\ucrt64\bin;' + $env:PATH

# 32 位小端 / 大端
clang --target=mipsel-unknown-elf -march=mips32r2 -mabi=32 -c -O2 -ffreestanding -nostdlib k.c -o k_le.o
clang --target=mips-unknown-elf   -march=mips32r2 -mabi=32 -c -O2 -ffreestanding -nostdlib k.c -o k_be.o
# 64 位
clang --target=mips64el-unknown-elf -march=mips64r2 -c -O2 -ffreestanding -nostdlib k.c -o k_64.o

# 链接：用自建的 GNU mips-elf-ld（clang 自带的 ld.lld 也能链，二选一）
mips-elf-ld -T link.ld -o kernel.elf k_le.o
# 或： clang --target=mipsel-unknown-elf -fuse-ld=lld -nostdlib -T link.ld -o kernel.elf k_le.o
```

注意 `mips-elf-gcc` 这个命令名目前**不存在**——本机没编出 GNU 的 MIPS gcc（原因见坑 16/17）。若构建脚本写死了 `mips-elf-gcc`，要么改成 clang 调用，要么在 Linux 上编一套真 GCC。

---

### 坑 12：`arm-none-eabi-gcc` 直接调用静默失败（exit 1、无任何输出）

- **现象**：`arm-none-eabi-gcc --version` 正常打印版本，但一编译就退出码 1、屏幕上什么都没有。以为工具链坏了。
- **原因**：与坑 6 同源但**更隐蔽**。`cc1.exe` 在 `C:\msys64\ucrt64\lib\gcc\arm-none-eabi\16.2.0\`，它启动时要找 `libgmp-10.dll`、`libmpfr-6.dll`、`zlib1.dll` 这些依赖，而 Windows 的 DLL 搜索先看 `cc1.exe` 自己所在目录（那里没有这些 DLL），于是静默秒退，gcc 只返回 1。
- **判别**：`--version` 走的是驱动本身，不加载 cc1，所以正常；`gcc -v -c` 能打印出 cc1 的命令行、之后就没下文，就是这个特征。
- **对策**：调用前把 `C:\msys64\ucrt64\bin` 加到 PATH **最前面**（不是末尾）：

  ```powershell
  $env:PATH = 'C:\msys64\ucrt64\bin;' + $env:PATH
  ```

  用 `C:\msys64\ucrt64.exe` 终端则天然满足。**`-B` 参数在这里不管用**——坑 6 补充里说 `-B C:\msys64\mingw32\bin` 能解决，是因为那次问题出在 `as`；本坑卡的是 `cc1`，`-B` 改的是汇编器/链接器搜索路径，管不到 cc1 的 DLL。

### 坑 13：`pacman -Ss mips` 什么都没有，别怀疑是镜像问题

- **现象**：`pacman -Ssq mips` 无输出且退出码 1；试了 `mingw-w64-ucrt-x86_64-mips-gcc`、`mingw-w64-cross-mips-gcc` 全是 `target not found`。
- **原因**：MSYS2 官仓**根本没有 MIPS 目标**，不是镜像缺文件。ARM 有 `arm-none-eabi-*`，MIPS 一个都没有。
- **对策**：见上面第 9 节——clang 编译 + 自建 `mips-elf` binutils。别在 pacman 上继续找。

### 坑 14：编 binutils 时 bfd 的 `info-recursive` 报错 1

- **现象**：`make -C bfd` 最后报 `make: *** [Makefile:1946：info-recursive] 错误 1`，前面编译都正常。
- **原因**：缺 `makeinfo`（msys 基础环境不一定带），缺了之后 `missing makeinfo` 脚本在这套环境下不回退成 touch，直接把目标判失败。
- **对策**：`pacman -S --noconfirm --needed texinfo`。装完 `makeinfo` 在 `C:\msys64\usr\bin\makeinfo`（是 perl 脚本，没有 `.exe` 后缀，正常）。

### 坑 15：binutils 顶层 `make` 静默空转，什么都不编却返回 0

- **现象**：`make -j8` 或 `make all` 跑完退出码 0、日志几乎为空，但 `binutils/objcopy.exe` 根本不存在；`make configure-gcc` 也是同样症状（无输出、rc=0、目标目录没建）。
- **原因**：这类顶层 Makefile 的配方是一整条巨型 `HOST_EXPORTS` 命令（含大量 `VAR=...; export VAR;` 与反引号），在本机 MSYS2 + PowerShell 组合下执行即失效，但 make 仍认为目标已更新。
- **对策**：**绕开顶层入口，直接驱动子目录**：

  ```bash
  make -C libiberty -j8 && make -C libiberty install
  make -C zlib      -j8 && make -C zlib install
  make -C opcodes   -j8 && make -C opcodes install
  make -C libsframe -j8 && make -C libsframe install   # 必须在 bfd 之前
  make -C bfd       -j8 && make -C bfd install
  make -C libctf -j8 && make -C libctf install
  make -C binutils  -j8 && make -C binutils install
  make -C gas       -j8 && make -C gas install
  make -C ld        -j8 && make -C ld install
  ```

  判别手法：`make -n <target>`（干跑）能打印出配方、真跑却无输出 ⇒ 就是本坑。

### 坑 16：`bfd` 依赖 `libsframe`，顺序错了直接失败

- **现象**：按 `libiberty → zlib → opcodes → bfd` 编，bfd 链接时报找不到 `libsframe.la`。
- **原因**：binutils 2.47 的 bfd 把 libsframe 作为依赖，而顶层 SUBDIRS 顺序在某些组合下由 make 并发调度掩盖了这一点。
- **对策**：把 `libsframe` 提到 `bfd` 之前（见坑 15 的顺序）。已编过的目录重复执行是幂等的，失败后调整顺序重跑即可。

### 坑 17：gengtype 读不懂 `/opt/...` 路径 → `libcpp/include/line-map.h: No such file or directory`

- **现象**：编 gcc 时 `build/gengtype.exe` 报 `/opt/src/gcc-16.2.0/gcc/../libcpp/include/line-map.h: No such file or directory`，可文件明明就在那里。
- **原因**：`gengtype.exe` 是**原生 Windows 程序**，它从 `gtyp-input.list` 里读到的路径是 POSIX 形式 `/opt/...`，Windows 会把它当成本盘根下的 `C:\opt\...`。编译阶段之所以正常，是因为 MSYS2 在 fork/exec 时替我们把命令行里的 `/opt/...` 转成了 `C:/msys64/opt/...`；而**文件内容里的路径不会被转换**。
- **对策**：建一个目录联接，让 `C:\opt` 真的指向 `C:\msys64\opt`：

  ```powershell
  New-Item -ItemType Junction -Path C:\opt -Target C:\msys64\opt
  ```

  建完 `/opt/src/...`（被解释成 `C:\opt\src\...`）就能正常打开。

### 坑 18：gengtype 的输出头文件按文件名重名覆盖（`pending_noexcept` 未声明的真凶）

- **现象**：编 `except.o` 报 `'pending_noexcept' was not declared in this scope`（来自 `gt-except.h`），可 `grep -r pending_noexcept` 在整个源码树里只命中 `gcc/cp/except.cc`（C++ 前端），`gcc/except.cc` 里根本没有这个东西。
- **原因**：gengtype 生成 `gt-*.h` 时按「相对 srcdir 的路径」命名。MSYS2 会把命令行里的 `-S /opt/src/gcc-16.2.0/gcc` 自动转成 `C:/msys64/opt/...`，而清单里的文件路径仍是 `/opt/...`，前缀匹配失败后 gengtype 退化成**只用文件名**做输出名，于是 `gcc/except.cc` 与 `gcc/cp/except.cc` 都写成 `gt-except.h`、`c/c-parser.cc` 被写成 `gt-c-parser.h`（源码要的是 `gt-c-c-parser.h`），互相覆盖。
- **判别**：`gt-except.h` 里出现只有 C++ 前端才有的符号；或 `gt-c-c-*.h` 系列缺文件、却多出一堆 `gt-<basename>.h`。
- **对策**：重新生成 gtype 头时**关掉 MSYS2 的参数路径转换**：

  ```bash
  export MSYS2_ARG_CONV_EXCL='*'
  cd /opt/src/build-gcc/gcc
  rm -f s-gtyp-input gtyp-input.list s-gtype gtype.state gt-*.h gtype-desc.cc gtype-desc.h
  make gtyp-input.list && make s-gtype
  ```

  正确时 `gt-c-c-parser.h`、`gt-cp-except.h` 各自独立存在，`grep -c pending_noexcept gt-except.h` 应为 0。

### 坑 19：MSYS2 给原生程序传参约 4 KB 封顶 → `ar` 归档 565 个目标文件必然 127

- **现象**：`ar rcT libbackend.a <几百个 .o>` 秒退 `错误 127`（command not found 的码），可 `ar --version` 一切正常、少量目标文件也没问题。日志里只剩 `make: *** [Makefile:2368: libbackend.a] 错误 127`。
- **实测临界**：同一命令带 200 个目标文件（命令行 3064 字节）成功、300 个（4510 字节）立刻 127。**给原生（非 MSYS）程序的命令行大约 4 KB 就是天花板**，与 ar 本身无关。
- **为什么试过 `xargs` 还不行**：`xargs` 默认按约 128 KB 分批，565 个目标文件仍然被塞进一条命令，等于没分批。必须显式加 `-s`：

  ```bash
  echo $objs | xargs -s 3000 ar rc libbackend.a
  ```

  或用 make 内建函数把列表落盘再喂 xargs（不经过 shell，避开超长命令行）：

  ```make
  libbackend.a: $(OBJS)
  	-rm -rf libbackend.a
  	$(file >tmp-backend-objs.txt,$(OBJS))
  	@xargs -s 3000 $(AR) $(AR_FLAGS) libbackend.a < tmp-backend-objs.txt
  ```

- **附带教训**：用 awk 往 Makefile 里写规则时别塞转义引号（`printf \"%s\n\"`），字面 `\"` 会让配方静默失败、命令返回 0 却什么都没做；优先选无引号的写法。

### 坑 20：子目录 configure 无法限制语言，gtype 里混进 rust/cp 的 GC 代码

- **现象**：`gtype-desc.cc` / `tree.o` 报 `struct rust_named_label_hash has no member named m_entries`、`invalid use of incomplete type 'struct MOIF_T'`。
- **原因**：`--enable-languages=c` 是**顶层** configure 的选项。直接 `gcc/gcc/configure` 单编子目录时该参数被忽略（日志里 `unrecognized options`），语言列表退化成全部，`gtyp-input.list` 于是包含 `cp/`、`rust/`、`m2/` 等文件，gengtype 为这些没编译的前端生成了 GC 代码。
- **对策（缓解，非根治）**：把清单裁剪到本工程真正编译的前端，并阻止 make 用完整 GTFILES 覆盖：

  ```bash
  grep -v -E '/(cp|rust|d|m2|go|fortran|ada|objc|jit)/' gtyp-input.list > tmp && mv tmp gtyp-input.list
  touch s-gtyp-input
  rm -f s-gtype gtype.state gtype-desc.cc gtype-desc.h gt-*.h
  make s-gtype
  ```

  裁剪后 `grep -c 'rust_\|MOIF_T' gtype-desc.cc` 应为 0。**但这只是止血**：本机仍会在 `except.o` 等 GTY 相关目标上反复出问题，最终没得到可用的 `mips-elf-gcc`。

### 坑 21：`WINDRES` 为空，make 把 `.rc` 当命令执行

- **现象**：编 `utf8rc-mingw32.o` 时报 `行 3: CREATEPROCESS_MANIFEST_RESOURCE_ID: 未找到命令`。
- **原因**：子目录 configure 没定义 `WINDRES`，而规则是 `$(WINDRES) $< $@`，变量为空时 shell 直接把 `.rc` 文件当脚本跑。
- **对策**：make 命令行补上（`windres` 在 `C:\msys64\ucrt64\bin`）：`make WINDRES=windres ...`。

### 关于 MIPS 的 GNU `mips-elf-gcc`（结论）

本机尝试按「源码编 binutils → 子目录单编 gcc」的路线产出 `mips-elf-gcc`，依次解决了坑 14~21，仍未能收敛：根因是**顶层 Makefile 在这套环境下静默失效（坑 15）**，被迫单编子目录后又缺 build 侧依赖（`libiberty.a`、`libcpp.a`、`libdecnumber.a`、`libbacktrace.a` 都得手工补齐并塞到 `../` 对应位置），且语言列表无法约束。**结论：MIPS 的 C 编译用 clang（见 9.3）；确实需要 GNU `mips-elf-gcc` 时，在 Linux（WSL/容器）里按 `--target=mips-elf` 编一套更快也更省心，本机没有 WSL。**

### 本次验证结果（2026-12-08）

| 工具 | 版本 | 位置 | 实测 |
|------|------|------|------|
| arm-none-eabi-gcc | 16.2.0 | `ucrt64\bin` | 产出 `elf32-littlearm` / armv7，objcopy 正常 |
| arm-none-eabi binutils | 2.47 | `ucrt64\bin` | as / ld / objdump / objcopy 可用 |
| newlib (arm) | 4.6.0 | `ucrt64\arm-none-eabi` | 随工具链安装 |
| clang | 23.1.6 | `ucrt64\bin` | mips / mipsel / mips64el 均编出 MIPS32r2、MIPS64r2 目标文件 |
| mips-elf-as / ld / objcopy / objdump | 2.47 | `opt\mips-elf\bin` | 大端 `elf32-bigmips`、`-EL` 小端 `elf32-littlemips` |
| GNU mips-elf-gcc | — | — | ❌ 未编成，见上文结论 |
