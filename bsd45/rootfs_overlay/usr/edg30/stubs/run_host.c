/*
 * run_host.c - minimal managed assembly launcher for BSD45 (S577).
 *
 * Compiled by the guest gcc 2.3.3 as plain C (no headers, like extra_stubs.c)
 * and linked AFTER cee_partial.o so its main wins over extra_stubs.o's stub
 * (the guest ld keeps the last definition in file order).
 *
 * Mirrors clr/src/tools/clix/clix.cpp:
 *   PAL_Initialize -> _CorExeMain2(NULL, 0, imageName, NULL, cmdLine)
 * where cmdLine holds the module name plus arguments (argv[0] for the EE).
 */

#include <sys/types.h>
#include <dirent.h>
#include <unistd.h>

typedef unsigned short WCHAR;

/* Remove stale PAL per-user/config dirs (hidden files inside a hidden dir
 * are skipped by the guest rm -rf, leaving SHM segment files that make
 * PAL_Initialize fail with -1 after an earlier SIGSEGV). */
static void clean_dir(const char *d)
{
    DIR *dp;
    struct dirent *de;
    char path[512];
    int i, n;

    dp = opendir(d);
    if (!dp)
        return;
    while ((de = readdir(dp)) != 0) {
        if (de->d_name[0] == '.' &&
            (de->d_name[1] == 0 || (de->d_name[1] == '.' && de->d_name[2] == 0)))
            continue;
        n = 0;
        while (d[n] && n < 500) {
            path[n] = d[n];
            n++;
        }
        path[n++] = '/';
        for (i = 0; de->d_name[i] && n < 510; i++)
            path[n++] = de->d_name[i];
        path[n] = 0;
        unlink(path);
    }
    closedir(dp);
    rmdir(d);
}

extern int PAL_Initialize(int argc, char **argv);
extern void PAL_Terminate(void);
extern int _CorExeMain2(void *pUnmappedPE, unsigned int cUnmappedPE,
                        WCHAR *pImageNameIn, WCHAR *pLoadersFileName,
                        WCHAR *pCmdLine);
/* S577: mscoree's DllMain normally calls EEDllMain(DLL_PROCESS_ATTACH),
 * which caches GetSystemInfo(&g_SystemInfo) and sets up interlocked ops.
 * Without it g_SystemInfo.dwPageSize is 0: SegmentInitialize computes
 * dwCommit = 0, the handle-table commit becomes a no-op and the first write
 * to the reserved PROT_NONE segment dies with SIGSEGV. */
/* EDG/MSVC C++ mangled name of EEDllMain(HINSTANCE,DWORD,LPVOID) in a.out: */
extern int EEDllMain__FPvUiT1(void *hInst, unsigned int dwReason, void *lpReserved);
extern int write(int fd, const void *buf, unsigned int n);
extern void *malloc(unsigned int n);
/* S577: utilcode's GetExecutionEngine() cannot LoadLibrary("mscoree.dll")
 * in this single static binary, so it falls back to UtilExecutionEngine whose
 * ClrGetProcessExecutableHeap() returns NULL and ClrHeapAlloc() then calls
 * HeapAlloc(NULL,...) -> NULL.  Debugger::LazyInit's first 0x70-byte
 * allocation failed and threw OOM.  Bind the statically linked
 * CExecutionEngine instance (IEE) before EEDllMain/_CorExeMain2 so
 * GetEEMemoryManager() caches the real CLR memory manager instead. */
extern void *IEE(void);
extern void *g_pExecutionEngine;

/* ---- realpath ----
 * extra_stubs.c inside cee_partial.o ships a placeholder returning NULL,
 * which makes PAL's INIT_FindEXEPath() fail and PAL_Initialize() return -1.
 * csc_stubs.c carries the working version for csc; duplicate it here (this
 * object is linked after cee_partial.o so this definition wins).
 */
char *
realpath(const char *path, char *resolved)
{
    char full[600];
    char out[600];
    const char *p;
    int n, o, start, k;

    if (path == 0)
        return 0;
    if (path[0] == '/') {
        n = 0;
        while (path[n] && n < (int)sizeof(full) - 1) {
            full[n] = path[n];
            n++;
        }
        full[n] = 0;
    } else {
        char cwd[400];
        int i;

        if (getcwd(cwd, sizeof(cwd)) == 0)
            return 0;
        i = 0;
        while (cwd[i] && i < 350) {
            full[i] = cwd[i];
            i++;
        }
        full[i++] = '/';
        n = 0;
        while (path[n] && i + n < (int)sizeof(full) - 1) {
            full[i + n] = path[n];
            n++;
        }
        n += i;
        full[n] = 0;
    }

    o = 0;
    p = full;
    while (*p) {
        while (*p == '/')
            p++;
        if (!*p)
            break;
        start = (int)(p - full);
        while (*p && *p != '/')
            p++;
        k = (int)(p - full) - start;
        if (k == 1 && full[start] == '.') {
            continue;
        }
        if (k == 2 && full[start] == '.' && full[start + 1] == '.') {
            while (o > 0 && out[o - 1] != '/')
                o--;
            if (o > 0)
                o--;
            continue;
        }
        if (o + k + 2 >= (int)sizeof(out))
            return 0;
        out[o++] = '/';
        for (k = 0; k < (int)(p - full) - start; k++)
            out[o++] = full[start + k];
    }
    if (o == 0)
        out[o++] = '/';
    out[o] = 0;
    if (resolved == 0) {
        resolved = (char *)malloc((unsigned)(o + 1));
        if (resolved == 0)
            return 0;
    }
    {
        int i;
        for (i = 0; i <= o; i++)
            resolved[i] = out[i];
    }
    return resolved;
}

#define LOG(s) write(2, s, sizeof(s) - 1)

/* ---- libgcc soft helper symbols needed by FJIT ----
 * Guest gcc 2.3.3 emits calls to __fixunssfdi/__fixunsdfdi for float/double
 * -> unsigned long long conversions (fjit.cpp), but the guest link has no
 * libgcc.  Decode IEEE-754 bits directly so these do not recurse into the
 * same helpers.
 */
typedef unsigned long long host_u64;
typedef unsigned int host_u32;
host_u64 __fixunssfdi(float a)
{
    union { float f; host_u32 u; } x;
    host_u32 frac;
    host_u64 m;
    int exp;

    x.f = a;
    if (x.u >> 31)
        return 0;
    exp = (int)((x.u >> 23) & 0xff) - 127;
    frac = x.u & 0x7fffff;
    if (exp < 0 || ((x.u & 0x7fffffff) == 0))
        return 0;
    if (exp > 63)
        return ~(host_u64)0;
    m = (host_u64)frac | 0x800000ULL;
    if (exp >= 23)
        m <<= (exp - 23);
    else
        m >>= (23 - exp);
    return m;
}
host_u64 __fixunsdfdi(double a)
{
    union { double d; host_u64 u; } x;
    host_u64 frac, m;
    int exp;

    x.d = a;
    if (x.u >> 63)
        return 0;
    exp = (int)((x.u >> 52) & 0x7ff) - 1023;
    frac = x.u & 0xfffffffffffffULL;
    if (exp < 0)
        return 0;
    if (exp > 63)
        return ~(host_u64)0;
    m = frac | 0x10000000000000ULL;
    if (exp >= 52)
        m <<= (exp - 52);
    else
        m >>= (52 - exp);
    return m;
}

extern void rt_run_static_ctors(void);

/* Diagnostic override of PAL MessageBoxW: log caller and strings instead of
 * printing the PAL dialog line, then return IDOK. */
static void log_hex(unsigned int v)
{
    static const char hexd[] = "0123456789abcdef";
    char b[10];
    int i;
    b[0] = '0';
    b[1] = 'x';
    for (i = 0; i < 8; i++)
        b[2 + i] = hexd[(v >> (28 - 4 * i)) & 0xf];
    write(2, b, 10);
}

static void log_wstr(const WCHAR *w)
{
    char b[256];
    int n = 0;

    if (w == 0) {
        write(2, "(null)", 6);
        return;
    }
    while (*w && n < 250) {
        if (*w >= 32 && *w < 127)
            b[n++] = (char)*w;
        else
            b[n++] = '?';
        w++;
    }
    write(2, b, n);
}

void VMDumpCOMErrors(int hr) __asm__("_VMDumpCOMErrors__Fi");
void VMDumpCOMErrors(int hr)
{
    write(2, "VMDumpCOMErrors hr=", 19);
    log_hex((unsigned int)hr);
    write(2, "\n", 1);
}

int MessageBoxW(void *hwnd, const WCHAR *text, const WCHAR *caption,
                unsigned int type)
{
    unsigned int *fp;
    unsigned int ra;

    asm("movl %%ebp,%0" : "=r"(fp));
    ra = fp[1];
    (void)hwnd;
    (void)type;
    write(2, "MBW ra=", 7);
    log_hex(ra);
    write(2, " cap=[", 6);
    log_wstr(caption);
    write(2, "] text=[", 8);
    log_wstr(text);
    write(2, "]\n", 2);
    {
        int i;
        unsigned int *f = fp;
        for (i = 0; i < 12; i++) {
            unsigned int next, ret;
            next = f[0];
            if (next < (unsigned int)f || next > 0xf0000000u)
                break;
            ret = ((unsigned int *)next)[1];
            if (ret < 0x08000000u || ret > 0x09000000u)
                break;
            write(2, "BT ", 3);
            log_hex(ret);
            write(2, "\n", 1);
            f = (unsigned int *)next;
        }
    }
    return 1;
}


int main(int argc, char **argv)
{
    static WCHAR wimage[512];
    static WCHAR wcmd[2048];
    int i, n;
    unsigned char *s;

    LOG("HOST: enter\n");
    /* S577: EDG static initializers of cee_partial.o (MIPList etc.); the
     * guest link has no munch step, so nothing else runs them. */
    rt_run_static_ctors();
    if (argc < 2 || argv[1] == 0)
        return 1;

    n = 0;
    s = (unsigned char *)argv[1];
    while (*s && n < 511)
        wimage[n++] = (WCHAR)*s++;
    wimage[n] = 0;

    n = 0;
    for (i = 1; i < argc; i++) {
        if (i > 1) {
            if (n < 2047)
                wcmd[n++] = (WCHAR)' ';
        }
        s = (unsigned char *)argv[i];
        while (*s && n < 2047)
            wcmd[n++] = (WCHAR)*s++;
    }
    wcmd[n] = 0;

    clean_dir("/mnt/tmp/.rotor-pal-0--1--1");
    clean_dir("/mnt/tmp/.rotor-0--1--1");
    i = PAL_Initialize(argc, argv);
    if (i) {
        char b[48];
        int v = i, k = 0, x;
        const char *p = "HOST: PAL_Initialize failed rc=";
        while (*p)
            b[k++] = *p++;
        if (v < 0) {
            b[k++] = '-';
            v = -v;
        }
        x = k;
        do { b[k++] = (char)('0' + (v % 10)); v /= 10; } while (v > 0);
        { int a = x, c = k - 1; while (a < c) { char t = b[a]; b[a] = b[c]; b[c] = t; a++; c--; } }
        b[k++] = '\n';
        write(2, b, k);
        return 1;
    }
    LOG("HOST: pal ok, EEDllMain\n");
    {
        extern void *PAL_get_stderr(int);
        extern int PAL_fprintf(void *, const char *, ...);
        PAL_fprintf(PAL_get_stderr(0), "HOST: ptest %x %x %x\n",
                    0x11111111u, 0x22222222u, 0x33333333u);
    }
    /* S577: install the real CExecutionEngine before anything in utilcode
     * calls GetExecutionEngine()/GetEEMemoryManager(). */
    g_pExecutionEngine = IEE();
    LOG("HOST: bound CExecutionEngine\n");
    i = EEDllMain__FPvUiT1((void *)0, 1 /* DLL_PROCESS_ATTACH */, (void *)0);
    if (!i) {
        LOG("HOST: EEDllMain failed\n");
        return 1;
    }
    LOG("HOST: calling _CorExeMain2\n");

    i = _CorExeMain2((void *)0, 0, wimage, (WCHAR *)0, wcmd);
    LOG("HOST: _CorExeMain2 returned\n");
    PAL_Terminate();
    return i;
}
