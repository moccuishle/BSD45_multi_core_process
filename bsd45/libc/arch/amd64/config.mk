# config.mk - libc/arch/amd64
#
# Copyright (c) 2026 jialiang.  All rights reserved.
#
# Architecture-specific assembly for the userland C library.
# build_sh.ps1 reads these lists to select the objects for ARCH.
# 中文：用户态 C 库的 amd64 汇编对象列表，build_sh.ps1 的 amd64 目标读取。

# obj-y +=
obj-y += crt0.s
obj-y += jmp.s
obj-y += syscall.asm
obj-y += pthread.asm

# asm-y += (same list, explicit)
asm-y += crt0.s
asm-y += jmp.s
asm-y += syscall.asm
asm-y += pthread.asm
