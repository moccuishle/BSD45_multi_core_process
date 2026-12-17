#!/usr/bin/env python3
"""mk_hdr_lite2.py - assemble the complete 4.4BSD-Lite2 header tree that the
SSCLI/PAL sources expect as /mnt/sscli/hdr on the guest data disk.

Why this exists
---------------
The ISO carries a pruned copy of bsd45's own libc headers at /usr/include
(iso9660 level 1 cannot even store 8.3-unfriendly names like syslimits.h), so
the SSCLI port uses a real, complete 4.4BSD-Lite2 include tree on the writable
JLFS disk instead.  That tree is built here from the stock Lite2 tarball:

  base     usr/src/include/*.h + arpa/ + protocols/   (top-level headers)
           usr/src/sys/{sys,net,netccitt,netinet,netiso,netns,nfs,ufs,vm}/*.h
           usr/src/sys/i386/include/*.h -> machine/
           errno.h fcntl.h syslog.h termios.h -> copies of sys/*.h
           float.h frame.h stdarg.h varargs.h -> copies of machine/*.h
           (the layout `make install` produces in 4.4BSD, but with copies
            instead of symlinks: JLFS symlinks are unnecessary here)

  overlay  bsd45's libc/include on top, recursively.  bsd45's userland headers
           are Lite2-derived but carry this kernel's ABI (struct timespec is
           ts_sec/ts_nsec, siginfo_t/SA_SIGINFO, pthread/ucontext/syslog/
           dlfcn additions, etc.) and the extras PAL needs (netinet/in.h with
           in_addr_t, sched.h).  Those must win over the stock Lite2 copies.

Usage:
  python tools/mk_hdr_lite2.py \
      --tar C:/Users/Administrator/Desktop/4.4BSD-Lite2.tar.gz \
      --libc libc/include --out build/sscli-hdr
"""
import argparse
import os
import shutil
import sys
import tarfile

TOP_DIRS = ["arpa", "protocols"]
SYS_DIRS = ["sys", "net", "netccitt", "netinet", "netiso", "netns", "nfs",
            "ufs", "vm"]
L_FILES = ["errno.h", "fcntl.h", "syslog.h", "termios.h"]
M_FILES = ["float.h", "frame.h", "stdarg.h", "varargs.h"]


def extract_members(tar_path, out_dir):
    """Extract only the Lite2 subtrees needed for the installed header tree."""
    wanted_prefixes = (
        "4.4BSD-Lite2/usr/src/include/",
        "4.4BSD-Lite2/usr/src/sys/i386/include/",
    )
    wanted_prefixes += tuple(
        "4.4BSD-Lite2/usr/src/sys/%s/" % d for d in SYS_DIRS)
    n = 0
    with tarfile.open(tar_path, "r:*") as tf:
        members = []
        for m in tf:
            if not m.isfile():
                continue
            if m.name.startswith(wanted_prefixes):
                members.append(m)
        # The stock tarball has one top-level directory (4.4BSD-Lite2/) that
        # the rest of this script assumes is gone.  Strip that first path
        # component while extracting so the staging layout is src/usr/src/...
        # regardless of the archive's root name.
        n = 0
        for m in members:
            rel = m.name.split("/", 1)[1]
            dst = os.path.join(out_dir, rel)
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            srcf = tf.extractfile(m)
            if srcf is None:
                continue
            with srcf, open(dst, "wb") as outf:
                shutil.copyfileobj(srcf, outf)
            n += 1
        return n


def copy_h(dst_dir, files, src_dir):
    os.makedirs(dst_dir, exist_ok=True)
    for name in files:
        if not name.endswith(".h"):
            continue
        src = os.path.join(src_dir, name)
        # The stock Lite2 CVS tree stores several machine/*.h as symlinks
        # (e.g. i386/include/ansi.h -> ../../hp300/include/ansi.h).  The tar
        # we extract only pulls the i386 subtree, so those links dangle; and
        # bsd45 ships its own real machine/i386 headers anyway.  Skip links.
        if not os.path.isfile(src):
            continue
        shutil.copyfile(src, os.path.join(dst_dir, name))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--tar", required=True,
                    help="path to 4.4BSD-Lite2.tar.gz")
    ap.add_argument("--src", default="build/bsd44src",
                    help="staging dir for the Lite2 source subtrees")
    ap.add_argument("--libc", default="libc/include",
                    help="bsd45 libc header dir overlaid on top")
    ap.add_argument("--out", default="build/sscli-hdr")
    args = ap.parse_args()

    here = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    os.chdir(here)

    src = args.src
    if not os.path.isdir(os.path.join(src, "usr/src/include")):
        sys.stderr.write("extracting Lite2 subtrees from %s ...\n" % args.tar)
        os.makedirs(src, exist_ok=True)
        n = extract_members(args.tar, src)
        sys.stderr.write("extracted %d files\n" % n)
    else:
        sys.stderr.write("reusing extracted tree %s\n" % src)

    inc = os.path.join(src, "usr/src/include")
    sysdir = os.path.join(src, "usr/src/sys")
    machdir = os.path.join(sysdir, "i386/include")
    out = args.out
    if os.path.isdir(out):
        shutil.rmtree(out)
    os.makedirs(out)

    # 1) top-level files + arpa/ + protocols/
    copy_h(out, os.listdir(inc), inc)
    for d in TOP_DIRS:
        copy_h(os.path.join(out, d), os.listdir(os.path.join(inc, d)),
               os.path.join(inc, d))

    # 2) sys-like directories, only *.h (Makefile and C sources stay out)
    for d in SYS_DIRS:
        os.makedirs(os.path.join(out, d), exist_ok=True)
        copy_h(os.path.join(out, d), os.listdir(os.path.join(sysdir, d)),
               os.path.join(sysdir, d))

    # 3) machine/ = bsd45's i386 machine headers (real files, kernel ABI).
    #    The stock Lite2 i386 set keeps most of them as symlinks into the
    #    hp300/pmax ports, which are not extracted here and would not match
    #    this kernel anyway (timespec ts_sec/ts_nsec, struct sigcontext, ...).
    os.makedirs(os.path.join(out, "machine"), exist_ok=True)
    b45mach = os.path.join(args.libc, "machine/i386")
    copy_h(os.path.join(out, "machine"), os.listdir(b45mach), b45mach)

    # 4) links `make install` creates -> plain copies
    for name in L_FILES:
        shutil.copyfile(os.path.join(out, "sys", name),
                        os.path.join(out, name))
    for name in M_FILES:
        shutil.copyfile(os.path.join(out, "machine", name),
                        os.path.join(out, name))

    # 5) bsd45 libc header overlay (recursive), bsd45 ABI wins
    libc = args.libc
    copied = 0
    for d, _, files in os.walk(libc):
        rel = os.path.relpath(d, libc)
        dst = out if rel == "." else os.path.join(out, rel)
        os.makedirs(dst, exist_ok=True)
        for f in files:
            shutil.copyfile(os.path.join(d, f), os.path.join(dst, f))
            copied += 1

    # 6) bsd45's machine/i386 headers become /usr/include/machine/*.h too
    #    (trimmed ABI-matching copies; the Lite2 i386 set has kernel-only
    #    headers like proc.h and predates bsd45's struct layouts).
    b45mach = os.path.join(libc, "machine/i386")
    for f in os.listdir(b45mach):
        if f.endswith(".h"):
            shutil.copyfile(os.path.join(b45mach, f),
                            os.path.join(out, "machine", f))

    total = sum(len(fs) for _, _, fs in os.walk(out))
    print("header tree: %s (%d files, %d from libc overlay)" %
          (out, total, copied))


if __name__ == "__main__":
    main()
