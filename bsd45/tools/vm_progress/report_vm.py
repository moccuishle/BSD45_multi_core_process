#!/usr/bin/env python3
"""report_vm.py - summarize the guest `make -j4 -k -f makefile.clr` run of
DIRS="utilcode vm" from the host after the VM is stopped.

Pulls /tmp/vm_make.out, /tmp/vm_ls.txt, /tmp/util_ls.txt from boot.jlfs and
prints how many vm/*.cpp produced .o, plus the failure list with the first
error line of each failing target's own cfe/gcc log (when present).
"""
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
BSD = os.path.dirname(os.path.dirname(HERE))
IMG = os.environ.get("VM_PROGRESS_IMG") or os.path.join(BSD, "build", "boot.jlfs")
EXTRACT = os.path.join(BSD, "hdd", "jlfs_extract.py")
OUTDIR = os.path.join(BSD, "build", "guest_artifacts", "diag")
os.makedirs(OUTDIR, exist_ok=True)


def extract(guest, out, optional=False):
    env = dict(os.environ, MSYS2_ARG_CONV_EXCL="*")
    p = subprocess.run([sys.executable, EXTRACT, IMG, guest, out],
                       env=env, capture_output=True, text=True)
    if p.returncode != 0:
        if optional:
            return None
        raise SystemExit("extract failed %s: %s %s" % (guest, p.stdout, p.stderr))
    return out


def names(path, suffix):
    out = set()
    for line in open(path, "rb").read().decode("latin-1").splitlines():
        line = line.strip()
        if line.endswith(suffix):
            out.add(line.split(".")[0])
    return out


def main():
    make_out = extract("/tmp/vm_make.out", os.path.join(OUTDIR, "vm_make.out"))
    vm_ls = extract("/tmp/vm_ls.txt", os.path.join(OUTDIR, "vm_ls.txt"))
    util_ls = extract("/tmp/util_ls.txt", os.path.join(OUTDIR, "util_ls.txt"),
                      optional=True)

    vm_bases = set(os.path.basename(p)[:-4] for p in
                   os.listdir(os.path.join(BSD, "rootfs_overlay", "usr",
                                           "shared-source-cli-2.0-master",
                                           "clr", "src", "vm"))
                   if p.endswith(".cpp"))
    # excluded from SRCS in makefile.clr? none in vm
    vm_objs = names(vm_ls, ".o")
    vm_ints = names(vm_ls, ".int.c")
    print("vm cpp sources: %d" % len(vm_bases))
    print("vm .int.c present: %d" % len(vm_ints & vm_bases))
    print("vm .o present: %d" % len(vm_objs & vm_bases))
    if util_ls and os.path.exists(util_ls):
        print("utilcode .o present: %d" % len(names(util_ls, ".o")))
    failed = sorted(vm_bases - vm_objs)
    print("vm targets without .o: %d" % len(failed))
    for b in failed:
        stage = "gcc" if b in vm_ints else "cfe"
        logname = "/tmp/clr/vm/%s.%s.log" % (b, "int.c.clr" if stage == "cfe" else "o.gcc")
        logpath = os.path.join(OUTDIR, "fail_%s.log" % b)
        first = ""
        try:
            extract(logname, logpath)
            d = open(logpath, "rb").read().decode("utf-8", "replace")
            for line in d.splitlines():
                if "error" in line.lower():
                    first = line.strip()[:150]
                    break
            if not first:
                lines = [l for l in d.splitlines() if l.strip()]
                first = lines[-1][:150] if lines else "(empty log)"
        except SystemExit:
            first = "(no %s log)" % stage
        print("  %-28s %-4s %s" % (b, stage, first))


if __name__ == "__main__":
    sys.exit(main())
