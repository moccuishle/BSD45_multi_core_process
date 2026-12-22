# eh_fix.awk - rewrite a cfe-generated .int.c for the per-thread EH state
# (S577-18; see eh_tls.h).
#
# cfe wraps its C output mid-declaration and interleaves #line directives
# (e.g. typeinfo.int.c had "extern \n#line 193\nunsigned short
# __eh_curr_region;"), so line-oriented sed rules miss some declarations.
# Here the whole file is first collapsed into one text: #line lines are
# dropped and every remaining line joined with a space (all cfe output is
# plain C once the #line directives are gone -- no comments beyond the
# header, no other # directives, no // comments).  Then the four
# declarations and the initialised definitions from vars.c are cut out with
# patterns that may span what used to be line breaks, and the result is
# printed as one long C line behind #include "/mnt/edg30/eh_tls.h".  gcc
# 2.3.3 was checked to compile a 40 KB single line.
#
# __curr_eh_stack_entry is special: cfe names the EH stack entry type per
# translation unit (struct __T151378748 * in one, an_eh_stack_entry_ptr in
# another), so its macro is emitted here from the declared type cut from this
# very file:
#   #define __curr_eh_stack_entry (*(<type> *)__edg_eh_stack_slot())
# which is an lvalue of the declared pointer type.  Files that never declare
# it (vars.c) get no macro, and none is needed there.
#
# usage: awk -f eh_fix.awk <file.int.c> > <file.fix>
/^#line / { next }
{ src = src $0 " " }
END {
    entry_type = ""
    if (match(src, /extern[^;]*__curr_eh_stack_entry[ ]*;/)) {
        d = substr(src, RSTART, RLENGTH)
        sub(/^extern[ ]*/, "", d)
        sub(/__curr_eh_stack_entry[ ]*;$/, "", d)
        gsub(/^ +/, "", d)
        gsub(/ +$/, "", d)
        entry_type = d
    }
    gsub(/extern[^;]*__eh_curr_region[ ]*;/, " ", src)
    gsub(/extern[^;]*__curr_eh_stack_entry[ ]*;/, " ", src)
    gsub(/extern[^;]*__catch_clause_number[ ]*;/, " ", src)
    gsub(/extern[^;]*__caught_object_address[ ]*;/, " ", src)
    gsub(/a_region_number[ ]*__eh_curr_region[ ]*=[^;]*;/, " ", src)
    gsub(/an_eh_stack_entry_ptr[ ]*__curr_eh_stack_entry[ ]*=[^;]*;/, " ", src)
    gsub(/int[ ]*__catch_clause_number[ ]*=[^;]*;/, " ", src)
    gsub(/void[ ]*\*[ ]*__caught_object_address[ ]*=[^;]*;/, " ", src)
    print "#include \"/mnt/edg30/eh_tls.h\""
    if (entry_type != "")
        print "#define __curr_eh_stack_entry (*(" entry_type " *)__edg_eh_stack_slot())"
    print src
}
