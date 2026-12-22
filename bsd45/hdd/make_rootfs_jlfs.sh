#!/usr/bin/env bash
# make_rootfs_jlfs.sh -- build the i386 JLFS *rootfs* image that the ISO
#                        installer writes into the virtual disk.
#
# Why this exists
# ---------------
# make_install_jlfs.sh packs a hard-coded 24-entry probe list (/sbin/init,
# /bin/sh, /hello and 21 tools).  After `install` the virtual disk therefore
# carries a flat mini-filesystem, not a root filesystem.
#
# This script packs the real rootfs instead.  The image root is the merge of
#   1. rootfs_overlay/          its directory hierarchy becomes / verbatim
#                               (bin core etc home include sbin tmp usr ...)
#   2. out/userland/*.elf       every libexec program goes to /bin/<name>
#                               (init -> /sbin/init), so all test programs
#                               (aiotest, cowtest, crash, cpubench, fdbench,
#                               ipctest, mmaptest, proctest, pthmain,
#                               pthpreempt, pthread, rdstress, schedtest,
#                               spin, subtest, badptr ...) are present
#   Overlay entries win when a destination collides with layer 2.
#
# Layout contract (hdd/mkdiskjlfs.sh): the image is a fixed 64 MiB blob at
# LBA 0, so an identical-size rebuild can be patched into an existing ISO
# without re-running mkisofs.  Keep BSD45_ROOTFS_SIZE at the default unless
# the disk layout is rebuilt too (JLFS must stay below KERNEL_LBA 262144).
#
# i386 only: ARCH must be unset/i386 and every ELF payload is checked for
# e_machine == EM_386, so an amd64/mips userland can never slip in.
#
# Usage: bash make_rootfs_jlfs.sh [output.img]
#   default output: hdd/BSD45.ROOTFS.JLFS
#
# Environment overrides:
#   ARCH=i386                 anything else is rejected
#   BSD45_OVERLAY=DIR         overlay tree (default <ws>/rootfs_overlay)
#   BSD45_USERLAND=DIR        ELF payload dir (default <ws>/out/userland)
#   BSD45_ROOTFS_SIZE=N       image size, default 67108864 (64 MiB)
#   BSD45_ROOTFS_IPG=N        inodes per cylinder group, default 4096
#
# Pure Bash: mkjlfs.sh is called with --spec-file; python is never invoked.

set -u

HERE=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
WS=$(dirname "$HERE")

ARCH="${ARCH:-i386}"
OVERLAY="${BSD45_OVERLAY:-$WS/rootfs_overlay}"
USERLAND="${BSD45_USERLAND:-$WS/out/userland}"
OUT="${1:-$HERE/BSD45.ROOTFS.JLFS}"
SIZE="${BSD45_ROOTFS_SIZE:-67108864}"
IPG="${BSD45_ROOTFS_IPG:-4096}"

if [[ "$ARCH" != i386 ]]; then
    printf 'make_rootfs_jlfs: ARCH=%s unsupported; the rootfs image is i386-only\n' \
        "$ARCH" >&2
    exit 2
fi
for d in "$OVERLAY" "$USERLAND"; do
    [[ -d "$d" ]] || { printf 'make_rootfs_jlfs: missing dir %s\n' "$d" >&2; exit 2; }
done

# ---------------------------------------------------------------- ELF check
# e_ident: 7f 45 4c 46 01 (ELFCLASS32) 01 (LSB); e_machine @18 = 03 00 (EM_386)
elf_is_i386() {
    local f="$1" hdr
    # od is in POSIX/MSYS2/Ubuntu base; xxd is not installed on every host.
    hdr=$(od -An -v -tx1 -N20 "$f" 2>/dev/null | tr -d ' \n')
    [[ "${hdr:0:8}" == 7f454c46 && "${hdr:8:2}" == 01 && "${hdr:36:4}" == 0300 ]]
}

# ------------------------------------------------------- collect spec lines
# spec order = image inode order; dashes are fine, mkjlfs creates parents.
declare -a BASE=() OVER_SPEC=()
declare -A OVER_HAS=() TAKEN=()

add_base() {  # add_base <dest> <src>
    local dest="$1" src="$2" name
    [[ -f "$src" ]] || { printf 'make_rootfs_jlfs: WARNING missing %s\n' "$src" >&2; return 0; }
    if ! elf_is_i386 "$src"; then
        printf 'make_rootfs_jlfs: %s is not an i386 ELF, refusing to pack it\n' "$src" >&2
        return 1
    fi
    name="${dest##*/}"
    if [[ -n "${TAKEN[$dest]:-}" ]]; then
        printf 'make_rootfs_jlfs: duplicate %s (%s vs %s)\n' "$dest" "${TAKEN[$dest]}" "$src" >&2
        return 1
    fi
    TAKEN[$dest]="$src"
    BASE+=("$dest=$src")
}

# layer 2: init -> /sbin/init, every other program -> /bin/<name>
add_base /sbin/init "$USERLAND/init.elf" || exit 2
# /sbin also carries the kernel itself (the BSD45 analogue of the system
# image Windows keeps under its own system directory); the boot path still
# loads the kernel from the raw LBA, this copy is the on-disk rootfs member.
KERNEL="${BSD45_KERNEL:-$WS/build/bsd45.elf}"
add_base /sbin/bsd45.elf "$KERNEL" || exit 2
for f in "$USERLAND"/*.elf; do
    [[ -f "$f" ]] || continue
    case "$f" in
        */.git/*) continue ;;
    esac
    b="${f##*/}"
    b="${b%.elf}"
    [[ "$b" == init ]] && continue
    # S551/S552: yacc/flex/ccom live in overlay /usr/bin, not /bin.
    case "$b" in yacc|flex|ccom) continue ;; esac
    add_base "/bin/$b" "$f" || exit 2
done

# /hello kept for compatibility with the monitor's `run /hello` path
add_base /hello "$USERLAND/hello.elf" || exit 2

# layer 1: overlay tree -> /, packed last so it overrides layer 2
overlay_files() {
    local tree="$1" f rel
    while IFS= read -r -d '' f; do
        rel="${f#"$tree"/}"
        case "$rel" in
            .git/*|*/.git/*) continue ;;
            # README.TXT 只属于 ISO 运行态说明，不是 rootfs 内容。
            README.TXT) continue ;;
            # usr/edg30 (EDG 3.0 sources, 16 MB) and shared-source-cli-2.0-master
            # (SSCLI 2.0 sources, 175 MB) live on the JLFS data disk, not in the
            # 64 MiB rootfs; usr/C++ 3.0.3 is the retired cfront reference tree.
            usr/edg30/*) continue ;;
            usr/shared-source-cli-2.0-master/*) continue ;;
            usr/C++\ 3.0.3/*) continue ;;
        esac
        printf '%s\n' "$rel"
    done < <(find "$tree" -type f -print0)
}

overlay_dirs() {
    local tree="$1" d rel
    while IFS= read -r -d '' d; do
        rel="${d#"$tree"/}"
        [[ -z "$rel" ]] && continue
        case "$rel" in
            .git|.git/*|*/.git|*/.git/*) continue ;;
        esac
        printf '%s\n' "$rel"
    done < <(find "$tree" -mindepth 1 -type d -print0)
}

# empty directories cannot be expressed in JLFS (mkjlfs only creates parents
# of files), so each leaf dir gets the same .keep placeholder the overlay
# tree already uses.
EMPTY_TMP=""
ensure_empty_marker() {
    local rel="$1"
    [[ -n "$EMPTY_TMP" ]] || EMPTY_TMP=$(mktemp "${TMPDIR:-/tmp}/bsd45_rootfs_keep_XXXXXX")
    OVER_SPEC+=("/$rel/.keep=$EMPTY_TMP")
    OVER_HAS["/$rel/.keep"]=1
}

while IFS= read -r rel; do
    src="$OVERLAY/$rel"
    dest="/$rel"
    OVER_SPEC+=("$dest=$src")
    OVER_HAS["$dest"]=1
done < <(overlay_files "$OVERLAY")

while IFS= read -r -d '' d; do
    rel="${d#"$OVERLAY"/}"
    [[ -z "$rel" ]] && continue
    case "$rel" in
        .git|.git/*|*/.git|*/.git/*) continue ;;
        usr/edg30/*|usr/shared-source-cli-2.0-master/*|usr/C++\ 3.0.3/*) continue ;;
    esac
    ensure_empty_marker "$rel"
done < <(find "$OVERLAY" -mindepth 1 -type d -empty -print0)

# ------------------------------------------------------------ merge + size
declare -a SPECS=("${OVER_SPEC[@]}")
for line in "${BASE[@]}"; do
    dest="${line%%=*}"
    [[ -n "${OVER_HAS[$dest]:-}" ]] && continue
    SPECS+=("$line")
done

# Batch stat calls: git-bash/MSYS silently drops output once the argv string
# gets too long (~4 KiB), so accumulate a batch up to 3000 chars.
payload=0
declare -a _batch=()
_batch_len=0
flush_stat_batch() {
    local sz
    (( ${#_batch[@]} )) || return 0
    for sz in $(stat -c %s "${_batch[@]}"); do
        payload=$((payload + ((sz + 4095) / 4096) * 4096))
    done
    _batch=()
    _batch_len=0
}
for line in "${SPECS[@]}"; do
    _src="${line#*=}"
    _batch+=("$_src")
    _batch_len=$((_batch_len + ${#_src} + 1))
    if ((_batch_len > 3000)); then
        flush_stat_batch
    fi
done
flush_stat_batch
# inode table + superblock + directory data, generous fixed reserve
reserve=$((4 * 1024 * 1024))
if ((payload + reserve > SIZE)); then
    printf 'make_rootfs_jlfs: payload %d + reserve %d exceeds image %d\n' \
        "$payload" "$reserve" "$SIZE" >&2
    exit 2
fi

spec=$(mktemp "${TMPDIR:-/tmp}/bsd45_rootfs_XXXXXX.txt") || exit 2
for line in "${SPECS[@]}"; do
    printf '%s\n' "$line" >> "$spec"
done

# S545: 内核不再另存裸副本；启动区间由 mkjlfs 报告，install 写进 MBR 清单。
kbt="${OUT%.*}.KBT"
if [[ -n "${BSD45_PYTHON:-}" ]]; then
    # Optional fast path: native mkjlfs.py (the bash port spawns dd per file,
    # which is slow under MSYS2 with thousands of overlay files).
    conv() { command -v cygpath >/dev/null 2>&1 && cygpath -m "$1" || printf '%s' "$1"; }
    "$BSD45_PYTHON" "$HERE/mkjlfs.py" -o "$(conv "$OUT")" -size "$SIZE" -ipg "$IPG" \
        --spec-file "$(conv "$spec")" --boot-info-dest /sbin/bsd45.elf \
        --boot-info-out "$(conv "$kbt")"
    rc=$?
else
    bash "$HERE/mkjlfs.sh" -o "$OUT" -size "$SIZE" -ipg "$IPG" --spec-file "$spec" \
        --boot-info-dest /sbin/bsd45.elf --boot-info-out "$kbt"
    rc=$?
fi
rm -f "$spec"
[[ -n "$EMPTY_TMP" ]] && rm -f "$EMPTY_TMP"

if ((rc == 0)); then
    nfiles=$(printf '%s\n' "${SPECS[@]}" | grep -c '=' || true)
    printf 'rootfs: %s (%s bytes, %s entries, payload %s bytes)\n' \
        "$OUT" "$(stat -c %s "$OUT")" "$nfiles" "$payload"
    printf '  layer2 userland: %d programs -> /bin, /sbin/init, /sbin/bsd45.elf, /hello\n' \
        "${#BASE[@]}"
    printf '  layer1 overlay : %s -> /\n' "$OVERLAY"
    [[ -f "$kbt" ]] && printf '  boot extent    : %s (%s)\n' "$kbt" "$(cat "$kbt")"
fi
exit $rc
