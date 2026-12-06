# `kernel/arch/mips/include/machine` — MIPS machine headers

## English

P2 (S507) replaced the P1 i386 baseline one header at a time.  Current state:

| Header | Status | Facts |
|---|---|---|
| `param.h` | **MIPS32** | 4 KB pages, `KERNBASE 0x80000000` (= KBOFF in `boot/mips/kernel.ld`) |
| `vmparam.h` | **MIPS32** | 2 GiB user / kseg0 at `0x80000000`, kseg0/1/2/3 documented |
| `trap.h` | **MIPS32** | CP0 Cause.ExcCode: Int/Mod/TLBL/TLBS/AdEL/AdES/.../MCheck |
| `psl.h` | **MIPS32** | CP0 Status: IE/EXL/ERL/KSU/IM0..IM7/BEV/CU0..CU3 |
| `reg.h` | **MIPS32** | o32 names rZERO..rRA, HI, LO, PC |
| `sysregs.h` | shared ABI (intentional) | the 16-word cross-port syscall frame; `usermode_asm.s` depends on it |
| others | i386 copy, pending | `pmap.h`/`pte.h`/`frame.h`/`cpu.h`/`pcb.h`/`kva.h`/`segments.h`/`tss.h`/`npx.h`/`specialreg.h`/... |

The remaining headers cannot be made MIPS-true in isolation: generic
`sys/usermode.c` (page-table manager), `sys/mon.c` and `vm/pagecache.c` still
read x86 pmap / frame fields.  They are being decoupled first; see
`RESUME-TASK.md` P2/P3.

## 中文

P2（S507）开始把 P1 的 i386 基线逐个头替换。当前状态见上表：

- `param.h`、`vmparam.h`、`trap.h`、`psl.h`、`reg.h` 已是 MIPS32 真实定义；
- `sysregs.h` 是有意保留的跨端口 syscall ABI（`usermode_asm.s` 依赖它）；
- 其余仍是 i386 副本，待通用代码解耦后再改：`pmap.h`/`pte.h`/`frame.h`/
  `cpu.h`/`pcb.h`/`kva.h`/`segments.h`/`tss.h`/`npx.h`/`specialreg.h` 等。

这些头无法单独改真：通用 `sys/usermode.c`（页表管理）、`sys/mon.c`、
`vm/pagecache.c` 仍直接读 x86 的 pmap/trapframe 字段。先解耦通用代码，
见 `RESUME-TASK.md` 的 P2/P3。
