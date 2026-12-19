#!/bin/sh
export PAL_DISABLE_ASSERTS=1
cd /mnt/edg30
echo W95_CC
/usr/bin/gcc -o /mnt/tmp/test_ptrace /mnt/edg30/test_ptrace.c > /mnt/tmp/w95_cc.out 2>&1
echo CC_RC=$?
cat /mnt/tmp/w95_cc.out
echo W95_RUN
/mnt/tmp/test_ptrace
echo RUN_RC=$?
echo W95_DONE
