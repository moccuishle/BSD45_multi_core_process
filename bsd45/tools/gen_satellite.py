#!/usr/bin/env python3
"""gen_satellite.py - build SSCLI cscomp.satellite from sccomp/pkgui/msgs.rc.

The satellite file format is the one read by palrt/src/loadstring.cpp
(PAL_LoadSatelliteStringW):

    [utf-8 string bytes][pad to even][table: (u16 id, u32 offset)*][pad? sentinel (u16, u32 table_off)]

where offsets are relative to the start of the file and the table is sorted
by string id (bsearch).  The last 4 bytes hold the table offset, which also
serves as the end offset of the last string and makes the table end exactly
6 bytes before EOF, matching PAL's psattblLast = rgb + cbMax - sizeof(SATTBL).
"""
import re
import struct
import sys


def parse_ids(path):
    ids = {}
    base = 0
    for line in open(path, 'r', encoding='latin1'):
        m = re.match(r'\s*#\s*define\s+(\w+)\s+(.*?)\s*(?://.*)?$', line)
        if not m:
            continue
        name, val = m.group(1), m.group(2).strip()
        m2 = re.match(r'CREATE_MSG\(\s*(\d+)\s*\)$', val)
        if m2:
            ids[name] = int(m2.group(1)) + base
        else:
            m3 = re.match(r'(\d+)$', val)
            if m3:
                ids[name] = int(m3.group(1))
                if name == 'IDS_BASE':
                    base = ids[name]
    return ids


def tokenize_rc(text):
    toks = []
    i = 0
    n = len(text)
    while i < n:
        c = text[i]
        if c in ' \t\r\n':
            i += 1
            continue
        if c == '/' and i + 1 < n and text[i + 1] == '/':
            j = text.find('\n', i)
            i = n if j < 0 else j + 1
            continue
        if c == '/' and i + 1 < n and text[i + 1] == '*':
            j = text.find('*/', i + 2)
            i = n if j < 0 else j + 2
            continue
        if c == '#':
            # preprocessor line (possibly with backslash continuation)
            while i < n:
                j = text.find('\n', i)
                if j < 0:
                    i = n
                    break
                if text[i:j].rstrip().endswith('\\'):
                    i = j + 1
                    continue
                i = j + 1
                break
            continue
        if c == '"':
            i += 1
            out = []
            while i < n:
                c = text[i]
                if c == '"':
                    if i + 1 < n and text[i + 1] == '"':
                        out.append('"')
                        i += 2
                        continue
                    i += 1
                    break
                if c == '\\' and i + 1 < n:
                    e = text[i + 1]
                    if e == '\n':
                        i += 2
                        continue
                    if e == '\r' and i + 2 < n and text[i + 2] == '\n':
                        i += 3
                        continue
                    mp = {'n': '\n', 'r': '\r', 't': '\t', '"': '"',
                          '\\': '\\', '0': '\0'}
                    out.append(mp.get(e, e))
                    i += 2
                    continue
                out.append(c)
                i += 1
            toks.append(('STR', ''.join(out)))
            continue
        if c.isalnum() or c == '_':
            j = i
            while j < n and (text[j].isalnum() or text[j] == '_'):
                j += 1
            toks.append(('ID', text[i:j]))
            i = j
            continue
        i += 1
    return toks


def parse_rc(path, ids):
    text = open(path, 'r', encoding='latin1').read()
    toks = tokenize_rc(text)
    strings = {}
    i = 0
    nt = len(toks)
    while i < nt:
        t, v = toks[i]
        if t == 'ID' and v.upper() == 'STRINGTABLE':
            i += 1
            if i < nt and toks[i][0] == 'ID' and toks[i][1].upper() == 'BEGIN':
                i += 1
            while i < nt:
                t, v = toks[i]
                if t == 'ID' and v.upper() == 'END':
                    i += 1
                    break
                if t != 'ID':
                    i += 1
                    continue
                name = v
                i += 1
                parts = []
                while i < nt and toks[i][0] == 'STR':
                    parts.append(toks[i][1])
                    i += 1
                if name not in ids:
                    print('warning: unknown resource id %s' % name,
                          file=sys.stderr)
                    continue
                sid = ids[name]
                s = ''.join(parts)
                if sid in strings and strings[sid] != s:
                    print('warning: duplicate id %d (%s)' % (sid, name),
                          file=sys.stderr)
                strings[sid] = s
            continue
        i += 1
    return strings


def build_satellite(strings):
    items = sorted(strings.items())
    for sid, _ in items:
        if sid < 0 or sid > 0xffff:
            raise SystemExit('id out of WORD range: %d' % sid)
    data = bytearray()
    table = []
    for sid, s in items:
        off = len(data)
        data += s.encode('utf-8')
        table.append((sid, off))
    i_index_min = len(data)
    if i_index_min & 1:
        data += b'\x00'
    out = bytearray(data)
    for sid, off in table:
        out += struct.pack('<HI', sid, off)
    out += struct.pack('<HI', 0, i_index_min)
    return bytes(out), len(table), i_index_min


def verify(blob, strings):
    n = len(blob)
    idx = struct.unpack_from('<I', blob, n - 4)[0]
    start = idx + (idx & 1)
    count = (n - 6 - start) // 6
    assert count == len(strings), (count, len(strings))
    for k in range(count):
        sid, off = struct.unpack_from('<HI', blob, start + k * 6)
        _, off_next = struct.unpack_from('<HI', blob,
                                         start + (k + 1) * 6) if k + 1 < count \
            else (0, idx)
        if k + 1 == count:
            off_next = idx
        raw = blob[off:off_next]
        assert raw.decode('utf-8') == strings[sid], sid


def main():
    import argparse
    ap = argparse.ArgumentParser()
    root = 'rootfs_overlay/usr/shared-source-cli-2.0-master/csharp'
    ap.add_argument('--rc', default=root + '/sccomp/pkgui/msgs.rc')
    ap.add_argument('--ids', default=root + '/inc/msgsids.h')
    ap.add_argument('-o', '--out', required=True)
    ap.add_argument('--dump', default=None,
                    help='write id<TAB>text dump for inspection')
    args = ap.parse_args()
    ids = parse_ids(args.ids)
    strings = parse_rc(args.rc, ids)
    blob, count, idx = build_satellite(strings)
    verify(blob, strings)
    with open(args.out, 'wb') as f:
        f.write(blob)
    if args.dump:
        with open(args.dump, 'w', encoding='utf-8') as f:
            for sid, s in sorted(strings.items()):
                f.write('%d\t%s\n' % (sid, s.replace('\n', '\\n')))
    print('satellite: %s (%d bytes, %d strings, table@%d)' %
          (args.out, len(blob), count, idx))


if __name__ == '__main__':
    main()
