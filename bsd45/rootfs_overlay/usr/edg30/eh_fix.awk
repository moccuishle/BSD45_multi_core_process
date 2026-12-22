# eh_fix.awk - rewrite a cfe-generated .int.c for the per-thread EH state
# (S577-18; see eh_tls.h).
#
# v3 (2026-12-23): line-oriented, with #line-aware joining.  The first
# version joined the whole file into one string and ran gsub() over it;
# nawk's gsub() result buffer is SUBSIZE (20 * RECSIZE = 61440 bytes) in
# run.c, so every CLR .int.c larger than that failed with "gsub() result
# ... too big".
#
# v2 streamed the file line by line and flushed a wrapped-extern chunk as
# soon as the appended line contained any ';'.  cfe can emit
#   #line 28
# between the wrapped pieces of one declaration, and its wrapped line can
# itself contain several ';' before ending in a dangling "extern int ":
# flushing at the first ';' left that tail in the output and put
# "__catch_clause_number;" (without its "extern ..." prefix, which sat on
# the previous line) on a line of its own, so gsub() never saw the
# declaration and gcc failed with "parse error before `->'" when the name
# expanded through eh_tls.h (codeman.int.c:3699).
#
# v3 keeps raw-joining lines into buf until the text after the last
# statement delimiter (; { }) no longer looks like an unfinished
# "extern ..." declaration.  #line lines are dropped while buf is being
# collected too.  cfe breaks at a fixed column, possibly inside a token;
# raw concatenation (no inserted space) restores its exact token stream.
# Each chunk stays short (only wrapped declarations are joined).  The four
# EH declarations and the initialized definitions (vars.c) are cut out with
# gsub on each chunk.  __curr_eh_stack_entry is special: cfe names the EH
# stack entry type per translation unit (struct __T151378748 * in one,
# an_eh_stack_entry_ptr in another), so its macro is emitted from the
# declared type cut from this very file:
#   #define __curr_eh_stack_entry (*(<type> *)__edg_eh_stack_slot())
# It is printed right before the line where the removed declaration sat,
# which is ahead of every use in the body.  Files that never declare it
# (vars.c) get no macro, and none is needed there.  Every use of the other
# three names becomes a macro from eh_tls.h (include printed in BEGIN).
#
# usage: awk [-mr 16384] -f eh_fix.awk <file.int.c> > <file.fix>

BEGIN {
    print "#include \"/mnt/edg30/eh_tls.h\""
    entry_type = ""
    buf = ""
}

/^#line / { next }

{
    buf = buf $0
    t = buf
    sub(/^.*[;{}]/, "", t)       # text after the last statement delimiter
    if (index(t, "extern") > 0 && index(t, ";") == 0)
        next                     # declaration is wrapped: keep collecting
    flushbuf(buf)
    buf = ""
}

END {
    if (buf != "")
        flushbuf(buf)
}

function flushbuf(s,   d) {
    if (entry_type == "" && match(s, /extern[^;]*__curr_eh_stack_entry[ ]*;/)) {
        d = substr(s, RSTART, RLENGTH)
        sub(/^extern[ ]*/, "", d)
        sub(/__curr_eh_stack_entry[ ]*;$/, "", d)
        gsub(/^ +/, "", d)
        gsub(/ +$/, "", d)
        entry_type = d
        print "#define __curr_eh_stack_entry (*(" entry_type " *)__edg_eh_stack_slot())"
    }
    gsub(/extern[^;]*__eh_curr_region[ ]*;/, " ", s)
    gsub(/extern[^;]*__curr_eh_stack_entry[ ]*;/, " ", s)
    gsub(/extern[^;]*__catch_clause_number[ ]*;/, " ", s)
    gsub(/extern[^;]*__caught_object_address[ ]*;/, " ", s)
    gsub(/a_region_number[ ]*__eh_curr_region[ ]*=[^;]*;/, " ", s)
    gsub(/an_eh_stack_entry_ptr[ ]*__curr_eh_stack_entry[ ]*=[^;]*;/, " ", s)
    gsub(/int[ ]*__catch_clause_number[ ]*=[^;]*;/, " ", s)
    gsub(/void[ ]*\*[ ]*__caught_object_address[ ]*=[^;]*;/, " ", s)
    if (s !~ /^[ ]*$/)
        print s
}
