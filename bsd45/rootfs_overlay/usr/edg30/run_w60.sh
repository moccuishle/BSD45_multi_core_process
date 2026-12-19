#!/bin/sh
export PAL_DISABLE_ASSERTS=1
cd /mnt/edg30
TMPDIR=/mnt/tmp /bin/make -j6 -k -f makefile.wave3 > /mnt/tmp/wave3_make.out 2>&1
W3=$?
echo W3_RC=$W3
if [ $W3 -ne 0 ]; then
    tail -60 /mnt/tmp/wave3_make.out
    for f in /mnt/tmp/wave3/alink/dll/*.clr.log /mnt/tmp/wave3/alink/dll/*.gcc.log; do
        if [ -f "$f" ]; then
            echo "== $f"
            grep -n "error:" "$f" | head -20
            tail -15 "$f"
        fi
    done
fi
if [ $W3 -eq 0 ]; then
    TMPDIR=/mnt/tmp /bin/sh /mnt/edg30/link_csc.sh > /mnt/tmp/link_csc.log 2>&1
    LINK=$?
    echo LINK_CSC_RC=$LINK
    tail -30 /mnt/tmp/link_csc.log
    if [ $LINK -eq 0 ]; then
        sh /mnt/edg30/test_csc.sh
    fi
fi
