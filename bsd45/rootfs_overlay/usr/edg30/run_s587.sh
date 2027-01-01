#!/bin/sh
export PATH=/usr/bin:/bin:$PATH
export PAL_DISABLE_ASSERTS=1
export TMPDIR=/mnt/tmp
cd /mnt/edg30
echo S587_START
rm -f /mnt/tmp/fjit/fjit/fjitcompiler.o
TMPDIR=/mnt/tmp /bin/make -f /mnt/edg30/makefile.fjit /mnt/tmp/fjit/fjit/fjitcompiler.o
echo FJIT_CC_RC=$?
ls -l /mnt/tmp/fjit/fjit/fjitcompiler.o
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
echo RELINK_S587_LD=$?
cp /mnt/tmp/runtime_wks_s587 /mnt/tmp/runtime_wks
rm -rf /tmp/.rotor-pal-* /mnt/tmp/.rotor-pal-*
/mnt/tmp/runtime_wks /mnt/tmp/hello.exe > /mnt/tmp/w587_hello.log 2>&1
echo W587_HELLO_RC=$?
grep "Hello from BSD45 C#" /mnt/tmp/w587_hello.log && echo W587_HELLO_OK || echo W587_HELLO_BAD
echo W587_HELLO_JITM=$(grep -c "JITM" /mnt/tmp/w587_hello.log)
rm -rf /tmp/.rotor-pal-* /mnt/tmp/.rotor-pal-*
/mnt/tmp/runtime_wks /mnt/tmp/bcltest.exe > /mnt/tmp/w587_bcl.log 2>&1
echo W587_BCL_RC=$?
grep "BCLTEST done" /mnt/tmp/w587_bcl.log && echo W587_BCL_OK || echo W587_BCL_BAD
rm -rf /tmp/.rotor-pal-* /mnt/tmp/.rotor-pal-*
/mnt/tmp/runtime_wks /mnt/tmp/s586test.exe > /mnt/tmp/w587_s586.log 2>&1
echo W587_S586_RC=$?
grep "S586TEST done" /mnt/tmp/w587_s586.log
echo W587_S586_JITM=$(grep -c "JITM" /mnt/tmp/w587_s586.log)
rm -rf /tmp/.rotor-pal-* /mnt/tmp/.rotor-pal-*
/mnt/tmp/runtime_wks /mnt/tmp/s585test.exe > /mnt/tmp/w587_s585.log 2>&1
echo W587_S585_RC=$?
grep "S585TEST done" /mnt/tmp/w587_s585.log
echo W587_S585_JITM=$(grep -c "JITM" /mnt/tmp/w587_s585.log)
rm -rf /tmp/.rotor-pal-* /mnt/tmp/.rotor-pal-*
/mnt/tmp/runtime_wks /mnt/tmp/s583test.exe > /mnt/tmp/w587_s583.log 2>&1
echo W587_S583_RC=$?
grep "S583TEST done" /mnt/tmp/w587_s583.log
echo W587_S583_JITM=$(grep -c "JITM" /mnt/tmp/w587_s583.log)
rm -rf /tmp/.rotor-pal-* /mnt/tmp/.rotor-pal-*
echo S587_DONE
