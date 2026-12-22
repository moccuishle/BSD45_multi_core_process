#!/bin/sh
# fix_eh_intc.sh - make a cfe-generated .int.c use the per-thread EH state
# (S577-18; see eh_tls.h and eh_fix.awk).
#
#   fix_eh_intc.sh <file.int.c>
#
# Runs eh_fix.awk over $1: it drops #line directives, joins the file to one
# text so declarations cfe split across lines are caught, deletes the four
# EDG EH-global declarations/definitions and prepends
# #include "/mnt/edg30/eh_tls.h", whose macros redirect those names to the
# calling thread's state block.  Rewritten via <file>.fix; the original is
# kept on any error.
f="$1"
if [ ! -f "$f" ]; then
    echo "fix_eh_intc: no such file: $f" >&2
    exit 1
fi
/usr/bin/awk -f /mnt/edg30/eh_fix.awk "$f" > "$f.fix" || { /bin/rm -f "$f.fix"; exit 1; }
/bin/mv "$f.fix" "$f" || exit 1
exit 0
