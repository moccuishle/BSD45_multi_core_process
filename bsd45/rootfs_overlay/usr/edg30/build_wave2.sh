#!/bin/sh
cd /mnt/edg30
/bin/mkdir -p /mnt/tmp /mnt/tmp/wave2
echo W2_START
TMPDIR=/mnt/tmp /bin/make -j6 -k -f makefile.wave2 > /mnt/tmp/wave2_make.out 2>&1
echo "W2_RC=$?"
echo W2_LINK
TMPDIR=/mnt/tmp /bin/sh /mnt/edg30/link_cee.sh > /mnt/tmp/link_more.log 2>&1
echo "LINK_RC=$?"
echo W2_ALLDONE_0
