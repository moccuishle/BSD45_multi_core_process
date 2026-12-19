#!/bin/sh
export PAL_DISABLE_ASSERTS=1
cd /mnt/edg30
echo W68_W1
/bin/rm -f /mnt/tmp/clr/utilcode/clrhost.o
TMPDIR=/mnt/tmp /bin/make -j6 -k -f makefile.clr /mnt/tmp/clr/utilcode/clrhost.o > /mnt/tmp/w68_w1.out 2>&1
echo W1_RC=$?
tail -5 /mnt/tmp/w68_w1.out
echo W68_W3
/bin/rm -f /mnt/tmp/wave3/scc/scc.o
TMPDIR=/mnt/tmp /bin/make -j6 -k -f makefile.wave3 /mnt/tmp/wave3/scc/scc.o > /mnt/tmp/w68_w3.out 2>&1
echo W3_RC=$?
tail -5 /mnt/tmp/w68_w3.out
TMPDIR=/mnt/tmp /bin/sh /mnt/edg30/link_cee.sh > /mnt/tmp/link_more.log 2>&1
echo LINK_CEE_RC=$?
tail -3 /mnt/tmp/link_more.log
TMPDIR=/mnt/tmp /bin/sh /mnt/edg30/link_csc.sh > /mnt/tmp/link_csc.log 2>&1
LINK=$?
echo LINK_CSC_RC=$LINK
tail -3 /mnt/tmp/link_csc.log
if [ $LINK -eq 0 ]; then
    echo W68_TEST
    /mnt/tmp/csc_wks -help > /mnt/tmp/csc_help.txt 2>&1
    echo W68_H_RC=$?
    /mnt/tmp/csc_wks -nologo -out:/mnt/tmp/hello.exe /mnt/edg30/hello.cs > /mnt/tmp/csc_hello.txt 2>&1
    echo W68_O_RC=$?
fi
echo W68_DONE
