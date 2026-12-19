#!/bin/sh
export PAL_DISABLE_ASSERTS=1
cd /mnt/edg30
echo W77_HOST_CC
TMPDIR=/mnt/tmp /usr/bin/gcc -c -o /mnt/tmp/run_host.o /mnt/edg30/stubs/run_host.c > /mnt/tmp/w77_cc.out 2>&1
echo HOST_CC_RC=$?
cat /mnt/tmp/w77_cc.out
echo W77_HOST_LINK
TMPDIR=/mnt/tmp /usr/bin/gcc -Wl,--allow-multiple-definitions /mnt/tmp/cee_partial.o /mnt/tmp/run_host.o /mnt/edg30/libedgrt.a /mnt/sscli/pal-c89/unix/librotor_pal.a -o /mnt/tmp/runtime_wks > /mnt/tmp/w77_link.out 2>&1
echo HOST_LINK_RC=$?
tail -20 /mnt/tmp/w77_link.out
echo W77_HOST_RUN
cd /mnt/tmp
/mnt/tmp/runtime_wks /mnt/tmp/hello.exe > /mnt/tmp/w77_run.out 2>&1
echo HOST_RUN_RC=$?
cat /mnt/tmp/w77_run.out
echo W77_DONE
