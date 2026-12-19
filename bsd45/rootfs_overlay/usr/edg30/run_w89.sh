#!/bin/sh
export PAL_DISABLE_ASSERTS=1
cd /mnt/edg30
echo W89_HOST_CC
TMPDIR=/mnt/tmp /usr/bin/gcc -c -o /mnt/tmp/run_host.o /mnt/edg30/stubs/run_host.c > /mnt/tmp/w89_cc.out 2>&1
echo HOST_CC_RC=$?
cat /mnt/tmp/w89_cc.out
echo W89_RELINK
TMPDIR=/mnt/tmp /bin/sh /mnt/edg30/link_cee.sh > /mnt/tmp/w89_link_cee.out 2>&1
echo LINK_CEE_RC=$?
tail -8 /mnt/tmp/w89_link_cee.out
echo W89_LINK
TMPDIR=/mnt/tmp /usr/bin/gcc -Wl,--allow-multiple-definitions /mnt/tmp/cee_partial.o /mnt/tmp/fjit/fjit/fjit.o /mnt/tmp/fjit/fjit/fjitcompiler.o /mnt/tmp/fjit/fjit/fjitencode.o /mnt/tmp/fjit/fjit/fjitverifier.o /mnt/tmp/fjit/fjit/x86fjitasm.o /mnt/tmp/run_host.o /mnt/edg30/libedgrt.a /mnt/sscli/pal-c89/unix/librotor_pal.a -o /mnt/tmp/runtime_wks > /mnt/tmp/w89_link.out 2>&1
echo HOST_LINK_RC=$?
tail -25 /mnt/tmp/w89_link.out
echo W89_RUN
cd /mnt/tmp
/mnt/tmp/runtime_wks /mnt/tmp/hello.exe > /mnt/tmp/w89_run.out 2>&1
echo HOST_RUN_RC=$?
cat /mnt/tmp/w89_run.out
echo W89_DONE
