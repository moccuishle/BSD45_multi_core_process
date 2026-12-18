#!/bin/sh
cd /mnt/sscli/pal-c89/unix
echo PALBUILD_START
/bin/rm -f librotor_pal.a
/bin/make -j6 -f makefile.bsd45 > /mnt/tmp/pal_build.log 2>&1
echo PALBUILD_RC=$?
tail -2 /mnt/tmp/pal_build.log
sh /mnt/edg30/test_probe.sh
sh /mnt/edg30/build_wave3.sh
export PAL_DISABLE_ASSERTS=1
sh /mnt/edg30/test_csc.sh
echo RUN39_DONE
