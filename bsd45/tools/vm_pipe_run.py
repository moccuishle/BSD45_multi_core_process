#!/usr/bin/env python3
"""vm_pipe_run.py - drive the BSD45 VMware guest over its COM1 named pipe.

usage:
  python vm_pipe_run.py --pipe bsd45_vm_serial --log vm_run.log \
      --steps "shell" "cd /mnt/edg30" "sh build_rt.sh" --done RT_BUILD_DONE \
      --timeout 1800

Connects to \\.\pipe\<pipe> (VMware serial0 endpoint=server), types "shell",
waits for the '#' prompt, sends each step followed by CR, and waits until the
--done string shows up in the serial stream (or timeout).  Everything received
is written to --log continuously.
"""
import argparse
import ctypes
import ctypes.wintypes as wt
import sys
import time

GENERIC_READ = 0x80000000
GENERIC_WRITE = 0x40000000
OPEN_EXISTING = 3
INVALID = wt.HANDLE(-1).value

k32 = ctypes.windll.kernel32
k32.CreateFileW.restype = wt.HANDLE
k32.CreateFileW.argtypes = [wt.LPCWSTR, wt.DWORD, wt.DWORD, ctypes.c_void_p,
                            wt.DWORD, wt.DWORD, wt.HANDLE]

def open_pipe(name, wait_ms=0):
    path = r"\\.\pipe" + "\\" + name
    deadline = time.time() + wait_ms / 1000.0
    while True:
        h = k32.CreateFileW(path, GENERIC_READ | GENERIC_WRITE, 0, None,
                            OPEN_EXISTING, 0, None)
        if h != INVALID and h is not None:
            return h
        if time.time() >= deadline:
            raise OSError("CreateFileW(%s) failed err=%d" % (path, k32.GetLastError()))
        time.sleep(0.05)

def write_pipe(h, data: bytes):
    n = wt.DWORD(0)
    ok = k32.WriteFile(h, data, len(data), ctypes.byref(n), None)
    if not ok:
        raise OSError("WriteFile failed err=%d" % k32.GetLastError())
    return n.value

def read_pipe(h):
    avail = wt.DWORD(0)
    ok = k32.PeekNamedPipe(h, None, 0, None, ctypes.byref(avail), None)
    if not ok:
        return b""
    if avail.value == 0:
        return b""
    total = b""
    while avail.value > 0:
        want = min(avail.value, 8192)
        buf = ctypes.create_string_buffer(want)
        got = wt.DWORD(0)
        ok = k32.ReadFile(h, buf, want, ctypes.byref(got), None)
        if not ok or got.value == 0:
            break
        total += buf.raw[:got.value]
        ok = k32.PeekNamedPipe(h, None, 0, None, ctypes.byref(avail), None)
        if not ok:
            break
    return total

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--pipe", default="bsd45_vm_serial")
    ap.add_argument("--log", required=True)
    ap.add_argument("--timeout", type=int, default=600)
    ap.add_argument("--done", default="")
    ap.add_argument("--steps", nargs="*", default=[])
    ap.add_argument("--script-file", default="")
    ap.add_argument("--shell", action="store_true",
                    help="enter 'shell' first and wait for the # prompt")
    ap.add_argument("--step-delay", type=float, default=1.0)
    ap.add_argument("--byte-delay", type=float, default=0.02,
                    help="per-byte pacing for typed lines (guest 100Hz RX tick)")
    ap.add_argument("--wait-pipe-ms", type=int, default=0,
                    help="retry opening the serial pipe for this long")
    args = ap.parse_args()

    h = open_pipe(args.pipe, args.wait_pipe_ms)
    buf = bytearray()
    logf = open(args.log, "wb")
    def pump(wait_s):
        t0 = time.time()
        while time.time() - t0 < wait_s:
            d = read_pipe(h)
            if d:
                buf.extend(d)
                logf.write(d)
                logf.flush()
            else:
                time.sleep(0.03)

    t_end = time.time() + args.timeout
    steps = list(args.steps)
    if args.script_file:
        with open(args.script_file, "r", encoding="utf-8") as sf:
            steps = [ln.rstrip("\r\n") for ln in sf if ln.strip()]
    if args.shell and "!shell" not in steps:
        steps.insert(0, "!shell")
    for step in steps:
        if step == "!shell":
            pump(0.3)
            write_pipe(h, b"\r")
            pump(0.5)
            write_pipe(h, b"shell\r")
            ps = time.time()
            while time.time() - ps < 25:
                pump(0.1)
                if b"# " in buf:
                    break
            print("shell prompt:", b"# " in buf, flush=True)
            pump(0.3)
            continue
        if step.startswith("!wait "):
            pump(float(step.split()[1]))
            continue
        print("send:", step, flush=True)
        # Pace one byte at a time: the guest serial RX is serviced on the
        # 100 Hz tick with a 16-byte FIFO, so a whole command written in one
        # burst loses its tail ("cd /mnt/edg30" arrives as "cd /mn").
        for b in (step + "\r").encode():
            write_pipe(h, bytes([b]))
            time.sleep(args.byte_delay)
        pump(args.step_delay)

    if args.done:
        marker = args.done.encode()
        ok = marker in buf
        while not ok and time.time() < t_end:
            pump(0.4)
            ok = marker in buf
        print("done:", ok, "bytes:", len(buf), flush=True)
        pump(0.5)
        logf.close()
        return 0 if ok else 1

    while time.time() < t_end:
        pump(0.4)
    logf.close()
    return 0

if __name__ == "__main__":
    sys.exit(main())