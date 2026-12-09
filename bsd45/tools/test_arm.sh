#!/usr/bin/env bash
# test_arm.sh - boot the ARM port under QEMU virt and drive the monitor.
#
#   bash tools/test_arm.sh
#   make test-arm
#
# The ELF entry is the physical address, so the loader device starts the CPU
# instead of -kernel.  Serial is a TCP server driven through bash's /dev/tcp.
# The clock is sampled twice: the ARM port has no PIT, so a rising tick count
# proves the generic timer + GIC PPI 30 path works.
set -uo pipefail
ws="$(cd "$(dirname "$0")/.." && pwd)"
elf="build/bsd45-arm.elf"
mem=128
timeout=60
log_out=""
port="${ARM_SERIAL_PORT:-$((5900 + RANDOM % 90))}"

while [ $# -gt 0 ]; do
    case "$1" in
        -Elf)        elf="$2"; shift 2 ;;
        -Mem)        mem="$2"; shift 2 ;;
        -TimeoutSec) timeout="$2"; shift 2 ;;
        -Log)        log_out="$2"; shift 2 ;;
        *) echo "unknown argument: $1" >&2; exit 2 ;;
    esac
done

find_qemu_arm() {
    if [ -n "${QEMU_ARM:-}" ] && [ -x "$QEMU_ARM" ]; then
        echo "$QEMU_ARM"; return 0
    fi
    command -v qemu-system-arm 2>/dev/null && return 0
    return 1
}

qemu="$(find_qemu_arm)" || { echo "qemu-system-arm not found (set QEMU_ARM)" >&2; exit 1; }
cd "$ws" || exit 1
[ -f "$elf" ] || { echo "no ELF at $elf: run 'make link-arm' first" >&2; exit 1; }

log="$(mktemp)"
trap 'rm -f "$log"; [ -n "${qpid:-}" ] && kill "$qpid" 2>/dev/null' EXIT

echo "arm: $qemu -M virt -cpu cortex-a15 -m $mem (loader)"
"$qemu" -M virt -cpu cortex-a15 -m "$mem" \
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

for k in help mem map "pte c0100000" clock; do
    printf '%s\r' "$k" >&3
    sleep 1
done
sleep 2
printf 'clock\r' >&3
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
echo "arm: monitor boot + help/mem/map + clock advance"
check banner "BSD/386 monitor"
check help   "vstress"
check mem    "Maxmem"
check pmap   "pmap: ARM L1"
check pte    "section pa="

ticks=$(grep -o 'clock: ticks [0-9]*' "$log" | awk '{print $3}')
n=$(echo "$ticks" | wc -l)
first=$(echo "$ticks" | tail -n 2 | head -n 1)
last=$(echo "$ticks" | tail -n 1)
if [ "$n" -ge 2 ] && [ "${last:-0}" -gt "${first:-0}" ] && [ "${first:-0}" -gt 50 ]; then
    echo "  ok   clock: $first -> $last"
else
    echo "  FAIL clock: samples $(echo $ticks | tr '\n' ',')"
    fails=$((fails + 1))
fi
if grep -qE "kernel (data abort|prefetch abort|undefined|svc)" "$log"; then
    echo "  FAIL arm exception"; fails=$((fails + 1))
fi
if grep -q "kernel TRAP" "$log"; then echo "  FAIL kernel TRAP"; fails=$((fails + 1)); fi

if [ "$fails" -ne 0 ]; then
    echo
    echo "arm monitor: FAILED ($fails)"
    exit 1
fi
echo
echo "arm monitor: PASSED"
exit 0
