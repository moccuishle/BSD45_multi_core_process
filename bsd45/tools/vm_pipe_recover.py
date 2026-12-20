#!/usr/bin/env python3
"""Recover a stuck guest shell (Ctrl-C), then send steps and wait for a plain marker.

Avoids $(...) in commands: the BSD45 /bin/sh is a classic sh without command
substitution, so `echo X_$(echo DONE)` leaves the shell at a `> ` continuation
prompt. Use a plain literal marker instead.
"""
import ctypes
import ctypes.wintypes as wt
import sys
import time

GENERIC_READ = 0x80000000
GENERIC_WRITE = 0x40000000
OPEN_EXISTING = 3
k32 = ctypes.windll.kernel32
k32.CreateFileW.restype = wt.HANDLE
k32.CreateFileW.argtypes = [wt.LPCWSTR, wt.DWORD, wt.DWORD, ctypes.c_void_p,
                            wt.DWORD, wt.DWORD, wt.HANDLE]

pipe = sys.argv[1] if len(sys.argv) > 1 else "bsd45_vm_serial"
logpath = sys.argv[2] if len(sys.argv) > 2 else "vm_recover.log"
cmd = sys.argv[3] if len(sys.argv) > 3 else "sh /mnt/edg30/run_gdb_build.sh"
marker = sys.argv[4] if len(sys.argv) > 4 else "GDBBUILD_DONE"
timeout = int(sys.argv[5]) if len(sys.argv) > 5 else 900

path = r"\\.\pipe" + "\\" + pipe
h = k32.CreateFileW(path, GENERIC_READ | GENERIC_WRITE, 0, None, OPEN_EXISTING, 0, None)
if h in (None, wt.HANDLE(-1).value):
    sys.exit("cannot open pipe")
logf = open(logpath, "wb")
buf = bytearray()

def pump(sec):
    end = time.time() + sec
    while time.time() < end:
        avail = wt.DWORD(0)
        ok = k32.PeekNamedPipe(h, None, 0, None, ctypes.byref(avail), None)
        if ok and avail.value > 0:
            want = min(avail.value, 8192)
            b = ctypes.create_string_buffer(want)
            got = wt.DWORD(0)
            k32.ReadFile(h, b, want, ctypes.byref(got), None)
            chunk = b.raw[:got.value]
            buf.extend(chunk)
            logf.write(chunk)
            logf.flush()
        else:
            time.sleep(0.05)

def send(s, pace=0.02):
    for c in s.encode():
        n = wt.DWORD(0)
        k32.WriteFile(h, bytes([c]), 1, ctypes.byref(n), None)
        time.sleep(pace)

# 1) Ctrl-C to break any `> ` continuation, then wait for '#' prompt
pump(0.5)
k32.WriteFile(h, bytes([3]), 1, ctypes.byref(wt.DWORD(0)), None)
pump(1.0)
send("\r")
pump(1.0)
# if still stuck at continuation, another Ctrl-C
if b"# " not in buf[-2000:]:
    k32.WriteFile(h, bytes([3]), 1, ctypes.byref(wt.DWORD(0)), None)
    pump(1.0)
    send("\r")
    pump(1.0)

# 2) send the real command
send(cmd + "\r")

# 3) wait for plain marker
t_end = time.time() + timeout
ok = marker.encode() in buf
while not ok and time.time() < t_end:
    pump(0.5)
    ok = marker.encode() in buf
logf.flush()
logf.close()
print("done:", ok, "bytes:", len(buf), flush=True)
sys.exit(0 if ok else 1)
