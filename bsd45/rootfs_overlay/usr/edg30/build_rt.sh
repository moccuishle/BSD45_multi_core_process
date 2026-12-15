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
# No set -e: every file is attempted and failures are reported per file so
# one bad runtime member does not hide the rest.

cd /mnt/edg30/lib_src
rm -rf ../rt_out
mkdir ../rt_out
CC=/usr/bin/gcc
CFE=../cfe
TMPDIR=/mnt/tmp
export TMPDIR
if [ ! -d /mnt/tmp ]; then mkdir /mnt/tmp; fi

echo RT_BUILD_START
for f in main static_init dtor_list edg_exit eh_util error exception exit memzero vars new delete newhandler set_new bad_alloc newnothrow delnothrow placenew placedel array_new array_del array_nodel array_nonew array_pnew array_pdel vec_cctor vec_newdel pure_virt rtti typeinfo stdexcept throw munch_ctors munch_dtors c99_complex
do
  if $CFE -p --building_runtime --instantiate=used -I. -I../include_c++ --gen_c_file_name=../rt_out/$f.int.c $f.c
  then
    if $CC -c -I. -I../include_c++ -o ../rt_out/$f.o ../rt_out/$f.int.c
    then
      echo RT_OK $f
    else
      echo RT_FAIL_GCC $f
    fi
  else
    echo RT_FAIL_CFE $f
  fi
done
echo RT_COMPILE_DONE
/usr/bin/ar rc ../libedgrt.a ../rt_out/*.o
echo RT_AR_RC=$?
ls ../libedgrt.a
echo RT_BUILD_DONE