#!/bin/sh
export PAL_DISABLE_ASSERTS=1
cd /mnt/sscli/pal-c89/unix
/bin/rm -f obj/misc/miscpalapi.o librotor_pal.a
TMPDIR=/mnt/tmp /bin/make -j6 -f makefile.bsd45 > /mnt/tmp/pal_build.log 2>&1
echo PAL_RC=$?
cd /mnt/edg30
/bin/rm -f /mnt/tmp/wave3/sccomp/compiler.o
TMPDIR=/mnt/tmp /bin/make -j6 -k -f makefile.wave3 > /mnt/tmp/wave3_make.out 2>&1
echo W3_RC=$?
TMPDIR=/mnt/tmp /bin/sh /mnt/edg30/link_csc.sh > /mnt/tmp/link_csc.log 2>&1
echo LINK_CSC_RC=$?
tail -5 /mnt/tmp/link_csc.log
sh /mnt/edg30/test_csc.sh
