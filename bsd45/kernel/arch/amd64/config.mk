# config.mk - kernel/amd64
#
# kbuild-style per-directory config (tc216 Makefile/config.mk style).
# THIS DIRECTORY PARTICIPATES IN THE KERNEL BUILD when ARCH=amd64.
#
# generated from arch/i386/config.mk for the amd64 port.

MAKEFILE_DIR_arch_amd64_mk := $(dir $(abspath $(lastword $(MAKEFILE_LIST))))
arch_amd64_OBJ_DIR = $(patsubst ${MAKEFILE_DIR_project_mk}%,${OBJ_DIR}/%,$(MAKEFILE_DIR_arch_amd64_mk))
$(shell mkdir -p ${arch_amd64_OBJ_DIR})

CPPFLAGS := $(CPPFLAGS) -I$(MAKEFILE_DIR_arch_amd64_mk)

# C sources (explicit; architecture-portable core)
arch_amd64_CSRCS := smp.c atomic.c ctx.c timer.c trap.c pmap_as.c
arch_amd64_COBJS := $(patsubst %.c,$(arch_amd64_OBJ_DIR)/%.o,$(arch_amd64_CSRCS))

# All kernel assembly lives under arch/ (asmble.md)
arch_amd64_ASMSRC := locore.s usermode_asm.s kswitch.s system.asm smp_ipi.s
arch_amd64_ASMOBJS := $(patsubst %.s,$(arch_amd64_OBJ_DIR)/%.o,$(arch_amd64_ASMSRC))

arch_amd64_OBJS := $(arch_amd64_COBJS) $(arch_amd64_ASMOBJS)

# ap_tramp.s is linked as a raw binary at 0x7000, not part of the kernel image.
arch_amd64_RAW := ap_tramp.s
