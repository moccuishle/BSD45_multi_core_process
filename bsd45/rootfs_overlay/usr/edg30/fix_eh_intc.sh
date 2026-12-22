#!/bin/sh
# fix_eh_intc.sh - make a cfe-generated .int.c use the per-thread EH state
# (S577-18; see eh_tls.h and eh_fix.awk).
#
#   fix_eh_intc.sh <file.int.c>
#
# Runs eh_fix.awk over $1: it streams the cfe output line by line (dropping
# #line lines, including ones cfe inserts between pieces of a wrapped
# declaration), raw-joins a declaration cfe wrapped across lines until its
# statement tail no longer looks like an unfinished "extern ..." (v3), and
# cuts the four EDG EH-global declarations/definitions out with gsub on
# short chunks.  (Do not collapse the whole file: nawk's gsub() result
# buffer is SUBSIZE = 20*RECSIZE = 61440 bytes, which every large CLR
# .int.c exceeds.)  Prepends #include "/mnt/edg30/eh_tls.h" and the
# per-file __curr_eh_stack_entry macro, whose macros redirect the old
# globals to the calling thread's state block.  Rewritten via <file>.fix;
# the original is kept on any error.
f="$1"
if [ ! -f "$f" ]; then
    echo "fix_eh_intc: no such file: $f" >&2
    exit 1
fi
/usr/bin/awk -mr 16384 -f /mnt/edg30/eh_fix.awk "$f" > "$f.fix" || { /bin/rm -f "$f.fix"; exit 1; }
/bin/mv "$f.fix" "$f" || exit 1
exit 0
