#!/bin/sh
export PATH=/usr/bin:/bin:$PATH
cd /mnt/tmp
SS=/mnt/sscli
PALRT=$SS/palrt
PAL=$SS/pal-c89
IDL=$SS/prebuilt/idl
INCS="-I$PALRT/inc -I$PALRT/src -I$IDL -I$SS/hdr -I$PAL/inc -I$PAL/unix/include -I$PAL/unix -I$PAL/unix/map -I$PAL/unix/thread -I$PAL/unix/debug -I$PAL/unix/loader -I$PAL/unix/exception -I$PAL/unix/cruntime -I$PAL/unix/misc -I$PAL/unix/file -I$PAL/unix/handlemgr -I$PAL/unix/init -I$PAL/unix/locale -I$PAL/unix/memory -I$PAL/unix/poll -I$PAL/unix/shmemory -I$PAL/unix/socket -I$PAL/unix/sync -I$PAL/unix/arch/i386"
FLAGS="-D__signed=signed -D__inline=inline -DPLATFORM_UNIX -D_X86_ -DUNICODE -D_UNICODE -D_GNU_SOURCE -DHAVE_CONFIG_H --instantiate=used --variadic_macros --no_wchar_t_keyword -p"
TMPDIR=/mnt/tmp /mnt/edg30/cfe $FLAGS $INCS --gen_c_file_name=/mnt/tmp/decimal.int.c $PALRT/src/decimal.cpp > /mnt/tmp/decimal.cfe.log 2>&1
echo CFE_RC=$?
ls -l /mnt/tmp/decimal.int.c
sh /mnt/edg30/fix_eh_intc.sh /mnt/tmp/decimal.int.c
echo FIX_RC=$?
TMPDIR=/mnt/tmp /usr/bin/gcc -O -DPLATFORM_UNIX -D_X86_ -DUNICODE -D_UNICODE -D_GNU_SOURCE -DHAVE_CONFIG_H -I/mnt/edg30/c89inc $INCS -c /mnt/tmp/decimal.int.c -o /mnt/tmp/decimal_new.o > /mnt/tmp/decimal.gcc.log 2>&1
echo GCC_RC=$?
echo S583T13_DONE
