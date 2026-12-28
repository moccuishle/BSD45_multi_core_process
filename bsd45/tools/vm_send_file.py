#!/usr/bin/env python3
"""Send one file to the BSD45 guest over the serial pipe via /mnt/tmp/xfer.

Uses a pure ASCII hex protocol so it works through the guest serial console's
canonical tty without needing termios raw mode.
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

if len(sys.argv) < 4:
    sys.exit("usage: vm_send_file.py <pipe> <guest_path> <host_file> [log] [pace]")
pipe, guest_path, host_file = sys.argv[1], sys.argv[2], sys.argv[3]
logpath = sys.argv[4] if len(sys.argv) > 4 else "vm_send.log"
pace = float(sys.argv[5]) if len(sys.argv) > 5 else 0.001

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
            time.sleep(0.005)

def send_raw(data):
    n = wt.DWORD(0)
    k32.WriteFile(h, data, len(data), ctypes.byref(n), None)

def send_text(s, pace=0.01):
    for c in s.encode():
        send_raw(bytes([c]))
        time.sleep(pace)

# Recover prompt
pump(0.3)
k32.WriteFile(h, bytes([3]), 1, ctypes.byref(wt.DWORD(0)), None)
pump(0.5)
send_text("\r")
pump(0.5)
if b"# " not in buf[-2000:]:
    k32.WriteFile(h, bytes([3]), 1, ctypes.byref(wt.DWORD(0)), None)
    pump(0.5)
    send_text("\r")
    pump(0.5)

data = open(host_file, "rb").read()
send_text("/mnt/tmp/xfer\r")
end = time.time() + 10
while b"XFER_READY" not in buf and time.time() < end:
    pump(0.2)
if b"XFER_READY" not in buf:
    logf.close()
    sys.exit("xfer did not become ready")

send_text("XFER %d %s\r" % (len(data), guest_path), pace)
pump(0.02)
for i in range(0, len(data), 64):
    line = data[i:i + 64].hex() + "\r"
    send_text(line, pace)
    pump(0.02)
end = time.time() + 20
while b"XFER_DONE" not in buf and b"XFER_ERR" not in buf and time.time() < end:
    pump(0.1)
logf.flush()
logf.close()
if b"XFER_DONE" not in buf:
    sys.exit("transfer failed")
print("sent %d bytes -> %s" % (len(data), guest_path))
