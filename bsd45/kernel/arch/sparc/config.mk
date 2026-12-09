# config.mk - kernel/arch/sparc
#
# kbuild-style per-directory config (tc216 Makefile/config.mk style).
# THIS DIRECTORY PARTICIPATES IN THE KERNEL BUILD when ARCH=sparc.
#
# Rebuilt from arch/i386/config.mk for the sparc port, replacing the 4.5BSD
# metadata that used to live here: those files listed sources the BSD45 build
# never compiled.

MAKEFILE_DIR_arch_sparc_mk := $(dir $(abspath $(lastword $(MAKEFILE_LIST))))
arch_sparc_OBJ_DIR = $(patsubst ${MAKEFILE_DIR_project_mk}%,${OBJ_DIR}/%,$(MAKEFILE_DIR_arch_sparc_mk))
$(shell mkdir -p ${arch_sparc_OBJ_DIR})

CPPFLAGS := $(CPPFLAGS) -I$(MAKEFILE_DIR_arch_sparc_mk)

# C sources (explicit; architecture-portable core)
arch_sparc_CSRCS := smp.c atomic.c ctx.c timer.c trap.c pmap_as.c
arch_sparc_COBJS := $(patsubst %.c,$(arch_sparc_OBJ_DIR)/%.o,$(arch_sparc_CSRCS))

# All kernel assembly lives under arch/ (asmble.md)
arch_sparc_ASMSRC := locore.s usermode_asm.s kswitch.s system.asm smp_ipi.s
arch_sparc_ASMOBJS := $(patsubst %.s,$(arch_sparc_OBJ_DIR)/%.o,$(arch_sparc_ASMSRC))

arch_sparc_OBJS := $(arch_sparc_COBJS) $(arch_sparc_ASMOBJS)

# ap_tramp.s is linked on its own; smp.c only needs its start/end markers.
arch_sparc_RAW := ap_tramp.s
