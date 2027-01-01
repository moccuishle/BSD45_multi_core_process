#!/bin/sh
export PATH=/usr/bin:/bin:$PATH
export PAL_DISABLE_ASSERTS=1
export TMPDIR=/mnt/tmp
cd /mnt/tmp
echo S586_VERIFY_START
rm -rf /tmp/.rotor-pal-* /mnt/tmp/.rotor-pal-*
/mnt/tmp/runtime_wks /mnt/tmp/hello.exe > /mnt/tmp/v_hello.log 2>&1
echo V_HELLO_RC=$?
grep "Hello from BSD45 C#" /mnt/tmp/v_hello.log && echo V_HELLO_OK || echo V_HELLO_BAD
rm -rf /tmp/.rotor-pal-* /mnt/tmp/.rotor-pal-*
/mnt/tmp/runtime_wks /mnt/tmp/bcltest.exe > /mnt/tmp/v_bcl.log 2>&1
echo V_BCL_RC=$?
grep "BCLTEST done" /mnt/tmp/v_bcl.log && echo V_BCL_OK || echo V_BCL_BAD
rm -rf /tmp/.rotor-pal-* /mnt/tmp/.rotor-pal-*
/mnt/tmp/runtime_wks /mnt/tmp/s586test.exe > /mnt/tmp/v_s586.log 2>&1
echo V_S586_RC=$?
grep "S586TEST done" /mnt/tmp/v_s586.log
rm -rf /tmp/.rotor-pal-* /mnt/tmp/.rotor-pal-*
/mnt/tmp/csc_wks -nologo -out:/mnt/tmp/s585test.exe /mnt/edg30/s585test.cs > /mnt/tmp/v_csc585.log 2>&1
echo V_CSC585_RC=$?
rm -rf /tmp/.rotor-pal-* /mnt/tmp/.rotor-pal-*
/mnt/tmp/runtime_wks /mnt/tmp/s585test.exe > /mnt/tmp/v_s585.log 2>&1
echo V_S585_RC=$?
grep "S585TEST done" /mnt/tmp/v_s585.log
rm -rf /tmp/.rotor-pal-* /mnt/tmp/.rotor-pal-*
/mnt/tmp/csc_wks -nologo -out:/mnt/tmp/s583test.exe /mnt/edg30/s583test.cs > /mnt/tmp/v_csc583.log 2>&1
echo V_CSC583_RC=$?
rm -rf /tmp/.rotor-pal-* /mnt/tmp/.rotor-pal-*
/mnt/tmp/runtime_wks /mnt/tmp/s583test.exe > /mnt/tmp/v_s583.log 2>&1
echo V_S583_RC=$?
grep "S583TEST done" /mnt/tmp/v_s583.log
grep "FAIL" /mnt/tmp/v_s583.log
rm -rf /tmp/.rotor-pal-* /mnt/tmp/.rotor-pal-*
echo S586_VERIFY_DONE
