import struct, sys
src, dst = sys.argv[1], sys.argv[2]
d = bytearray(open(src, 'rb').read())
magic, text, data, bss, syms, entry, trsize, drsize = struct.unpack_from('<8I', d, 0)
assert magic == 0x107, hex(magic)
so = 32 + text + data + trsize + drsize
strp = so + syms
textoff = 32
want = {
    '_NDirectGenericStubComputeFrameSize': 12,
    '_NDirectGenericStubBuildArguments': 28,
    '_NDirectGenericStubPostCall': 36,
}
pat = bytes.fromhex('5b5e5fc9c3000000')
done = {}
for i in range(syms // 12):
    n_strx, n_type, n_other, n_desc, n_value = struct.unpack_from('<IBBhI', d, so + i*12)
    if n_strx == 0:
        continue
    e = d.find(b'\0', strp + n_strx)
    nm = bytes(d[strp + n_strx:e]).decode('latin1')
    if nm in want:
        v = n_value
        win = bytes(d[textoff + v:textoff + v + 0x1000])
        idx = win.find(pat)
        assert idx >= 0, (nm, hex(v))
        pos = textoff + v + idx
        assert bytes(d[pos:pos+8]) == pat, (nm, hex(pos), bytes(d[pos:pos+8]).hex())
        n = want[nm]
        d[pos+4:pos+8] = b'\xc2' + struct.pack('<H', n) + b'\x00'
        done[nm] = (pos, n, bytes(d[pos:pos+8]).hex())
        print('%s: value=%08x pos=%08x ret=%d -> %s' % (nm, v, pos, n, done[nm][2]))
assert len(done) == 3, done
open(dst, 'wb').write(d)
print('wrote', dst, len(d))
