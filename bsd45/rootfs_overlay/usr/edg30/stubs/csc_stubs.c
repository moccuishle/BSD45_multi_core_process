/*
 * csc_stubs.c - small host-side gap fillers for the SSCLI C# compiler
 * (csharp/ -> /mnt/tmp/csc_wks) built on BSD45.
 *
 * Compiled by the guest gcc 2.3.3 as plain C (no headers) and linked ahead
 * of /tmp/cee_partial.o, so these definitions win over the old extra_stubs.o
 * copy inside the wave-2 partial link.
 */
#include <stdio.h>
#include <stdarg.h>
typedef unsigned long long u64;

/* ---- GetRealProcAddress (csc/sccomp/import.cpp InitFusionAPIs) ----
 * The real one lives in palrt/sscoree/sscoree_exports.cpp (sscoree.dll shim),
 * which is not part of the link.  The two entry points csc asks for are
 * implemented in-process by the wave-2 fusion objects that are already in
 * cee_partial.o (fusion/binder/naming.cpp, fusion/binder/fxretarget.cpp), so
 * hand out their addresses directly; anything else fails with E_FAIL.
 */
extern int CreateAssemblyNameObject(void);
extern int CompareAssemblyIdentity(void);

static int
csc_streq(const char *a, const char *b)
{
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *a == *b;
}

long
GetRealProcAddress(const char *name, void **ppv)
{
    if (ppv == 0)
        return 0x80004003L;             /* E_POINTER */
    *ppv = 0;
    if (name == 0)
        return 0x80004005L;             /* E_FAIL */
    if (csc_streq(name, "CreateAssemblyNameObject")) {
        *ppv = (void *)CreateAssemblyNameObject;
        return 0;
    }
    if (csc_streq(name, "CompareAssemblyIdentity")) {
        *ppv = (void *)CompareAssemblyIdentity;
        return 0;
    }
    return 0x80004005L;                 /* E_FAIL */
}

/* ---- realpath ----
 * extra_stubs.c ships a placeholder that returns NULL, which makes PAL's
 * INIT_FindEXEPath() fail and PAL_Initialize() abort with -1.  Absolute
 * paths on BSD45 are simple (no symlinks), so canonicalise lexically:
 * resolve "." and ".." components and return the absolute path.
 */
extern char *getcwd(char *buf, int size);
extern void *malloc(unsigned int n);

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
                o--;                    /* drop the slash too */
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

/* ---- PAL_RegisterLibraryW ----
 * csc's main registers "rotor_palrt" and "sscoree" by name and gives up if
 * either fails.  Both are statically linked into this binary on BSD45, so
 * hand out a non-NULL placeholder for those two names (and only those).
 */
static int
csc_weq(const unsigned short *s, const char *a)
{
    while (*a) {
        if (*s != (unsigned short)(unsigned char)*a)
            return 0;
        s++;
        a++;
    }
    return *s == 0;
}

/* palrt's DllMain does TlsAlloc(g_itlsAppData), InitNumInfo(TRUE) and
 * PAL_Initialize(NULL, NULL); normally PAL runs it when "rotor_palrt" is
 * loaded, but palrt is statically linked here, the real
 * PAL_RegisterLibraryW is stubbed out, and the guest ld keeps the last
 * DllMain definition (sccomp's, not palrt's).  Do palrt's init here.
 * PAL's first init refuses NULL argv, so initialize with a real argv.
 * Without g_itlsAppData every GetNumInfo/GetAppData call (e.g.
 * VarR8FromStr for non-zero float literals) fails with E_OUTOFMEMORY. */
extern unsigned int g_itlsAppData;
extern unsigned int TlsAlloc(void);
/* EDG C++ mangled name of void InitNumInfo(BOOL) in palrt/src/convert.cpp */
extern void InitNumInfo__Fi(int fInit);
extern int PAL_Initialize(int argc, char **argv);

void *
PAL_RegisterLibraryW(const unsigned short *name)
{
    static int palrt_inited = 0;

    if (name != 0 && csc_weq(name, "rotor_palrt")) {
        if (!palrt_inited) {
            static char argv0[] = "/mnt/tmp/csc_wks";
            static char *argv[2];
            argv[0] = argv0;
            argv[1] = 0;
            palrt_inited = 1;
            PAL_Initialize(1, argv);
            if (g_itlsAppData == 0xffffffffu) {
                g_itlsAppData = TlsAlloc();
                InitNumInfo__Fi(1);
            }
        }
        return (void *)1;
    }
    if (name != 0 && csc_weq(name, "sscoree"))
        return (void *)1;
    return (void *)0;
}

/* ---- isxdigit (missing from the BSD45 guest libc) ---- */
#undef isxdigit
int
isxdigit(int c)
{
    return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') ||
           (c >= 'A' && c <= 'F');
}

/* ---- __fixunsdfdi: double -> unsigned long long (gcc 2.3.3 libgcc gap) ----
 * Done on the IEEE-754 bit pattern so no floating-point cast (which would
 * call __fixunsdfdi again) is needed.  Truncates toward zero; negative,
 * NaN and Inf yield 0; values >= 2^64 saturate to ~0.  i386 is little-endian
 * so w[0] is the low word of the double.
 */
u64
__fixunsdfdi(double a)
{
    union {
        double d;
        unsigned int w[2];
    } u;
    unsigned int hi, lo, exp, mant_hi, mant_lo;
    int e, sh;
    u64 m;

    u.d = a;
    hi = u.w[1];
    lo = u.w[0];
    if (hi & 0x80000000u)
        return 0;                       /* negative */
    exp = (hi >> 20) & 0x7ffu;
    if (exp == 0x7ffu)
        return 0;                       /* Inf / NaN */
    if (exp < 1023u)
        return 0;                       /* |a| < 1.0 */
    e = (int)exp - 1023;
    if (e > 63)
        return ~(u64)0;
    mant_hi = (hi & 0xfffffu) | 0x100000u;
    mant_lo = lo;
    m = ((u64)mant_hi << 32) | (u64)mant_lo;   /* 53-bit significand */
    if (e >= 52) {
        sh = e - 52;
        /* sh <= 11 here (e <= 63) */
        return m << sh;
    }
    sh = 52 - e;
    return m >> sh;
}

/* ---- __fixunssfdi: float -> unsigned long long (gcc 2.3.3 libgcc gap) ----
 * Needed once the FJIT objects are linked into csc_wks (fjit.o calls it).
 */
u64
__fixunssfdi(float a)
{
    union {
        float f;
        unsigned int w;
    } u;
    unsigned int frac;
    int e;
    u64 m;

    u.f = a;
    if (u.w & 0x80000000u)
        return 0;                       /* negative */
    if ((u.w & 0x7fffffffu) == 0)
        return 0;
    e = (int)((u.w >> 23) & 0xffu) - 127;
    if (e < 0)
        return 0;                       /* |a| < 1.0 */
    if (e > 63)
        return ~(u64)0;                 /* saturate */
    frac = u.w & 0x7fffffu;
    m = (u64)frac | 0x800000ULL;
    if (e >= 23)
        m <<= (e - 23);
    else
        m >>= (23 - e);
    return m;
}

/* ---- _lfind (Win32 CRT linear search, used by alink assembly.cpp) ---- */
void *
_lfind(const void *key, const void *base, unsigned int *num,
       unsigned int width, int (*compare)(const void *, const void *))
{
    unsigned int i;
    const char *p = (const char *)base;

    if (num == 0)
        return 0;
    for (i = 0; i < *num; i++, p += width)
        if (compare(key, p) == 0)
            return (void *)p;
    return 0;
}

/* ---- getcwd (BSD45 libc stub rejects buf==NULL) ----
 * PAL's GetCurrentDirectoryA/W and directory.c call getcwd(NULL, MAX_PATH+1)
 * expecting an allocated path.  Our root is always "/".
 */
char *
getcwd(char *buf, int size)
{
    if (buf == 0) {
        int n = size > 1 ? size : 512;
        buf = (char *)malloc((unsigned)n);
        if (buf == 0)
            return 0;
    }
    if (size < 2)
        return 0;
    buf[0] = '/';
    buf[1] = 0;
    return buf;
}

/* ---- PAL_CoCreateInstance ----
 * palrt's cocreate.cpp LoadLibraryW("mscorwks.dll") from the PAL directory;
 * on BSD45 mscorwks and the metadata dispenser are statically linked into
 * csc_wks, so route straight to the in-process MetaDataGetDispenser.
 */
extern long MetaDataGetDispenser(const void *rclsid, const void *riid, void **ppv);

long
PAL_CoCreateInstance(const void *rclsid, const void *riid, void **ppv)
{
    return MetaDataGetDispenser(rclsid, riid, ppv);
}

/* ---- vsnprintf ----
 * PAL's printf.c rewrites %I64d to %lld and hands it to the host vsnprintf.
 * The BSD45 libc vfprintf is 4.4BSD-based and has no C99 "ll" modifier: it
 * only understands the BSD "q" (quad_t) modifier, so %lld printed garbage
 * (e.g. 0x4000000000000000 became 0) and csc's switch-label naming
 * (getSwitchLabelName uses L"case %I64d:") produced duplicate case labels
 * for switch on UInt64 (BCL datetime.cs Kind).  Translate ll -> q (and hh ->
 * h, I64 -> q) before calling vfprintf, same fake-FILE trick as libc's
 * vsnprintf.c.
 */
extern void free(void *p);

static int
csc_fixfmt(const char *fmt, char *out, int cap)
{
    int i = 0, o = 0;

    while (fmt[i] && o < cap - 12) {
        if (fmt[i] != '%') {
            out[o++] = fmt[i++];
            continue;
        }
        out[o++] = '%';
        i++;
        if (fmt[i] == '%') {
            out[o++] = '%';
            i++;
            continue;
        }
        while (fmt[i] == '-' || fmt[i] == '+' || fmt[i] == ' ' ||
               fmt[i] == '#' || fmt[i] == '0')
            out[o++] = fmt[i++];
        while (fmt[i] >= '0' && fmt[i] <= '9')
            out[o++] = fmt[i++];
        if (fmt[i] == '*')
            out[o++] = fmt[i++];
        if (fmt[i] == '.') {
            out[o++] = fmt[i++];
            while (fmt[i] >= '0' && fmt[i] <= '9')
                out[o++] = fmt[i++];
            if (fmt[i] == '*')
                out[o++] = fmt[i++];
        }
        for (;;) {
            if (fmt[i] == 'I' && fmt[i + 1] == '6' && fmt[i + 2] == '4') {
                out[o++] = 'q';
                i += 3;
            } else if (fmt[i] == 'l' && fmt[i + 1] == 'l') {
                out[o++] = 'q';
                i += 2;
            } else if (fmt[i] == 'h' && fmt[i + 1] == 'h') {
                out[o++] = 'h';
                i += 2;
            } else if (fmt[i] == 'j') {
                out[o++] = 'q';
                i++;
            } else if (fmt[i] == 'z' || fmt[i] == 't') {
                out[o++] = 'l';
                i++;
            } else if (fmt[i] == 'l' || fmt[i] == 'h' || fmt[i] == 'q' ||
                       fmt[i] == 'L') {
                out[o++] = fmt[i++];
            } else {
                break;
            }
        }
        if (fmt[i])
            out[o++] = fmt[i++];
    }
    out[o] = 0;
    return o;
}

int
vsnprintf(char *str, size_t n, const char *fmt, va_list ap)
{
    FILE f;
    char *buf;
    int len, ret;

    if (fmt == 0)
        return -1;
    len = 0;
    while (fmt[len])
        len++;
    buf = (char *)malloc((unsigned)(len * 2 + 16));
    if (buf == 0)
        return -1;
    csc_fixfmt(fmt, buf, len * 2 + 16);
    f._lock = f._lockown = f._lockdepth = 0;
    if ((int)n < 1) {
        free(buf);
        return -1;
    }
    f._flags = __SWR | __SSTR;
    f._bf._base = f._p = (unsigned char *)str;
    f._bf._size = f._w = n - 1;
    ret = vfprintf(&f, buf, ap);
    *f._p = 0;
    free(buf);
    return ret;
}

/* ---- host_static_pal_lookup (run_host.c) ----
 * cee_partial.o (linked into csc_partial.o) now references the P/Invoke
 * host shim host_static_pal_lookup() that lives in run_host.c; csc_wks is
 * linked without run_host.o (it has its own main), so provide a stub here.
 * The C# compiler does not perform P/Invoke lookups while compiling
 * hello.cs, so returning NULL is enough to satisfy the link.
 */
void *
host_static_pal_lookup(const char *name)
{
    (void)name;
    return (void *)0;
}
