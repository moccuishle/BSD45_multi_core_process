#!/bin/sh
#
# build.sh - build as(1) on BSD45 itself, with nothing but the tools that
# live in this machine's /usr/bin and /usr/lib:
#
#	cpp	preprocess   (pcc is a separate preprocessor + compiler pair)
#	ccom	compile      (pcc i386 back end)
#	as	assemble     (this assembler, already installed)
#	ld	link         (a.out objects in, BSD45 ELF32 out)
#	/usr/lib/libc.a, /usr/lib/crt0.o
#
# 中文：在 BSD45 本机编译 as：cpp 预处理、ccom 编译、as 汇编、ld 链接
# （a.out 目标文件进，BSD45 ELF32 可执行文件出），最后接 libc.a。

set -e

CC=${CC:-ccom}
CPP=${CPP:-cpp}
AS=${AS:-as}
LD=${LD:-ld}
CFLAGS=${CFLAGS:-"-I. -Iconfig -DSIGTY=void -Derror=as_fatal -DNON_BROKEN_WORDS"}
LIBS=${LIBS:-/usr/lib/libc.a}
CRT=${CRT:-/usr/lib/crt0.o}

SRCS="app append as atof-generic bignum-copy expr flonum-const flonum-copy
      flonum-mult frags hash hex-value input-file input-scrub messages
      obstack output-file read subsegs symbols version write xmalloc
      xrealloc"

objs=

for f in $SRCS; do
	$CPP $CFLAGS $f.c > $f.i
	$CC $f.i $f.s
	$AS -o $f.o $f.s
	objs="$objs $f.o"
done

# The two machine dependent files live in config/.
for f in i386 atof-ieee; do
	$CPP $CFLAGS config/$f.c > $f.i
	$CC $f.i $f.s
	$AS -o $f.o $f.s
	objs="$objs $f.o"
done

$LD -o as $CRT $objs $LIBS
echo "built as"
