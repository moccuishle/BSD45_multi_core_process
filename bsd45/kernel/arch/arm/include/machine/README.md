# `kernel/arch/arm/include/machine` — ARM machine headers

## English

P2 (S507) replaced the P1 i386 baseline one header at a time.  Current state:

| Header | Status | Facts |
|---|---|---|
| `param.h` | **ARMv7-A** | 4 KB pages, 1 MB L1 section, `KERNBASE 0xC0000000` (= KBOFF in `boot/arm/kernel.ld`) |
| `vmparam.h` | **ARMv7-A** | 3 GiB user / 1 GiB kernel split at `0xC0000000` |
| `trap.h` | **ARMv7-A** | reset/undef/SVC/prefetch abort/data abort/IRQ/FIQ, DFSR/IFSR status |
| `psl.h` | **ARMv7-A** | CPSR mode field, A/I/F masks, N/Z/C/V/Q |
| `reg.h` | **ARMv7-A** | r0..r15, CPSR, SPSR |
| `sysregs.h` | shared ABI (intentional) | the 16-word cross-port syscall frame; `usermode_asm.s` depends on it |
| others | i386 copy, pending | `pmap.h`/`pte.h`/`frame.h`/`cpu.h`/`pcb.h`/`kva.h`/`segments.h`/`tss.h`/`npx.h`/`specialreg.h`/... |

The remaining headers cannot be made ARM-true in isolation: generic
`sys/glue.c` (trap, now moved to `arch/<port>/trap.c`), `sys/usermode.c`
(page-table manager), `sys/mon.c` and `vm/pagecache.c` still read x86 pmap /
frame fields.  They are being decoupled first; see `RESUME-TASK.md` P2/P3.

## 中文

P2（S507）开始把 P1 的 i386 基线逐个头替换。当前状态见上表：

- `param.h`、`vmparam.h`、`trap.h`、`psl.h`、`reg.h` 已是 ARMv7-A 真实定义；
- `sysregs.h` 是有意保留的跨端口 syscall ABI（`usermode_asm.s` 依赖它）；
- 其余仍是 i386 副本，待通用代码解耦后再改：`pmap.h`/`pte.h`/`frame.h`/
  `cpu.h`/`pcb.h`/`kva.h`/`segments.h`/`tss.h`/`npx.h`/`specialreg.h` 等。

这些头无法单独改真：通用 `sys/glue.c`（trap 已下沉）、`sys/usermode.c`
（页表管理）、`sys/mon.c`、`vm/pagecache.c` 仍直接读 x86 的 pmap/trapframe
字段。先解耦通用代码，见 `RESUME-TASK.md` 的 P2/P3。
