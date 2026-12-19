#!/usr/bin/env python3
"""qemu_run.py - boot BSD45 in QEMU and drive the guest over COM1 TCP.

Same script dialect as tools/vm_pipe_run.py:
  !wait <sec>   pause
  !shell        send CR + "shell", wait for the '#' prompt
  anything else is typed one byte at a time (guest RX is 100 Hz + 16-byte FIFO)
  blank lines and lines starting with '#' are ignored

usage:
  python tools/qemu_run.py --disk build/boot.jlfs --log build/q1.log \
      --script-file tools/vm_progress/w66.txt --done W66Z_DONE --timeout 900 \
      --mem 2048 --smp 6
"""
import argparse
import os
import socket
import subprocess
import sys
import time


def find_qemu():
    cands = [
        os.environ.get("QEMU", ""),
        r"C:\msys64\ucrt64\bin\qemu-system-i386.exe",
        r"C:\msys64\mingw64\bin\qemu-system-i386.exe",
        r"C:\msys64\mingw32\bin\qemu-system-i386.exe",
    ]
    for c in cands:
        if c and os.path.exists(c):
            return c
    return "qemu-system-i386.exe"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--iso", default="")
    ap.add_argument("--disk", default="")
    ap.add_argument("--mem", type=int, default=2048)
    ap.add_argument("--smp", type=int, default=6)
    ap.add_argument("--log", required=True)
    ap.add_argument("--timeout", type=int, default=600)
    ap.add_argument("--boot-timeout", type=int, default=120)
    ap.add_argument("--done", default="")
    ap.add_argument("--steps", nargs="*", default=[])
    ap.add_argument("--script-file", default="")
    ap.add_argument("--step-delay", type=float, default=1.0)
    ap.add_argument("--byte-delay", type=float, default=0.02)
    ap.add_argument("--serial-port", type=int, default=0)
    ap.add_argument("--no-boot-wait", action="store_true")
    ap.add_argument("--keep-qemu", action="store_true")
    ap.add_argument("--extra-arg", action="append", default=[])
    args = ap.parse_args()

    ws = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    iso = args.iso or os.path.join(ws, "out", "BSD45-ELF-x86.iso")
    if not os.path.exists(iso):
        raise SystemExit("ISO not found: %s" % iso)
    qemu = find_qemu()

    port = args.serial_port
    if not port:
        s = socket.socket()
        s.bind(("127.0.0.1", 0))
        port = s.getsockname()[1]
        s.close()

    cmd = [
        qemu, "-cdrom", iso, "-boot", "d", "-m", str(args.mem),
        "-smp", str(args.smp), "-display", "none", "-no-reboot",
        "-serial", "tcp:127.0.0.1:%d,server=on,wait=on" % port,
        "-monitor", "none",
    ]
    if args.disk:
        if not os.path.exists(args.disk):
            raise SystemExit("disk not found: %s" % args.disk)
        cmd += ["-drive",
                "file=%s,format=raw,if=ide,index=0,media=disk,cache=writeback" % args.disk]
    cmd += args.extra_arg
    creationflags = 0
    if os.name == "nt":
        creationflags = getattr(subprocess, "CREATE_NO_WINDOW", 0)
    print("qemu:", " ".join(cmd), flush=True)
    proc = subprocess.Popen(cmd, stdout=subprocess.DEVNULL,
                            stderr=subprocess.DEVNULL, creationflags=creationflags)

    sock = socket.socket()
    deadline = time.time() + 20
    while True:
        try:
            sock.connect(("127.0.0.1", port))
            break
        except OSError:
            if time.time() > deadline:
                raise SystemExit("cannot connect to qemu serial tcp:%d" % port)
            time.sleep(0.1)
    sock.setblocking(False)

    buf = bytearray()
    logf = open(args.log, "wb")

    def pump(wait_s):
        t0 = time.time()
        while True:
            try:
                d = sock.recv(8192)
                if d:
                    buf.extend(d)
                    logf.write(d)
                    logf.flush()
                    continue
            except BlockingIOError:
                pass
            except OSError:
                return
            if time.time() - t0 >= wait_s:
                break
            time.sleep(0.03)

    def send_line(text):
        for b in (text + "\r").encode():
            try:
                sock.sendall(bytes([b]))
            except OSError:
                return False
            time.sleep(args.byte_delay)
        return True

    try:
        if not args.no_boot_wait:
            t_boot = time.time() + args.boot_timeout
            while b"bsd45>" not in buf and time.time() < t_boot:
                pump(0.2)
            if b"bsd45>" not in buf:
                print("boot timeout: no monitor prompt; tail:", bytes(buf[-300:]), flush=True)
                return 3
            pump(0.3)

        steps = list(args.steps)
        if args.script_file:
            with open(args.script_file, "r", encoding="utf-8") as sf:
                steps = [ln.rstrip("\r\n") for ln in sf
                         if ln.strip() and not ln.lstrip().startswith("#")]
        t_end = time.time() + args.timeout
        for step in steps:
            if step == "!shell":
                pump(0.3)
                send_line("")
                pump(0.5)
                send_line("shell")
                ps = time.time()
                while time.time() - ps < 30:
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
            if not send_line(step):
                print("serial closed while sending", flush=True)
                break
            pump(args.step_delay)

        if args.done:
            marker = args.done.encode()
            ok = marker in buf
            while not ok and time.time() < t_end:
                pump(0.4)
                ok = marker in buf
            print("done:", ok, "bytes:", len(buf), flush=True)
            pump(0.5)
            return 0 if ok else 1
        while time.time() < t_end:
            pump(0.4)
        return 0
    finally:
        try:
            sock.close()
        except OSError:
            pass
        logf.close()
        if not args.keep_qemu:
            try:
                proc.kill()
            except OSError:
                pass


if __name__ == "__main__":
    sys.exit(main())
