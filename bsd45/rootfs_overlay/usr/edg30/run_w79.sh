#!/bin/sh
export PAL_DISABLE_ASSERTS=1
cd /mnt/edg30
echo W79_FJIT_BUILD
/bin/mkdir -p /mnt/tmp /mnt/tmp/fjit
TMPDIR=/mnt/tmp /bin/make -j6 -k -f makefile.fjit > /mnt/tmp/w78_fjit_make.out 2>&1
echo FJIT_RC=$?
tail -12 /mnt/tmp/w78_fjit_make.out
echo W79_CODEMAN
/bin/rm -f /mnt/tmp/clr/vm/codeman.o /mnt/tmp/clr/vm/fjit_eetwain.o
TMPDIR=/mnt/tmp /bin/make -j6 -k -f makefile.clr DIRS="vm" > /mnt/tmp/w78_codeman.out 2>&1
echo CODEMAN_RC=$?
tail -6 /mnt/tmp/w78_codeman.out
echo W79_HOST_CC
TMPDIR=/mnt/tmp /usr/bin/gcc -c -o /mnt/tmp/run_host.o /mnt/edg30/stubs/run_host.c > /mnt/tmp/w78_cc.out 2>&1
echo HOST_CC_RC=$?
echo W79_LINK
TMPDIR=/mnt/tmp /usr/bin/gcc -Wl,--allow-multiple-definitions /mnt/tmp/cee_partial.o /mnt/tmp/clr/vm/codeman.o /mnt/tmp/clr/vm/fjit_eetwain.o /mnt/tmp/fjit/fjit/fjit.o /mnt/tmp/fjit/fjit/fjitcompiler.o /mnt/tmp/fjit/fjit/fjitencode.o /mnt/tmp/fjit/fjit/fjitverifier.o /mnt/tmp/fjit/fjit/x86fjitasm.o /mnt/tmp/run_host.o /mnt/edg30/libedgrt.a /mnt/sscli/pal-c89/unix/librotor_pal.a -o /mnt/tmp/runtime_wks > /mnt/tmp/w78_link.out 2>&1
echo HOST_LINK_RC=$?
tail -25 /mnt/tmp/w78_link.out
echo W79_RUN
cd /mnt/tmp
echo W79_TMP_BEFORE
/bin/ls /mnt/tmp
/bin/rm -rf /mnt/tmp/.rotor-pal-0--1--1 /mnt/tmp/.rotor-0--1--1
echo W79_RM_RC=$?
echo W79_TMP_AFTER
/mnt/tmp/runtime_wks /mnt/tmp/hello.exe > /mnt/tmp/w78_run.out 2>&1
echo HOST_RUN_RC=$?
cat /mnt/tmp/w78_run.out
echo W79_DONE
