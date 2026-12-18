#!/bin/sh
cd /mnt/sscli/pal-c89/unix
echo PALBUILD_START
/bin/rm -f librotor_pal.a
/bin/make -j6 -f makefile.bsd45 > /mnt/tmp/pal_build.log 2>&1
echo PALBUILD_RC=$?
tail -6 /mnt/tmp/pal_build.log
cd /mnt/tmp
echo PAL_T_START
/usr/bin/gcc -O -c /mnt/edg30/pal_probe.c -o /mnt/tmp/pal_probe.o > /mnt/tmp/pal_probe_build.log 2>&1
echo BUILD_RC=$?
if [ -f /mnt/tmp/pal_probe.o ]; then
    /usr/bin/gcc -Wl,--allow-multiple-definitions /mnt/tmp/cee_partial.o /mnt/tmp/pal_probe.o /mnt/edg30/libedgrt.a /mnt/sscli/pal-c89/unix/librotor_pal.a -o /mnt/tmp/pal_probe >> /mnt/tmp/pal_probe_build.log 2>&1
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
