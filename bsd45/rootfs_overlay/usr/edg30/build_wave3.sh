#!/bin/sh
cd /mnt/edg30
/bin/mkdir -p /mnt/tmp /mnt/tmp/wave3
echo W3_START
TMPDIR=/mnt/tmp /bin/make -j6 -k -f makefile.wave3 > /mnt/tmp/wave3_make.out 2>&1
echo "W3_RC=$?"
echo W3_ALLDONE_0
