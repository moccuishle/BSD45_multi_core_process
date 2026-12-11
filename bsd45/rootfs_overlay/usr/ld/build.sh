#!/bin/sh
#
# build.sh - build ld(1) on BSD45 itself, with nothing but the tools that
# live in this machine's /usr/bin and /usr/lib:
#
#	cpp	preprocess
#	ccom	compile      (pcc i386 back end, or CC=gcc)
#	as	assemble
#	ld	link         (this linker, already installed)
#	/usr/lib/libc.a, /usr/lib/crt0.o
#
# This linker reads both the BSD a.out objects the guest assembler writes
# and i386 ELF32 relocatable objects, and it emits BSD45 ELF32 executables.
#
# 中文：在 BSD45 本机编译 ld：cpp 预处理、ccom 编译、as 汇编、ld 链接。
# 本 ld 既能读 gas 生成的 a.out 目标文件，也能读 i386 ELF32 目标文件，
# 输出 BSD45 内核可直接执行的 ELF32 可执行文件。

set -e

CC=${CC:-ccom}
CPP=${CPP:-cpp}
AS=${AS:-as}
LD=${LD:-ld}
CFLAGS=${CFLAGS:-"-I."}
LIBS=${LIBS:-/usr/lib/libc.a}
CRT=${CRT:-/usr/lib/crt0.o}

SRCS="ld cplus-dem"

objs=

for f in $SRCS; do
	$CPP $CFLAGS $f.c > $f.i
	$CC $f.i $f.s
	$AS -o $f.o $f.s
	objs="$objs $f.o"
done

$LD -o ld $CRT $objs $LIBS
echo "built ld"
