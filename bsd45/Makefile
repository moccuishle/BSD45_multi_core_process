# BSD45 unified build entry.
#
#   make arch=x86        i386: full compile + link
#   make arch=arm        ARM:  objects only (cross)
#   make arch=amd64      amd64: objects only (cross)
#   make arch=mips       MIPS: objects + ELF link, boot test under QEMU
#   make link-arm        ARM: objects + ELF link (build/bsd45-arm.elf)
#   make link-amd64      amd64: objects + ELF link (build/bsd45-amd64.elf)
#   make test-mips       MIPS: run QEMU Malta, drive help/mem, check output
#
# Windows runs the PowerShell drivers, Ubuntu runs the bash drivers.  This
# file only dispatches; the build rules stay in build_kernel.* and
# tools/build_cross.*, so both hosts produce the same artifacts.
#
# JOBS=n forwards BSD45_JOBS to the underlying parallel compile.
# 中文：统一入口。Windows 走 PowerShell，Ubuntu 走 bash；构建规则仍在原脚本里，
# 本文件只做分发，保证两个宿主产出同一套对象。JOBS=n 透传并行度。

# Accept the documented lowercase `make arch=...` and `make ARCH=...`.
ifneq ($(strip $(arch)),)
ARCH := $(arch)
endif
ARCH ?= x86

ifneq ($(filter $(ARCH),x86 arm amd64 mips),$(ARCH))
$(error unsupported arch '$(ARCH)' (expected x86, arm, amd64 or mips))
endif

ifneq ($(strip $(JOBS)),)
export BSD45_JOBS := $(JOBS)
endif

ifeq ($(OS),Windows_NT)
HOST_OS := windows
else
HOST_OS := unix
endif

.PHONY: all x86 arm amd64 mips link-arm link-amd64 test-arm test-mips check

all: $(ARCH)

x86:
ifeq ($(HOST_OS),windows)
	powershell -NoProfile -ExecutionPolicy Bypass -File build_kernel.ps1
else
	bash build_kernel.sh
endif

arm:
ifeq ($(HOST_OS),windows)
	powershell -NoProfile -ExecutionPolicy Bypass -File tools/build_cross.ps1 -Arch arm
else
	bash tools/build_cross.sh arm
endif

amd64:
ifeq ($(HOST_OS),windows)
	powershell -NoProfile -ExecutionPolicy Bypass -File tools/build_cross.ps1 -Arch amd64
else
	bash tools/build_cross.sh amd64
endif

mips:
ifeq ($(HOST_OS),windows)
	CROSS_LINK=1 powershell -NoProfile -ExecutionPolicy Bypass -File tools/build_cross.ps1 -Arch mips
else
	CROSS_LINK=1 bash tools/build_cross.sh mips
endif

link-arm:
ifeq ($(HOST_OS),windows)
	CROSS_LINK=1 powershell -NoProfile -ExecutionPolicy Bypass -File tools/build_cross.ps1 -Arch arm
else
	CROSS_LINK=1 bash tools/build_cross.sh arm
endif

link-amd64:
ifeq ($(HOST_OS),windows)
	CROSS_LINK=1 powershell -NoProfile -ExecutionPolicy Bypass -File tools/build_cross.ps1 -Arch amd64
else
	CROSS_LINK=1 bash tools/build_cross.sh amd64
endif

test-arm:
ifeq ($(HOST_OS),windows)
	powershell -NoProfile -ExecutionPolicy Bypass -File tools/test_arm.ps1
else
	bash tools/test_arm.sh
endif

test-mips:
ifeq ($(HOST_OS),windows)
	powershell -NoProfile -ExecutionPolicy Bypass -File tools/test_mips.ps1
else
	bash tools/test_mips.sh
endif

check:
ifeq ($(HOST_OS),windows)
	powershell -NoProfile -ExecutionPolicy Bypass -File verify.ps1
else
	bash tools/check-x86-coupling.sh
endif
