# config.mk - kernel/mips
#
# kbuild-style per-directory config (tc216 Makefile/config.mk style).
# THIS DIRECTORY PARTICIPATES IN THE KERNEL BUILD when ARCH=mips.
#
# generated from arch/i386/config.mk for the mips port.

MAKEFILE_DIR_arch_mips_mk := $(dir $(abspath $(lastword $(MAKEFILE_LIST))))
arch_mips_OBJ_DIR = $(patsubst ${MAKEFILE_DIR_project_mk}%,${OBJ_DIR}/%,$(MAKEFILE_DIR_arch_mips_mk))
$(shell mkdir -p ${arch_mips_OBJ_DIR})

CPPFLAGS := $(CPPFLAGS) -I$(MAKEFILE_DIR_arch_mips_mk)

# C sources (explicit; architecture-portable core)
arch_mips_CSRCS := smp.c atomic.c ctx.c timer.c trap.c pmap_as.c
arch_mips_COBJS := $(patsubst %.c,$(arch_mips_OBJ_DIR)/%.o,$(arch_mips_CSRCS))

# All kernel assembly lives under arch/ (asmble.md)
arch_mips_ASMSRC := locore.s usermode_asm.s kswitch.s system.asm smp_ipi.s
arch_mips_ASMOBJS := $(patsubst %.s,$(arch_mips_OBJ_DIR)/%.o,$(arch_mips_ASMSRC))

arch_mips_OBJS := $(arch_mips_COBJS) $(arch_mips_ASMOBJS)

# ap_tramp.s is linked as a raw binary at 0x7000, not part of the kernel image.
arch_mips_RAW := ap_tramp.s
