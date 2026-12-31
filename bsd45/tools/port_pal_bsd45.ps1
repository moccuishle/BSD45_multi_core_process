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
$cfg = $cfg -replace '(?m)^#undef _DEBUG\s*$', '/* #undef _DEBUG: S576-20 leave undefined so PAL ASSERTs compile out */'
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
        if ($t.IndexOf($new, [StringComparison]::Ordinal) -ge 0) {
            Write-Host "already patched: $rel ($why)"
            return
        }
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

# (9) S576-20: on BSD45 librotor_pal is linked statically, so there is no
# librotor_pal.so for LOADGetLibRotorPalSoFileName to find.  It returned -1
# and INIT_InitPalConfigDir aborted PAL_Initialize (pal_probe: the first
# failing step).  Keep the pre-set name and let the inode/dev = -1 branch
# below (already written for this case) carry on.
$oldPalSo = ("    ret = LOADGetLibRotorPalSoFileName((LPSTR) &PALLibRotorPalName);`n" +
    "    if (ret < 0)`n" +
    "    {`n" +
    "        return FALSE;`n" +
    "    }`n")
$newPalSo = ("    ret = LOADGetLibRotorPalSoFileName((LPSTR) &PALLibRotorPalName);`n" +
    "    if (ret < 0)`n" +
    "    {`n" +
    "        /* BSD45: static librotor_pal, no .so to stat; inode/dev stay -1 */`n" +
    "        strcpy((LPSTR)&PALLibRotorPalName, `"static-librotor_pal`");`n" +
    "    }`n")
Patch-PalSource "unix\init\pal.c" $oldPalSo $newPalSo `
    'static PAL: no librotor_pal.so to stat'

# (9b) S576-24: PAL_GetPALDirectoryW derives the compiler's satellite/message
# directory (and GetCORSystemDirectory) from pal_module.lib_name.  With the
# static librotor_pal that name is "static-librotor_pal" (no slash), so the
# lookup always failed and cscomp.satellite/mscorlib.dll were never found.
# Fall back to the directory containing the executable (g_ExePath).
$oldPalDirDecl = ("    LPWSTR lpFullPathAndName = NULL;`n" +
    "    LPWSTR lpEndPoint = NULL;`n" +
    "    BOOL bRet = FALSE;`n")
$newPalDirDecl = ("    LPWSTR lpFullPathAndName = NULL;`n" +
    "    LPWSTR lpEndPoint = NULL;`n" +
    "    BOOL bRet = FALSE;`n" +
    "    extern char g_ExePath[];`n")
Patch-PalSource "unix\misc\miscpalapi.c" $oldPalDirDecl $newPalDirDecl `
    'PAL_GetPALDirectoryW declares g_ExePath'

$oldPalDir = ("    lpFullPathAndName = pal_module.lib_name;`n" +
    "    lpEndPoint = PAL_wcsrchr( lpFullPathAndName, '/' );`n")
$newPalDir = ("    lpFullPathAndName = pal_module.lib_name;`n" +
    "    /* BSD45: static librotor_pal has no .so path; use executable dir. */`n" +
    "    if (lpFullPathAndName == NULL || PAL_wcsrchr(lpFullPathAndName, '/') == NULL)`n" +
    "    {`n" +
    "        char *exeSlash = strrchr(g_ExePath, '/');`n" +
    "        if (exeSlash != NULL)`n" +
    "        {`n" +
    "            size_t exeLen = (size_t)(exeSlash - g_ExePath) + 1;`n" +
    "            size_t exeIdx;`n" +
    "            if (exeLen < cchDirectoryName)`n" +
    "            {`n" +
    "                for (exeIdx = 0; exeIdx < exeLen; exeIdx++)`n" +
    "                    lpDirectoryName[exeIdx] = (WCHAR)(unsigned char)g_ExePath[exeIdx];`n" +
    "                lpDirectoryName[exeLen] = '\0';`n" +
    "                bRet = TRUE;`n" +
    "                goto EXIT;`n" +
    "            }`n" +
    "            SetLastError(ERROR_INSUFFICIENT_BUFFER);`n" +
    "            goto EXIT;`n" +
    "        }`n" +
    "    }`n" +
    "    lpEndPoint = PAL_wcsrchr( lpFullPathAndName, '/' );`n")
Patch-PalSource "unix\misc\miscpalapi.c" $oldPalDir $newPalDir `
    'PAL_GetPALDirectoryW fallback to exe dir'

# (10) S576-20: BSD45's root filesystem has no /etc/passwd, so
# getpwuid(0) returns NULL and INIT_InitPalConfigDir also failed there.
# Fall back to /tmp as the home directory for the per-user PAL config dirs.
$oldPw = ("    passwd = getpwuid(uid);`n" +
    "    if(!passwd)`n" +
    "    {`n" +
    "        ASSERT(`"getpwuid(%d) returned NULL!\n`", uid);`n" +
    "        return FALSE;`n" +
    "    }`n")
$newPw = ("    passwd = getpwuid(uid);`n" +
    "    if(!passwd)`n" +
    "    {`n" +
    "        /* BSD45: no /etc/passwd; use /tmp as the home directory */`n" +
    "        static struct passwd pwFallback;`n" +
    "        static char pwNameFallback[] = `"root`";`n" +
    "        static char pwDirFallback[] = `"/mnt/tmp`";`n" +
    "        pwFallback.pw_name = pwNameFallback;`n" +
    "        pwFallback.pw_dir = pwDirFallback;`n" +
    "        passwd = &pwFallback;`n" +
    "    }`n")
Patch-PalSource "unix\init\pal.c" $oldPw $newPw `
    'getpwuid returns NULL without /etc/passwd'

# (10b) S576-20: /tmp is a 16-node, 64 KiB-per-file tmpfs on BSD45, too small
# for PAL's shared-memory segments and thread pipes.  Put the PAL config dirs
# under /mnt/tmp (the JLFS data disk) instead.
Patch-PalSource "unix\init\pal.c" `"/tmp/.rotor-pal-%ld-%ld-%ld`" `"/mnt/tmp/.rotor-pal-%ld-%ld-%ld`" `
    'PAL config dir on tmpfs'

# (11) S576-20: BSD45 has no FIFO/mkfifo syscall, so createBlockingPipe's
# mkfifo() failed and THREADCreateInitialThread returned NULL (PAL ASSERT
# "Could not create a blocking pipe").  Skip the mkfifo and let the open
# below create a regular file with O_CREAT; the blocking pipe is only used
# by SuspendThread/ResumeThread, which the compiler workload never calls.
$threadSrc = Get-Content -LiteralPath (Join-Path $Out "unix\thread\thread.c") -Raw
if ($threadSrc.IndexOf("if (pipe(fds) == -1)", [StringComparison]::Ordinal) -ge 0) {
    # S584: thread.c now creates a real kernel pipe() for the blocking pipe.
    Write-Host "already patched: unix\thread\thread.c (real pipe blocking pipe)"
} else {
$oldMk = "    if ( mkfifo(PipeFilename, S_IRWXU ) == -1 )`n"
$newMk = ("    /* BSD45: no FIFO support; regular file created by open() below */`n" +
    "    if ( 0 && mkfifo(PipeFilename, S_IRWXU ) == -1 )`n")
Patch-PalSource "unix\thread\thread.c" $oldMk $newMk `
    'no FIFO: skip mkfifo'
$oldOp = "    pipe = open(PipeFilename, O_RDWR | O_NONBLOCK);`n"
$newOp = "    pipe = open(PipeFilename, O_RDWR | O_CREAT | O_NONBLOCK, 0600);`n"
Patch-PalSource "unix\thread\thread.c" $oldOp $newOp `
    'no FIFO: regular file for the blocking pipe'
}

# (12) S576-20: JLFS media carries no execute bits (every file reads 0100644),
# so UTIL_IsExecuteBitsSet() rejected /mnt/tmp/csc_wks and INIT_FindEXEPath()
# returned NULL, aborting PAL_Initialize with -1.  PAL only asks "is this a
# runnable file": accept every non-directory.
$oldExec = ("    if ( (stat_data->st_mode & S_IFMT) == S_IFDIR )`n" +
    "    {`n" +
    "        return FALSE;`n" +
    "    }`n")
$newExec = ($oldExec +
    "    /* BSD45: no execute bits on JLFS; a regular file is runnable. */`n" +
    "    return TRUE;`n")
Patch-PalSource "unix\misc\utils.c" $oldExec $newExec `
    'no execute bits on JLFS: accept regular files'

# (13) S576-20: disable PAL's debug/assert output master switch at compile time.
# ASSERTs baked into the EDG-built PAL C++ modules (module.cpp etc., linked in
# cee_partial.o) still call DBG_printf_gcc, and its %s path crashes inside
# Silent_PAL_vsnprintf on BSD45.  With the master switch off the ASSERT prints
# nothing; PAL_DISABLE_ASSERTS=1 suppresses the remaining DebugBreak trap.
Patch-PalSource "unix\misc\dbgmsg.c" `
    "volatile BOOL dbg_master_switch = TRUE;" `
    "volatile BOOL dbg_master_switch = FALSE; /* BSD45: no ASSERT/TRACE output */" `
    'debug master switch off'

# (14) S576-20: bypass PAL's signal-to-SEH layer so a real fault is delivered
# to the kernel's default handler and prints its user-fault PC/stack dump
# (PAL's handler turns it into an exception and calls ExitProcess with a
# meaningless exit status, hiding the crash site).
$oldSig = ("void SEHInitializeSignals(void)`n" +
    "{`n" +
    "    TRACE(`"Initializing signal handlers\n`");`n")
$newSig = ("void SEHInitializeSignals(void)`n" +
    "{`n" +
    "    TRACE(`"Initializing signal handlers\n`");`n" +
    "    /* BSD45: leave signal disposition to the kernel for fault dumps */`n" +
    "    return;`n")
Patch-PalSource "unix\exception\signal.c" $oldSig $newSig `
    'disable PAL signal handlers for fault visibility'

# (15) S576-20: EDG-built csc code used _alloca as an out-of-line call: with
# PLATFORM_UNIX and no __GNUC__, rotor_pal.h maps _alloca -> alloca, which
# resolved to extra_stubs' alloca() helper returning a pointer into its own
# (already popped) stack frame -> stack corruption / SIGSEGV.  Let EDG emit
# gcc's __builtin_alloca, which the guest gcc expands inline.
$rp = Join-Path $Out "inc\rotor_pal.h"
$rt = Get-Content -LiteralPath $rp -Raw
$rt = $rt.Replace("#elif defined(PLATFORM_UNIX)`n#define _alloca alloca",
                  "#elif defined(PLATFORM_UNIX) || defined(__EDG__)`n#define _alloca __builtin_alloca")
$rt = $rt.Replace("#if defined(__GNUC__) && defined(PLATFORM_UNIX)`n/* we set -fno-builtin",
                  "#if (defined(__GNUC__) || defined(__EDG__)) && defined(PLATFORM_UNIX)`n/* we set -fno-builtin")
Set-Content -LiteralPath $rp -Value $rt -Encoding ascii -NoNewline

# (16) S576-20 wave1 PAL C++: cfe/EDG strictness + no ptrace/dladdr.
# debug.cpp: PAL_PTRACE maps to ptrace_not_configured_for_this_platform
# (config.h HAVE_TTRACE=0); provide the stub (errno=ENOSYS, return -1).
$oldDbgChan = "`nSET_DEFAULT_DEBUG_CHANNEL(DEBUG);`n"
$newDbgChan = "`n" +
    "extern `"C`" int ptrace_not_configured_for_this_platform(int cmd, int pid, void *addr, int data)`n" +
    "{`n" +
    "    (void)cmd; (void)pid; (void)addr; (void)data;`n" +
    "    errno = ENOSYS;`n" +
    "    return -1;`n" +
    "}`n" +
    "`nSET_DEFAULT_DEBUG_CHANNEL(DEBUG);`n"
Patch-PalSource "unix\debug\debug.cpp" $oldDbgChan $newDbgChan 'PAL_PTRACE stub'

# debug.cpp: EDG rejects cast-to-lvalue ++ ((int*)p)++; use explicit pointer
# updates that preserve the post-increment value semantics.
Patch-PalSource "unix\debug\debug.cpp" `
    "             ((int*)lpBaseAddressAligned)++, nbInts--)" `
    "             lpBaseAddressAligned = (LPVOID)((int*)lpBaseAddressAligned + 1), nbInts--)" `
    'cast lvalue ++ in read loop'
$oldW1 = "        if (DBGWriteProcMem_IntWithMask(processId,`n" +
    "                                        ((int*)lpBaseAddressAligned)++,`n" +
    "                                        *lpInt++, FirstIntMask) `n" +
    "            == 0)`n" +
    "        {`n" +
    "            goto CLEANUP2;`n" +
    "        }`n"
$newW1 = "        if (DBGWriteProcMem_IntWithMask(processId,`n" +
    "                                        (int*)lpBaseAddressAligned,`n" +
    "                                        *lpInt++, FirstIntMask) `n" +
    "            == 0)`n" +
    "        {`n" +
    "            goto CLEANUP2;`n" +
    "        }`n" +
    "        lpBaseAddressAligned = (LPVOID)((int*)lpBaseAddressAligned + 1);`n"
Patch-PalSource "unix\debug\debug.cpp" $oldW1 $newW1 'cast lvalue ++ first int'
$oldW2 = "          if (DBGWriteProcMem_Int(processId, ((int*)lpBaseAddressAligned)++,`n" +
    "                                  *lpInt++) == 0)`n" +
    "          {`n" +
    "              goto CLEANUP2;`n" +
    "          }`n"
$newW2 = "          if (DBGWriteProcMem_Int(processId, (int*)lpBaseAddressAligned,`n" +
    "                                  *lpInt++) == 0)`n" +
    "          {`n" +
    "              goto CLEANUP2;`n" +
    "          }`n" +
    "          lpBaseAddressAligned = (LPVOID)((int*)lpBaseAddressAligned + 1);`n"
Patch-PalSource "unix\debug\debug.cpp" $oldW2 $newW2 'cast lvalue ++ loop'
Patch-PalSource "unix\debug\debug.cpp" `
    "        if (PAL_PTRACE(PAL_PT_DETACH, processId, 1, 0) == -1)" `
    "        if (PAL_PTRACE(PAL_PT_DETACH, processId, (void*)1, 0) == -1)" `
    'void* cast for ptrace addr'

# modulename.cpp: no dladdr()/Dl_info in static BSD45 libc; PAL_dladdr -> NULL.
Patch-PalSource "unix\loader\modulename.cpp" `
    "const char *PAL_dladdr(LPVOID ProcAddress)`n{`n    Dl_info dl_info;`n" `
    "const char *PAL_dladdr(LPVOID ProcAddress)`n{`n    /* BSD45: static link, no dladdr()/Dl_info. */`n    (void)ProcAddress;`n    return NULL;`n#if 0`n    Dl_info dl_info;`n" `
    'PAL_dladdr static stub'
Patch-PalSource "unix\loader\modulename.cpp" `
    "        return dl_info.dli_fname;`n    }`n}`n" `
    "        return dl_info.dli_fname;`n    }`n#endif`n}`n" `
    'PAL_dladdr dead code #endif'

# virtual.cpp: 4.4BSD mmap/munmap/mprotect take caddr_t (char*); EDG C++ does
# not convert void*/LPVOID implicitly, so cast the address argument.
$vp = Join-Path $Out "unix\map\virtual.cpp"
$vt = Get-Content -LiteralPath $vp -Raw
$vt = $vt.Replace("munmap(pFreeBlock->startBoundary", "munmap((caddr_t)pFreeBlock->startBoundary")
$vt = $vt.Replace("munmap(pRetVal", "munmap((caddr_t)pRetVal")
$vt = $vt.Replace("munmap( pRetVal", "munmap( (caddr_t)pRetVal")
$vt = $vt.Replace("mprotect(pRetVal", "mprotect((caddr_t)pRetVal")
$vt = $vt.Replace("mmap(pRetVal", "mmap((caddr_t)pRetVal")
$vt = $vt.Replace("mmap( pRetVal", "mmap( (caddr_t)pRetVal")
$vt = $vt.Replace("mmap(0, BACKING_FILE_SIZE", "mmap((caddr_t)0, BACKING_FILE_SIZE")
$vt = $vt.Replace("munmap(gBackingBaseAddress", "munmap((caddr_t)gBackingBaseAddress")
$vt = $vt.Replace("munmap( (LPVOID)pMemoryToBeReleased->startBoundary", "munmap( (caddr_t)pMemoryToBeReleased->startBoundary")
$vt = $vt.Replace("mmap((void *) pMemoryToBeReleased->startBoundary", "mmap((caddr_t) pMemoryToBeReleased->startBoundary")
$vt = $vt.Replace("(LPVOID) StartBoundary", "(caddr_t) StartBoundary")
$vt = $vt.Replace("(LPVOID)StartBoundary", "(caddr_t)StartBoundary")
$vt = $vt.Replace("(void *) StartBoundary", "(caddr_t) StartBoundary")
Set-Content -LiteralPath $vp -Value $vt -Encoding ascii -NoNewline

# (17) S576-23: EDG 3.0 fixes for PAL C++ wave1 that the old machine had
# applied by hand to pal-c89 and were missing from this script.
# palinternal.h: after the PAL header block it #undefs wchar_t, but EDG was
# invoked with --no_wchar_t_keyword and defines __cplusplus, so stdlib.h skips
# its C++-guarded typedef and every wchar_t in the system headers is undefined.
# Keep the macro (it maps wchar_t to the 16-bit wchar_16 typedef) for EDG.
Patch-PalSource "unix\include\pal\palinternal.h" `
    "#undef wchar_t`n#undef ptrdiff_t`n" `
    "#ifndef __EDG__`n#undef wchar_t`n#endif`n#undef ptrdiff_t`n" `
    'EDG: keep wchar_t -> wchar_16 alias'
# dbgmsg.h: EDG 3.0's --variadic_macros accepts C99 `...`/__VA_ARGS__ but not
# GNU named variadic macros (`args...`), so keep EDG out of the GNU branch and
# let it use the C99 branch that is already in the header.
Patch-PalSource "unix\include\pal\dbgmsg.h" `
    "variable-argument macros */`n#ifdef __GNUC__`n" `
    "variable-argument macros */`n#if defined(__GNUC__) && !defined(__EDG__)`n" `
    'EDG: keep out of GNU named-variadic branch'
Patch-PalSource "unix\include\pal\dbgmsg.h" `
    "#if defined __STDC_VERSION__ && __STDC_VERSION__ >=199901L`n" `
    "#if (defined __STDC_VERSION__ && __STDC_VERSION__ >=199901L) || defined(__EDG__)`n" `
    'EDG: use C99 variadic macro branch'

# (18) S577: MapViewOfFile mapped read-only views (FILE_MAP_READ) with
# MAP_SHARED.  The BSD45 kernel pins one page-cache entry per faulted page of
# a shared file VMA for the whole mapping lifetime and the cache has only 128
# slots, so LayoutILOnly's copy of mscorlib.dll (>128 pages) SIGSEGV'd once
# the cache was full.  Read-only views do not need cross-process write
# visibility: MAP_PRIVATE copies the page and drops the cache pin.
Patch-PalSource "unix\map\map.c" `
    "            int flags = MAP_SHARED;`n" `
    "            /* BSD45 S577: read-only views must not pin the 128-slot`n               page cache for the lifetime of the mapping. */`n            int flags = (prot == PROT_READ) ? MAP_PRIVATE : MAP_SHARED;`n" `
    'read-only file views pin the page cache'

# --- makefile -----------------------------------------------------------
Copy-Item -LiteralPath (Join-Path $ws "tools\sscli-port\makefile.bsd45") `
    -Destination (Join-Path $Out "unix\makefile.bsd45") -Force

$srccount = (Get-ChildItem -LiteralPath (Join-Path $Out "unix") -Recurse -Filter *.c |
    Where-Object { $_.DirectoryName -notmatch '\\examples\\|\\dlcompat\\|\\ppc\\' }).Count
Write-Host ("port tree ready: {0} (C sources in scope: {1})" -f $Out, $srccount)
exit 0