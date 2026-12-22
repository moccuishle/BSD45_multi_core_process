#!/bin/sh
# Build the EDG 3.0 (2002 tag, -cafd8bd) C++/C front end inside the BSD45 guest.
#
# Everything here runs in the guest with the guest's own gcc 2.3.3. No host
# cross compilation, by design.
#
# Layout expected: this script sits in /mnt/edg30 and src/ is beside it.
# Usage:  cd /mnt/edg30 && /bin/sh build_edg.sh
#
# The file list is explicit on purpose: the 4.4BSD /bin/sh in this root has no
# reliable globbing for large argument lists, and our own make is serial, so a
# single gcc invocation with every name spelled out is the least surprising
# thing that can work.

set -e
cd src

CC=/usr/bin/gcc
CFLAGS="-O -I. -I../include_c++ -I../include_c99 -DUSER_CONTROL_OF_STRUCT_PACKING=1"

# gcc 2.3.3 writes the preprocessed source to a temp file via $TMPDIR.  In this
# root /tmp is a 16-node x 64 KiB tmpfs: every EDG translation unit preprocesses
# to more than 64 KiB, so the temp file was silently truncated and cc1 reported
# "err_codes.h:978: parse error at end of input" at whatever line the cut fell
# on (976 for some files, 978 for others).  A file that only includes
# err_codes.h is ~40 KiB and compiled fine, which is what gave the trick away.
# Put gcc's temp files on the JLFS data disk, which has ~250 MB free.
TMPDIR=/mnt/tmp
export TMPDIR
if [ ! -d /mnt/tmp ]; then mkdir /mnt/tmp; fi

echo "EDG30_BUILD_START"

# Error tables first.  util/mk_errinfo reads error_msg.txt + error_tag.txt and
# writes err_codes.h + err_data.h; error.h and error.c include them, so without
# this step 54 of the 59 files stop with "err_codes.h: No such file or directory".
if [ ! -f err_codes.h ] || [ ! -f err_data.h ]; then
    echo "generating error tables"
    $CC -o mk_errinfo ../util/mk_errinfo.c -I. || exit 1
    ./mk_errinfo error_msg.txt error_tag.txt err_codes.h err_data.h || exit 1
fi
echo "EDG30_MKERRINFO_DONE"

# S576-D: build the 59 translation units in parallel on the 6 vCPUs with our
# own make (-j6).  Targets are independent, so this scales over the single
# serial `gcc -c <59 names>` line; the link to ../cfe is the makefile's last
# target and only runs once every object is done.
# src/makefile.edg carries the 59 EDG objects plus lg.o (the two gcc
# 64-bit helpers ___cmpdi2/___fixunsdfdi that /usr/lib/libgcc.a lacks).
TMPDIR=/mnt/tmp /bin/make -j6 -f makefile.edg
echo "EDG30_COMPILE_DONE"

echo "EDG30_LINK_DONE"
ls ../cfe
