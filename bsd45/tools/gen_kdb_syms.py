#!/usr/bin/env python3
"""gen_kdb_syms.py - patch the kdb symbol table into a linked kernel ELF."""
import struct
import sys

SYMSZ = 96 * 1024
MAGIC = 0x4b444253


def main():
    for path in sys.argv[1:]:
        b = bytearray(open(path, "rb").read())
        e_phoff, e_shoff = struct.unpack_from("<II", b, 28)
        e_phentsize, e_phnum, e_shentsize, e_shnum = struct.unpack_from("<HHHH", b, 42)
        ph = [struct.unpack_from("<IIIIII", b, e_phoff + i * e_phentsize)
              for i in range(e_phnum)]
        sh = [struct.unpack_from("<IIIIIIIIII", b, e_shoff + i * e_shentsize)
              for i in range(e_shnum)]
        syms = []
        for s in sh:
            if s[1] != 2:
                continue
            off, size, link = s[4], s[5], s[6]
            stro = sh[link][4]
            for p in range(off, off + size, 16):
                nmoff, val, sz, inf, oth, shndx = struct.unpack_from("<IIIBBH", b, p)
                if shndx == 0 or shndx >= 0xff00 or nmoff == 0:
                    continue
                e = b.find(b"\0", stro + nmoff)
                if e < 0:
                    continue
                nm = b[stro + nmoff:e].decode("latin1")
                if not nm or nm[0] in ".$":
                    continue
                sec = sh[shndx]
                if not (sec[2] & 2):
                    continue
                if sec[2] & 4:
                    tc = "T"
                elif sec[1] == 8:
                    tc = "B"
                elif sec[2] & 1:
                    tc = "D"
                else:
                    tc = "R"
                if nm[0] == "_":
                    nm = nm[1:]
                syms.append((val, nm, tc))
        syms.sort(key=lambda x: (x[0], x[1]))
        seen = set()
        uniq = []
        for a, n, t in syms:
            if (a, n) not in seen:
                seen.add((a, n))
                uniq.append((a, n, t))
        syms = uniq
        names = {}
        pool = bytearray()
        for a, n, t in syms:
            if n not in names:
                names[n] = len(pool)
                pool += n.encode("latin1") + b"\0"
        stroff = 16 + len(syms) * 12
        total = stroff + len(pool)
        if total > SYMSZ:
            raise SystemExit("symbol table too big: %d" % total)
        buf = bytearray(SYMSZ)
        struct.pack_into("<IIII", buf, 0, MAGIC, len(syms), stroff, len(pool))
        for i, (a, n, t) in enumerate(syms):
            struct.pack_into("<IIBBH", buf, 16 + i * 12, a, names[n], ord(t), len(n), 0)
        buf[stroff:total] = pool
        target = None
        for a, n, t in syms:
            if n == "kdb_symdata":
                target = a
                break
        if target is None:
            raise SystemExit("kdb_symdata not found")
        foff = None
        for p_type, p_offset, p_vaddr, p_paddr, p_filesz, p_memsz in ph:
            if p_type == 1 and p_vaddr <= target < p_vaddr + p_filesz:
                foff = p_offset + (target - p_vaddr)
                break
        if foff is None or foff + SYMSZ > len(b):
            raise SystemExit("kdb_symdata not in file")
        b[foff:foff + SYMSZ] = buf
        open(path, "wb").write(b)
        print("%s: %d syms, %d bytes, patched at %08x file %x" %
              (path, len(syms), total, target, foff))


if __name__ == "__main__":
    main()
