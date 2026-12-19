#!/bin/sh
G=/mnt/edg30/gdb-4.7.LBL
echo W99_START
cd $G/bfd
echo WC_ELF
wc elf.c
echo COPY_ELF
cat elf.c > /tmp/elf_copy.c
wc /tmp/elf_copy.c
echo CC_COPY
/usr/bin/gcc -O -c -I. -I../include /tmp/elf_copy.c -o /tmp/elf.o 2>&1
echo RC_CC_COPY=$?
echo CC_ORIG
/usr/bin/gcc -O -c -I. -I../include elf.c -o /tmp/elf2.o 2>&1
echo RC_CC_ORIG=$?
echo W99_DONE
