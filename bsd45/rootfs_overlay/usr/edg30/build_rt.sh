#!/bin/sh
# Build the EDG 3.0 C++ runtime (lib_src/*.c) inside the BSD45 guest.
#
# The runtime sources are C++ (they define exception::exception, use
# namespaces, throw specs), so they cannot go straight to gcc 2.3.3.
# Instead the guest-built cfe translates each one to C first
# (foo.c -> rt_out/foo.int.c), then gcc 2.3.3 compiles the generated C.
#
# Output: /mnt/edg30/libedgrt.a
#
# S576-D: the former serial `for f in ...` loop is now a real 4-target-parallel
# make (-j4) in makefile.rt; -k keeps going past a failing member so all 35
# are attempted and each target keeps its own compiler log in ../rt_out.

cd /mnt/edg30/lib_src
rm -rf ../rt_out
mkdir ../rt_out
TMPDIR=/mnt/tmp
export TMPDIR
if [ ! -d /mnt/tmp ]; then mkdir /mnt/tmp; fi

echo RT_BUILD_START
TMPDIR=/mnt/tmp /bin/make -j4 -k -f ../makefile.rt
echo RT_MAKE_RC=$?
ls ../libedgrt.a
echo RT_BUILD_DONE
