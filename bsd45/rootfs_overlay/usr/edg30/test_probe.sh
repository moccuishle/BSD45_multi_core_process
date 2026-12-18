#!/bin/sh
export PAL_DISABLE_ASSERTS=1
cd /mnt/tmp
echo PAL_T_START
/usr/bin/gcc -O -c /mnt/edg30/pal_probe.c -o /mnt/tmp/pal_probe.o > /mnt/tmp/pal_probe_build.log 2>&1
echo BUILD_RC=$?
/usr/bin/gcc -O -c /mnt/edg30/stubs/csc_stubs.c -o /mnt/tmp/csc_stubs.o >> /mnt/tmp/pal_probe_build.log 2>&1
echo STUBS_RC=$?
if [ -f /mnt/tmp/pal_probe.o ]; then
    /usr/bin/gcc -Wl,--allow-multiple-definitions /mnt/tmp/cee_partial.o /mnt/tmp/csc_stubs.o /mnt/tmp/pal_probe.o /mnt/edg30/libedgrt.a /mnt/sscli/pal-c89/unix/librotor_pal.a -o /mnt/tmp/pal_probe >> /mnt/tmp/pal_probe_build.log 2>&1
    echo LINK_RC=$?
fi
cat /mnt/tmp/pal_probe_build.log
if [ -f /mnt/tmp/pal_probe ]; then
    /mnt/tmp/pal_probe 1
    echo P1_RC=$?
    /mnt/tmp/pal_probe 0
    echo P0_RC=$?
fi
echo PAL_T_DONE
