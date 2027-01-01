#!/bin/sh
# S586: relink runtime_wks from the prebuilt snapshot objects using the
# binary-patched cee_partial.o (NDirect generic stub ret 12/28/36 cleanup),
# then compile and run s586test.cs.
# Run inside the BSD45 guest, from /mnt/tmp:
#   sh /path/to/relink_s586.sh
export PATH=/usr/bin:/bin:$PATH
export PAL_DISABLE_ASSERTS=1
export TMPDIR=/mnt/tmp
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
  -o /mnt/tmp/runtime_wks_s586
rc=$?
echo RELINK_S586_LD=$rc
if [ $rc -ne 0 ]; then
    exit 1
fi
cp /mnt/tmp/runtime_wks_s586 /mnt/tmp/runtime_wks
rm -rf /tmp/.rotor-pal-*
rm -rf /mnt/tmp/.rotor-pal-*
/mnt/tmp/csc_wks -nologo -out:/mnt/tmp/s586test.exe /mnt/edg30/s586test.cs
echo CSC_S586_RC=$?
rm -rf /tmp/.rotor-pal-*
rm -rf /mnt/tmp/.rotor-pal-*
/mnt/tmp/runtime_wks /mnt/tmp/s586test.exe
echo S586TEST_RC=$?
rm -rf /tmp/.rotor-pal-*
rm -rf /mnt/tmp/.rotor-pal-*
echo RELINK_S586_DONE
