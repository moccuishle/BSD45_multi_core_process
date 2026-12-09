# config.mk - kernel/riscv
#
# kbuild-style per-directory config (tc216 Makefile/config.mk style).
# THIS DIRECTORY PARTICIPATES IN THE KERNEL BUILD when ARCH=riscv.
#
# generated from arch/i386/config.mk for the riscv port.

MAKEFILE_DIR_arch_riscv_mk := $(dir $(abspath $(lastword $(MAKEFILE_LIST))))
arch_riscv_OBJ_DIR = $(patsubst ${MAKEFILE_DIR_project_mk}%,${OBJ_DIR}/%,$(MAKEFILE_DIR_arch_riscv_mk))
$(shell mkdir -p ${arch_riscv_OBJ_DIR})

CPPFLAGS := $(CPPFLAGS) -I$(MAKEFILE_DIR_arch_riscv_mk)

# C sources (explicit; architecture-portable core)
arch_riscv_CSRCS := smp.c atomic.c ctx.c timer.c trap.c pmap_as.c
arch_riscv_COBJS := $(patsubst %.c,$(arch_riscv_OBJ_DIR)/%.o,$(arch_riscv_CSRCS))

# All kernel assembly lives under arch/ (asmble.md)
arch_riscv_ASMSRC := locore.s usermode_asm.s kswitch.s system.asm smp_ipi.s
arch_riscv_ASMOBJS := $(patsubst %.s,$(arch_riscv_OBJ_DIR)/%.o,$(arch_riscv_ASMSRC))

arch_riscv_OBJS := $(arch_riscv_COBJS) $(arch_riscv_ASMOBJS)

# ap_tramp.s is linked as a raw binary at 0x7000, not part of the kernel image.
arch_riscv_RAW := ap_tramp.s
