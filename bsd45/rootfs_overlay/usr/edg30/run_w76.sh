#!/bin/sh
export PAL_DISABLE_ASSERTS=1
cd /mnt/edg30
echo W76_CLRHOST
/bin/rm -f /mnt/tmp/clr/utilcode/clrhost.o
TMPDIR=/mnt/tmp /bin/make -j6 -k -f makefile.clr DIRS="utilcode" > /mnt/tmp/w76_clr.out 2>&1
echo CLRHOST_RC=$?
tail -4 /mnt/tmp/w76_clr.out
echo W76_MORE
sh /mnt/edg30/build_more.sh
echo W76_WAVE2
sh /mnt/edg30/build_wave2.sh
echo W76_WAVE3
sh /mnt/edg30/build_wave3.sh
echo W76_TEST
sh /mnt/edg30/test_csc.sh
echo W76_DONE
