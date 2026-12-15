#!/bin/sh
# Build cfront 1.0 inside the BSD45 guest.
#
# cfront 1.0 shipped as *pre-translated C*: cxx/ holds the original C++ sources
# and c/ holds what cfront itself produced from them (30 .c files, ~60k lines,
# y.tab..c included).  That is why the bootstrap starts here - any C compiler
# can build it, and the guest already has one.
#
# Note: this root has no sed/basename, so object files are simply written next
# to their sources and the link line uses a glob.
#
# Usage:  cd /mnt/cfront/1.0 && /bin/sh build_cfront10.sh

set -e
CC=/usr/bin/gcc
CFLAGS="-O -I. -I../cxx"

echo CFRONT10_BUILD_START

for f in c/*.c; do
    echo "cc $f"
    $CC $CFLAGS -c "$f" || exit 1
done
echo CFRONT10_COMPILE_DONE

$CC -o cfront10 c/*.o || exit 1
echo CFRONT10_LINK_DONE
ls -l cfront10