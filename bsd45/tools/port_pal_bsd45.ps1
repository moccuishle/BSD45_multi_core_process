# port_pal_bsd45.ps1 - assemble the PAL tree that the BSD45 guest can compile.
#
# Steps (all reproducible, nothing hand-edited in the copy):
#   1. copy pal/ to build\pal-c89\ and rewrite "//" comments as "/* */"
#      (port_c89.py) -- gcc 2.3.3 rejects them: "parse error before `/`".
#   2. write config.h from pal/unix/config.h.in with the HAVE_* answers that
#      match BSD45's headers (measured against build\isodir\usr\include).
#   3. copy the hand-written makefile.bsd45 next to the sources.
#
# Then the tree is packed into the writable disk image and built *in the guest*:
#
#   powershell -File tools\port_pal_bsd45.ps1
#   powershell -File tools\mk_sscli_jlfs.ps1 -Extra "/sscli/pal-c89=$PWD\build\pal-c89"
#   powershell -File tools\boot_disk.ps1 -Hda build\sscli.jlfs `
#       -Keys 'cd /mnt/sscli/pal-c89/unix','/bin/make -f makefile.bsd45 -k'
param(
    [string]$Src = "",
    [string]$Out = ""
)
$ErrorActionPreference = "Stop"
$ws = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
if (!$Src) { $Src = Join-Path $ws "third_party\shared-source-cli-2.0\pal" }
if (!$Out) { $Out = Join-Path $ws "build\pal-c89" }
if (!(Test-Path -LiteralPath $Src)) { throw "PAL source tree not found: $Src" }

$python = Get-Command python -ErrorAction SilentlyContinue
if (!$python) { throw "python not found on PATH (needed for port_c89.py)" }

if (Test-Path -LiteralPath $Out) { Remove-Item -LiteralPath $Out -Recurse -Force }
& python (Join-Path $ws "tools\port_c89.py") $Src $Out
if ($LASTEXITCODE -ne 0) { throw "port_c89.py failed ($LASTEXITCODE)" }

# --- config.h -----------------------------------------------------------
# Answers taken from the guest's header set:
#   sys/param.h, sys/time.h, sys/filio.h, sys/sockio.h, netdb.h  -> present
#   struct stat carries st_atimespec/st_mtimespec/st_ctimespec    -> TIMESPEC
#   struct sockaddr carries sa_len, struct tm carries tm_gmtoff   -> 1
#   wchar.h, wctype.h, stdint.h, inttypes.h, alloca.h, poll.h     -> absent
#   getpwuid_r does not exist in 4.4BSD                            -> 0
#   no sysctl(3) wrapper in the guest libc                         -> 0
$on = @(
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
    # Provided by this libc on purpose for portable callers (see libc_sys.c
    # sysconf/copysign/timegm and pthread.c keys/rwlocks).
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
    'HAVE_PT_REGS'
)
$cfgPath = Join-Path $Src "unix\config.h.in"
$cfg = Get-Content -LiteralPath $cfgPath -Raw
foreach ($name in $on) {
    if ($name -like '*PLACEHOLDER*') { continue }
    $pattern = "(?m)^#define\s+$name\s+0\s*$"
    if ($cfg -notmatch $pattern) { throw "config.h.in has no '#define $name 0' line" }
    $cfg = [regex]::Replace($cfg, $pattern, "#define $name 1")
}
# The PAL header block above the macros expects these two choices; the template
# already carries them as 0/1 literals, but be explicit about debug output.
$cfg = $cfg -replace '(?m)^#undef _DEBUG\s*$', '#define _DEBUG 0'
$cfg = $cfg -replace '(?m)^#define _NO_DEBUG_MESSAGES_ 0\s*$', '#define _NO_DEBUG_MESSAGES_ 1'
# config.h.in itself uses "//" comments and apostrophes ("configure won't...").
# It is written after port_c89.py ran on the tree, so the same rewrite has to
# happen here -- otherwise gcc 2.3.3 reports "unterminated character constant"
# for every line that contains a quote, and every file fails to compile.
$cfgLines = foreach ($line in ($cfg -split "`r?`n")) {
    $t = $line.TrimStart()
    if ($t.StartsWith('//')) {
        $body = $t.Substring(2).TrimEnd().Replace('*/', '* /')
        $indent = $line.Substring(0, $line.Length - $t.Length)
        $indent + '/*' + $body + ' */'
    } else {
        $line
    }
}
($cfgLines -join "`n") | Set-Content -LiteralPath (Join-Path $Out "unix\config.h") -Encoding ascii

# --- va_list, restored by hand -------------------------------------------
# palinternal.h renames the native libc names to DUMMY_* before the system
# headers, then #undefs them again at the bottom of that block -- including
# `#undef va_list`.  On the original Unix build the native <stdarg.h> then
# typedefs va_list again from __builtin_va_list.  gcc 2.3.3 has no
# __builtin_va_list, and the port's <stdarg.h> deliberately keeps quiet when
# rotor_pal.h already installed the PAL's own va_arg, so after that #undef
# nothing defines va_list any more and every va_list declaration in
# cruntime.h dies with "parse error before va_list".
$piPath = Join-Path $Out "unix\include\pal\palinternal.h"
$pi = Get-Content -LiteralPath $piPath -Raw
$nl = "`n"
if ($pi -match "`r`n") { $nl = "`r`n" }
$vaFix = "#undef va_list" + $nl +
    "#if defined(__GNUC__) && (__GNUC__ < 3)" + $nl +
    "/* gcc 2 has no __builtin_va_list; varargs are a char* cursor here. */" + $nl +
    "typedef char *va_list;" + $nl +
    "#endif" + $nl
$anchor = "#undef va_list"
$at = $pi.IndexOf($anchor, [StringComparison]::Ordinal)
if ($at -lt 0) { throw "palinternal.h: no '#undef va_list' line" }
$pi = $pi.Substring(0, $at) + $vaFix + $pi.Substring($at + $anchor.Length)
$pi | Set-Content -LiteralPath $piPath -Encoding ascii -NoNewline

# --- the two PAL source edits the port genuinely needs -------------------
# Everything else is handled by config.h answers or by libc.  These two cannot
# be: one is an unconditional #error for a platform feature BSD45 does not have,
# the other hard-codes POSIX timespec member names that BSD45 spells `ts_nsec'.
$patchCount = 0
function Patch-PalSource([string]$rel, [string]$old, [string]$new, [string]$why) {
    $p = Join-Path $Out $rel
    if (!(Test-Path -LiteralPath $p)) { throw "patch target missing: $rel" }
    $t = Get-Content -LiteralPath $p -Raw
    if ($t.IndexOf($old, [StringComparison]::Ordinal) -lt 0) {
        throw "patch anchor not found in ${rel}: $why"
    }
    $helperPath = $p
    $t = $t.Replace($old, $new)
    Set-Content -LiteralPath $helperPath -Value $t -Encoding ascii -NoNewline
    $script:patchCount++
}

# (1) timestamps: struct timespec here is ts_sec/ts_nsec, not tv_sec/tv_nsec.
Patch-PalSource "unix\include\pal\filetime.h" `
    '((statstruct)->st_atimespec.tv_nsec)' '((statstruct)->st_atimespec.ts_nsec)' `
    'BSD45 struct timespec member is ts_nsec'
Patch-PalSource "unix\include\pal\filetime.h" `
    '((statstruct)->st_mtimespec.tv_nsec)' '((statstruct)->st_mtimespec.ts_nsec)' `
    'BSD45 struct timespec member is ts_nsec'
Patch-PalSource "unix\include\pal\filetime.h" `
    '((statstruct)->st_ctimespec.tv_nsec)' '((statstruct)->st_ctimespec.ts_nsec)' `
    'BSD45 struct timespec member is ts_nsec'

# (2) FILE_FLAG_NO_BUFFERING: no O_DIRECT, no F_NOCACHE, no directio() here.
# PAL's own Solaris comment says ignoring the flag is acceptable; do the same
# instead of refusing to build the file.
Patch-PalSource "unix\file\file.c" `
    '#error Insufficient support for uncached I/O on this platform' `
    '/* BSD45: no O_DIRECT / F_NOCACHE / directio(); FILE_FLAG_NO_BUFFERING is
           advisory here, exactly as PAL already treats it on Solaris. */' `
    'uncached I/O is advisory on BSD45'

# (3) <sys/user.h> is the kernel's per-process block; it pulls in vm/vm.h,
# sys/resourcevar.h and sys/signalvar.h, none of which belong in a userland
# build, and misc/sysinfo.c never touches `struct user'.  What it actually needs
# is VM_MAXUSER_ADDRESS, which now comes from <sys/vmparam.h>.
Patch-PalSource "unix\misc\sysinfo.c" `
    '#include <sys/user.h>' `
    '/* BSD45: <sys/user.h> is the kernel per-process block and drags in
           vm/vm.h + sys/resourcevar.h + sys/signalvar.h; this file uses
           nothing from it (only VM_MAXUSER_ADDRESS, from <sys/vmparam.h>). */' `
    'sys/user.h is a kernel header'

# (4) signal return.  The kernel hands every handler a sigframe whose return
# trampoline issues SYS_sigreturn (103), so a plain return restores the
# interrupted context -- but the CONTEXT edits above are then not applied.
# Documented in docs/sscli-port.md as an open item for the SEH stage.
Patch-PalSource "unix\exception\signal.c" `
    '#else
#error Missing a sigreturn equivalent on this platform!
#endif' `
    '#else
        /* BSD45: the kernel puts every handler on a sigframe whose trampoline
           issues SYS_sigreturn (103), so returning restores the interrupted
           context.  The CONTEXT edits above are therefore NOT applied; see
           docs/sscli-port.md. */
        return;
#endif' `
    'no userland sigreturn on BSD45'

# (5) include/pal/context.h uses siginfo_t in its prototypes but every caller
# that needs it includes this header before <signal.h> (exception/signal.c does
# exactly that), so the type is not yet declared and gcc 2.3.3 reports
# "parse error before `*'" at the CONTEXTGetExceptionCodeForSignal prototype.
# A header has to be self-contained; include the declaring header here.
Patch-PalSource "unix\include\pal\context.h" `
    '#if HAVE_UCONTEXT_T
#include <ucontext.h>' `
    '#if HAVE_UCONTEXT_T
#include <ucontext.h>
/* BSD45: siginfo_t appears in the prototypes below and callers include this
   header before <signal.h>, so declare it here rather than relying on the
   caller include order. */
#include <signal.h>' `
    'context.h needs siginfo_t'

# (6) async.c: gcc 2.3.3 rejects declarations after a statement in a block
# ("parse error before `struct'").  The EBADF retry path declares struct stat
# and struct pollfd after TRACE(...); hoist the declarations to the top of
# that block (still C89-legal).
$oldAsyncDecl = ("            else if (errno == EBADF)`n" +
    "            {`n" +
    "                TRACE(`"poll() failed with EBADF; re-polling\n`");`n" +
    "                struct stat sockStat;`n" +
    "                struct pollfd *pollfd;")
$newAsyncDecl = ("            else if (errno == EBADF)`n" +
    "            {`n" +
    "                struct stat sockStat;`n" +
    "                struct pollfd *pollfd;`n" +
    "                TRACE(`"poll() failed with EBADF; re-polling\n`");")
Patch-PalSource "unix\socket\async.c" $oldAsyncDecl $newAsyncDecl `
    'mixed declarations after statement'

# (7) struct timespec in this libc spells the fields ts_sec/ts_nsec (see
# sys/time.h); async.c writes tv_sec/tv_nsec.
$oldAsyncTs = ("        timespec.tv_sec = tv.tv_sec;`n" +
    "        timespec.tv_nsec = tv.tv_usec*1000;")
$newAsyncTs = ("        timespec.ts_sec = tv.tv_sec;`n" +
    "        timespec.ts_nsec = tv.tv_usec*1000;")
Patch-PalSource "unix\socket\async.c" $oldAsyncTs $newAsyncTs `
    'timespec fields are ts_sec/ts_nsec'

# (8) interlock.c MemoryBarrier: gcc 2.3.3 reports "inconsistent operand
# constraints" for `xchg %eax, mem` with "eax" in the clobber list.  A locked
# no-op add on the memory operand is the same full barrier and lowers cleanly.
$oldBarrier = ("    __asm__ __volatile__(`n" +
    "        `"xchg %%eax, %0`"`n" +
    "        :`n" +
    "        : `"m`" (Barrier)`n" +
    "        : `"memory`", `"eax`");")
$newBarrier = ("    /* BSD45: gcc 2.3.3 reports `"inconsistent operand constraints`"`n" +
    "       for an asm with a memory clobber and no output operand; a dummy`n" +
    "       output keeps the syntax legal and `"lock; addl `$0,(%1)`" is the`n" +
    "       same full x86 barrier. */`n" +
    "    LONG dummy;`n" +
    "    __asm__ __volatile__(`n" +
    "        `"lock; addl `$0, (%1)`"`n" +
    "        : `"=r`" (dummy)`n" +
    "        : `"r`" (&Barrier)`n" +
    "        : `"memory`");")
Patch-PalSource "unix\arch\i386\interlock.c" $oldBarrier $newBarrier `
    'operand constraints on xchg'

# --- makefile -----------------------------------------------------------
Copy-Item -LiteralPath (Join-Path $ws "tools\sscli-port\makefile.bsd45") `
    -Destination (Join-Path $Out "unix\makefile.bsd45") -Force

$srccount = (Get-ChildItem -LiteralPath (Join-Path $Out "unix") -Recurse -Filter *.c |
    Where-Object { $_.DirectoryName -notmatch '\\examples\\|\\dlcompat\\|\\ppc\\' }).Count
Write-Host ("port tree ready: {0} (C sources in scope: {1})" -f $Out, $srccount)
exit 0