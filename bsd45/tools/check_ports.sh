#!/usr/bin/env bash
# check_ports.sh - static self-check of the eight BSD45 architecture ports.
#
#	bash tools/check_ports.sh [--verbose]
#
# This file answers "is the multi-architecture skeleton still consistent?" -
# it never compiles anything, because most of these ports have no toolchain on
# the machine running it.  It checks, per port:
#
#  1. kernel/arch/<port>/ carries the same file set as the other ports,
#  2. boot/<port>/ has stage1.s + stage2.s + kernel.ld,
#  3. stage1.s carries the "BDMF" manifest (build_blob.sh patches it),
#  4. the ELF magic stage2 compares agrees with the port's byte order,
#  5. whether arch/<port>/include/machine/ has real headers (S506: no
#     include/i386 fallback; a port without them fails the headers step),
#  6. the build scripts know the port: arch_cflags(), build_blob.sh table,
#     build_iso.sh dispatch,
#  7. the cross toolchain is on PATH (a warning, not a failure - the usual
#     case is that the checker runs on a machine without it).
#
# Exit status: 0 when nothing is wrong, 1 when at least one check failed.
set -uo pipefail
ws="$(cd "$(dirname "$0")/.." && pwd)"
verbose=0
[ "${1:-}" = "--verbose" ] && verbose=1

PORTS="amd64 arm mips riscv sparc tahoe vax"
# Tools the port's toolchain must provide (tools-find.sh picks the same names).
toolchain_of() {
	case "$1" in
	amd64) echo x86_64-linux-gnu-gcc ;;
	arm)   echo arm-linux-gnueabi-gcc ;;
	mips)  echo mipsel-linux-gnu-gcc ;;
	riscv) echo riscv64-linux-gnu-gcc ;;
	sparc) echo sparc-linux-gnu-gcc ;;
	tahoe|vax) echo "" ;;
	esac
}
endian_of() {
	case "$1" in sparc) echo be ;; *) echo le ;; esac
}

# The shared port file set (i386 is the historical tree and is not compared).
want="README.md acpi.c ap_tramp.s atomic.c atomic.h config.mk cons.c cons.h
      ctx.c genassym.c io.h ioapic.c kswitch.s locore.s smp.c smp_ipi.s
      timer.c usermode_asm.s system.asm"

# has_case_arm <file> <port> - true when the file contains a shell case arm
# naming that port, either alone ("arm)") or in a group ("tahoe|vax)").
# Parsing the arm instead of grepping the bare name keeps comment text from
# counting as wiring.
has_case_arm() {
	awk -v p="$2" '
		/^[[:space:]]*#/ { next }
		match($0, /^[[:space:]]*[A-Za-z0-9_*|-]+\)/) {
			pat = substr($0, RSTART, RLENGTH)
			gsub(/[[:space:])]/, "", pat)
			n = split(pat, a, "|")
			for (i = 1; i <= n; i++) if (a[i] == p) { found = 1; exit }
		}
		END { exit(found ? 0 : 1) }
	' "$1"
}

fails=0
printf '%-7s %-9s %-9s %-7s %-9s %-6s %s\n' port arch boot manifest elfmag machine toolchain
printf '%-7s %-9s %-9s %-7s %-9s %-6s %s\n' -------- --------- --------- ------- --------- ------ ---------

for p in $PORTS; do
	prob=""
	# ---- 1. port file set
	adir="$ws/kernel/arch/$p"
	n=0; missing=""
	for f in $want; do
		if [ -e "$adir/$f" ]; then n=$((n+1)); else missing="$missing $f"; fi
	done
	[ -d "$adir/include" ] || prob="$prob include/"
	[ -n "$missing" ] && prob="$prob missing:$missing"
	[ $((n)) -eq 19 ] || prob="$prob filecount=$n/19"

	# ---- 2. boot chain
	bdir="$ws/boot/$p"
	for f in stage1.s stage2.s kernel.ld; do
		[ -f "$bdir/$f" ] || prob="$prob boot-no-$f"
	done
	# stage1_hdd.s is the x86 disk stage; only the x86 family has one.
	if [ "$p" = amd64 ] && [ ! -f "$bdir/stage1_hdd.s" ]; then
		prob="$prob boot-no-stage1_hdd"
	fi

	# ---- 3. manifest in stage1
	mani="-"
	if [ -f "$bdir/stage1.s" ]; then
		if grep -q 'BDMF' "$bdir/stage1.s"; then
			# three 4-byte fields follow the magic
			nl=$(awk '/BDMF/{f=1;next} f&&/\.(word|long)/{c++} f&&c==3{exit} END{print c+0}' \
				"$bdir/stage1.s")
			mani="ok/$nl"
			[ "$nl" -eq 3 ] || prob="$prob manifest-fields=$nl"
		else
			mani="MISSING"; prob="$prob no-BDMF"
		fi
	fi

	# ---- 4. ELF magic vs byte order
	s2="$bdir/stage2.s"
	magic="-"; endian="$(endian_of "$p")"
	if [ -f "$s2" ]; then
		if grep -qi '0x464C457F' "$s2"; then magic=le
		elif grep -qi '0x7F454C46' "$s2"; then magic=be
		else magic="?"; fi
		if [ "$magic" != "$endian" ] && [ "$magic" != "?" ]; then
			prob="$prob elfmagic=$magic-want-$endian"
		fi
	fi

	# ---- 5. machine headers live in arch/<port>/include/machine (S506)
	ov=0
	if [ -d "$adir/include/machine" ]; then
		ov=$(ls -1 "$adir/include/machine"/*.h 2>/dev/null | wc -l)
	fi
	if [ "$ov" -gt 0 ]; then
		mach="$ov hdr"
	else
		mach="none"
		prob="$prob no-machine-headers"
	fi

	# ---- 6. build wiring
	has_case_arm "$ws/build_kernel.sh"    "$p" || prob="$prob no-arch_cflags"
	has_case_arm "$ws/tools/build_blob.sh" "$p" || prob="$prob no-blob-table"
	has_case_arm "$ws/build_iso.sh"       "$p" || prob="$prob no-iso-dispatch"

	# ---- 7. toolchain presence (warning only)
	tc="$(toolchain_of "$p")"
	if [ -z "$tc" ]; then
		tc="none(refused)"
	elif command -v "$tc" >/dev/null 2>&1; then
		tc="on-path"
	else
		tc="absent"
	fi

	printf '%-7s %-9s %-9s %-7s %-9s %-6s %s\n' \
		"$p" "$n/19" "ok" "$mani" "$magic" "$mach" "$tc"
	if [ -n "$prob" ]; then
		fails=$((fails+1))
		printf '        !%s\n' "$prob"
	fi
	[ "$verbose" -eq 1 ] && printf '        arch=%s endian=%s boot=%s\n' "$adir" "$endian" "$bdir"
done

echo
echo "i386 (reference port): arch=$(ls -1 "$ws/kernel/arch/i386" | wc -l) entries, boot=$(ls -1 "$ws/boot/i386" | tr '\n' ' ')"
if [ "$fails" -eq 0 ]; then
	echo "ports: all checks passed (static only - nothing was compiled)"
	exit 0
fi
echo "ports: $fails port(s) reported problems above"
exit 1
