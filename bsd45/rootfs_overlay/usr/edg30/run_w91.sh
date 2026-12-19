#!/bin/sh
export PAL_DISABLE_ASSERTS=1
cd /mnt/edg30
echo W91_BUILD
/bin/rm -f /mnt/tmp/clr/vm/appdomain.o /mnt/tmp/clr/vm/ceemain.o
TMPDIR=/mnt/tmp /bin/make -j6 -k -f makefile.clr DIRS="vm" > /mnt/tmp/w91_clr.out 2>&1
echo CLR_RC=$?
TMPDIR=/mnt/tmp /usr/bin/gcc -c -o /mnt/tmp/run_host.o /mnt/edg30/stubs/run_host.c > /mnt/tmp/w91_cc.out 2>&1
echo HOST_CC_RC=$?
cat /mnt/tmp/w91_cc.out
echo W91_RELINK
TMPDIR=/mnt/tmp /bin/sh /mnt/edg30/link_cee.sh > /mnt/tmp/w91_link_cee.out 2>&1
echo LINK_CEE_RC=$?
echo W91_LINK
TMPDIR=/mnt/tmp /usr/bin/gcc -Wl,--allow-multiple-definitions /mnt/tmp/cee_partial.o /mnt/tmp/fjit/fjit/fjit.o /mnt/tmp/fjit/fjit/fjitcompiler.o /mnt/tmp/fjit/fjit/fjitencode.o /mnt/tmp/fjit/fjit/fjitverifier.o /mnt/tmp/fjit/fjit/x86fjitasm.o /mnt/tmp/run_host.o /mnt/edg30/libedgrt.a /mnt/sscli/pal-c89/unix/librotor_pal.a -o /mnt/tmp/runtime_wks > /mnt/tmp/w91_link.out 2>&1
echo HOST_LINK_RC=$?
tail -12 /mnt/tmp/w91_link.out
echo W91_RUN
cd /mnt/tmp
/mnt/tmp/runtime_wks /mnt/tmp/hello.exe > /mnt/tmp/w91_run.out 2>&1
echo HOST_RUN_RC=$?
cat /mnt/tmp/w91_run.out
echo W91_DONE
