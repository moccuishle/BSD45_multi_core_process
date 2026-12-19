#!/usr/bin/env python3
"""jlfs_addtree.py - add a whole host directory tree to a JLFS image in place.
usage: jlfs_addtree.py image.jlfs /guest/dir hostdir
Allocates inodes/blocks and appends directory entries; creates missing
directories.  Stop QEMU/VMware before patching."""
import os
import struct
import sys
import time

IMG, DEST, SRC = sys.argv[1], sys.argv[2], sys.argv[3]
BSIZE = 4096
INOSIZE = 128
NIN = 1024
IFREG = 0o100000
IFDIR = 0o040000
IFMT = 0o170000
CG_INOMAP = 64

f = open(IMG, "r+b")


def rd(off, n):
    f.seek(off)
    return f.read(n)


def wr(off, b):
    f.seek(off)
    f.write(b)


def u32(b, o):
    return struct.unpack_from("<I", b, o)[0]


def u16(b, o):
    return struct.unpack_from("<H", b, o)[0]


SB = bytearray(rd(8192, 1400))
if u32(SB, 1372) != 0x011954:
    sys.exit("bad magic")
TOTAL = u32(SB, 36)
IBLKNO = u32(SB, 16)
DBLKNO = u32(SB, 20)
FSBTODB = u32(SB, 100)
NIN = u32(SB, 116) if False else NIN
INOPB = u32(SB, 120)
CSADDR = u32(SB, 152)
CGSIZE = u32(SB, 160)
IPG = u32(SB, 184)
FRAGMAP = max((64 + (IPG + 7) // 8 + 7) // 8 * 8, 128)


def sec(frag):
    return (frag << FSBTODB) * 512


def ino_off(ino):
    return sec(IBLKNO + ((ino - 1) // INOPB) * 8) + ((ino - 1) % INOPB) * INOSIZE


def read_ino(ino):
    return rd(ino_off(ino), INOSIZE)


def write_ino(ino, din):
    wr(ino_off(ino), bytes(din))


def block_frag(din, lbn):
    if lbn < 12:
        return u32(din, 40 + lbn * 4)
    idx = lbn - 12
    if idx < NIN:
        indir = u32(din, 88)
        if indir == 0:
            return 0
        return u32(rd(sec(indir) + idx * 4, 4), 0)
    idx -= NIN
    dindir = u32(din, 92)
    if dindir == 0:
        return 0
    sub = u32(rd(sec(dindir) + (idx // NIN) * 4, 4), 0)
    if sub == 0:
        return 0
    return u32(rd(sec(sub) + (idx % NIN) * 4, 4), 0)


def read_file(ino):
    din = read_ino(ino)
    size = struct.unpack_from("<Q", din, 8)[0]
    out = bytearray()
    lbn = 0
    while len(out) < size:
        frag = block_frag(din, lbn)
        if frag == 0:
            break
        out += rd(sec(frag), BSIZE)
        lbn += 1
    return bytes(out[:size])


def lookup_part(dir_ino, part):
    ents = read_file(dir_ino)
    pos = 0
    while pos + 8 <= len(ents):
        e_ino = u32(ents, pos)
        reclen = u16(ents, pos + 4)
        namlen = ents[pos + 7]
        if reclen < 8 or pos + reclen > len(ents):
            break
        if e_ino and namlen and ents[pos + 8:pos + 8 + namlen].decode("latin1") == part:
            return e_ino
        pos += reclen
    return None


cg_off = sec(CSADDR)
cg = bytearray(rd(cg_off, CGSIZE))
if u32(cg, 0) != 0x4a4c4653:
    sys.exit("bad CG magic")

used_frags = 0
nifree = u32(SB, 200)
nffree = u32(SB, 204)


def alloc_block():
    global used_frags
    start = (max(DBLKNO, 0) + 7) // 8 * 8
    for fr in range(start, TOTAL - 8, 8):
        byte_i = FRAGMAP + fr // 8
        if cg[byte_i] == 0:
            cg[byte_i] = 0xff
            used_frags += 8
            return fr
    sys.exit("no free block in bitmap")


def alloc_inode():
    for ino in range(2, IPG + 1):
        bi = CG_INOMAP + (ino - 1) // 8
        mask = 1 << ((ino - 1) % 8)
        if (cg[bi] & mask) == 0:
            cg[bi] |= mask
            return ino
    sys.exit("no free inode in bitmap")


def alloc_blocks(nblocks):
    if nblocks > 12 + NIN + NIN * NIN:
        sys.exit("file too big: %d blocks" % nblocks)
    blocks = [alloc_block() for _ in range(min(nblocks, 12))]
    rest = nblocks - 12
    ib0 = ib1 = 0
    if rest > 0:
        n1 = min(rest, NIN)
        ib0 = alloc_block()
        p0 = [alloc_block() for _ in range(n1)]
        arr = bytearray(BSIZE)
        for i, b in enumerate(p0):
            struct.pack_into("<I", arr, i * 4, b)
        wr(sec(ib0), bytes(arr))
        blocks += p0
        rest -= n1
    if rest > 0:
        ib1 = alloc_block()
        dsub = []
        while rest > 0:
            sub = alloc_block()
            n = min(rest, NIN)
            ptrs = [alloc_block() for _ in range(n)]
            arr = bytearray(BSIZE)
            for i, b in enumerate(ptrs):
                struct.pack_into("<I", arr, i * 4, b)
            wr(sec(sub), bytes(arr))
            dsub.append(sub)
            blocks += ptrs
            rest -= n
        arr = bytearray(BSIZE)
        for i, b in enumerate(dsub):
            struct.pack_into("<I", arr, i * 4, b)
        wr(sec(ib1), bytes(arr))
    return blocks, ib0, ib1


def write_data(blocks, data):
    for i, fr in enumerate(blocks):
        chunk = data[i * BSIZE:(i + 1) * BSIZE]
        if len(chunk) < BSIZE:
            chunk = chunk + bytes(BSIZE - len(chunk))
        wr(sec(fr), chunk)


def make_inode(mode, size, blocks, ib0, ib1):
    now = int(time.time()) + 86400
    nd = bytearray(INOSIZE)
    struct.pack_into("<H", nd, 0, mode)
    struct.pack_into("<h", nd, 2, 1 if (mode & IFMT) == IFREG else 2)
    struct.pack_into("<Q", nd, 8, size)
    struct.pack_into("<i", nd, 24, now)
    struct.pack_into("<i", nd, 32, now)
    db = [blocks[i] if i < min(len(blocks), 12) else 0 for i in range(12)]
    struct.pack_into("<12I", nd, 40, *db)
    struct.pack_into("<3I", nd, 88, ib0, ib1, 0)
    struct.pack_into("<I", nd, 104, len(blocks) * 8)
    struct.pack_into("<I", nd, 108, 1)
    return nd


def dir_append(dir_ino, child_ino, dtype, name):
    ddin = bytearray(read_ino(dir_ino))
    if (u16(ddin, 0) & IFMT) != IFDIR:
        sys.exit("parent not a directory")
    old_dir = read_file(dir_ino)
    namlen = len(name)
    reclen = (namlen + 8 + 3) & ~3
    ent = struct.pack("<IHBB", child_ino, reclen, dtype, namlen) + name.encode("latin1")
    ent += bytes(reclen - len(ent))
    new_dir = old_dir + ent
    old_nblocks = (len(old_dir) + BSIZE - 1) // BSIZE
    new_nblocks = (len(new_dir) + BSIZE - 1) // BSIZE
    for lbn in range(new_nblocks):
        frag = block_frag(ddin, lbn)
        if frag == 0:
            frag = alloc_block()
            if lbn < 12:
                struct.pack_into("<I", ddin, 40 + lbn * 4, frag)
            else:
                idx = lbn - 12
                if idx < NIN:
                    ind = u32(ddin, 88)
                    if ind == 0:
                        ind = alloc_block()
                        wr(sec(ind), bytes(BSIZE))
                        struct.pack_into("<I", ddin, 88, ind)
                    buf = bytearray(rd(sec(ind), BSIZE))
                    struct.pack_into("<I", buf, idx * 4, frag)
                    wr(sec(ind), bytes(buf))
                else:
                    sys.exit("directory too large")
        chunk = new_dir[lbn * BSIZE:(lbn + 1) * BSIZE]
        if len(chunk) < BSIZE:
            chunk = chunk + bytes(BSIZE - len(chunk))
        wr(sec(frag), chunk)
    struct.pack_into("<Q", ddin, 8, len(new_dir))
    struct.pack_into("<I", ddin, 104, new_nblocks * 8)
    write_ino(dir_ino, ddin)


def mkdir(dir_ino, name):
    ino = alloc_inode()
    frag = alloc_block()
    dirbuf = bytearray(BSIZE)
    r1 = (1 + 8 + 3) & ~3
    r2 = (2 + 8 + 3) & ~3
    struct.pack_into("<IHBB", dirbuf, 0, ino, r1, 4, 1)
    dirbuf[8] = ord(".")
    struct.pack_into("<IHBB", dirbuf, r1, dir_ino, r2, 4, 2)
    dirbuf[r1 + 8] = ord(".")
    dirbuf[r1 + 9] = ord(".")
    wr(sec(frag), bytes(dirbuf))
    nd = make_inode(IFDIR | 0o755, r1 + r2, [frag], 0, 0)
    write_ino(ino, nd)
    dir_append(dir_ino, ino, 4, name)
    return ino


def add_file(dir_ino, name, data):
    nblocks = max(1, (len(data) + BSIZE - 1) // BSIZE)
    blocks, ib0, ib1 = alloc_blocks(nblocks)
    write_data(blocks, data)
    nd = make_inode(IFREG | 0o644, len(data), blocks, ib0, ib1)
    ino = alloc_inode()
    write_ino(ino, nd)
    dir_append(dir_ino, ino, 8, name)


# ---- resolve/create destination directory ----------------------------
parts = [p for p in DEST.split("/") if p]
dir_ino = 2
for part in parts:
    nxt = lookup_part(dir_ino, part)
    if nxt is None:
        nxt = mkdir(dir_ino, part)
    dir_ino = nxt

cache = {"": dir_ino}
nfiles = ndirs = 0


def ensure(rel):
    global ndirs
    ino = cache.get(rel)
    if ino is not None:
        return ino
    parent, name = os.path.split(rel)
    pino = ensure(parent)
    ino = lookup_part(pino, name)
    if ino is None:
        ino = mkdir(pino, name)
        ndirs += 1
        print("dir", rel)
    cache[rel] = ino
    return ino


for root, dirs, files in os.walk(SRC):
    dirs.sort()
    files.sort()
    relroot = os.path.relpath(root, SRC)
    if relroot == ".":
        relroot = ""
    dino = ensure(relroot) if relroot else dir_ino
    for fn in files:
        full = os.path.join(root, fn)
        rel = os.path.join(relroot, fn) if relroot else fn
        if lookup_part(dino, fn) is not None:
            continue
        if not os.path.exists(full):
            print("skip link", rel)
            continue
        with open(full, "rb") as fh:
            data = fh.read()
        add_file(dino, fn, data)
        nfiles += 1
        if nfiles % 100 == 0:
            print("added", nfiles)

# ---- flush bitmap/superblock -----------------------------------------
wr(cg_off, bytes(cg))
struct.pack_into("<i", SB, 204, nffree - used_frags)
struct.pack_into("<i", SB, 200, nifree - (nfiles + ndirs))
wr(8192, bytes(SB))
f.flush()
f.close()
print("added %d files, %d dirs, %d frags; free inodes %d -> %d, free frags %d -> %d" %
      (nfiles, ndirs, used_frags, nifree, nifree - nfiles - ndirs,
       nffree, nffree - used_frags))
