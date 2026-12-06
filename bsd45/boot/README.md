# boot/ - per-architecture boot loaders

<!-- 本目录存放各指令集平台的引导代码。x86 是已经跑通的那一套，其余三个移植
     目录按同一套三段式结构（stage1 → stage2 → 内核）改写为各自的原生启动方式。 -->

## 目录

| 目录 | 平台 | stage1 入口 | stage2 | 内核物理装载 |
|---|---|---|---|---|
| `i386/` | x86 (BIOS) | El Torito 0x7C00 / MBR | 0x90000 (32 位) | 0x101000 |
| `amd64/` | x86-64 (BIOS→长模式) | El Torito 0x7C00 / MBR | 0x90000 / 0x8000 (64 位) | 0x101000 |
| `arm/` | ARM AArch32 (U-Boot) | blob 0x40008000 | 0x40090000 | 0x40100000 |
| `mips/` | MIPS32 (kseg0) | blob 0x80010000 | 0x80080000 | kseg0 0x80101000 |
| `riscv/` | RISC-V RV32 (OpenSBI S 模式) | blob 0x80200000 | 0x80300000 | 0x81000000 |
| `sparc/` | SPARC V8 (OpenBoot, 大端) | 0x4000 | 0x9000 | 0x101000 |
| `tahoe/` | CCI Power 6/32 (VAX 家族, 小端) | 0x4000 | 0x9000 | 0x101000 |
| `vax/` | VAX (小端) | 0x4000 | 0x9000 | 0x101000 |

每个目录都带一份 `kernel.ld`。链接脚本里的 `PHDRS` + `AT()` 把物理装载地址写进
ELF 的 `p_paddr`，所以 stage2 不需要猜 KERNBASE——换板子只改脚本里的两个数字和
stage1 里的同名常量。

## 三段式结构

x86 那条链（`i386/`）是这个目录的参考实现：

1. **stage1** — 固件能加载的最小代码。做三件事：把内核 ELF 读/搬到暂存区，
   把 stage2 搬到一个不冲突的地址，然后把 CPU 置入 stage2 期望的模式
   （x86 是实模式→保护模式，amd64 再往上是长模式）。
2. **stage2** — ELF 装载器。校验 `e_ident`，遍历程序头表，把每个 `PT_LOAD`
   段拷到 `p_paddr`，清零 `p_memsz - p_filesz` 的尾部（bss），跳到 `e_entry`。
3. **内核 `locore.s`** — 拿到的就是链接后的地址，建栈、清 bss、调 `_main`。

四个新架构完整保留了这个分工，只是"读扇区"换成了各自固件的交接方式：

- **amd64** 与 x86 最接近：仍走 BIOS，但 stage2 是 64 位，stage1 要自己建
  4 级页表（PML4/PDPT/PD）、开 PAE 和 `EFER.LME`。额外提供 `stage1_hdd.s`
  （MBR，512 字节扇区）对应 ISO 的 `stage1.s`（2048 字节扇区）。
- **arm / mips / riscv / sparc / tahoe / vax** 没有 BIOS，固件把一整块**扁平 blob**
  放进 RAM 并从首字节跳入。blob 布局统一为：

  ```
  +0x0000  stage1（补齐到 32 KiB；sparc/tahoe/vax 是 20 KiB）
  +0x8000  stage2（4 KiB）        ← sparc/tahoe/vax 在 +0x5000
  +0x8000+对齐  内核 ELF          ← sparc/tahoe/vax 在 +0x6000
  ```

  blob 开头的 `manifest`（魔数 `BDMF`）记录 stage2 偏移、内核偏移和内核字节数，
  由构建脚本回填——和 x86 的 manifest 是同一个约定。stage1 在这里做的是内存
  拷贝而不是读盘。

### 三个方向的差异，值得记一笔

| 方面 | 处理 |
|---|---|
| 字节序 | sparc 大端；tahoe/vax/arm/mips/riscv 小端；amd64 小端。大端的 `e_ident` 首字是 `0x7F454C46`，小端是 `0x464C457F`——**不做字节交换**，因为镜像与 CPU 同序 |
| 控制台 | sparc 用 ZS8530（sun4c `0xF1000000` / sun4m `0xFB000000`）；arm/mips/riscv 用 PL011 或 16550；**tahoe/vax 没有统一的控制台 CSR**，代码里收在 `CONSOLE_DATA`/`CONSOLE_CTRL` 后面，默认只在 0x2000 留进度标记 |
| 工具链 | amd64/arm/mips/riscv 有现成交叉工具链；sparc 有 `binutils-sparc-linux-gnu`；**tahoe 和 vax 没有主流交叉工具链**，文件用通用子集编写，指令编码以目标汇编器为准 |

## 构建接线现状（S483 起已接线，仍未跑通）

`i386/` 与 `amd64/` 走 El Torito：`build_iso.sh` 用 `boot/$ARCH/stage1.s` +
`stage2.s`，`build_kernel.sh` 用 `boot/$ARCH/kernel.ld`。amd64 是**混合位宽**——
`stage1.s` 仍按 16 位汇编（`-m32` + `elf_i386`），只有 `stage2.s` 是 64 位
（`-m64` + `elf_x86_64`、入口 `_start64`）。

`arm/`、`mips/`、`riscv/`、`sparc/`、`tahoe/`、`vax/` 的 blob 拼接已经写进脚本：
`tools/build_blob.sh` 负责 `stage1（补齐）‖ stage2（补齐到 4 KiB）‖ 内核`，并按
端口字节序回填 manifest 的三个字段。`build_iso.sh` 遇到这六个 ARCH 会直接转交给
它，产物是 `out/BSD45-ELF-<arch>.img`；`build_all.sh --arch <port>` 同样直达。

**但这条链一次都没有真正跑过**：本机没有 amd64/arm/mips/riscv/sparc 的交叉工具链，
所以上面所有"已接线"都只到"脚本能解析到正确的源文件与常量"为止，不代表能编译、
能链接或能启动。tahoe/vax 会在选工具链那一步就被明确拒绝（`tools-find.sh`）。

自检：`bash tools/check_ports.sh` 会静态核对每个端口的文件集、引导链、manifest
字段、ELF 字节序、机器头来源与构建接线，不编译。

## 与内核端口的关系

`kernel/arch/{amd64,arm,mips,riscv,sparc,tahoe,vax}/locore.s` 期望的状态与本目录一致：
MMU/分页关闭、`start` 在链接地址上可执行。但内核 C 层（`smp.c`/`timer.c`/`acpi.c`/
`ioapic.c`）仍是 i386 逻辑骨架，所以在真实硬件上跑起来还需要一轮架构适配——本目录
只负责把"装载到入口"这一段补齐。
