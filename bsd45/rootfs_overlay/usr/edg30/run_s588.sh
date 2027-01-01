#!/bin/sh
# S588 full regression after relinking runtime_wks with lc_socket.o.
export PATH=/usr/bin:/bin:$PATH
export PAL_DISABLE_ASSERTS=1
export TMPDIR=/mnt/tmp
cd /mnt/tmp
echo S588F_START
rm -rf /tmp/.rotor-pal-* /mnt/tmp/.rotor-pal-*
/mnt/tmp/runtime_wks /mnt/tmp/hello.exe > /mnt/tmp/f588_hello.log 2>&1
echo S588F_HELLO_RC=$?
grep "Hello from BSD45 C#" /mnt/tmp/f588_hello.log && echo S588F_HELLO_OK || echo S588F_HELLO_BAD
rm -rf /tmp/.rotor-pal-* /mnt/tmp/.rotor-pal-*
/mnt/tmp/runtime_wks /mnt/tmp/bcltest.exe > /mnt/tmp/f588_bcl.log 2>&1
echo S588F_BCL_RC=$?
grep "BCLTEST done" /mnt/tmp/f588_bcl.log && echo S588F_BCL_OK || echo S588F_BCL_BAD
for t in s586test s587test s585test s583test s588test; do
    rm -rf /tmp/.rotor-pal-* /mnt/tmp/.rotor-pal-*
    /mnt/tmp/csc_wks -nologo -out:/mnt/tmp/$t.exe /mnt/edg30/$t.cs > /mnt/tmp/f588_c_$t.log 2>&1
    echo S588F_C_${t}_RC=$?
    rm -rf /tmp/.rotor-pal-* /mnt/tmp/.rotor-pal-*
    /mnt/tmp/runtime_wks /mnt/tmp/$t.exe > /mnt/tmp/f588_$t.log 2>&1
    echo S588F_${t}_RC=$?
    grep "FAIL " /mnt/tmp/f588_$t.log
    grep "TEST done" /mnt/tmp/f588_$t.log
done
rm -rf /tmp/.rotor-pal-* /mnt/tmp/.rotor-pal-*
echo S588_FULL_DONE
