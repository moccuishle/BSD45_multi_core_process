#!/bin/sh
G=/mnt/edg30/gdb-4.7.LBL
echo W98_START
echo DF_MNT
df /mnt
echo DF_TMP
df /tmp
ls -l /tmp | head -20
cd $G/bfd
echo WC_ELF
wc -c elf.c
echo TAIL_ELF
tail -3 elf.c
echo CC_ELF
/usr/bin/gcc -O -c -I. -I../include elf.c -o /tmp/elf.o 2>&1
echo RC_CC=$?
ls -l /tmp/elf.o 2>&1
echo W98_DONE
