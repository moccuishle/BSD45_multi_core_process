#!/bin/sh
export PATH=/usr/bin:/bin:$PATH
export PAL_DISABLE_ASSERTS=1
export TMPDIR=/mnt/tmp
cd /mnt/edg30
echo S587F_START
rm -f /mnt/tmp/fjit/fjit/fjitcompiler.o
TMPDIR=/mnt/tmp /bin/make -f /mnt/edg30/makefile.fjit /mnt/tmp/fjit/fjit/fjitcompiler.o
echo S587F_FJIT_RC=$?
cd /mnt/tmp
gcc -Wl,--allow-multiple-definitions \
  /mnt/tmp/cee_partial.o \
  /mnt/tmp/fjit/fjit/fjit.o \
  /mnt/tmp/fjit/fjit/fjitcompiler.o \
  /mnt/tmp/fjit/fjit/fjitencode.o \
  /mnt/tmp/fjit/fjit/fjitverifier.o \
  /mnt/tmp/fjit/fjit/x86fjitasm.o \
  /mnt/tmp/rt_ctors.o \
  /mnt/edg30/libedgrt.a \
  /mnt/sscli/pal-c89/unix/librotor_pal.a \
  /mnt/tmp/s585_override.o \
  /mnt/tmp/run_host_new.o \
  -o /mnt/tmp/runtime_wks_s587
echo S587F_LINK_RC=$?
cp /mnt/tmp/runtime_wks_s587 /mnt/tmp/runtime_wks
rm -rf /tmp/.rotor-pal-* /mnt/tmp/.rotor-pal-*
/mnt/tmp/csc_wks -nologo -out:/mnt/tmp/s586test.exe /mnt/edg30/s586test.cs > /mnt/tmp/f_c586.log 2>&1
echo S587F_C586_RC=$?
rm -rf /tmp/.rotor-pal-* /mnt/tmp/.rotor-pal-*
/mnt/tmp/csc_wks -nologo -out:/mnt/tmp/s587test.exe /mnt/edg30/s587test.cs > /mnt/tmp/f_c587.log 2>&1
echo S587F_C587_RC=$?
tail -5 /mnt/tmp/f_c587.log
rm -rf /tmp/.rotor-pal-* /mnt/tmp/.rotor-pal-*
/mnt/tmp/csc_wks -nologo -out:/mnt/tmp/s585test.exe /mnt/edg30/s585test.cs > /mnt/tmp/f_c585.log 2>&1
echo S587F_C585_RC=$?
rm -rf /tmp/.rotor-pal-* /mnt/tmp/.rotor-pal-*
/mnt/tmp/csc_wks -nologo -out:/mnt/tmp/s583test.exe /mnt/edg30/s583test.cs > /mnt/tmp/f_c583.log 2>&1
echo S587F_C583_RC=$?
rm -rf /tmp/.rotor-pal-* /mnt/tmp/.rotor-pal-*
/mnt/tmp/runtime_wks /mnt/tmp/hello.exe > /mnt/tmp/f_hello.log 2>&1
echo S587F_HELLO_RC=$?
grep "Hello from BSD45 C#" /mnt/tmp/f_hello.log && echo S587F_HELLO_OK || echo S587F_HELLO_BAD
echo S587F_HELLO_JITM=$(grep -c "JITM" /mnt/tmp/f_hello.log)
rm -rf /tmp/.rotor-pal-* /mnt/tmp/.rotor-pal-*
/mnt/tmp/runtime_wks /mnt/tmp/bcltest.exe > /mnt/tmp/f_bcl.log 2>&1
echo S587F_BCL_RC=$?
grep "BCLTEST done" /mnt/tmp/f_bcl.log && echo S587F_BCL_OK || echo S587F_BCL_BAD
rm -rf /tmp/.rotor-pal-* /mnt/tmp/.rotor-pal-*
/mnt/tmp/runtime_wks /mnt/tmp/s586test.exe > /mnt/tmp/f_s586.log 2>&1
echo S587F_S586_RC=$?
grep "S586TEST done" /mnt/tmp/f_s586.log
rm -rf /tmp/.rotor-pal-* /mnt/tmp/.rotor-pal-*
/mnt/tmp/runtime_wks /mnt/tmp/s587test.exe > /mnt/tmp/f_s587.log 2>&1
echo S587F_S587_RC=$?
grep "FAIL" /mnt/tmp/f_s587.log
grep "S587TEST done" /mnt/tmp/f_s587.log
echo S587F_S587_JITM=$(grep -c "JITM" /mnt/tmp/f_s587.log)
rm -rf /tmp/.rotor-pal-* /mnt/tmp/.rotor-pal-*
/mnt/tmp/runtime_wks /mnt/tmp/s585test.exe > /mnt/tmp/f_s585.log 2>&1
echo S587F_S585_RC=$?
grep "S585TEST done" /mnt/tmp/f_s585.log
rm -rf /tmp/.rotor-pal-* /mnt/tmp/.rotor-pal-*
/mnt/tmp/runtime_wks /mnt/tmp/s583test.exe > /mnt/tmp/f_s583.log 2>&1
echo S587F_S583_RC=$?
grep "S583TEST done" /mnt/tmp/f_s583.log
rm -rf /tmp/.rotor-pal-* /mnt/tmp/.rotor-pal-*
echo S587_FULL_DONE
