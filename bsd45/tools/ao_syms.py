#!/usr/bin/env python3
"""Read 4.4BSD i386 a.out (OMAGIC/QMAGIC/ZMAGIC) object symbols.
usage: ao_syms.py <file.o> ...   prints JSON: {file: {"undef":[...], "def":[...]}}
"""
import struct, sys, json

N_UNDF, N_ABS, N_TEXT, N_DATA, N_BSS, N_FN, N_EXT = 0x0, 0x2, 0x4, 0x6, 0x8, 0xe, 0x1

def parse(path):
    d = open(path, 'rb').read()
    if len(d) < 32: return None
    a_info, a_text, a_data, a_bss, a_syms, a_entry, a_trsize, a_drsize = struct.unpack('<IIIIIIII', d[:32])
    magic = a_info & 0xffffffff
    if (a_info & 0xffff) not in (0x107, 0x108, 0x10b):
        # try alternate: a_info sometimes split
        pass
    off = 32 + a_text + a_data + a_trsize + a_drsize
    if a_syms == 0 or off + 12 > len(d):
        return {"undef": [], "def": [], "magic": hex(magic)}
    n = a_syms // 12
    str_off = off + a_syms
    undef, deff = [], []
    for i in range(n):
        n_strx, n_type, n_other, n_desc, n_value = struct.unpack('<IBBHI', d[off+i*12: off+i*12+12])
        if n_strx == 0:
            name = ''
        else:
            e = d.find(b'\0', str_off + n_strx)
            name = d[str_off + n_strx:e].decode('latin-1')
        t = n_type & 0x1e
        if not name: continue
        if t == N_UNDF:
            if n_value == 0: undef.append(name)
            else: deff.append(name)  # common
        else:
            if n_type & N_EXT: deff.append(name)
    return {"undef": undef, "def": deff, "magic": hex(magic)}

if __name__ == '__main__':
    out = {}
    for p in sys.argv[1:]:
        out[p] = parse(p)
    json.dump(out, sys.stdout)
