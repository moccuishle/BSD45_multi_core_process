#!/bin/sh
export PAL_DISABLE_ASSERTS=1
echo W61_PALRT_START
/bin/rm -f /mnt/tmp/more/palrt/src/loadstring.o
cd /mnt/edg30
TMPDIR=/mnt/tmp /bin/make -j6 -k -f makefile.more > /mnt/tmp/more_make_w61.out 2>&1
echo MORE_RC=$?
tail -5 /mnt/tmp/more_make_w61.out
if [ ! -f /mnt/tmp/more/palrt/src/loadstring.o ]; then
    echo MORE_LOADSTRING_FAIL
    for f in /mnt/tmp/more/palrt/src/loadstring.int.c.clr.log /mnt/tmp/more/palrt/src/loadstring.int.c.gcc.log; do
        if [ -f "$f" ]; then echo "== $f"; tail -30 "$f"; fi
    done
fi
cd /mnt/edg30
TMPDIR=/mnt/tmp /bin/sh /mnt/edg30/link_cee.sh > /mnt/tmp/link_cee_w61.log 2>&1
echo LINK_CEE_RC=$?
tail -15 /mnt/tmp/link_cee_w61.log
cd /mnt/edg30
TMPDIR=/mnt/tmp /bin/make -j6 -k -f makefile.wave3 > /mnt/tmp/wave3_make.out 2>&1
W3=$?
echo W3_RC=$W3
if [ $W3 -ne 0 ]; then
    tail -40 /mnt/tmp/wave3_make.out
    for f in /mnt/tmp/wave3/alink/merge/*.clr.log /mnt/tmp/wave3/alink/merge/*.gcc.log; do
        if [ -f "$f" ]; then echo "== $f"; grep -n "error:" "$f" | head -20; tail -15 "$f"; fi
    done
fi
cd /mnt/edg30
TMPDIR=/mnt/tmp /usr/bin/gcc -O -c /mnt/edg30/stubs/csc_stubs.c -o /mnt/tmp/csc_stubs.o > /mnt/tmp/csc_stubs_w61.log 2>&1
echo CSC_STUBS_RC=$?
tail -15 /mnt/tmp/csc_stubs_w61.log
if [ $W3 -eq 0 ]; then
    cd /mnt/edg30
    TMPDIR=/mnt/tmp /bin/sh /mnt/edg30/link_csc.sh > /mnt/tmp/link_csc.log 2>&1
    LINK=$?
    echo LINK_CSC_RC=$LINK
    tail -30 /mnt/tmp/link_csc.log
    if [ $LINK -eq 0 ]; then
        sh /mnt/edg30/test_csc.sh
    fi
fi
echo W61_DONE
