#!/usr/bin/env bash
# test_mips.sh - boot the MIPS port under QEMU Malta and drive the monitor.
#
#   bash tools/test_mips.sh
#   make test-mips
#
# The image is a little-endian ELF, so the machine is qemu-system-mipsel and
# the kernel is loaded through -device loader (-kernel does not jump on the
# QEMU builds this tree is tested on).  Serial is a TCP server, driven through
# bash's /dev/tcp, same as run_qemu_test.sh.
set -uo pipefail
ws="$(cd "$(dirname "$0")/.." && pwd)"
elf="build/bsd45-mips.elf"
mem=128
timeout=60
keys="help|mem"
log_out=""
port="${MIPS_SERIAL_PORT:-$((5900 + RANDOM % 90))}"

while [ $# -gt 0 ]; do
    case "$1" in
        -Elf)        elf="$2"; shift 2 ;;
        -Mem)        mem="$2"; shift 2 ;;
        -Keys)       keys="$2"; shift 2 ;;
        -TimeoutSec) timeout="$2"; shift 2 ;;
        -Log)        log_out="$2"; shift 2 ;;
        *) echo "unknown argument: $1" >&2; exit 2 ;;
    esac
done

find_qemu_mipsel() {
    if [ -n "${QEMU_MIPSEL:-}" ] && [ -x "$QEMU_MIPSEL" ]; then
        echo "$QEMU_MIPSEL"; return 0
    fi
    command -v qemu-system-mipsel 2>/dev/null && return 0
    return 1
}

qemu="$(find_qemu_mipsel)" || { echo "qemu-system-mipsel not found (set QEMU_MIPSEL)" >&2; exit 1; }
cd "$ws" || exit 1
[ -f "$elf" ] || { echo "no ELF at $elf: run 'make arch=mips' first" >&2; exit 1; }

log="$(mktemp)"
trap 'rm -f "$log"; [ -n "${qpid:-}" ] && kill "$qpid" 2>/dev/null' EXIT

echo "mips: $qemu -M malta -cpu 24Kc -m $mem (loader)"
"$qemu" -M malta -cpu 24Kc -m "$mem" \
    -device "loader,file=$elf,cpu-num=0" \
    -display none -no-reboot \
    -serial "tcp:127.0.0.1:$port,server=on,wait=on" -monitor none &
qpid=$!

ok=0
for _ in $(seq 1 100); do
    if (exec 3<>"/dev/tcp/127.0.0.1/$port") 2>/dev/null; then ok=1; break; fi
    sleep 0.1
done
[ "$ok" -eq 1 ] || { echo "cannot connect to serial port $port" >&2; exit 1; }
exec 3<>"/dev/tcp/127.0.0.1/$port"

( stdbuf -o0 cat <&3 >> "$log" 2>/dev/null || cat <&3 >> "$log" ) &
catpid=$!

wait_text() {   # wait_text <pattern> <seconds>
    local end=$(( $(date +%s) + $2 ))
    while [ "$(date +%s)" -lt "$end" ]; do
        grep -q "$1" "$log" 2>/dev/null && return 0
        sleep 0.15
    done
    return 1
}

if ! wait_text "bsd45>" "$timeout"; then
    echo "boot timeout: no monitor prompt" >&2
    cat "$log" >&2
    exit 1
fi

keys_prot="${keys//\\|/$'\x01'}"
IFS='|' read -r -a cmdlist <<< "$keys_prot"
for i in "${!cmdlist[@]}"; do
    cmdlist[$i]="${cmdlist[$i]//$'\x01'/|}"
done
for k in "${cmdlist[@]}"; do
    [ -n "$k" ] || continue
    printf '%s\r' "$k" >&3
    sleep 1.2
done
sleep 1

kill "$catpid" 2>/dev/null || true
exec 3<&-
cat "$log"
if [ -n "$log_out" ]; then cp -f "$log" "$log_out"; fi

fails=0
check() {   # check <name> <needle>
    if grep -q -- "$2" "$log"; then
        echo "  ok   $1: $2"
    else
        echo "  FAIL $1: missing $2"
        fails=$((fails + 1))
    fi
}
echo "mips: monitor boot + help/mem"
check banner  "BSD/386 monitor"
check help    "vstress"
check mem     "Maxmem"
check physmem "physmem"
check avail   "avail"
if grep -q "EXC epc=" "$log"; then echo "  FAIL mips trap: EXC epc="; fails=$((fails + 1)); fi
if grep -q "kernel TRAP" "$log"; then echo "  FAIL kernel TRAP"; fails=$((fails + 1)); fi

if [ "$fails" -ne 0 ]; then
    echo
    echo "mips monitor: FAILED ($fails)"
    exit 1
fi
echo
echo "mips monitor: PASSED"
exit 0
