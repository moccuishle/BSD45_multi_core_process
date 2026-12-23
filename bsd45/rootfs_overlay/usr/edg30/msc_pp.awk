# msc_pp.awk - guest-side preprocessor for SSCLI bcl/system/appdomainsetup.cs.
# Guest gcc 2.3.3 has no -include/-x, so replicate the makefile.inc gcc -E step:
#   usage: awk -mr 16384 -f msc_pp.awk fusionpriv.h fusion.h fusionsetup.h appdomainsetup.cs
# Header files: collect #define NAME value values (strip the L prefix).
# All object-like macros are collected (not only ACTAG_/LOADER_) because
# appdomainsetup.cs also uses fusionsetup.h strings such as LICENSE_FILE,
# CONFIGURATION_EXTENSION, APPENV_RELATIVEPATH and MACHINE_CONFIGURATION_FILE.
# Last file: drop `#if !PLATFORM_UNIX` branches (PLATFORM_UNIX=1), keep #else
# branches and #pragma lines, and replace macro tokens with their values.

function collect(   line, s, nm, val) {
    line = $0
    if (!match(line, /^#[ \t]*define[ \t]+[A-Za-z_][A-Za-z0-9_]*[ \t]+/))
        return
    s = substr(line, RSTART, RLENGTH)
    val = substr(line, RSTART + RLENGTH)
    sub(/\/\*.*$/, "", val)
    sub(/\/\/.*$/, "", val)
    sub(/[ \t\r]+$/, "", val)
    if (val == "")
        return
    nm = s
    sub(/^#[ \t]*define[ \t]+/, "", nm)
    sub(/[ \t]+$/, "", nm)
    if (val ~ /^L"/)
        val = substr(val, 2)
    macro[nm] = val
}

function subst(line,   out, i, n, c, w) {
    out = ""
    i = 1
    n = length(line)
    while (i <= n) {
        c = substr(line, i, 1)
        if (c ~ /[A-Za-z_]/) {
            w = ""
            while (i <= n) {
                c = substr(line, i, 1)
                if (c ~ /[A-Za-z0-9_]/) {
                    w = w c
                    i++
                } else
                    break
            }
            if (w in macro)
                out = out macro[w]
            else
                out = out w
        } else {
            out = out c
            i++
        }
    }
    return out
}

FILENAME !~ /appdomainsetup\.cs$/ {
    collect()
    next
}

{
    line = $0
    if (line ~ /^[ \t]*#[ \t]*if[ \t]*!PLATFORM_UNIX/) {
        skip = 1
        next
    }
    if (line ~ /^[ \t]*#[ \t]*else/) {
        if (skip == 1) {
            skip = 2
            next
        }
    }
    if (line ~ /^[ \t]*#[ \t]*endif/) {
        if (skip == 1 || skip == 2) {
            skip = 0
            next
        }
    }
    if (skip == 1)
        next
    if (line ~ /^[ \t]*#[ \t]*pragma/) {
        print line
        next
    }
    print subst(line)
}
