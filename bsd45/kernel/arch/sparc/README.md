# `kernel/arch/sparc` — SPARC V8 machine-dependent code

<!-- 原来的内容只有 4.5BSD 的 config.mk/README 元数据，构建系统从不消费。
     现按 arch/i386 的文件集重建，汇编用 SPARC V8 原生指令。 -->

## English

SPARC (V8) port of the BSD45 kernel's machine-dependent layer.  The file set
mirrors `arch/i386/` so the generic kernel C code links unchanged: exported
symbol names and the `struct sysregs` ABI are identical across all ports.

| File | Purpose |
|---|---|
| `locore.s` | kernel entry (`start`), BSS clear, boot stack, call `_main` |
| `usermode_asm.s` | user entry, `ta` syscall stub, `rett` return, IRQ0 trap |
| `kswitch.s` | cooperative kernel stack switch |
| `system.asm` | CPU control; the port-I/O names are deliberate no-ops (SPARC has no port space) |
| `smp_ipi.s` | cross-trap IPI stubs |
| `ap_tramp.s` | AP start markers (sun4m starts APs through the PROM, not a trampoline) |
| `atomic.c/.h` | atomics on `ldstub`/`swap` + `stbar` |
| `ctx.c` | context HAL hooks (stack, address space, trap flags) |
| `smp.c`, `timer.c`, `acpi.c`, `ioapic.c`, `io.h`, `cons.c`, `genassym.c` | platform controllers |

Symbols carry a leading underscore because the C side is compiled with
`-fleading-underscore`, matching the i386 ELF build; `start` keeps its plain
name because the linker script's `ENTRY(start)` needs it.

## 中文

BSD45 内核机器相关层的 SPARC (V8) 端口，文件集与 `arch/i386/` 对齐，导出的符号名
和 `struct sysregs` ABI 在全部端口间一致，通用内核 C 代码无需修改即可链接。

`system.asm` 的文件名是为了 ABI 对齐保留的：SPARC 没有端口地址空间，`hal_inb` 这类
入口写成有注释的空操作，而不是看起来对的指令。

## Port status

汇编层移植已完成。C 平台控制器（`smp.c`、`timer.c`、`acpi.c`、`ioapic.c`）仍是
i386 的逻辑骨架，真机启动需要一轮针对 sun4c/sun4m 中断控制器、MMU 上下文与时钟的
适配；交叉汇编验证另行跟踪。

S515 更新：`include/machine/` 已按 SPARC V8（PSR/WIM/TBR、Sun MMU context、
大端）分叉，`ctx.c` 已补齐 S513/S514 钩子。未编译、未真机验证。
