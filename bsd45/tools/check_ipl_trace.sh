#!/usr/bin/env bash
# check_ipl_trace.sh - independent replay of the kernel's IPL transition trace.
#
# Bash counterpart of check_ipl_trace.ps1.  Deliberately a log-only checker:
# it re-derives the os.md invariants instead of trusting the kernel self-test.
#
#   R (raise)    to >  from
#   X (restore)  to <= from
#   E (irq in)   to >  from, push from
#   I (irq out)  to == popped from
#   D (dispatch) to >  from, ipending bit 'to' set, push from
#   d (done)     to == popped from
#
# Sequence numbers must increase and levels must stay in 0..15.
set -uo pipefail

log="${1:-}"
if [ -z "$log" ] || [ ! -f "$log" ]; then
	echo "usage: $0 <serial-log>" >&2
	exit 2
fi

events=0
errs=0
checked=0
prev=-1
estack=()
dstack=()

while IFS= read -r line; do
	[[ "$line" =~ ^[[:space:]]*itrace:[[:space:]]+([0-9]+)[[:space:]]+([RXEIDd])[[:space:]]+([0-9]+)[[:space:]]+([0-9]+)[[:space:]]+([0-9a-fA-F]+) ]] || continue
	seq=$((10#${BASH_REMATCH[1]}))
	kind="${BASH_REMATCH[2]}"
	from=$((10#${BASH_REMATCH[3]}))
	to=$((10#${BASH_REMATCH[4]}))
	pend=$((16#${BASH_REMATCH[5]}))
	events=$((events + 1))

	if [ "$seq" -le "$prev" ]; then
		echo "  FAIL seq not increasing at $seq" >&2
		errs=$((errs + 1))
	fi
	prev=$seq

	if [ "$from" -lt 0 ] || [ "$from" -gt 15 ] || [ "$to" -lt 0 ] || [ "$to" -gt 15 ]; then
		echo "  FAIL level out of range seq $seq" >&2
		errs=$((errs + 1))
		continue
	fi

	case "$kind" in
		R) [ "$to" -gt "$from" ] || { echo "  FAIL R seq $seq: $from->$to" >&2; errs=$((errs + 1)); } ;;
		X) [ "$to" -le "$from" ] || { echo "  FAIL X seq $seq: $from->$to" >&2; errs=$((errs + 1)); } ;;
		E)
			[ "$to" -gt "$from" ] || { echo "  FAIL E not up seq $seq" >&2; errs=$((errs + 1)); }
			estack+=("$from")
			;;
		I)
			if [ "${#estack[@]}" -gt 0 ]; then
				want="${estack[${#estack[@]}-1]}"
				[ "$to" -eq "$want" ] || { echo "  FAIL I seq $seq: want $want got $to" >&2; errs=$((errs + 1)); }
				estack=("${estack[@]:0:${#estack[@]}-1}")
			fi
			;;
		D)
			[ "$to" -gt "$from" ] || { echo "  FAIL D not up seq $seq" >&2; errs=$((errs + 1)); }
			if [ $(((pend >> to) & 1)) -ne 1 ]; then
				echo "  FAIL D pending bit missing seq $seq ipl $to" >&2
				errs=$((errs + 1))
			fi
			dstack+=("$from")
			;;
		d)
			if [ "${#dstack[@]}" -gt 0 ]; then
				want="${dstack[${#dstack[@]}-1]}"
				[ "$to" -eq "$want" ] || { echo "  FAIL d seq $seq: want $want got $to" >&2; errs=$((errs + 1)); }
				dstack=("${dstack[@]:0:${#dstack[@]}-1}")
			fi
			;;
	esac
	checked=$((checked + 1))
done < "$log"

if [ "$events" -eq 0 ]; then
	echo "  FAIL ipl trace: no events found" >&2
	exit 1
fi

# A full 256-entry ring may start or end mid-transition; report but only fail
# when a complete trace leaves unmatched frames and the ring wrapped.
if [ "${#estack[@]}" -ne 0 ] || [ "${#dstack[@]}" -ne 0 ]; then
	if [ "$events" -lt 256 ]; then
		echo "  FAIL unmatched frames: irq ${#estack[@]}, dispatch ${#dstack[@]}" >&2
		errs=$((errs + 1))
	else
		echo "  info trace ring wrapped; unmatched head frames ignored"
	fi
fi

if [ "$errs" -ne 0 ]; then
	echo "check_ipl_trace: FAILED ($errs error(s), $checked events)" >&2
	exit 1
fi
echo "check_ipl_trace: PASS ($checked events, nesting and order verified)"
exit 0
