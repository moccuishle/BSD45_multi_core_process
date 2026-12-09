# config.mk - kernel/arch/tahoe
#
# kbuild-style per-directory config (tc216 Makefile/config.mk style).
# THIS DIRECTORY PARTICIPATES IN THE KERNEL BUILD when ARCH=tahoe.
#
# Rebuilt from arch/i386/config.mk for the tahoe port, replacing the 4.5BSD
# metadata that used to live here: those files listed sources the BSD45 build
# never compiled.

MAKEFILE_DIR_arch_tahoe_mk := $(dir $(abspath $(lastword $(MAKEFILE_LIST))))
arch_tahoe_OBJ_DIR = $(patsubst ${MAKEFILE_DIR_project_mk}%,${OBJ_DIR}/%,$(MAKEFILE_DIR_arch_tahoe_mk))
$(shell mkdir -p ${arch_tahoe_OBJ_DIR})

CPPFLAGS := $(CPPFLAGS) -I$(MAKEFILE_DIR_arch_tahoe_mk)

# C sources (explicit; architecture-portable core)
arch_tahoe_CSRCS := smp.c atomic.c ctx.c timer.c trap.c pmap_as.c
arch_tahoe_COBJS := $(patsubst %.c,$(arch_tahoe_OBJ_DIR)/%.o,$(arch_tahoe_CSRCS))

# All kernel assembly lives under arch/ (asmble.md)
arch_tahoe_ASMSRC := locore.s usermode_asm.s kswitch.s system.asm smp_ipi.s
arch_tahoe_ASMOBJS := $(patsubst %.s,$(arch_tahoe_OBJ_DIR)/%.o,$(arch_tahoe_ASMSRC))

arch_tahoe_OBJS := $(arch_tahoe_COBJS) $(arch_tahoe_ASMOBJS)

# ap_tramp.s is linked on its own; smp.c only needs its start/end markers.
arch_tahoe_RAW := ap_tramp.s
