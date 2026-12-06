#!/usr/bin/env python3
"""check-x86-includes.py - which generic files still include x86-only headers.

	S486: read-only inventory, run from anywhere.

For every .c/.h under kernel/ (excluding kernel/arch/ and kernel/include/i386/),
this reports each `#include <machine/NAME.h>` and whether any symbol that NAME.h
*itself* defines (macro, struct/union/enum tag, typedef, function) is spelled in
the file.  Zero hits means the include is very likely dead - but it is only
evidence, not proof: a header can be included for its transitive includes, and
this script deliberately does not follow those.

Exit status is always 0; the output is meant to be read, and the count is meant
to go down.  Nothing is modified.
"""
import os
import re
import sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "kernel")
SKIP = {"arch"}

KEYWORDS = set("""
auto break case char const continue default do double else enum extern float for
goto if inline int long register return short signed sizeof static struct switch
typedef union unsigned void volatile while define include ifdef ifndef endif pragma
error defined
""".split())

COMMENT_RE = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)
INCLUDE_RE = re.compile(r'^\s*#\s*include\s*<machine/([A-Za-z0-9_]+\.h)>', re.M)
IDENT_RE = re.compile(r"[A-Za-z_][A-Za-z0-9_]*")


def uncomment(text):
    return COMMENT_RE.sub(" ", text)


def read(path):
    with open(path, encoding="utf-8", errors="ignore") as fh:
        return fh.read()


def own_symbols(header_path):
    """Identifiers the header itself defines (no transitive includes)."""
    if not os.path.exists(header_path):
        return set()
    body = uncomment(read(header_path))
    names = set()
    for line in body.split("\n"):
        m = re.match(r"\s*#\s*define\s+([A-Za-z_][A-Za-z0-9_]*)", line)
        if m:
            names.add(m.group(1))
            continue
        m = re.match(r"\s*(?:struct|union|enum)\s+([A-Za-z_][A-Za-z0-9_]*)", line)
        if m:
            names.add(m.group(1))
            continue
        m = re.match(r"\s*typedef\b[^;]*?([A-Za-z_][A-Za-z0-9_]*)\s*;", line)
        if m:
            names.add(m.group(1))
            continue
        m = re.match(r"\s*(?:extern\s+)?[A-Za-z_][A-Za-z0-9_ \*]*\s+\**([A-Za-z_][A-Za-z0-9_]*)\s*\(", line)
        if m:
            names.add(m.group(1))
            continue
        # file-scope object definitions and extern declarations: `int want_resched;`
        m = re.match(r"\s*(?:extern\s+)?"
                     r"(?:(?:unsigned|signed|const|volatile|struct|union|enum)\s+)*"
                     r"[A-Za-z_][A-Za-z0-9_]*\s+\**([A-Za-z_][A-Za-z0-9_]*)"
                     r"\s*(?:\[[^\]]*\])?\s*(?:=[^;]*)?;", line)
        if m:
            names.add(m.group(1))
    return names - KEYWORDS


def header_path(name):
    for candidate in (os.path.join(ROOT, "include", "machine", name),
                      os.path.join(ROOT, "include", "i386", name)):
        if os.path.exists(candidate):
            return candidate
    return os.path.join(ROOT, "include", "machine", name)


def main():
    rows = []
    for dirpath, dirnames, files in os.walk(ROOT):
        rel = os.path.relpath(dirpath, ROOT)
        if SKIP & set(rel.split(os.sep)):
            continue
        if rel.split(os.sep)[:2] == ["include", "i386"]:
            continue
        for name in sorted(files):
            if not name.endswith((".c", ".h")):
                continue
            path = os.path.join(dirpath, name)
            body = uncomment(read(path))
            for m in INCLUDE_RE.finditer(body):
                hname = m.group(1)
                syms = own_symbols(header_path(hname))
                rest = body[:m.start()] + body[m.end():]
                used = sorted(s for s in syms
                              if re.search(r"\b%s\b" % re.escape(s), rest))
                rows.append((len(used), os.path.join(rel, name).replace("\\", "/"),
                             hname, used))

    rows.sort(key=lambda r: (r[0], r[2], r[1]))
    dead = [r for r in rows if r[0] == 0]
    print("%-24s %-13s %s" % ("file", "header", "symbols used from it"))
    print("%-24s %-13s %s" % ("----", "------", "--------------------"))
    for count, path, hname, used in rows:
        mark = "*" if count == 0 else " "
        print("%s %-22s %-13s %s" % (mark, path, hname,
                                     ",".join(used[:5]) if used else "none"))
    print()
    print("%d include(s) of x86 headers; %d have no symbol used at all (marked *)"
          % (len(rows), len(dead)))
    print("A '*' is evidence, not proof: the include may exist for a transitive header.")


if __name__ == "__main__":
    sys.exit(main())
