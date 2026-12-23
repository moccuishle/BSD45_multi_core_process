# Guest awk clone of SSCLI env/bin/finddefines.pl:
# keep preprocessor lines from a header without trailing backslash, strip L prefix on strings.
/^#(define|if|else|endif)/ {
    if ($0 !~ /\\$/) {
        gsub(/L"/, "\"")
        print
    }
}
