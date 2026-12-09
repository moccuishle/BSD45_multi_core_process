# config.mk - kernel/arm
#
# kbuild-style per-directory config (tc216 Makefile/config.mk style).
# THIS DIRECTORY PARTICIPATES IN THE KERNEL BUILD when ARCH=arm.
#
# generated from arch/i386/config.mk for the arm port.

MAKEFILE_DIR_arch_arm_mk := $(dir $(abspath $(lastword $(MAKEFILE_LIST))))
arch_arm_OBJ_DIR = $(patsubst ${MAKEFILE_DIR_project_mk}%,${OBJ_DIR}/%,$(MAKEFILE_DIR_arch_arm_mk))
$(shell mkdir -p ${arch_arm_OBJ_DIR})

CPPFLAGS := $(CPPFLAGS) -I$(MAKEFILE_DIR_arch_arm_mk)

# C sources (explicit; architecture-portable core)
arch_arm_CSRCS := smp.c atomic.c ctx.c timer.c trap.c pmap_as.c
arch_arm_COBJS := $(patsubst %.c,$(arch_arm_OBJ_DIR)/%.o,$(arch_arm_CSRCS))

# All kernel assembly lives under arch/ (asmble.md)
arch_arm_ASMSRC := locore.s usermode_asm.s vectors.s kswitch.s system.asm smp_ipi.s
arch_arm_ASMOBJS := $(patsubst %.s,$(arch_arm_OBJ_DIR)/%.o,$(arch_arm_ASMSRC))

arch_arm_OBJS := $(arch_arm_COBJS) $(arch_arm_ASMOBJS)

# ap_tramp.s is linked as a raw binary at 0x7000, not part of the kernel image.
arch_arm_RAW := ap_tramp.s
