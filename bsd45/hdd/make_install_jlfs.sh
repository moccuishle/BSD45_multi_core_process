#!/usr/bin/env bash
# make_install_jlfs.sh -- build a native-JLFS install image (64 MiB by default)
#                         for BSD45.
#
# JLFS counterpart of the original make_install_ffs.sh: same userland selection,
# then calls mkjlfs.sh with -size 64MiB -ipg 4096.  The output has a native
# JLFS CG bitmap, so jlfs_mount() mounts it rw without a rebuild scan.  python
# is NEVER invoked.  The original make_install_ffs.sh / mkffs.sh are NOT modified.
#
# Usage: bash make_install_jlfs.sh [output.img]
# Default output: hdd/BSD45.JLFS (67108864 bytes).
#
# Optional environment overrides:
#   BSD45_USERLAND=DIR     use DIR instead of <workspace>/out/userland.
#   BSD45_JLFS_SIZE=N      image bytes (default 67108864).
#   BSD45_JLFS_IPG=N       inodes per cylinder group (default 4096).
#   BSD45_PROJECT_DIR=DIR  recursively pack DIR into the image.
#   BSD45_PROJECT_DEST=P   image path prefix for the tree (default /project).

set -u

HERE=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
WS=$(dirname "$HERE")
USERLAND="${BSD45_USERLAND:-$WS/out/userland}"
OUT="${1:-$HERE/BSD45.JLFS}"

FILES=(
    "/sbin/init:init.elf"
    "/bin/sh:sh.elf"
    "/hello:hello.elf"
)
TOOLS=(echo ls cat mkdir rm cp mv wc grep head tail df mount ps uname sleep
       kill true false date vmstat test)

spec=$(mktemp "${TMPDIR:-/tmp}/bsd45_jlfs_XXXXXX.txt") || exit 2

for pair in "${FILES[@]}"; do
    dest="${pair%%:*}"
    name="${pair##*:}"
    src="$USERLAND/$name"
    if [[ -f "$src" ]]; then
        printf '%s=%s\n' "$dest" "$src" >> "$spec"
    else
        printf 'make_install_jlfs: WARNING missing %s\n' "$src" >&2
    fi
done
for name in "${TOOLS[@]}"; do
    src="$USERLAND/$name.elf"
    if [[ -f "$src" ]]; then
        printf '/bin/%s=%s\n' "$name" "$src" >> "$spec"
    fi
done

# Optional project tree, recursively packed under BSD45_PROJECT_DEST.
if [[ -n "${BSD45_PROJECT_DIR:-}" && -d "$BSD45_PROJECT_DIR" ]]; then
    tree="${BSD45_PROJECT_DIR%/}"
    prefix="${BSD45_PROJECT_DEST:-/project}"
    prefix="${prefix%/}"
    while IFS= read -r -d '' f; do
        rel="${f#"$tree"/}"
        case "$rel" in
            .git/*|*/.git/*) continue ;;
        esac
        printf '%s/%s=%s\n' "$prefix" "$rel" "$f" >> "$spec"
    done < <(find "$tree" -type f -print0)
fi

if ! grep -q '^/bin/sh=' "$spec" || ! grep -q '^/sbin/init=' "$spec"; then
    printf 'make_install_jlfs: init.elf or sh.elf missing in out/userland\n' >&2
    rm -f "$spec"
    exit 2
fi

bash "$HERE/mkjlfs.sh" -o "$OUT" -size "${BSD45_JLFS_SIZE:-67108864}" \
    -ipg "${BSD45_JLFS_IPG:-4096}" --spec-file "$spec"
rc=$?
rm -f "$spec"
exit $rc
