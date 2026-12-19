#!/bin/sh
export PAL_DISABLE_ASSERTS=1
/bin/mkdir -p /mnt/tmp /mnt/tmp/clr/utilcode /mnt/tmp/clr/vm /mnt/tmp/clr/vm/i386 /mnt/tmp/more /mnt/tmp/wave2 /mnt/tmp/wave3
cd /mnt/sscli/pal-c89/unix
/bin/rm -f librotor_pal.a obj/misc/miscpalapi.o
echo G2_STEP_PAL
TMPDIR=/mnt/tmp /bin/make -j6 -f makefile.bsd45 > /mnt/tmp/pal_build.log 2>&1
echo PAL_RC=$?
tail -3 /mnt/tmp/pal_build.log
cd /mnt/edg30
echo G2_STEP_CLR
/bin/rm -f /mnt/tmp/clr/utilcode/util.o /mnt/tmp/clr/utilcode/clrhost.o
TMPDIR=/mnt/tmp /bin/make -j6 -k -f makefile.clr > /mnt/tmp/clr_build.out 2>&1
echo CLR_RC=$?
tail -3 /mnt/tmp/clr_build.out
echo G2_STEP_MORE
sh /mnt/edg30/build_more.sh
echo G2_STEP_WAVE2
sh /mnt/edg30/build_wave2.sh
echo G2_STEP_WAVE3
sh /mnt/edg30/build_wave3.sh
echo G2_STEP_TEST
sh /mnt/edg30/test_csc.sh
echo G2_$(echo DONE)
