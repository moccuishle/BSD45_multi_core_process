#!/bin/sh
# One-shot rebuild/replace cycle for BSD45 CLR debugging.
# Usage:
#   sh /mnt/edg30/cycle.sh /mnt/tmp/clr/vm/dllimport.o ...
# With no object targets it just recompiles stubs, relinks and runs hello.exe.
cd /mnt/edg30 || exit 1
for t in "$@"; do
    mf=""
    case "$t" in
        /mnt/tmp/clr/*.o) mf=makefile.clr ;;
        /mnt/tmp/wave2/*.o) mf=makefile.wave2 ;;
        /mnt/tmp/fjit/*.o) mf=makefile.fjit ;;
    esac
    if [ -n "$mf" ]; then
        rm -f "$t"
        TMPDIR=/mnt/tmp /bin/make -f "$mf" "$t" || return 1
    fi
done
sh /mnt/edg30/relink_rt.sh
