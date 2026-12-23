#!/bin/sh
# build_mscorlib.sh - build /mnt/tmp/mscorlib.dll from the SSCLI BCL sources
# inside the BSD45 guest with the guest-built /mnt/tmp/csc_wks.
#
# Mirrors clr/src/bcl/sources + makefile.inc for the Unix free build:
#   - appdomainsetup.cs: guest awk preprocessor (msc_pp.awk) replacing the
#     gcc -E/-include step (guest gcc 2.3.3 lacks -include); drops
#     `#if !PLATFORM_UNIX` branches (PLATFORM_UNIX=1) and expands
#     ACTAG_*/LOADER_* from prebuilt/idl/fusionpriv.h + inc/fusionsetup.h.
#   - compatibilityflags.cs: pre-expanded mscorlib_compatflags.cs.
#   - hand-written assembly attributes (mscorlib_assemblyinfo.cs).
#   - compile 801 BCL .cs via response file mscorlib.rsp
#     (/nostdlib+, ECMA delay-sign, official Unix defines).
export PAL_DISABLE_ASSERTS=1
export TMPDIR=/mnt/tmp
MSC=/mnt/tmp/msc
BCL=/mnt/sscli/clr/src/bcl
INC=/mnt/sscli/clr/src/inc
IDL=/mnt/sscli/prebuilt/idl
AWK="/usr/bin/awk -mr 16384"
mkdir $MSC 2>/dev/null
echo MSC_START
/usr/bin/gcc -v > $MSC/gcc_v.txt 2>&1
tail -2 $MSC/gcc_v.txt
ls /mnt/sscli/env/bin/ecmapublickey.snk
/bin/rm -f $MSC/appdomainsetup.cs
$AWK -f /mnt/edg30/msc_pp.awk $IDL/fusionpriv.h $IDL/fusion.h $INC/fusionsetup.h $BCL/system/appdomainsetup.cs > $MSC/appdomainsetup.cs
echo MSC_PP_RC=$?
$AWK 'END{print "MSC_PP_LINES=" NR}' $MSC/appdomainsetup.cs
echo MSC_PP_LEFTOVER
$AWK '/ACTAG_|LOADER_|PLATFORM_UNIX/{n++} END{print "MSC_PP_LEFTOVER_LINES=" n+0}' $MSC/appdomainsetup.cs
echo MSC_PP_HEAD
$AWK 'NR>=300 && NR<=330{print}' $MSC/appdomainsetup.cs
echo MSC_CSC_START
cd /mnt/tmp
/mnt/tmp/csc_wks @/mnt/edg30/mscorlib.rsp > /mnt/tmp/msc_csc.out 2>&1
echo MSC_CSC_RC=$?
$AWK 'END{print "MSC_CSC_OUT_LINES=" NR}' /mnt/tmp/msc_csc.out
echo MSC_CSC_HEAD
$AWK 'NR<=80{print}' /mnt/tmp/msc_csc.out
echo MSC_CSC_TAIL
tail -25 /mnt/tmp/msc_csc.out
echo MSC_OUT_LS
ls /mnt/tmp/mscorlib.dll
echo MSC_DONE_0
