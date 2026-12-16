#!/usr/bin/env bash
# boot_disk.sh - boot the BSD45 ISO under QEMU, optionally with the writable
#                JLFS data disk attached as primary master, type a sequence of
#                commands into the guest shell and dump the serial log.
#
# Bash counterpart of tools/boot_disk.ps1 for Ubuntu/Linux hosts.  QEMU serial
# is a local TCP server driven by an embedded python3 helper with the same
# byte-wise pacing as the .ps1 (guest RX has a 16-byte FIFO on a 100 Hz tick).
# Keys are "command::delay_ms" (default delay 3000 ms).
#
#   bash tools/boot_disk.sh -Hda build/edg30s.jlfs -SmpOn \
#       -Keys 'cd /mnt/edg30' 'TMPDIR=/mnt/tmp /bin/make -j4 -k -f makefile.clr' \
#       -Done CLRBATCH_DONE
set -uo pipefail

tools="$(cd "$(dirname "$0")" && pwd)"
ws="$(dirname "$tools")"
. "$ws/tools-find.sh"

Iso="$ws/out/BSD45-ELF-x86.iso"
Hda=""
MemMB=128
CpuCount=4
BootTimeoutSec=60
Log=""
Done=""
DoneTimeoutMs=3600000
Tail=60
SmpOn=0
Keys=()

while [ $# -gt 0 ]; do
	case "$1" in
		-Iso|--iso) Iso="${2:-}"; shift 2 || shift ;;
		-Hda|--hda) Hda="${2:-}"; shift 2 || shift ;;
		-MemMB|--mem) MemMB="${2:-}"; shift 2 || shift ;;
		-CpuCount|--cpus) CpuCount="${2:-}"; shift 2 || shift ;;
		-BootTimeoutSec|--boot-timeout) BootTimeoutSec="${2:-}"; shift 2 || shift ;;
		-Log|--log) Log="${2:-}"; shift 2 || shift ;;
		-Done|--done) Done="${2:-}"; shift 2 || shift ;;
		-DoneTimeoutMs|--done-timeout-ms) DoneTimeoutMs="${2:-}"; shift 2 || shift ;;
		-Tail|--tail) Tail="${2:-}"; shift 2 || shift ;;
		-SmpOn|--smp-on) SmpOn=1; shift ;;
		-Keys|--keys)
			shift
			while [ $# -gt 0 ]; do
				case "$1" in -*) break ;; esac
				Keys+=("$1"); shift
			done ;;
		-h|--help) sed -n '2,15p' "$0" | sed 's/^# \{0,1\}//'; exit 0 ;;
		*) echo "boot_disk.sh: unknown option $1" >&2; exit 2 ;;
	esac
done

[ -f "$Iso" ] || { echo "ISO not found: $Iso" >&2; exit 1; }
[ -z "$Hda" ] || [ -f "$Hda" ] || { echo "disk image not found: $Hda" >&2; exit 1; }
QEMU="${QEMU:-$(command -v qemu-system-i386 || true)}"
[ -n "$QEMU" ] || { echo "qemu-system-i386 not found" >&2; exit 1; }
PY="$(command -v python3 || command -v python || true)"
[ -n "$PY" ] || { echo "python3 not found" >&2; exit 1; }
[ -n "$Log" ] || Log="$ws/build/boot-$(date +%H%M%S).log"
[ -n "$Hda" ] && Hda="$(cd "$(dirname "$Hda")" && pwd)/$(basename "$Hda")"

"$PY" - "$QEMU" "$Iso" "$Hda" "$MemMB" "$CpuCount" "$BootTimeoutSec" "$Log" \
	"$Done" "$DoneTimeoutMs" "$Tail" "$SmpOn" "${Keys[@]}" <<'PY'
import os, socket, subprocess, sys, time

(qemu, iso, hda, mem, cpus, boot_to, log_path, done, done_to_ms,
 tail, smp_on) = sys.argv[1:12]
keys = sys.argv[12:]

ls = socket.socket()
ls.bind(("127.0.0.1", 0))
port = ls.getsockname()[1]
ls.listen(1)

args = [qemu, "-cdrom", iso, "-boot", "d", "-m", str(mem), "-smp", str(cpus),
        "-display", "none", "-no-reboot",
        "-serial", "tcp:127.0.0.1:%d,server=on,wait=off" % port]
if hda:
    args += ["-drive", "file=%s,format=raw,if=ide,index=0,media=disk,cache=writeback" % hda]

proc = subprocess.Popen(args, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
ls.settimeout(10.0)
try:
    conn, _ = ls.accept()
except Exception as e:
    proc.kill()
    sys.exit("cannot connect to serial: %s" % e)
conn.setblocking(False)

buf = bytearray()
last_flush = time.time()

def flush():
    global last_flush
    try:
        open(log_path, "wb").write(bytes(buf))
    except OSError:
        pass
    last_flush = time.time()

def pump(ms):
    end = time.time() + ms / 1000.0
    while time.time() < end:
        try:
            d = conn.recv(8192)
            if not d:
                return
            buf.extend(d)
            if time.time() - last_flush > 2:
                flush()
        except BlockingIOError:
            time.sleep(0.04)

def wait_text(t, ms):
    end = time.time() + ms / 1000.0
    b = t.encode()
    while time.time() < end:
        pump(120)
        if b in buf:
            return True
    return False

def send(line):
    for b in (line + "\r").encode("ascii", "replace"):
        conn.sendall(bytes([b]))
        time.sleep(0.025)

failure = ""
try:
    if not wait_text("bsd45>", float(boot_to) * 1000):
        raise RuntimeError("boot timeout waiting for firmware prompt")
    pump(500)
    if smp_on == "1":
        send("smpon")
        if not wait_text("smpon:", 90000):
            raise RuntimeError("smpon did not answer")
        pump(500)
        send("smpuser 1")
        if not wait_text("smpuser:", 10000):
            raise RuntimeError("smpuser did not answer")
        pump(300)
    send("shell")
    if not wait_text("# ", 20000):
        raise RuntimeError("shell did not start")
    pump(300)
    for k in keys:
        cmd, delay = k, 3000
        ix = k.rfind("::")
        if ix > 0:
            cmd, delay = k[:ix], int(k[ix + 2:])
        send(cmd)
        pump(delay)
    if done:
        if not wait_text(done, float(done_to_ms)):
            raise RuntimeError('timeout waiting for "%s"' % done)
        pump(800)
    pump(700)
except Exception as e:
    failure = str(e)
finally:
    try:
        conn.close()
    except Exception:
        pass
    try:
        ls.close()
    except Exception:
        pass
    if proc.poll() is None:
        proc.kill()
    time.sleep(0.3)

text = bytes(buf).decode("latin-1")
open(log_path, "w", encoding="utf-8", errors="replace",
     newline="\n").write(text)
if int(tail) > 0:
    lines = [x for x in text.replace("\r", "").split("\n") if x]
    print("\n".join(lines[-int(tail):]))
print("LOG: %s" % log_path)
if failure:
    print("FAILED: %s" % failure)
    sys.exit(1)
PY
