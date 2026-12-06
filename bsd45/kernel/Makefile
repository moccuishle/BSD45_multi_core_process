# current file directory
MAKEFILE_DIR_project_mk := $(dir $(abspath $(lastword $(MAKEFILE_LIST))))
.DEFAULT_GOAL = all

# ---------------------------------------------------------------------------
# BSD45 kernel kbuild-style build (tc216 Makefile/config.mk style).
#
# Toolchain flow (matches the Windows build_kernel.ps1 "PE" mode, now on
# Ubuntu with the MinGW i686 cross toolchain):
#   gcc   -> PE/COFF object files (.o)
#   ld    -> link objects into kernel.pe  (i386pe, two passes for _end etc.)
#   objcopy -> convert kernel.pe to bsd45.elf (elf32-i386)
#
# Each source subdirectory contributes its objects through its own config.mk;
# objects are placed in build/obj/<subdir>/ by directory name.
# `make` alone performs a self-contained build.  Headers, assym.s and embed.c
# are checked-in files now; prepare only verifies that they exist (S506).
# ---------------------------------------------------------------------------

# build options
ARCH ?= i386
DEBUG ?= n

# MinGW i686 cross toolchain: gcc emits PE/COFF, ld speaks i386pe,
# objcopy converts PE -> ELF32.
CROSS ?= i686-w64-mingw32-
CC      := $(CROSS)gcc
LD      := $(CROSS)ld
OBJCOPY := $(CROSS)objcopy
OBJDUMP := $(CROSS)objdump
AR      := $(CROSS)ar

# build paths (shared with build_kernel.ps1/.sh)
BUILD_DIR ?= $(abspath $(MAKEFILE_DIR_project_mk)/../build)
OBJ_DIR   ?= $(BUILD_DIR)/obj
KERNEL_PE := $(BUILD_DIR)/kernel.pe
KERNEL_ELF:= $(BUILD_DIR)/bsd45.elf
$(shell mkdir -p $(OBJ_DIR))

# flags (freestanding 32-bit i386; -fleading-underscore for PE/COFF nameing)
CPPFLAGS += -nostdinc \
    -I$(MAKEFILE_DIR_project_mk)/arch/$(ARCH)/include \
    -I$(MAKEFILE_DIR_project_mk) \
    -I$(MAKEFILE_DIR_project_mk)/include \
    -I$(MAKEFILE_DIR_project_mk)/include/sys \
    -I$(MAKEFILE_DIR_project_mk)/include/machine \
    -I$(MAKEFILE_DIR_project_mk)/arch \
    -I$(MAKEFILE_DIR_project_mk)/arch/$(ARCH) \
    -I$(MAKEFILE_DIR_project_mk)/fs \
    -I$(MAKEFILE_DIR_project_mk)/driver \
    -I$(MAKEFILE_DIR_project_mk)/net \
    -I$(MAKEFILE_DIR_project_mk)/include/sys \
    -isystem /usr/lib/gcc/i686-w64-mingw32/13-win32/include

CFLAGS += -m32 -std=gnu89 -O2 -ffreestanding -fleading-underscore \
    -fno-pie -fno-pic -fcommon -fno-builtin -fno-stack-protector \
    -fno-asynchronous-unwind-tables -fno-unwind-tables \
    -fno-tree-loop-distribute-patterns -march=i386 \
    -mno-sse -mno-sse2 -mno-mmx -mno-avx -mno-ms-bitfields \
    -mpreferred-stack-boundary=2 -ffunction-sections -fdata-sections \
    -DKERNEL -DARCH_$(ARCH)

ifeq (${DEBUG}, y)
CFLAGS += -O0 -g
endif

ASMFLAGS := -m32 -c -x assembler-with-cpp -nostdinc -DKERNEL -DLOCORE \
    -I$(MAKEFILE_DIR_project_mk)/arch/$(ARCH)/include \
    -I$(MAKEFILE_DIR_project_mk)/include \
    -I$(MAKEFILE_DIR_project_mk)/include/sys \
    -I$(MAKEFILE_DIR_project_mk)/include/machine \
    -I$(MAKEFILE_DIR_project_mk)/arch \
    -I$(MAKEFILE_DIR_project_mk)/arch/$(ARCH) \
    -I$(MAKEFILE_DIR_project_mk)/fs \
    -I$(MAKEFILE_DIR_project_mk)/driver \
    -I$(MAKEFILE_DIR_project_mk)/net

# ---------------------------------------------------------------------------
define PREPARE_SCRIPT
#!/usr/bin/env bash
# prepare.sh - S506: the Makefile no longer stages or generates headers.
# Every input is a real file in the tree; this target only verifies them.
set -u
ws="$(abspath $(MAKEFILE_DIR_project_mk)/..)"
src="$$ws/kernel"
arch="$(ARCH)"
[ -d "$$src/arch/$$arch/include/machine" ] || {
    echo "missing $$src/arch/$$arch/include/machine" >&2; exit 1; }
for f in "$$src/arch/$$arch/include/assym.s" "$$src/arch/$$arch/include/vector.s"; do
    [ -s "$$f" ] || { echo "missing $$f" >&2; exit 1; }
done
[ -f "$$src/arch/$$arch/embed.c" ] || {
    echo "missing $$src/arch/$$arch/embed.c" >&2; exit 1; }
echo "[prepare] checked-in inputs OK ($$arch)"
endef

# preparation: verify the checked-in headers, assym.s, vector.s and embed.c
# ---------------------------------------------------------------------------
.PHONY: prepare
prepare:
	@echo "---------------------[prepare]---------------------------------------"
	$(file >$(BUILD_DIR)/.prepare.gen.sh,$(PREPARE_SCRIPT))
	@bash $(BUILD_DIR)/.prepare.gen.sh

# ---------------------------------------------------------------------------
# include kernel module config.mk files (each dir contributes *_OBJS)
# ---------------------------------------------------------------------------
include $(MAKEFILE_DIR_project_mk)/lib/config.mk
OBJS += $(lib_OBJS)
include $(MAKEFILE_DIR_project_mk)/sys/config.mk
OBJS += $(sys_OBJS)
include $(MAKEFILE_DIR_project_mk)/thread/config.mk
OBJS += $(thread_OBJS)
include $(MAKEFILE_DIR_project_mk)/fs/config.mk
OBJS += $(fs_OBJS)
include $(MAKEFILE_DIR_project_mk)/fs/jlfs/config.mk
OBJS += $(jlfs_OBJS)
include $(MAKEFILE_DIR_project_mk)/driver/config.mk
OBJS += $(driver_OBJS)
include $(MAKEFILE_DIR_project_mk)/vm/config.mk
OBJS += $(vm_OBJS)
include $(MAKEFILE_DIR_project_mk)/arch/config.mk
OBJS += $(arch_OBJS)

# embed.o is compiled from the checked-in arch/$(ARCH)/embed.c
EMBED_OBJ := $(OBJ_DIR)/embed.o
OBJS += $(EMBED_OBJ)

# strip duplicate items
OBJS := $(sort $(OBJS))

# all objects depend on the input check
$(OBJS): | prepare

$(EMBED_OBJ): $(MAKEFILE_DIR_project_mk)/arch/$(ARCH)/embed.c
	@echo ---------------------[build $<]----------------------------------
	$(CC) $(CFLAGS) -c $(CPPFLAGS) $< -o $@

# ---------------------------------------------------------------------------
# targets: PE link (two passes for _end/_edata/_etext) then objcopy to ELF
# ---------------------------------------------------------------------------
all: $(KERNEL_ELF)

LDFLAGS := -m i386pe --image-base 0xFE000000 -Ttext 0xFE001000 \
    --subsystem console -e start --gc-sections --disable-reloc-section \
    --file-alignment 0x1000 --section-alignment 0x1000

# pass 1: discover the section layout with harmless symbols
$(KERNEL_PE): $(OBJS)
	@echo "---------------------[link PE pass1 $@]------------------------------"
	$(LD) $(LDFLAGS) --defsym _end=0xFE080000 --defsym _edata=0xFE040000 \
	    --defsym _etext=0xFE040000 -o $@ $(OBJS) 2>&1 | head -40
	@END=$$($(OBJDUMP) -h $@ | awk "/^ *[0-9]+ *\.(text|data|bss)/ { \
	    sz=strtonum(\"0x\"\$$3); va=strtonum(\"0x\"\$$4); \
	    if (\$$2==\".text\") t=va+sz; \
	    if (\$$2==\".bss\")  d=va; \
	    e=va+sz; if (e>m) m=e } END { \
	    end=int((m+4095)/4096)*4096; \
	    if (t==0) t=4261562368; if (d==0) d=m; \
	    printf \"%x %x %x\", end, d, t }"); \
	set -- $$END; \
	echo "  _end=0x$$1 _edata=0x$$2 _etext=0x$$3"; \
	echo "---------------------[link PE pass2 $@]------------------------------"; \
	$(LD) $(LDFLAGS) --defsym _end=0x$$1 --defsym _edata=0x$$2 \
	    --defsym _etext=0x$$3 -o $@ $(OBJS) 2>&1 | head -40

$(KERNEL_ELF): $(KERNEL_PE)
	@echo "---------------------[objcopy -> ELF $@]-----------------------------"
	$(OBJCOPY) -O elf32-i386 -R .idata -R .reloc $< $@
	@file $@

clean::
	rm -f $(OBJS) $(KERNEL_PE) $(KERNEL_ELF)
