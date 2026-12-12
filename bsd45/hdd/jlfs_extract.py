"""jlfs_extract.py - pull one file out of a JLFS image built by hdd/mkjlfs.*

usage: python jlfs_extract.py image.jlfs /path/inside/image out.bin

The guest mounts the same image at /mnt, so "/build/bsd45.elf" here is
"/mnt/build/bsd45.elf" in the guest.  Used to fetch the kernel that
build_kernel_guest.sh wrote onto the source disk, so it can be packed into an
ISO and booted (see docs/in-guest-kernel-build.md).

The on-disk layout is the 4.4BSD UFS1 one that hdd/mkjlfs.py paints: 8192-byte
superblock, 128-byte dinodes, frag-addressed block pointers with single and
double indirect blocks.
"""
import struct
import sys

if len(sys.argv) != 4:
    sys.exit(__doc__.splitlines()[2].strip())

IMG, PATH, OUT = sys.argv[1], sys.argv[2], sys.argv[3]
data = open(IMG, 'rb').read()
SB = 8192


def u32(b, o):
    return struct.unpack_from('<I', b, o)[0]


def u16(b, o):
    return struct.unpack_from('<H', b, o)[0]


BSIZE = u32(data, SB + 48)
FSIZE = u32(data, SB + 52)
FRAG = u32(data, SB + 56)
IBLKNO = u32(data, SB + 16)
FSBTODB = u32(data, SB + 100)
NINDIR = u32(data, SB + 116)
INOPB = u32(data, SB + 120)
IPG = u32(data, SB + 184)
MAGIC = u32(data, SB + 1372)
if MAGIC != 0x011954:
    sys.exit('bad magic %#x' % MAGIC)


def sec(frag):
    return (frag << FSBTODB) * 512


def read_ino(ino):
    frag = IBLKNO + ((ino - 1) // INOPB) * FRAG
    off = ((ino - 1) % INOPB) * 128
    o = sec(frag) + off
    return data[o:o + 128]


def block_frag(din, lbn):
    if lbn < 12:
        return u32(din, 40 + lbn * 4)
    idx = lbn - 12
    if idx < NINDIR:
        indir = u32(din, 88)
        if indir == 0:
            return 0
        return u32(data, sec(indir) + idx * 4)
    idx -= NINDIR
    dindir = u32(din, 92)
    if dindir == 0:
        return 0
    sub = u32(data, sec(dindir) + (idx // NINDIR) * 4)
    if sub == 0:
        return 0
    return u32(data, sec(sub) + (idx % NINDIR) * 4)


def read_file(ino):
    din = read_ino(ino)
    size = u32(din, 8)
    out = bytearray()
    lbn = 0
    while len(out) < size:
        frag = block_frag(din, lbn)
        if frag == 0:
            break
        out += data[sec(frag):sec(frag) + BSIZE]
        lbn += 1
    return bytes(out[:size])


ino = 2
for part in [p for p in PATH.split('/') if p]:
    ents = read_file(ino)
    pos, found = 0, None
    while pos + 8 <= len(ents):
        e_ino = u32(ents, pos)
        reclen = u16(ents, pos + 4)
        namlen = ents[pos + 7]
        if reclen < 8 or pos + reclen > len(ents):
            break
        if e_ino and namlen and ents[pos + 8:pos + 8 + namlen].decode('latin1') == part:
            found = e_ino
            break
        pos += reclen
    if found is None:
        sys.exit('not found: ' + part)
    ino = found

blob = read_file(ino)
open(OUT, 'wb').write(blob)
print('extracted %s ino=%d %d bytes -> %s' % (PATH, ino, len(blob), OUT))
