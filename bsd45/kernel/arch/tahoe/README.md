# `kernel/arch/tahoe` — Tahoe (CCI Power 6/32, VAX family) machine-dependent code

<!-- 原来的内容只有 4.5BSD 的 config.mk/README 元数据，构建系统从不消费。
     现按 arch/i386 的文件集重建，汇编用 VAX 家族原生指令。 -->

## English

Tahoe port of the BSD45 kernel's machine-dependent layer.  Tahoe is
VAX-family (little-endian, 32-bit, autodecrement/autoincrement addressing).
The file set mirrors `arch/i386/` so the generic kernel C code links
unchanged: exported symbol names and the `struct sysregs` ABI match every
other port.

| File | Purpose |
|---|---|
| `locore.s` | kernel entry (`start`), BSS clear, boot stack, call `_main` |
| `usermode_asm.s` | user entry, CHMK syscall stub, `REI` return, IRQ0 trap |
| `kswitch.s` | cooperative kernel stack switch (three instructions: RSB does the work) |
| `system.asm` | CPU control; port-I/O names are deliberate no-ops |
| `smp_ipi.s` | IPI stubs |
| `ap_tramp.s` | AP start markers only (no trampoline exists here) |
| `atomic.c/.h` | atomics on BBSSI/BBCCI interlocked bit instructions |
| `ctx.c` | context HAL hooks |
| `smp.c`, `timer.c`, `acpi.c`, `ioapic.c`, `io.h`, `cons.c`, `genassym.c` | platform controllers |

## 中文

BSD45 内核机器相关层的 Tahoe 端口。Tahoe 属 VAX 家族（小端、32 位、自增/自减寻址）。
文件集与 `arch/i386/` 对齐，导出的符号名与 `struct sysregs` ABI 与其它端口一致，
通用内核 C 代码无需修改即可链接。

原子操作建在 BBSSI/BBCCI 这对互锁位指令上；`kswitch.s` 只有三条指令，因为 VAX 的
`RSB` 会从当前栈弹出返回 PC，而那时当前栈已经是新线程的栈。

## Port status

汇编层移植已完成。C 平台控制器仍是 i386 逻辑骨架；BBSSI/BBCCI 的确切分支语义与
指令编码需用目标汇编器复核（没有主流 tahoe 交叉工具链），这一点在 `atomic.c` 的
注释里也标了。

S515 更新：`include/machine/` 已按 Tahoe/VAX 家族（PSL、SBR/SLR 页表）分叉，
`ctx.c` 已补齐 S513/S514 钩子。无交叉工具链，未编译、未真机验证。
