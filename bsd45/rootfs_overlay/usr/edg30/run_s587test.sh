#!/bin/sh
export PATH=/usr/bin:/bin:$PATH
export PAL_DISABLE_ASSERTS=1
export TMPDIR=/mnt/tmp
cd /mnt/tmp
rm -rf /tmp/.rotor-pal-* /mnt/tmp/.rotor-pal-*
/mnt/tmp/csc_wks -nologo -out:/mnt/tmp/s587test.exe /mnt/edg30/s587test.cs > /mnt/tmp/w587_csc.log 2>&1
rc=$?
echo W587_CSC_RC=$rc
if [ $rc -ne 0 ]; then cat /mnt/tmp/w587_csc.log; fi
rm -rf /tmp/.rotor-pal-* /mnt/tmp/.rotor-pal-*
/mnt/tmp/runtime_wks /mnt/tmp/s587test.exe > /mnt/tmp/w587_s587.log 2>&1
echo W587_S587_RC=$?
grep "PASS " /mnt/tmp/w587_s587.log
grep "FAIL " /mnt/tmp/w587_s587.log
grep "S587TEST done" /mnt/tmp/w587_s587.log
echo W587_S587_JITM=$(grep -c "JITM" /mnt/tmp/w587_s587.log)
echo PROG_BEGIN
cat /mnt/tmp/s587_prog.txt
echo PROG_END
rm -rf /tmp/.rotor-pal-* /mnt/tmp/.rotor-pal-*
echo S587TEST_RUN_DONE
