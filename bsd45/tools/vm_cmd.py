#!/usr/bin/env python3
"""Robust BSD45 guest serial command runner.

Sends one command slowly (serial RX FIFO is only 16 bytes), waits for an
explicit marker printed by the command itself, and streams everything to a log.
"""
import argparse
import ctypes
import ctypes.wintypes as wt
import time

GENERIC_READ = 0x80000000
GENERIC_WRITE = 0x40000000
OPEN_EXISTING = 3
INVALID = wt.HANDLE(-1).value

k32 = ctypes.windll.kernel32
k32.CreateFileW.restype = wt.HANDLE
k32.CreateFileW.argtypes = [
    wt.LPCWSTR, wt.DWORD, wt.DWORD, ctypes.c_void_p,
    wt.DWORD, wt.DWORD, wt.HANDLE,
]


def open_pipe(name, wait_ms=0):
    path = "\\\\.\\pipe\\" + name
    deadline = time.time() + wait_ms / 1000.0
    while True:
        h = k32.CreateFileW(
            path, GENERIC_READ | GENERIC_WRITE, 0, None,
            OPEN_EXISTING, 0, None,
        )
        if h not in (INVALID, None, 0):
            return h
        if time.time() >= deadline:
            raise OSError("cannot open pipe %s err=%d" % (name, k32.GetLastError()))
        time.sleep(0.1)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--pipe", default="bsd45_vm_serial")
    ap.add_argument("--log", required=True)
    ap.add_argument("--cmd", required=True)
    ap.add_argument("--marker", required=True)
    ap.add_argument("--timeout", type=int, default=60)
    ap.add_argument("--pace", type=float, default=0.06)
    ap.add_argument("--wait-prompt", type=int, default=15)
    ap.add_argument("--wait-pipe-ms", type=int, default=0)
    args = ap.parse_args()

    h = open_pipe(args.pipe, args.wait_pipe_ms)
    logf = open(args.log, "wb")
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
                time.sleep(0.02)

    def send(text):
        for byte in (text + "\r").encode():
            n = wt.DWORD(0)
            k32.WriteFile(h, bytes([byte]), 1, ctypes.byref(n), None)
            time.sleep(args.pace)

    # Drain whatever is pending, then wait for a shell prompt if needed.
    pump(0.3)
    if not buf.rstrip().endswith(b"#"):
        deadline = time.time() + args.wait_prompt
        while time.time() < deadline:
            pump(0.2)
            if buf.rstrip().endswith(b"#"):
                break

    send(args.cmd)

    marker = args.marker.encode()
    deadline = time.time() + args.timeout
    done = False
    while time.time() < deadline:
        pump(0.3)
        if marker in bytes(buf):
            done = True
            break
    pump(0.3)
    logf.close()
    print("done=%s bytes=%d" % (done, len(buf)), flush=True)
    return 0 if done else 1


if __name__ == "__main__":
    raise SystemExit(main())
