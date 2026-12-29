#!/bin/sh
export PAL_DISABLE_ASSERTS=1
export PATH=/usr/bin:/bin:$PATH
echo S583T31_START
cd /mnt/edg30
rm -f /mnt/tmp/clr/vm/virtualcallstub.o
TMPDIR=/mnt/tmp /bin/make -f makefile.clr /mnt/tmp/clr/vm/virtualcallstub.o
echo VCS_RC=$?
ls -l /mnt/tmp/clr/vm/virtualcallstub.o
sh /mnt/edg30/link_cee.sh
echo LINKCEE_RC=$?
sh /mnt/edg30/relink_rt.sh
echo RELINK_RC=$?
cd /mnt/tmp
/mnt/tmp/csc_wks -nologo -out:/mnt/tmp/mfmt.exe /mnt/edg30/s583_diag.cs
echo CSCC_RC=$?
rm -f /mnt/tmp/.rotor-pal-0--1--1/.rotor_pal_shmlockfile
rm -f /mnt/tmp/.rotor-pal-0--1--1/.rotor_pal_shm_segment_1
rm -f /mnt/tmp/.rotor-pal-0--1--1/.file_mapping*
rm -f /mnt/tmp/.rotor-pal-0--1--1/.shm*
rmdir /mnt/tmp/.rotor-pal-0--1--1
/mnt/tmp/runtime_wks /mnt/tmp/mfmt.exe
echo MFMT_RC=$?
echo S583T31_DONE
