#!/usr/bin/env python3
"""jlfs_put.py - overwrite an existing file in a JLFS image in place.
usage: jlfs_put.py image.jlfs /guest/path localfile
Reuses the file's existing data blocks when the new content fits; otherwise
allocates additional blocks (direct + single/double indirect). Stop the VM
before patching. Because it keeps the same inode, the guest sees the change
after reboot unlike addtree-added files in some kernels.
"""
import os
import struct
import sys

IMG, DEST, SRC = sys.argv[1], sys.argv[2], sys.argv[3]
BSIZE = 4096
INOSIZE = 128
NIN = 1024
IFMT = 0o170000
IFREG = 0o100000
CG_INOMAP = 64

f = open(IMG, "r+b")

def rd(off, n):
    f.seek(off); return f.read(n)
def wr(off, b):
    f.seek(off); f.write(b)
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

def set_block_frag(din, lbn, frag):
    if lbn < 12:
        struct.pack_into("<I", din, 40 + lbn * 4, frag)
        return
    idx = lbn - 12
    if idx < NIN:
        ind = u32(din, 88)
        if ind == 0:
            ind = alloc_block()
            wr(sec(ind), bytes(BSIZE))
            struct.pack_into("<I", din, 88, ind)
        buf = bytearray(rd(sec(ind), BSIZE))
        struct.pack_into("<I", buf, idx * 4, frag)
        wr(sec(ind), bytes(buf))
        return
    idx -= NIN
    dind = u32(din, 92)
    if dind == 0:
        dind = alloc_block()
        wr(sec(dind), bytes(BSIZE))
        struct.pack_into("<I", din, 92, dind)
    sub = u32(rd(sec(dind) + (idx // NIN) * 4, 4), 0)
    if sub == 0:
        sub = alloc_block()
        wr(sec(sub), bytes(BSIZE))
        buf = bytearray(rd(sec(dind), BSIZE))
        struct.pack_into("<I", buf, (idx // NIN) * 4, sub)
        wr(sec(dind), bytes(buf))
    sbuf = bytearray(rd(sec(sub), BSIZE))
    struct.pack_into("<I", sbuf, (idx % NIN) * 4, frag)
    wr(sec(sub), bytes(sbuf))

# resolve destination path
parts = [p for p in DEST.split("/") if p]
ino = 2
for part in parts:
    nxt = lookup_part(ino, part)
    if nxt is None:
        sys.exit("not found: " + part)
    ino = nxt

din = bytearray(read_ino(ino))
if (u16(din, 0) & IFMT) != IFREG:
    sys.exit("not a regular file")

with open(SRC, "rb") as fh:
    data = fh.read()
nblocks = max(1, (len(data) + BSIZE - 1) // BSIZE)

# reuse existing blocks, allocate more if needed
for lbn in range(nblocks):
    frag = block_frag(din, lbn)
    if frag == 0:
        frag = alloc_block()
        set_block_frag(din, lbn, frag)
    chunk = data[lbn * BSIZE:(lbn + 1) * BSIZE]
    if len(chunk) < BSIZE:
        chunk = chunk + bytes(BSIZE - len(chunk))
    wr(sec(frag), chunk)

struct.pack_into("<Q", din, 8, len(data))
struct.pack_into("<I", din, 104, nblocks * 8)
write_ino(ino, din)

wr(cg_off, bytes(cg))
struct.pack_into("<i", SB, 204, nffree - used_frags)
wr(8192, bytes(SB))
f.flush()
f.close()
print("put %s (%d bytes, %d blocks) -> %s ino=%d" % (SRC, len(data), nblocks, DEST, ino))
