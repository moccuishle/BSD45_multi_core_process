#!/bin/sh
# S587 final relink: prebuilt patched cee_partial.o + FJIT objects + PAL + overrides.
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
  -o /mnt/tmp/runtime_wks_s587
rc=$?
cp /mnt/tmp/runtime_wks_s587 /mnt/tmp/runtime_wks
exit $rc
