"""aout_sym.py - symbol lister for the guest a.out (0x107) objects/archives.

usage:
  python aout_sym.py syms OBJ_OR_ARCHIVE...    # defined (name type value) + undef names
  python aout_sym.py defs OBJ...              # defined global symbols (set)
  python aout_sym.py undef OBJ...             # undefined global symbols (set)
  python aout_sym.py owners LISTFILE FILE...  # which file defines each wanted symbol
"""
import sys

TYPE_NAMES = {0: 'UNDF', 2: 'ABS', 4: 'TEXT', 6: 'DATA', 8: 'BSS', 10: 'COMM'}


def parse_obj(d):
    if len(d) < 32:
        return None
    magic, text, data, bss, syms, entry, trsize, drsize = \
        __import__('struct').unpack_from('<8I', d, 0)
    if magic != 0x107:
        return None
    so = 32 + text + data + trsize + drsize
    strp = so + syms
    strtab = d[strp:]
    defs, undefs = set(), set()
    for i in range(syms // 12):
        n_strx, n_type, n_other, n_desc, n_value = \
            __import__('struct').unpack_from('<IBBhI', d, so + i * 12)
        if n_strx == 0:
            continue
        e = strtab.find(b'\0', n_strx)
        name = strtab[n_strx:e].decode('latin1')
        ext = n_type & 0x01
        t = n_type & 0xfe
        if not ext:
            continue
        if t == 0:
            undefs.add(name)
        else:
            defs.add(name)
    return defs, undefs


def parse_file(path):
    d = open(path, 'rb').read()
    if d[:8] == b'!<arch>\n':
        pos = 8
        defs, undefs = set(), set()
        while pos + 60 <= len(d):
            name = d[pos:pos + 16].decode('latin1').strip()
            size = int(d[pos + 48:pos + 58].decode('latin1').strip() or 0)
            body = d[pos + 60:pos + 60 + size]
            pos += 60 + size
            if pos % 2:
                pos += 1
            if name in ('/', '//', '/SYM64/'):
                continue
            r = parse_obj(body)
            if r:
                defs |= r[0]
                undefs |= r[1]
        return defs, undefs
    return parse_obj(d)


if __name__ == '__main__':
    cmd = sys.argv[1]
    if cmd in ('defs', 'undef'):
        out = set()
        for p in sys.argv[2:]:
            r = parse_file(p)
            if r:
                out |= r[0] if cmd == 'defs' else r[1]
        for s in sorted(out):
            print(s)
    elif cmd == 'owners':
        want = set(l.strip() for l in open(sys.argv[2]) if l.strip())
        found = {}
        for p in sys.argv[3:]:
            r = parse_file(p)
            if not r:
                continue
            for s in r[0]:
                if s in want:
                    found.setdefault(s, p)
        for s in sorted(want):
            print(('DEF %s <- %s' % (s, found[s])) if s in found else ('MISS %s' % s))
