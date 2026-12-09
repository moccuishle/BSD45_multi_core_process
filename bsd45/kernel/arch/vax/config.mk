# config.mk - kernel/arch/vax
#
# kbuild-style per-directory config (tc216 Makefile/config.mk style).
# THIS DIRECTORY PARTICIPATES IN THE KERNEL BUILD when ARCH=vax.
#
# Rebuilt from arch/i386/config.mk for the vax port, replacing the 4.5BSD
# metadata that used to live here: those files listed sources the BSD45 build
# never compiled.

MAKEFILE_DIR_arch_vax_mk := $(dir $(abspath $(lastword $(MAKEFILE_LIST))))
arch_vax_OBJ_DIR = $(patsubst ${MAKEFILE_DIR_project_mk}%,${OBJ_DIR}/%,$(MAKEFILE_DIR_arch_vax_mk))
$(shell mkdir -p ${arch_vax_OBJ_DIR})

CPPFLAGS := $(CPPFLAGS) -I$(MAKEFILE_DIR_arch_vax_mk)

# C sources (explicit; architecture-portable core)
arch_vax_CSRCS := smp.c atomic.c ctx.c timer.c trap.c pmap_as.c
arch_vax_COBJS := $(patsubst %.c,$(arch_vax_OBJ_DIR)/%.o,$(arch_vax_CSRCS))

# All kernel assembly lives under arch/ (asmble.md)
arch_vax_ASMSRC := locore.s usermode_asm.s kswitch.s system.asm smp_ipi.s
arch_vax_ASMOBJS := $(patsubst %.s,$(arch_vax_OBJ_DIR)/%.o,$(arch_vax_ASMSRC))

arch_vax_OBJS := $(arch_vax_COBJS) $(arch_vax_ASMOBJS)

# ap_tramp.s is linked on its own; smp.c only needs its start/end markers.
arch_vax_RAW := ap_tramp.s
