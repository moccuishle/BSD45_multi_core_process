#!/usr/bin/env python3
"""port_c89.py - rewrite C++-only syntax in a C source tree so a C89 compiler
can read it, without changing anything else.

Why: the guest toolchain is gcc 2.3.3 (1993).  Measured against it inside the
guest, `long long` and `inline` are accepted (GNU extensions), but:

    /mnt/probe/p1.c:1: parse error before `/`      <- "// comment"
    /mnt/probe/p3.c:1: parse error before `int`    <- declaration after statement

SSCLI 2.0's PAL is written for gcc 3.x, so 32 of its 58 C files use `//`
comments.  This script converts those to `/* ... */` while copying the tree.
It deliberately does NOT touch declaration placement: hoisting declarations
needs judgement per function, so that is done by hand from compiler errors.

The scanner tracks string and character literals and existing block comments,
so `"http://x"` and `//` inside a /* */ comment are left alone.  A `//` comment
that ends without a newline, or a line that already contains `*/`, is escaped by
splitting the comment into pieces so the emitted /* */ can never close early.

Usage:
    python port_c89.py <src-dir> <dst-dir> [--dry-run]

Exit status is 0 on success.  The number of converted lines and files is
printed so a rerun can be compared.
"""
import os
import sys


def strip_gnu_attrs(text: str, out: list) -> int:
    """Remove __attribute__((...)) and __extension__ from code text.

    gcc 2.3.3 has no __attribute__ at all: rotor_pal.h uses it on ~30
    declarations and every one of them is a "parse error before
    `__attribute__'".  Passing '-D__attribute__(x)=' on the command line is
    rejected by this gcc ("malformed option"), so the tokens are removed from
    the port copy instead.

    Returns the number of tokens removed.  The caller handles strings and
    comments, so this only ever sees code.
    """
    removed = 0
    i = 0
    n = len(text)
    while i < n:
        if text.startswith("__attribute__", i):
            j = i + len("__attribute__")
            while j < n and text[j] in " \t":
                j += 1
            if j < n and text[j] == "(":
                depth = 0
                while j < n:
                    if text[j] == "(":
                        depth += 1
                    elif text[j] == ")":
                        depth -= 1
                        if depth == 0:
                            j += 1
                            break
                    j += 1
                i = j
                removed += 1
                continue
        if text.startswith("__extension__", i):
            j = i + len("__extension__")
            while j < n and text[j] in " \t":
                j += 1
            i = j
            removed += 1
            continue
        out.append(text[i])
        i += 1
    return removed


def convert_text(text: str) -> tuple[str, int, int]:
    """Return (converted, comments_converted, gnu_attrs_removed)."""
    out = []
    i = 0
    n = len(text)
    converted = 0
    attrs = 0
    while i < n:
        ch = text[i]
        # String literal: copy verbatim (escapes included).
        if ch == '"':
            out.append(ch)
            i += 1
            while i < n:
                c = text[i]
                out.append(c)
                if c == "\\" and i + 1 < n:
                    out.append(text[i + 1])
                    i += 2
                    continue
                i += 1
                if c == '"':
                    break
            continue
        # Character literal.
        if ch == "'":
            out.append(ch)
            i += 1
            while i < n:
                c = text[i]
                out.append(c)
                if c == "\\" and i + 1 < n:
                    out.append(text[i + 1])
                    i += 2
                    continue
                i += 1
                if c == "'":
                    break
            continue
        # Existing block comment: copy verbatim.
        if ch == "/" and i + 1 < n and text[i + 1] == "*":
            out.append("/*")
            i += 2
            while i < n:
                if text[i] == "*" and i + 1 < n and text[i + 1] == "/":
                    out.append("*/")
                    i += 2
                    break
                out.append(text[i])
                i += 1
            continue
        # Line comment: rewrite as a block comment on the same line.
        if ch == "/" and i + 1 < n and text[i + 1] == "/":
            j = text.find("\n", i)
            if j < 0:
                j = n
            body = text[i + 2:j].rstrip("\r")
            # "*/" inside the body would close our comment early.
            body = body.replace("*/", "* /")
            out.append("/*" + body + " */")
            converted += 1
            i = j
            continue
        if ch == "_" and (text.startswith("__attribute__", i) or
                          text.startswith("__extension__", i)):
            # Take the whole code run up to the next string/comment/line end,
            # strip the GNU attributes inside it, then continue the scanner.
            j = i
            while j < n and text[j] not in "\"'/":
                j += 1
            chunk = text[i:j]
            sub = []
            attrs += strip_gnu_attrs(chunk, sub)
            out.append("".join(sub))
            i = j
            continue
        out.append(ch)
        i += 1
    return "".join(out), converted, attrs


def main(argv):
    if len(argv) < 3:
        print(__doc__)
        return 2
    src, dst = argv[1], argv[2]
    dry = "--dry-run" in argv[3:]
    if not os.path.isdir(src):
        print("source directory not found: %s" % src)
        return 2
    files = 0
    changed_files = 0
    comments = 0
    attrs = 0
    for root, _dirs, names in os.walk(src):
        for name in names:
            sp = os.path.join(root, name)
            rel = os.path.relpath(sp, src)
            dp = os.path.join(dst, rel)
            data = open(sp, "rb").read()
            # Latin-1 round-trips every byte, so a file that carries a stray
            # cp1252 quote (0x93/0x94) inside a comment is still a C source:
            # decoding as ASCII used to fail and the file was copied through
            # untouched, which left its "//" comments in place and turned a
            # later apostrophe into "unterminated character constant".
            # Only NUL bytes mean real binary.
            if b"\x00" in data:
                if not dry:
                    os.makedirs(os.path.dirname(dp) or ".", exist_ok=True)
                    open(dp, "wb").write(data)
                files += 1
                continue
            text = data.decode("latin-1")
            new, cnt, nattr = convert_text(text)
            files += 1
            comments += cnt
            attrs += nattr
            if cnt or nattr:
                changed_files += 1
            if not dry:
                os.makedirs(os.path.dirname(dp) or ".", exist_ok=True)
                open(dp, "wb").write(new.encode("latin-1"))
    print("files %d, files changed %d, // comments converted %d, "
          "__attribute__/__extension__ removed %d"
          % (files, changed_files, comments, attrs))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))