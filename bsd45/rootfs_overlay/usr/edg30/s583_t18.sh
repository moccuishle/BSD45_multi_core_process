#!/bin/sh
export PAL_DISABLE_ASSERTS=1
export PATH=/usr/bin:/bin:$PATH
echo S583T18_START
cd /mnt/edg30
rm -f /mnt/tmp/more/palrt/src/decimal.o /mnt/tmp/more/palrt/src/numprs.o
TMPDIR=/mnt/tmp /bin/make -f makefile.more /mnt/tmp/more/palrt/src/decimal.o /mnt/tmp/more/palrt/src/numprs.o
echo PALRT_RC=$?
sh /mnt/edg30/link_cee.sh
echo LINKCEE_RC=$?
sh /mnt/edg30/link_csc.sh
echo LINKCSC_RC=$?
sh /mnt/edg30/relink_rt.sh
echo RELINK_RC=$?
cd /mnt/tmp
sh /mnt/edg30/build_mscorlib.sh > /mnt/tmp/msc_build18.log 2>&1
echo MSC_BUILD_RC=$?
tail -5 /mnt/tmp/msc_build18.log
/mnt/tmp/csc_wks -nologo -out:/mnt/tmp/mfmt.exe /mnt/edg30/s583_diag.cs
echo DSCC_RC=$?
rm -f /mnt/tmp/.rotor-pal-0--1--1/.rotor_pal_shmlockfile
rm -f /mnt/tmp/.rotor-pal-0--1--1/.rotor_pal_shm_segment_1
rm -f /mnt/tmp/.rotor-pal-0--1--1/.file_mapping*
rm -f /mnt/tmp/.rotor-pal-0--1--1/.shm*
rmdir /mnt/tmp/.rotor-pal-0--1--1
/mnt/tmp/runtime_wks /mnt/tmp/mfmt.exe
echo MFMT_RC=$?
echo S583T18_DONE
