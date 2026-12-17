#!/usr/bin/env python3
import struct, sys, time, os
HERE = os.path.dirname(os.path.abspath(__file__))
BSD = os.path.dirname(os.path.dirname(HERE))
IMG = os.environ.get('VM_PROGRESS_IMG') or os.path.join(BSD, 'build', 'boot.jlfs')
SB = 8192
def snapshot():
    data = open(IMG, 'rb').read()
    u32 = lambda b, o: struct.unpack_from('<I', b, o)[0]
    u16 = lambda b, o: struct.unpack_from('<H', b, o)[0]
    BSIZE = u32(data, SB + 48); FRAG = u32(data, SB + 56); IBLKNO = u32(data, SB + 16)
    FSBTODB = u32(data, SB + 100); NINDIR = u32(data, SB + 116); INOPB = u32(data, SB + 120)
    sec = lambda f: (f << FSBTODB) * 512
    def ino_bytes(ino):
        o = sec(IBLKNO + ((ino - 1) // INOPB) * FRAG) + ((ino - 1) % INOPB) * 128
        return data[o:o + 128]
    def block_frag(din, lbn):
        if lbn < 12: return u32(din, 40 + lbn * 4)
        idx = lbn - 12
        if idx < NINDIR:
            ind = u32(din, 88)
            return 0 if ind == 0 else u32(data, sec(ind) + idx * 4)
        idx -= NINDIR
        d = u32(din, 92)
        if d == 0: return 0
        sub = u32(data, sec(d) + (idx // NINDIR) * 4)
        if sub == 0: return 0
        return u32(data, sec(sub) + (idx % NINDIR) * 4)
    def readfile(ino):
        din = ino_bytes(ino); size = u32(din, 8)
        out = bytearray(); lbn = 0
        while len(out) < size:
            f = block_frag(din, lbn)
            if f == 0: break
            out += data[sec(f):sec(f) + BSIZE]; lbn += 1
        return bytes(out[:size])
    def listdir(ino):
        ent = readfile(ino); pos = 0; res = []
        while pos + 8 <= len(ent):
            e = u32(ent, pos); rl = u16(ent, pos + 4); nl = ent[pos + 7]
            if rl < 8 or pos + rl > len(ent): break
            if e and nl: res.append((ent[pos + 8:pos + 8 + nl].decode('latin1'), e))
            pos += rl
        return res
    def resolve(path):
        ino = 2
        for part in [p for p in path.split('/') if p]:
            found = None
            for n, e in listdir(ino):
                if n == part: found = e; break
            if found is None: return None
            ino = found
        return ino
    res = {}
    for d in ['/tmp/clr/utilcode', '/tmp/clr/vm']:
        ino = resolve(d)
        if ino is None:
            res[d] = None; continue
        names = [n for n, e in listdir(ino)]
        objs = set(n[:-2] for n in names if n.endswith('.o') and not n.endswith('.o.gcc.log'))
        logs = set()
        for n in names:
            if n.endswith('.int.c.clr.log'): logs.add(n[:-14])
            elif n.endswith('.o.gcc.log'): logs.add(n[:-10])
        res[d] = {'o': sorted(objs), 'logs': sorted(logs - objs),
                  'intc': sum(1 for n in names if n.endswith('.int.c'))}
    return res
if __name__ == '__main__':
    while True:
        try:
            s = snapshot()
        except Exception as e:
            print(time.strftime('%H:%M:%S'), 'ERR', e, flush=True); time.sleep(15); continue
        u = s.get('/tmp/clr/utilcode'); v = s.get('/tmp/clr/vm')
        print('%s  utilcode o=%s/54 (logs=%s)   vm o=%s/193 (logs=%s, int.c=%s)' % (
            time.strftime('%H:%M:%S'),
            len(u['o']) if u else '?', len(u['logs']) if u else '?',
            len(v['o']) if v else '?', len(v['logs']) if v else '?',
            v['intc'] if v else '?'), flush=True)
        if v and v['logs']:
            print('   vm pending/fail logs: ' + ' '.join(v['logs'][:10]) + (' ...' if len(v['logs']) > 10 else ''), flush=True)
        time.sleep(20)
