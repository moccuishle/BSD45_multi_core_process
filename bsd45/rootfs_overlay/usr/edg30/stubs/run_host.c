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
static void clean_path(const char *path, int depth)
{
    DIR *dp;
    struct dirent *de;
    char child[512];
    int i, n;

    dp = opendir(path);
    if (!dp) {
        unlink(path);
        return;
    }
    if (depth < 6) {
        while ((de = readdir(dp)) != 0) {
            if (de->d_name[0] == '.' &&
                (de->d_name[1] == 0 || (de->d_name[1] == '.' && de->d_name[2] == 0)))
                continue;
            n = 0;
            while (path[n] && n < 500) {
                child[n] = path[n];
                n++;
            }
            child[n++] = '/';
            for (i = 0; de->d_name[i] && n < 510; i++)
                child[n++] = de->d_name[i];
            child[n] = 0;
            clean_path(child, depth + 1);
        }
    }
    closedir(dp);
    rmdir(path);
}

static void clean_dir(const char *d)
{
    clean_path(d, 0);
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
extern void free(void *p);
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


/* BSD45: 单体运行时没有动态库；BCL 的 P/Invoke（如 Console 的
 * GetStdHandle/WriteFile）会 LoadLibrary("librotor_pal.so")。这里提供
 * 自己的 dlopen/dlsym：对一个占位的可执行文件 librotor_pal.so 返回
 * 非空句柄，再按符号表直接解析到已静态链接进 runtime_wks 的 PAL 函数。 */
extern void *GetStdHandle(unsigned int nStdHandle);
extern int WriteFile(void *h, const void *buf, unsigned int n,
                     unsigned int *written, void *ov);
extern int ReadFile(void *h, void *buf, unsigned int n,
                    unsigned int *read, void *ov);
extern unsigned int GetConsoleOutputCP(void);
extern unsigned int GetConsoleCP(void);
extern unsigned int GetFileType(void *h);
extern int SetConsoleCtrlHandler(void *handler, int add);
extern int CloseHandle();
extern int FlushFileBuffers();
extern unsigned int GetFileSize();
extern int SetFilePointer();
extern void *CreateFileW();
extern void *CreateFileA();
extern unsigned int GetACP();
extern int MultiByteToWideChar();
extern int WideCharToMultiByte();
extern unsigned int GetLastError();
extern void SetLastError();
extern void *CreateFileMappingW();
extern void *CreateFileMappingA();
extern void *MapViewOfFile();
extern int UnmapViewOfFile();

static int host_streq(const char *a, const char *b)
{
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *a == *b;
}

static int host_endswith(const char *s, const char *suffix)
{
    int n = 0, m = 0;
    while (s[n])
        n++;
    while (suffix[m])
        m++;
    if (m > n)
        return 0;
    return host_streq(s + n - m, suffix);
}

struct host_sym {
    const char *name;
    void *addr;
};

static const struct host_sym host_syms[] = {
    { "GetStdHandle", (void *)GetStdHandle },
    { "WriteFile", (void *)WriteFile },
    { "ReadFile", (void *)ReadFile },
    { "GetConsoleOutputCP", (void *)GetConsoleOutputCP },
    { "GetConsoleCP", (void *)GetConsoleCP },
    { "GetFileType", (void *)GetFileType },
    { "SetConsoleCtrlHandler", (void *)SetConsoleCtrlHandler },
    { "CloseHandle", (void *)CloseHandle },
    { "FlushFileBuffers", (void *)FlushFileBuffers },
    { "GetFileSize", (void *)GetFileSize },
    { "SetFilePointer", (void *)SetFilePointer },
    { "CreateFileW", (void *)CreateFileW },
    { "CreateFileA", (void *)CreateFileA },
    { "GetACP", (void *)GetACP },
    { "MultiByteToWideChar", (void *)MultiByteToWideChar },
    { "WideCharToMultiByte", (void *)WideCharToMultiByte },
    { "GetLastError", (void *)GetLastError },
    { "SetLastError", (void *)SetLastError },
    { "CreateFileMappingW", (void *)CreateFileMappingW },
    { "CreateFileMappingA", (void *)CreateFileMappingA },
    { "MapViewOfFile", (void *)MapViewOfFile },
    { "UnmapViewOfFile", (void *)UnmapViewOfFile },
    { 0, 0 }
};

static char *dl_last_error = "dynamic loading is not supported on BSD45";

void *dlopen(const char *file, int mode)
{
    /* S585: every native library on BSD45 is statically linked into
     * runtime_wks, so any requested name (libc.so.6, custom P/Invoke
     * names, ...) is served by the same ELF .symtab fallback in dlsym().
     * Return a placeholder handle and let dlsym decide whether the symbol
     * exists. */
    (void)mode;
    (void)file;
    return (void *)1;
}

int dlclose(void *handle)
{
    (void)handle;
    return 0;
}

char *dlerror(void)
{
    return dl_last_error;
}

/* 通用回退：直接读取当前 runtime_wks ELF 的 .symtab，按名字解析任意已
 * 静态链接的 PAL 符号，避免每缺一个 P/Invoke 符号就改表重编。 */
struct host_elf32_ehdr {
    unsigned char e_ident[16];
    unsigned short e_type, e_machine;
    unsigned int e_version, e_entry, e_phoff, e_shoff, e_flags;
    unsigned short e_ehsize, e_phentsize, e_phnum;
    unsigned short e_shentsize, e_shnum, e_shstrndx;
};
struct host_elf32_shdr {
    unsigned int sh_name, sh_type, sh_flags, sh_addr, sh_offset;
    unsigned int sh_size, sh_link, sh_info, sh_align, sh_entsize;
};
struct host_elf32_sym {
    unsigned int st_name, st_value, st_size;
    unsigned char st_info, st_other;
    unsigned short st_shndx;
};

static struct host_sym *host_elf_syms = 0;
static int host_elf_sym_count = 0;
static int host_elf_tried = 0;

static int host_read_exact(int fd, void *buf, int n)
{
    char *p = (char *)buf;
    while (n > 0) {
        int r = read(fd, p, n);
        if (r <= 0)
            return 0;
        p += r;
        n -= r;
    }
    return 1;
}

static void host_elf_load_syms(void)
{
    int fd, i, count, nsh, sym_count;
    struct host_elf32_ehdr eh;
    struct host_elf32_shdr *sh;
    struct host_elf32_shdr *symsh = 0, *strsh = 0;
    struct host_elf32_sym *raw;
    char *strbuf;
    int str_size;

    host_elf_tried = 1;
    fd = open("/mnt/tmp/runtime_wks", 0);
    if (fd < 0)
        return;
    if (!host_read_exact(fd, &eh, sizeof(eh)) || eh.e_ident[0] != 0x7f ||
        eh.e_ident[4] != 1 || eh.e_shoff == 0 || eh.e_shnum == 0 ||
        eh.e_shentsize < sizeof(struct host_elf32_shdr)) {
        close(fd);
        return;
    }
    nsh = (int)eh.e_shnum;
    sh = (struct host_elf32_shdr *)malloc((unsigned)(nsh * sizeof(*sh)));
    if (sh == 0) {
        close(fd);
        return;
    }
    if (lseek(fd, (long)eh.e_shoff, 0) < 0 ||
        !host_read_exact(fd, sh, nsh * (int)sizeof(*sh))) {
        free(sh);
        close(fd);
        return;
    }
    for (i = 0; i < nsh; i++) {
        if (sh[i].sh_type == 2) { /* SHT_SYMTAB */
            symsh = &sh[i];
            if (sh[i].sh_link < (unsigned int)nsh)
                strsh = &sh[sh[i].sh_link];
            break;
        }
    }
    if (symsh == 0 || strsh == 0 || symsh->sh_entsize < sizeof(struct host_elf32_sym) ||
        strsh->sh_size == 0) {
        free(sh);
        close(fd);
        return;
    }
    str_size = (int)strsh->sh_size;
    strbuf = (char *)malloc((unsigned)str_size);
    sym_count = (int)(symsh->sh_size / symsh->sh_entsize);
    raw = (struct host_elf32_sym *)malloc((unsigned)(sym_count * sizeof(*raw)));
    host_elf_syms = (struct host_sym *)malloc((unsigned)((sym_count + 1) * sizeof(*host_elf_syms)));
    if (strbuf == 0 || raw == 0 || host_elf_syms == 0) {
        free(sh);
        if (strbuf) free(strbuf);
        if (raw) free(raw);
        if (host_elf_syms) { free(host_elf_syms); host_elf_syms = 0; }
        close(fd);
        return;
    }
    if (lseek(fd, (long)strsh->sh_offset, 0) < 0 ||
        !host_read_exact(fd, strbuf, str_size) ||
        lseek(fd, (long)symsh->sh_offset, 0) < 0 ||
        !host_read_exact(fd, raw, sym_count * (int)sizeof(*raw))) {
        free(sh); free(strbuf); free(raw); free(host_elf_syms);
        host_elf_syms = 0;
        close(fd);
        return;
    }
    count = 0;
    for (i = 0; i < sym_count; i++) {
        if (raw[i].st_value == 0 || raw[i].st_name == 0 ||
            raw[i].st_name >= (unsigned int)str_size)
            continue;
        host_elf_syms[count].name = strbuf + raw[i].st_name;
        host_elf_syms[count].addr = (void *)raw[i].st_value;
        count++;
    }
    host_elf_syms[count].name = 0;
    host_elf_syms[count].addr = 0;
    host_elf_sym_count = count;
    free(sh);
    free(raw);
    close(fd);
}

void *host_static_pal_lookup(const char *name)
{
    const struct host_sym *p;
    char alt[200];
    int i;

    if (name == 0)
        return 0;
    for (i = 0; i < 3; i++) {
        const char *q = name;
        if (i == 1) {
            int n = 0;
            while (name[n] && n < 190) { alt[n] = name[n]; n++; }
            alt[n++] = 'W'; alt[n] = 0; q = alt;
        } else if (i == 2) {
            int n = 0;
            while (name[n] && n < 190) { alt[n] = name[n]; n++; }
            alt[n++] = 'A'; alt[n] = 0; q = alt;
        }
        for (p = host_syms; p->name != 0; p++) {
            if (host_streq(q, p->name))
                return p->addr;
        }
        if (!host_elf_tried)
            host_elf_load_syms();
        for (p = host_elf_syms; p != 0 && p->name != 0; p++) {
            if (p->name[0] == '_' && host_streq(p->name + 1, q))
                return p->addr;
            if (host_streq(p->name, q))
                return p->addr;
        }
    }
    return 0;
}

void *dlsym(void *handle, const char *name)
{
    (void)handle;
    return host_static_pal_lookup(name);
}

/* S585: guest gettimeofday() only has whole-second RTC resolution, which
 * breaks PAL GetTickCount() users such as PollBlockingPipe short timeouts.
 * Use the 100 Hz kernel tick counter (syscall 430) for a 10ms ms clock. */
extern int __syscall0(int n);
extern int __syscall2(int n, int a, int b);
extern void *memcpy(void *dst, const void *src, unsigned int n);

unsigned int GetTickCount(void)
{
    return (unsigned int)__syscall0(430) * 10u;
}

struct s585_timeval { int tv_sec; int tv_usec; };

/* S585: the kernel RTC only supplies whole seconds (tv_usec=0), so
 * DateTime.UtcNow/GetSystemTimeAsFileTime had 1s granularity.  Anchor the
 * epoch second once and advance from the 100 Hz tick counter (syscall 430),
 * giving a monotonic 10ms wall clock.  Override the PAL export (run_host.o
 * is linked after librotor_pal.a; a libc gettimeofday override would lose
 * because gcc appends libc.a after user objects). */
void GetSystemTimeAsFileTime(unsigned int *ft)
{
    static int inited;
    static int base_sec;
    static unsigned int base_tick;
    struct s585_timeval rt;
    unsigned int dt, sec, usec;
    unsigned long long t;

    if (!inited) {
        rt.tv_sec = 0;
        rt.tv_usec = 0;
        __syscall2(116, (int)&rt, 0);
        base_sec = rt.tv_sec;
        base_tick = (unsigned int)__syscall0(430);
        inited = 1;
    }
    dt = (unsigned int)__syscall0(430) - base_tick;
    sec = (unsigned int)base_sec + dt / 100u;
    usec = (dt % 100u) * 10000u;
    t = ((unsigned long long)sec + 11644473600ULL) * 10000000ULL
        + (unsigned long long)usec * 10ULL;
    ft[0] = (unsigned int)t;
    ft[1] = (unsigned int)(t >> 32);
}

/* S585: palrt/sscoree interop helpers used by Marshal Read/Write APIs. */
int ND_RU1(void *psrc, int ofs)
{
    return (int)*(unsigned char *)((char *)psrc + ofs);
}
int ND_RI2(void *psrc, int ofs)
{
    return (int)*(short *)((char *)psrc + ofs);
}
int ND_RI4(void *psrc, int ofs)
{
    return *(int *)((char *)psrc + ofs);
}
long long ND_RI8(void *psrc, int ofs)
{
    return *(long long *)((char *)psrc + ofs);
}
void ND_WU1(void *psrc, int ofs, int val)
{
    *(unsigned char *)((char *)psrc + ofs) = (unsigned char)val;
}
void ND_WI2(void *psrc, int ofs, int val)
{
    *(short *)((char *)psrc + ofs) = (short)val;
}
void ND_WI4(void *psrc, int ofs, int val)
{
    *(int *)((char *)psrc + ofs) = val;
}
void ND_WI8(void *psrc, int ofs, long long val)
{
    *(long long *)((char *)psrc + ofs) = val;
}
void ND_CopyObjSrc(void *src, int ofs, void *dst, int cb)
{
    memcpy(dst, (char *)src + ofs, (unsigned)cb);
}
void ND_CopyObjDst(void *src, void *dst, int ofs, int cb)
{
    memcpy((char *)dst + ofs, src, (unsigned)cb);
}

extern int chmod(const char *path, int mode);

int main(int argc, char **argv)
{
    static WCHAR wimage[512];
    static WCHAR wcmd[2048];
    int i, n, dummyfd;
    unsigned char *s;

    dummyfd = open("/mnt/tmp/librotor_pal.so", 0x0601, 0755);
    if (dummyfd >= 0)
        close(dummyfd);
    chmod("/mnt/tmp/librotor_pal.so", 0755);
    dummyfd = open("/mnt/tmp/librotor_palrt.so", 0x0601, 0755);
    if (dummyfd >= 0)
        close(dummyfd);
    chmod("/mnt/tmp/librotor_palrt.so", 0755);
    dummyfd = open("/mnt/tmp/libsscoree.so", 0x0601, 0755);
    if (dummyfd >= 0)
        close(dummyfd);
    chmod("/mnt/tmp/libsscoree.so", 0755);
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
