#!/usr/bin/env bash
# check-x86-coupling.sh - regression gate for the x86 decoupling work.
#
#	bash tools/check-x86-coupling.sh          # gate: exit 1 on regression
#	bash tools/check-x86-coupling.sh -v       # show the matching lines too
#
# Every rule below is a number that was brought to a known value by S486-S492.
# The gate does not judge new code; it only refuses to let those numbers grow
# back.  Nothing is compiled.
#
# A limit with a small allowance is written as "at most N" - when a check
# legitimately needs to grow, raise the number here and say why in the commit.
set -uo pipefail
ws="$(cd "$(dirname "$0")/.." && pwd)"
k="$ws/kernel"
verbose=0
[ "${1:-}" = "-v" ] && verbose=1

fails=0
row() { # row <name> <value> <limit> <op> [detail]
	local name="$1" val="$2" lim="$3" op="$4" detail="${5:-}" ok=1
	case "$op" in
	eq) [ "$val" -eq "$lim" ] || ok=0 ;;
	le) [ "$val" -le "$lim" ] || ok=0 ;;
	esac
	if [ "$ok" -eq 1 ]; then
		printf '  PASS  %-34s %3d (limit %s %d)\n' "$name" "$val" "$op" "$lim"
	else
		printf '  FAIL  %-34s %3d (limit %s %d)\n' "$name" "$val" "$op" "$lim"
		[ -n "$detail" ] && printf '%s\n' "$detail" | head -8 | sed 's/^/          /'
		fails=$((fails+1))
	fi
}

# 1. all assembly lives under arch/ (asmble.md)
v=$(grep -rn --include=*.c --include=*.h -E "__asm__|asm[[:space:]]+volatile" "$k" \
	--exclude-dir=arch 2>/dev/null | grep -v "/include/i386/" | wc -l)
row "inline asm outside arch/" "$v" 0 eq

# 2. no instruction encodings in generic C: `int 0x80` is cd 80
v=$(grep -rn --include=*.c -E "0xcd,[[:space:]]*0x80" "$k" --exclude-dir=arch 2>/dev/null | wc -l)
row "int 0x80 opcode bytes in C" "$v" 0 eq

# 3. syscall/trap frame is addressed through tf_* only
v=$(grep -rn --include=*.c -E "\br->(eax|ebx|ecx|edx|esi|edi|eip|uesp)\b" "$k" \
	--exclude-dir=arch 2>/dev/null | grep -vE ':[0-9]+:[[:space:]]*(\*|/\*|//)' | wc -l)
row "raw sysregs register access" "$v" 0 eq

# 4. same for the user-visible signal frame
v=$(grep -rn --include=*.c -E "\bfp->(eax|ebx|ecx|edx|esi|edi|eip|uesp)\b" "$k" \
	--exclude-dir=arch 2>/dev/null | grep -v "isofs" | wc -l)
row "raw sigframe register access" "$v" 0 eq

# 5. kernel VA windows come from <machine/kva.h> only.  Trailing /* ... */ and
#    // comments are stripped before the address is looked for, so prose in a
#    comment cannot trip the rule and code cannot hide behind one.
strip_c() { sed 's:/[/*].*::'; }
scan_win() {
	grep -rn --include=*.c --include=*.h -E "0x(FE|FC)[0-9A-Fa-f]{6,}" "$k" --exclude-dir=arch 2>/dev/null \
		| grep -v "/include/i386/" \
		| grep -vE ':[0-9]+:[[:space:]]*(\*|/\*|//)' \
		| strip_c | grep -E "0x(FE|FC)[0-9A-Fa-f]{6,}"
}
v=$(scan_win | wc -l)
row "bare kernel window addresses" "$v" 0 eq "$(scan_win | head -8)"

# 6. the machine-agnostic tree does not define the machine frame or the map
v=$(grep -rn --include=*.h -E "^struct (sysregs|sigframe) \{" "$k" --exclude-dir=arch 2>/dev/null \
	| grep -v "/include/i386/" | wc -l)
row "frame structs defined outside machine/" "$v" 0 eq

# 7. port I/O primitives stay inside arch/
v=$(grep -rn --include=*.c --include=*.h -wE "inb|outb|inw|outw|inl|outl" "$k" \
	--exclude-dir=arch 2>/dev/null | grep -v "/include/i386/" | grep -v "hal_out" | wc -l)
row "raw port I/O outside arch/" "$v" 0 eq

# 8. machine/cpu.h is a legacy header; its reach must not grow again.
#    Occurrences inside comments do not count - the S495 build fix leaves a note
#    in glue.c explaining why cpu.h became frame.h, and that note spelled the
#    header name, which made this rule report 12 instead of 11.  A comment is
#    not an include, so the line is dropped before matching, same as rule 5.
#    S500: the four includes listed as dead were only two.  init_main.c really
#    uses cpu_set_init_frame() and kern_lock.c really uses BACKTRACE(), so the
#    baseline dropped 11 -> 9, not to 7.
#    S501: the port-neutral hooks moved to <sys/cpu_generic.h>, so the five
#    generic users (kern_sig, kern_synch, kern_time, vm_glue, stubs) no longer
#    include machine/cpu.h.  What remains is genuinely machine-bound:
#    init_main (cpu_set_init_frame), kern_lock (BACKTRACE), kern_clock
#    (clockframe/CLKF_*) and usermode (tf_* through frame.h).
v=$(grep -rn --include=*.c --include=*.h "<machine/cpu.h>" "$k" --exclude-dir=arch 2>/dev/null \
	| grep -v "/include/i386/" \
	| grep -vE ':[0-9]+:[[:space:]]*(\*|/\*|//)' \
	| awk -F: '{print $1}' | sort -u | wc -l)
row "machine/cpu.h includers" "$v" 4 le

# 9. PC device constants live in driver/pc and nowhere else: VGA text pages,
#    COM1, the PATA task-file registers.
v=$(grep -rn --include=*.c --include=*.h -E "0x(B8000|B0000|3[fF]8|1[fF]0|3[fF]6)\b" "$k" \
	--exclude-dir=arch 2>/dev/null | grep -v "/include/i386/" | grep -v "/driver/pc/" \
	| grep -vE ':[0-9]+:[[:space:]]*(\*|/\*|//)' | wc -l)
row "PC device constants outside driver/pc" "$v" 0 eq

echo
if [ "$fails" -eq 0 ]; then
	echo "coupling gate: OK (static only, nothing compiled)"
	exit 0
fi
echo "coupling gate: $fails check(s) regressed"
exit 1
