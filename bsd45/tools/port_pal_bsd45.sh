#!/usr/bin/env bash
# port_pal_bsd45.sh - assemble the PAL tree that the BSD45 guest can compile.
#
# Bash counterpart of tools/port_pal_bsd45.ps1 (same edits, same answers).
#
# Steps (all reproducible, nothing hand-edited in the copy):
#   1. copy pal/ to build/pal-c89/ and rewrite "//" comments / __attribute__
#      (port_c89.py) -- gcc 2.3.3 rejects them.
#   2. write config.h from pal/unix/config.h.in with the HAVE_* answers that
#      match BSD45's headers.
#   3. fix palinternal.h va_list, apply the 8 source patches documented in the
#      .ps1, copy the hand-written makefile.bsd45 next to the sources.
#
# Then the tree is packed into the writable disk image and built in the guest:
#
#   bash tools/port_pal_bsd45.sh
#   bash tools/mk_sscli_jlfs.sh -ExtraTree "/sscli/pal-c89=$PWD/build/pal-c89"
#   bash tools/boot_disk.sh -Hda build/sscli.jlfs -SmpOn \
#       -Keys 'cd /mnt/sscli/pal-c89/unix','TMPDIR=/mnt/tmp /bin/make -f makefile.bsd45 -k'
set -uo pipefail

tools="$(cd "$(dirname "$0")" && pwd)"
ws="$(dirname "$tools")"
Src="${1:-$ws/third_party/shared-source-cli-2.0/pal}"
Out="${2:-$ws/build/pal-c89}"

[ -d "$Src" ] || { echo "PAL source tree not found: $Src" >&2; exit 1; }

py="$(command -v python3 || command -v python || true)"
[ -n "$py" ] || { echo "python3 not found on PATH (needed for port_c89.py)" >&2; exit 1; }

rm -rf "$Out"
"$py" "$tools/port_c89.py" "$Src" "$Out"
rc=$?
[ "$rc" -eq 0 ] || { echo "port_c89.py failed ($rc)" >&2; exit "$rc"; }

# --- config.h, va_list, source patches, makefile ---------------------------
# The edit list below mirrors tools/port_pal_bsd45.ps1 line for line.
"$py" - "$Out" "$ws" <<'PY'
import os, re, shutil, sys

out, ws = sys.argv[1], sys.argv[2]
fail = 0

def die(msg):
    sys.stderr.write(msg + "\n")
    sys.exit(1)

# --- config.h -----------------------------------------------------------
# Answers taken from the guest's header set:
#   sys/param.h, sys/time.h, sys/filio.h, sys/sockio.h, netdb.h  -> present
#   struct stat carries st_atimespec/st_mtimespec/st_ctimespec    -> TIMESPEC
#   struct sockaddr carries sa_len, struct tm carries tm_gmtoff   -> 1
#   wchar.h, wctype.h, stdint.h, inttypes.h, alloca.h, poll.h     -> absent
#   getpwuid_r does not exist in 4.4BSD                            -> 0
#   no sysctl(3) wrapper in the guest libc                         -> 0
ON = [
    'HAVE_CASE_SENSITIVE_FILESYSTEM',
    'HAVE_SYS_VMPARAM_H_PLACEHOLDER',   # never matched; keeps the list readable
    'HAVE_SYS_PARAM_H',
    'HAVE_SYS_VMPARAM_H',
    'HAVE_SYS_TIME_H',
    'HAVE_SYS_FILIO_H',
    'HAVE_SYS_SOCKIO_H',
    'HAVE_NETDB_H',
    'HAVE_STAT_TIMESPEC',
    'HAVE_SOCKADDR_SA_LEN',
    'HAVE_TM_GMTOFF',
    'HAVE_TZNAME',
    'HAVE_UTIMES',
    'HAVE_SYSCONF',
    'HAVE_COPYSIGN',
    'HAVE_TIMEGM',
    'HAVE_UCONTEXT_T',
    'HAVE_PTHREAD_RWLOCK_T',
    'HAVE_SIGINFO_T',
    # S576: libc gained getcontext(), sched_yield()/<sched.h>, the pthread
    # attr/cleanup/schedparam/suspend APIs and netinet/in.h with in_addr_t.
    'HAVE_GETCONTEXT',
    'HAVE_IN_ADDR_T',
    'HAVE_PTHREAD_SUSPEND',
    'HAVE_PTHREAD_CONTINUE',
    'HAVE_PT_REGS',
]
cfg_path = os.path.join(out, "unix", "config.h.in")
try:
    cfg = open(cfg_path, "r", encoding="latin-1", newline="").read()
except OSError as e:
    die("cannot read %s: %s" % (cfg_path, e))
for name in ON:
    if 'PLACEHOLDER' in name:
        continue
    pat = re.compile(r"^#define\s+%s\s+0\s*$" % re.escape(name), re.M)
    if not pat.search(cfg):
        die("config.h.in has no '#define %s 0' line" % name)
    cfg = pat.sub("#define %s 1" % name, cfg, count=1)
cfg = re.sub(r"(?m)^#undef _DEBUG\s*$", "#define _DEBUG 0", cfg)
cfg = re.sub(r"(?m)^#define _NO_DEBUG_MESSAGES_ 0\s*$",
             "#define _NO_DEBUG_MESSAGES_ 1", cfg)
# config.h.in uses "//" comments and apostrophes; rewrite // lines the same
# way port_c89.py did for the sources, or gcc 2.3.3 reports unterminated chars.
out_lines = []
for line in cfg.splitlines():
    t = line.lstrip()
    if t.startswith("//"):
        body = t[2:].rstrip().replace("*/", "* /")
        indent = line[:len(line) - len(t)]
        out_lines.append(indent + "/*" + body + " */")
    else:
        out_lines.append(line)
cfg_text = "\n".join(out_lines) + "\n"
open(os.path.join(out, "unix", "config.h"), "w", encoding="latin-1",
     newline="\n").write(cfg_text)

# --- va_list, restored by hand ------------------------------------------
# palinternal.h renames native libc names to DUMMY_* then #undefs them,
# including `#undef va_list`.  gcc 2 has no __builtin_va_list, so redeclare
# va_list right after that #undef.
pi_path = os.path.join(out, "unix", "include", "pal", "palinternal.h")
try:
    pi = open(pi_path, "r", encoding="latin-1", newline="").read()
except OSError as e:
    die("cannot read %s: %s" % (pi_path, e))
anchor = "#undef va_list"
at = pi.find(anchor)
if at < 0:
    die("palinternal.h: no '#undef va_list' line")
va_fix = (anchor + "\n"
          "#if defined(__GNUC__) && (__GNUC__ < 3)\n"
          "/* gcc 2 has no __builtin_va_list; varargs are a char* cursor here. */\n"
          "typedef char *va_list;\n"
          "#endif\n")
pi = pi[:at] + va_fix + pi[at + len(anchor):]
open(pi_path, "w", encoding="latin-1", newline="").write(pi)

# --- the PAL source edits the port genuinely needs ----------------------
def patch(rel, old, new, why):
    global fail
    p = os.path.join(out, rel)
    if not os.path.exists(p):
        die("patch target missing: %s" % rel)
    t = open(p, "r", encoding="latin-1", newline="").read()
    if old not in t:
        die("patch anchor not found in %s: %s" % (rel, why))
    t = t.replace(old, new, 1)
    open(p, "w", encoding="latin-1", newline="").write(t)

# (1) struct timespec here is ts_sec/ts_nsec, not tv_sec/tv_nsec.
patch("unix/include/pal/filetime.h",
      "((statstruct)->st_atimespec.tv_nsec)",
      "((statstruct)->st_atimespec.ts_nsec)",
      "BSD45 struct timespec member is ts_nsec")
patch("unix/include/pal/filetime.h",
      "((statstruct)->st_mtimespec.tv_nsec)",
      "((statstruct)->st_mtimespec.ts_nsec)",
      "BSD45 struct timespec member is ts_nsec")
patch("unix/include/pal/filetime.h",
      "((statstruct)->st_ctimespec.tv_nsec)",
      "((statstruct)->st_ctimespec.ts_nsec)",
      "BSD45 struct timespec member is ts_nsec")

# (2) FILE_FLAG_NO_BUFFERING: no O_DIRECT / F_NOCACHE / directio() here.
patch("unix/file/file.c",
      "#error Insufficient support for uncached I/O on this platform",
      "/* BSD45: no O_DIRECT / F_NOCACHE / directio(); FILE_FLAG_NO_BUFFERING is\n"
      "           advisory here, exactly as PAL already treats it on Solaris. */",
      "uncached I/O is advisory on BSD45")

# (3) <sys/user.h> is the kernel's per-process block; sysinfo.c only needs
#     VM_MAXUSER_ADDRESS, which now comes from <sys/vmparam.h>.
patch("unix/misc/sysinfo.c",
      "#include <sys/user.h>",
      "/* BSD45: <sys/user.h> is the kernel per-process block and drags in\n"
      "           vm/vm.h + sys/resourcevar.h + sys/signalvar.h; this file uses\n"
      "           nothing from it (only VM_MAXUSER_ADDRESS, from <sys/vmparam.h>). */",
      "sys/user.h is a kernel header")

# (4) signal return: the kernel's sigframe trampoline issues SYS_sigreturn.
patch("unix/exception/signal.c",
      "#else\n#error Missing a sigreturn equivalent on this platform!\n#endif",
      "#else\n"
      "        /* BSD45: the kernel puts every handler on a sigframe whose trampoline\n"
      "           issues SYS_sigreturn (103), so returning restores the interrupted\n"
      "           context.  The CONTEXT edits above are therefore NOT applied; see\n"
      "           docs/sscli-port.md. */\n"
      "        return;\n"
      "#endif",
      "no userland sigreturn on BSD45")

# (5) include/pal/context.h uses siginfo_t before <signal.h> in some callers.
patch("unix/include/pal/context.h",
      "#if HAVE_UCONTEXT_T\n#include <ucontext.h>",
      "#if HAVE_UCONTEXT_T\n#include <ucontext.h>\n"
      "/* BSD45: siginfo_t appears in the prototypes below and callers include this\n"
      "   header before <signal.h>, so declare it here rather than relying on the\n"
      "   caller include order. */\n"
      "#include <signal.h>",
      "context.h needs siginfo_t")

# (6) async.c: hoist declarations before statements (C89).
patch("unix/socket/async.c",
      "            else if (errno == EBADF)\n"
      "            {\n"
      "                TRACE(\"poll() failed with EBADF; re-polling\\n\");\n"
      "                struct stat sockStat;\n"
      "                struct pollfd *pollfd;",
      "            else if (errno == EBADF)\n"
      "            {\n"
      "                struct stat sockStat;\n"
      "                struct pollfd *pollfd;\n"
      "                TRACE(\"poll() failed with EBADF; re-polling\\n\");",
      "mixed declarations after statement")

# (7) struct timespec fields ts_sec/ts_nsec in async.c.
patch("unix/socket/async.c",
      "        timespec.tv_sec = tv.tv_sec;\n"
      "        timespec.tv_nsec = tv.tv_usec*1000;",
      "        timespec.ts_sec = tv.tv_sec;\n"
      "        timespec.ts_nsec = tv.tv_usec*1000;",
      "timespec fields are ts_sec/ts_nsec")

# (8) interlock.c MemoryBarrier: gcc 2.3.3 rejects the xchg asm constraints;
#     `lock; addl $0,(%1)` with a dummy output is the same full barrier.
patch("unix/arch/i386/interlock.c",
      "    __asm__ __volatile__(\n"
      "        \"xchg %%eax, %0\"\n"
      "        :\n"
      "        : \"m\" (Barrier)\n"
      "        : \"memory\", \"eax\");",
      "    /* BSD45: gcc 2.3.3 reports \"inconsistent operand constraints\"\n"
      "       for an asm with a memory clobber and no output operand; a dummy\n"
      "       output keeps the syntax legal and \"lock; addl $0,(%1)\" is the\n"
      "       same full x86 barrier. */\n"
      "    LONG dummy;\n"
      "    __asm__ __volatile__(\n"
      "        \"lock; addl $0, (%1)\"\n"
      "        : \"=r\" (dummy)\n"
      "        : \"r\" (&Barrier)\n"
      "        : \"memory\");",
      "operand constraints on xchg")

# (9) S577: MapViewOfFile mapped read-only views (FILE_MAP_READ) with
#     MAP_SHARED.  The BSD45 kernel pins one page-cache entry per faulted page
#     of a shared file VMA for the whole mapping lifetime and the cache has
#     only 128 slots, so LayoutILOnly's copy of mscorlib.dll (>128 pages)
#     SIGSEGV'd once the cache was full.  Read-only views do not need
#     cross-process write visibility: MAP_PRIVATE copies the page and drops
#     the cache pin.
patch("unix/map/map.c",
      "            int flags = MAP_SHARED;\n",
      "            /* BSD45 S577: read-only views must not pin the 128-slot\n"
      "               page cache for the lifetime of the mapping. */\n"
      "            int flags = (prot == PROT_READ) ? MAP_PRIVATE : MAP_SHARED;\n",
      "read-only file views pin the page cache")

# --- makefile -----------------------------------------------------------
src_mk = os.path.join(ws, "tools", "sscli-port", "makefile.bsd45")
if not os.path.exists(src_mk):
    die("missing %s" % src_mk)
shutil.copyfile(src_mk, os.path.join(out, "unix", "makefile.bsd45"))

# Count C sources in scope (excluding examples, dlcompat, ppc).
count = 0
for root, dirs, files in os.walk(os.path.join(out, "unix")):
    if any(x in root for x in ("/examples", "/dlcompat", "/ppc")):
        continue
    count += sum(1 for f in files if f.endswith(".c"))
print("port tree ready: %s (C sources in scope: %d)" % (out, count))
PY
