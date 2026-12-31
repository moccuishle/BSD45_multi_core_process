/*
 * extra_stubs.c - link-gate stubs for symbols missing on BSD45.
 *
 * Compiled directly by the guest gcc 2.3.3 as C (no headers, so no // comment
 * surprises and no prototype conflicts).  Each function keeps the calling
 * convention and return width the callers expect.
 *
 * S583: the former "return 0/1" link-gate stubs for math, strtok_r,
 * localtime_r/ctime_r, putenv, realpath, srand48/mrand48, mbtowc/wctomb,
 * fgetpos/fsetpos/getw/putw are replaced by real implementations.  Stubs that
 * shadowed a real guest-libc routine (waitpid, getcontext, sched_yield,
 * pthread_cond_timedwait / pthread_attr_* / pthread_getschedparam /
 * pthread_setschedparam / pthread_suspend / pthread_continue /
 * pthread_cleanup_*) were removed so the libc versions link through.
 */

/* ---- S577: kernel syscall entry points used by select() ---- */
extern int __syscall0(int n);
extern int __syscall3(int n, int a, int b, int c);

/* ---- guest libc externs (all present in rootfs_overlay/usr/lib/libc.a) ---- */
extern char **environ;
extern void *malloc(unsigned int);
extern void free(void *);
extern unsigned int strlen(const char *);
extern char *strcpy(char *, const char *);
extern int strcmp(const char *, const char *);
extern void *memcpy(void *, const void *, unsigned int);
extern char *getcwd(char *, unsigned int);
extern void *localtime(const void *);
extern char *ctime(const void *);
extern long ftell(void *);
extern int fseek(void *, long, int);
extern int fgetc(void *);
extern int fputc(int, void *);
extern long fread(void *, unsigned long, unsigned long, void *);
extern long fwrite(const void *, unsigned long, unsigned long, void *);

extern int errno;

/*
 * S583: BSD45 has no network stack in the kernel, so socket syscalls cannot
 * be implemented here.  Return -1 and set errno = ENOSYS (78, BSD45 value)
 * instead of leaving errno stale; gethostname/inet_addr remain useful locally.
 */
#define X_ENOSYS 78

int socket(int a, int b, int c) { (void)a; (void)b; (void)c; errno = X_ENOSYS; return -1; }
int bind(int s, void *addr, int len) { (void)s; (void)addr; (void)len; errno = X_ENOSYS; return -1; }
int listen(int s, int backlog) { (void)s; (void)backlog; errno = X_ENOSYS; return -1; }
int accept(int s, void *addr, int *len) { (void)s; (void)addr; (void)len; errno = X_ENOSYS; return -1; }
int connect(int s, void *addr, int len) { (void)s; (void)addr; (void)len; errno = X_ENOSYS; return -1; }
int send(int s, void *buf, int len, int flags) { (void)s; (void)buf; (void)len; (void)flags; errno = X_ENOSYS; return -1; }
int recv(int s, void *buf, int len, int flags) { (void)s; (void)buf; (void)len; (void)flags; errno = X_ENOSYS; return -1; }
int sendto(int s, void *buf, int len, int flags, void *addr, int alen) { (void)s; (void)buf; (void)len; (void)flags; (void)addr; (void)alen; errno = X_ENOSYS; return -1; }
int recvfrom(int s, void *buf, int len, int flags, void *addr, int *alen) { (void)s; (void)buf; (void)len; (void)flags; (void)addr; (void)alen; errno = X_ENOSYS; return -1; }
int getsockopt(int s, int level, int optname, void *optval, int *optlen) { (void)s; (void)level; (void)optname; (void)optval; (void)optlen; errno = X_ENOSYS; return -1; }
int setsockopt(int s, int level, int optname, void *optval, int optlen) { (void)s; (void)level; (void)optname; (void)optval; (void)optlen; errno = X_ENOSYS; return -1; }
int shutdown(int s, int how) { (void)s; (void)how; errno = X_ENOSYS; return -1; }
int getsockname(int s, void *addr, int *len) { (void)s; (void)addr; (void)len; errno = X_ENOSYS; return -1; }
int getpeername(int s, void *addr, int *len) { (void)s; (void)addr; (void)len; errno = X_ENOSYS; return -1; }
int gethostname(char *name, int len)
{
    static const char hn[] = "bsd45";
    int i;

    if (name == 0 || len <= 0)
        return -1;
    for (i = 0; hn[i] != 0 && i + 1 < len; i++)
        name[i] = hn[i];
    name[i] = 0;
    return 0;
}
int h_errno = 0;
unsigned int inet_addr(const char *cp);
/* S585: BSD45 has no network stack, but resolving the local host and
 * numeric IPv4 addresses can still work offline (localhost -> 127.0.0.1). */
struct x_hostent {
    char *h_name;
    char **h_aliases;
    int h_addrtype;
    int h_length;
    char **h_addr_list;
};
static char x_host_name[] = "localhost";
static char x_host_addr[4] = { 127, 0, 0, 1 };
static char *x_host_aliases[1] = { 0 };
static char *x_host_addrs[2] = { x_host_addr, 0 };
static struct x_hostent x_host_ent = {
    x_host_name, x_host_aliases, 2, 4, x_host_addrs
};
void *gethostbyname(const char *name)
{
    unsigned int a;

    if (name == 0) {
        h_errno = 1;
        return (void *)0;
    }
    if (strcmp(name, "localhost") == 0) {
        h_errno = 0;
        return (void *)&x_host_ent;
    }
    a = inet_addr(name);
    if (a != 0xffffffffu) {
        *(unsigned int *)x_host_addr = a;
        h_errno = 0;
        return (void *)&x_host_ent;
    }
    h_errno = 1;
    return (void *)0;
}
void *gethostbyaddr(const char *addr, int len, int type)
{
    if (addr != 0 && len == 4 && type == 2 &&
        (unsigned char)addr[0] == 127 && (unsigned char)addr[1] == 0 &&
        (unsigned char)addr[2] == 0 && (unsigned char)addr[3] == 1) {
        h_errno = 0;
        return (void *)&x_host_ent;
    }
    h_errno = 1;
    return (void *)0;
}
unsigned int inet_addr(const char *cp)
{
    unsigned int parts[4];
    unsigned int v;
    int i, nd;
    unsigned char *bp;

    if (cp == 0)
        return 0xffffffffu;
    for (i = 0; i < 4; i++) {
        nd = 0;
        parts[i] = 0;
        while (*cp >= '0' && *cp <= '9') {
            parts[i] = parts[i] * 10u + (unsigned int)(*cp - '0');
            if (parts[i] > 255u)
                return 0xffffffffu;
            cp++;
            nd++;
        }
        if (nd == 0)
            return 0xffffffffu;
        if (i < 3) {
            if (*cp != '.')
                return 0xffffffffu;
            cp++;
        }
    }
    if (*cp != 0)
        return 0xffffffffu;
    v = 0;
    bp = (unsigned char *)&v;
    bp[0] = (unsigned char)parts[0];
    bp[1] = (unsigned char)parts[1];
    bp[2] = (unsigned char)parts[2];
    bp[3] = (unsigned char)parts[3];
    return v;
}

/*
 * S577: real select() on top of kernel syscall 470 (fd_poll) and 430
 * (getticks).  PAL's WaitForMultipleObjects/ThreadWait polls its per-thread
 * blocking pipe through fakepoll.c -> select(); returning -1 here made the
 * debugger helper thread think every wait timed out, so it entered
 * SuspendComplete -> SendSyncCompleteIPCEvent and blocked forever waiting for
 * a managed debugger that does not exist.
 */
static int
xfd_isset(void *set, int fd)
{
    unsigned char *p = (unsigned char *)set;
    if (!set)
        return 0;
    return (p[fd >> 3] & (1 << (fd & 7))) != 0;
}

static void
xfd_clr(void *set, int fd)
{
    unsigned char *p = (unsigned char *)set;
    p[fd >> 3] &= (unsigned char)~(1 << (fd & 7));
}

/* Return number of ready fds; clear non-ready bits when clear != 0. */
static int
xfd_scan(int nfds, void *r, void *w, int clear)
{
    int fd, nready = 0;

    for (fd = 0; fd < nfds; fd++) {
        int rr = xfd_isset(r, fd);
        int ww = xfd_isset(w, fd);
        int rdy = 0, q;

        if (rr) {
            q = __syscall3(470, fd, 1, 0);
            if (q < 0)
                return -1;
            if (q > 0)
                rdy = 1;
            else if (clear)
                xfd_clr(r, fd);
        }
        if (ww) {
            q = __syscall3(470, fd, 2, 0);
            if (q < 0)
                return -1;
            if (q > 0)
                rdy = 1;
            else if (clear)
                xfd_clr(w, fd);
        }
        if (rdy)
            nready++;
    }
    return nready;
}

int select(int nfds, void *r, void *w, void *e, void *tv)
{
    int nready, infinite, nbits = 0, only_fd = -1, only_rw = 0, fd;
    unsigned int timeout_ms = 0, ticks = 0, start = 0, now;

    (void)e;
    if (nfds < 0)
        return -1;
    if (nfds > 16384)
        nfds = 16384;
    if (tv == 0)
        infinite = 1;
    else {
        unsigned int sec = ((unsigned int *)tv)[0];
        unsigned int usec = ((unsigned int *)tv)[1];
        timeout_ms = sec * 1000u + usec / 1000u;
        infinite = 0;
        ticks = (timeout_ms + 9u) / 10u;
    }
    for (fd = 0; fd < nfds; fd++) {
        if (xfd_isset(r, fd)) {
            nbits++;
            only_fd = fd;
            only_rw = 1;
        }
        if (xfd_isset(w, fd)) {
            nbits++;
            only_fd = fd;
            only_rw = 2;
        }
    }
    if (nbits == 0) {
        if (infinite || timeout_ms == 0)
            return 0;
        start = (unsigned int)__syscall0(430);
        for (;;) {
            now = (unsigned int)__syscall0(430);
            if (now - start >= ticks)
                return 0;
            __syscall3(444, 0, 0, 0);
        }
    }
    nready = xfd_scan(nfds, r, w, 0);
    if (nready < 0)
        return -1;
    if (nready > 0)
        return xfd_scan(nfds, r, w, 1);
    if (!infinite && timeout_ms == 0) {
        (void)xfd_scan(nfds, r, w, 1);
        return 0;
    }
    if (infinite && nbits == 1) {
        int q = __syscall3(470, only_fd, only_rw, 1);
        if (q < 0)
            return -1;
        return (q > 0) ? 1 : 0;
    }
    if (!infinite)
        start = (unsigned int)__syscall0(430);
    for (;;) {
        nready = xfd_scan(nfds, r, w, 0);
        if (nready < 0)
            return -1;
        if (nready > 0)
            return xfd_scan(nfds, r, w, 1);
        if (!infinite) {
            now = (unsigned int)__syscall0(430);
            if (now - start >= ticks) {
                (void)xfd_scan(nfds, r, w, 1);
                return 0;
            }
        }
        __syscall3(444, 0, 0, 0);
    }
}

/* ---- remaining unsupported POSIX gaps (documented in S583) ---- */
/* BSD45 has no mkfifo syscall in its kernel (SYS_mkfifo 132 unimplemented). */
int mkfifo(const char *path, int mode) { (void)path; (void)mode; errno = 78; return -1; }
/* BSD45 ATA/JLFS writes are synchronous; there is no dirty write-behind
 * cache to flush, so sync() is a no-op. */
void sync(void) {}
static char x_c_locale[] = "C";
char *setlocale(int category, const char *locale)
{
    if (category < 0 || category > 5)
        return (char *)0;
    if (locale == 0)
        return x_c_locale;
    if (locale[0] == 0 || strcmp(locale, "C") == 0 ||
        strcmp(locale, "POSIX") == 0)
        return x_c_locale;
    return (char *)0;
}
int toupper(int c) { return (c >= 'a' && c <= 'z') ? c - 32 : c; }
int isdigit(int c) { return c >= '0' && c <= '9'; }
/* C locale struct lconv (layout matches libc/include/locale.h). */
struct x_lconv {
    char *decimal_point;
    char *thousands_sep;
    char *grouping;
    char *int_curr_symbol;
    char *currency_symbol;
    char *mon_decimal_point;
    char *mon_thousands_sep;
    char *mon_grouping;
    char *positive_sign;
    char *negative_sign;
    char int_frac_digits;
    char frac_digits;
    char p_cs_precedes;
    char p_sep_by_space;
    char n_cs_precedes;
    char n_sep_by_space;
    char p_sign_posn;
    char n_sign_posn;
};
void *localeconv(void)
{
    static char x_dot[] = ".";
    static char x_empty[] = "";
    static struct x_lconv x_lc = {
        x_dot, x_empty, x_empty, x_empty, x_empty, x_empty,
        x_empty, x_empty, x_empty, x_empty,
        127, 127, 127, 127, 127, 127, 127, 127
    };
    return (void *)&x_lc;
}

/* ---- S583: reentrant string/time/env helpers ---- */
char *strtok_r(char *s, const char *delim, char **save)
{
    char *spanp, *tok;
    int c, sc;

    if (s == 0 && (s = *save) == 0)
        return 0;
cont:
    c = *s++;
    for (spanp = (char *)delim; (sc = *spanp++) != 0; ) {
        if (c == sc) {
            c = *s++;
            goto cont;
        }
    }
    if (c == 0) {
        *save = 0;
        return 0;
    }
    tok = s - 1;
    for (;;) {
        c = *s++;
        spanp = (char *)delim;
        do {
            if ((sc = *spanp++) == c) {
                if (c == 0)
                    s = 0;
                else
                    s[-1] = 0;
                *save = s;
                return tok;
            }
        } while (sc != 0);
    }
}

/* bsd45 struct tm: 9 ints + long + char* = 44 bytes (libc/include/time.h). */
void *localtime_r(const void *timep, void *result)
{
    void *p;

    if (timep == 0 || result == 0)
        return 0;
    p = localtime(timep);
    if (p == 0)
        return 0;
    memcpy(result, p, 44);
    return result;
}

char *ctime_r(const void *timep, char *buf)
{
    char *s;

    if (timep == 0 || buf == 0)
        return 0;
    s = ctime(timep);
    if (s == 0)
        return 0;
    strcpy(buf, s);
    return buf;
}

static int
env_name_eq(const char *entry, const char *name, int len)
{
    int i;

    for (i = 0; i < len; i++) {
        if (entry[i] != name[i])
            return 0;
    }
    return entry[len] == '=';
}

int putenv(const char *str)
{
    const char *p;
    char *copy;
    char **ne;
    int len, n, i, j;

    if (str == 0)
        return -1;
    p = str;
    while (*p != 0 && *p != '=')
        p++;
    if (*p != '=')
        return -1;
    len = (int)(p - str);
    copy = (char *)malloc(strlen(str) + 1);
    if (copy == 0)
        return -1;
    strcpy(copy, str);

    n = 0;
    if (environ != 0) {
        while (environ[n] != 0)
            n++;
        for (i = 0; i < n; i++) {
            if (env_name_eq(environ[i], str, len)) {
                environ[i] = copy;
                return 0;
            }
        }
    }
    ne = (char **)malloc((unsigned int)(n + 2) * sizeof(char *));
    if (ne == 0) {
        free(copy);
        return -1;
    }
    for (j = 0; j < n; j++)
        ne[j] = environ[j];
    ne[n] = copy;
    ne[n + 1] = 0;
    environ = ne;
    return 0;
}

static int
path_collapse(const char *in, char *out)
{
    int oi = 0, i = 0;

    while (in[i] != 0) {
        const char *seg;
        int seglen, j;

        while (in[i] == '/')
            i++;
        if (in[i] == 0)
            break;
        seg = in + i;
        seglen = 0;
        while (in[i] != 0 && in[i] != '/') {
            i++;
            seglen++;
        }
        if (seglen == 1 && seg[0] == '.')
            continue;
        if (seglen == 2 && seg[0] == '.' && seg[1] == '.') {
            while (oi > 0 && out[oi - 1] != '/')
                oi--;
            if (oi > 0)
                oi--;
            continue;
        }
        out[oi++] = '/';
        for (j = 0; j < seglen; j++)
            out[oi++] = seg[j];
    }
    if (oi == 0)
        out[oi++] = '/';
    out[oi] = 0;
    return oi;
}

char *realpath(const char *path, char *resolved)
{
    char tmp[1024];
    char norm[1024];
    int n;

    if (path == 0)
        return 0;
    if (path[0] == '/') {
        if (strlen(path) >= 1000)
            return 0;
        strcpy(tmp, path);
    } else {
        if (getcwd(tmp, 900) == 0)
            return 0;
        n = (int)strlen(tmp);
        if (n + 1 + (int)strlen(path) >= 1000)
            return 0;
        tmp[n] = '/';
        strcpy(tmp + n + 1, path);
    }
    path_collapse(tmp, norm);
    n = (int)strlen(norm) + 1;
    if (resolved == 0) {
        resolved = (char *)malloc((unsigned int)n);
        if (resolved == 0)
            return 0;
    }
    strcpy(resolved, norm);
    return resolved;
}

/* ---- S583: multibyte (UTF-8) helpers ---- */
int mbtowc(unsigned short *pwc, const char *s, int n)
{
    unsigned char c;
    unsigned short v;

    if (s == 0)
        return 0;
    if (n <= 0)
        return -1;
    c = (unsigned char)s[0];
    if (c < 0x80) {
        if (pwc)
            *pwc = (unsigned short)c;
        return 1;
    }
    if ((c & 0xE0) == 0xC0) {
        if (n < 2)
            return -1;
        v = (unsigned short)(((c & 0x1F) << 6) |
            ((unsigned char)s[1] & 0x3F));
        if (pwc)
            *pwc = v;
        return 2;
    }
    if ((c & 0xF0) == 0xE0) {
        if (n < 3)
            return -1;
        v = (unsigned short)(((c & 0x0F) << 12) |
            (((unsigned char)s[1] & 0x3F) << 6) |
            ((unsigned char)s[2] & 0x3F));
        if (pwc)
            *pwc = v;
        return 3;
    }
    return -1;
}

int wctomb(char *s, unsigned short wc)
{
    if (s == 0)
        return 0;
    if (wc < 0x80) {
        s[0] = (char)wc;
        return 1;
    }
    if (wc < 0x800) {
        s[0] = (char)(0xC0 | (wc >> 6));
        s[1] = (char)(0x80 | (wc & 0x3F));
        return 2;
    }
    s[0] = (char)(0xE0 | (wc >> 12));
    s[1] = (char)(0x80 | ((wc >> 6) & 0x3F));
    s[2] = (char)(0x80 | (wc & 0x3F));
    return 3;
}

/* ---- S583: 48-bit LCG drand48 family ---- */
static unsigned int d48[3] = { 0x330E, 0xABCD, 0x1234 };

void srand48(long seed)
{
    unsigned long s = (unsigned long)seed;

    d48[0] = 0x330E;
    d48[1] = (unsigned int)(s & 0xFFFFUL);
    d48[2] = (unsigned int)((s >> 16) & 0xFFFFUL);
}

long mrand48(void)
{
    unsigned int x0 = d48[0] & 0xFFFF, x1 = d48[1] & 0xFFFF, x2 = d48[2] & 0xFFFF;
    unsigned int p, s, lo, n0, n1, n2, c1, c2;

    p = x0 * 0xE66D + 0xB;
    n0 = p & 0xFFFF;
    c1 = p >> 16;
    p = x0 * 0xDEEC;
    s = x1 * 0xE66D;
    lo = (p & 0xFFFF) + (s & 0xFFFF) + c1;
    n1 = lo & 0xFFFF;
    c2 = (p >> 16) + (s >> 16) + (lo >> 16);
    lo = ((x0 * 5) & 0xFFFF) + ((x1 * 0xDEEC) & 0xFFFF) +
         ((x2 * 0xE66D) & 0xFFFF) + c2;
    n2 = lo & 0xFFFF;
    d48[0] = n0;
    d48[1] = n1;
    d48[2] = n2;
    return (long)(int)((n2 << 16) | n1);
}

long mrand48_fallback(void) { return mrand48(); }

/* ---- S583: stdio gaps on top of libc fseek/ftell/fgetc/fputc/fread/fwrite ---- */
int fgetpos(void *fp, void *pos)
{
    long v = ftell(fp);

    if (v == -1L)
        return -1;
    *(long *)pos = v;
    return 0;
}

int fsetpos(void *fp, const void *pos)
{
    return fseek(fp, *(const long *)pos, 0);
}

int getw(void *fp)
{
    unsigned char b[4];
    int v;

    if (fread(b, 1, 4, fp) != 4)
        return -1;
    v = (int)b[0] | ((int)b[1] << 8) | ((int)b[2] << 16) | ((int)b[3] << 24);
    return v;
}

int putw(int w, void *fp)
{
    unsigned char b[4];

    b[0] = (unsigned char)(w & 0xFF);
    b[1] = (unsigned char)((w >> 8) & 0xFF);
    b[2] = (unsigned char)((w >> 16) & 0xFF);
    b[3] = (unsigned char)((w >> 24) & 0xFF);
    if (fwrite(b, 1, 4, fp) != 4)
        return -1;
    return 0;
}

/* ---- old-style varargs helpers expected by PAL printf/dbgmsg ---- */
void va_start(void) {}
void va_end(void) {}

/* ---- 64-bit integer compare helpers (__cmpdi2 returns 0/1/2) ---- */
int __cmpdi2(long long a, long long b) { return (a < b) ? 0 : ((a > b) ? 2 : 1); }
int __ucmpdi2(unsigned long long a, unsigned long long b)
{
    return (a < b) ? 0 : ((a > b) ? 2 : 1);
}

/* ---- CRT entry for the link gate ---- */
int main(void) { return 0; }

/* ---- PAL APIs the Unix PAL drop did not port ---- */
unsigned int GetShortPathNameW(const unsigned short *src, unsigned short *dst,
                               unsigned int cch)
{
    unsigned int i = 0;
    if (!src || !dst || cch == 0)
        return 0;
    while (src[i] && i + 1 < cch) {
        dst[i] = src[i];
        i++;
    }
    dst[i] = 0;
    return i;
}

extern int fstat(int fd, void *sb);
extern void *FILEAcquireFileStruct(void *handle);
extern void FILEReleaseFileStruct(void *handle, void *file_data);
extern void SetLastError(unsigned int err);
/* S585: fill BY_HANDLE_FILE_INFORMATION from the PAL file handle's fd.
 * PAL's struct _file has HOBJSTRUCT handle_data (12 bytes) at offset 0,
 * self_addr at 12 and unix_fd at 16.  Guest struct stat (96 bytes) has
 * st_dev 0, st_ino 4, st_mode 8 (u16), st_nlink 10 (u16), st_size 48 (u64). */
int GetFileInformationByHandle(void *hFile, void *lpInfo)
{
    void *file_data;
    unsigned char *info = (unsigned char *)lpInfo;
    unsigned char sb[96];
    unsigned int i, mode;
    unsigned long long sz;
    int fd;

    if (lpInfo == 0 || hFile == 0)
        return 0;
    file_data = FILEAcquireFileStruct(hFile);
    if (file_data == 0) {
        SetLastError(6);	/* ERROR_INVALID_HANDLE */
        return 0;
    }
    fd = *(int *)((char *)file_data + 16);
    if (fstat(fd, sb) != 0) {
        FILEReleaseFileStruct(hFile, file_data);
        SetLastError(6);
        return 0;
    }
    FILEReleaseFileStruct(hFile, file_data);
    for (i = 0; i < 52; i++)
        info[i] = 0;
    mode = (unsigned)sb[8] | ((unsigned)sb[9] << 8);
    *(unsigned int *)(info + 0) =
        ((mode & 0170000) == 0040000) ? 0x10u : 0x80u;
    *(unsigned int *)(info + 28) = *(unsigned int *)(sb + 0);
    sz = (unsigned long long)(*(unsigned int *)(sb + 48)) |
         ((unsigned long long)(*(unsigned int *)(sb + 52)) << 32);
    *(unsigned int *)(info + 32) = (unsigned int)(sz >> 32);
    *(unsigned int *)(info + 36) = (unsigned int)sz;
    *(unsigned int *)(info + 40) = (unsigned int)sb[10] | ((unsigned)sb[11] << 8);
    *(unsigned int *)(info + 44) = 0;
    *(unsigned int *)(info + 48) = *(unsigned int *)(sb + 4);
    return 1;
}

/* ---- S583: real double-precision math ---------------------------------- */
double fabs(double);
double sqrt(double);
double floor(double);
double ceil(double);
double fmod(double, double);
double modf(double, double *);
double exp(double);
double log(double);
double log10(double);
double pow(double, double);
double sin(double);
double cos(double);
double tan(double);
double asin(double);
double acos(double);
double atan(double);
double atan2(double, double);
double sinh(double);
double cosh(double);
double tanh(double);

union xd {
    double d;
    struct { unsigned int lo, hi; } w;
};

static double
xnan(void)
{
    union xd u;
    u.w.lo = 0;
    u.w.hi = 0x7ff80000u;
    return u.d;
}

static double
xinf(int neg)
{
    union xd u;
    u.w.lo = 0;
    u.w.hi = neg ? 0xfff00000u : 0x7ff00000u;
    return u.d;
}

static int
xisnan(double x)
{
    union xd u;
    u.d = x;
    if ((u.w.hi & 0x7fffffffu) != 0x7ff00000u)
        return 0;
    return (u.w.lo != 0) || ((u.w.hi & 0xfffffu) != 0);
}

static int
xisinf(double x)
{
    union xd u;
    u.d = x;
    return ((u.w.hi & 0x7fffffffu) == 0x7ff00000u) && (u.w.lo == 0);
}

static int
xsignbit(double x)
{
    union xd u;
    u.d = x;
    return (u.w.hi >> 31) != 0;
}

double
fabs(double x)
{
    union xd u;
    u.d = x;
    u.w.hi &= 0x7fffffffu;
    return u.d;
}

double
sqrt(double x)
{
    double r;

    if (x == 0.0)
        return x;
    if (xisnan(x))
        return x;
    if (x < 0.0)
        return xnan();
    if (xisinf(x))
        return x;
    __asm__ ("fsqrt" : "=t" (r) : "0" (x));
    return r;
}

double
floor(double x)
{
    union xd v;
    unsigned int sign, ex, mask;
    int e;

    v.d = x;
    sign = v.w.hi & 0x80000000u;
    ex = (v.w.hi >> 20) & 0x7ffu;
    if (ex == 0x7ffu)
        return x;
    e = (int)ex - 1023;
    if (e >= 52)
        return x;
    if (ex == 0 || e < 0) {
        if (ex == 0 && v.w.lo == 0 && (v.w.hi & 0xfffffu) == 0)
            return x;
        return sign ? -1.0 : 0.0;
    }
    if (e >= 20) {
        mask = (1u << (52 - e)) - 1u;
        if (v.w.lo & mask) {
            v.w.lo &= ~mask;
            if (sign)
                v.d -= 1.0;
        }
    } else {
        mask = (1u << (20 - e)) - 1u;
        if (v.w.lo != 0 || (v.w.hi & mask) != 0) {
            v.w.hi &= ~mask;
            v.w.lo = 0;
            if (sign)
                v.d -= 1.0;
        }
    }
    return v.d;
}

double
ceil(double x)
{
    union xd v;
    unsigned int sign, ex, mask;
    int e;

    v.d = x;
    sign = v.w.hi & 0x80000000u;
    ex = (v.w.hi >> 20) & 0x7ffu;
    if (ex == 0x7ffu)
        return x;
    e = (int)ex - 1023;
    if (e >= 52)
        return x;
    if (ex == 0 || e < 0) {
        if (ex == 0 && v.w.lo == 0 && (v.w.hi & 0xfffffu) == 0)
            return x;
        if (sign) {
            v.w.hi = 0x80000000u;
            v.w.lo = 0;
            return v.d;
        }
        return 1.0;
    }
    if (e >= 20) {
        mask = (1u << (52 - e)) - 1u;
        if (v.w.lo & mask) {
            v.w.lo &= ~mask;
            if (!sign)
                v.d += 1.0;
        }
    } else {
        mask = (1u << (20 - e)) - 1u;
        if (v.w.lo != 0 || (v.w.hi & mask) != 0) {
            v.w.hi &= ~mask;
            v.w.lo = 0;
            if (!sign)
                v.d += 1.0;
        }
    }
    return v.d;
}

double
modf(double x, double *ip)
{
    union xd v;
    double t;
    int sign, ex;

    v.d = x;
    sign = (v.w.hi >> 31) != 0;
    ex = (int)((v.w.hi >> 20) & 0x7ffu);
    if (ex == 0x7ff) {
        *ip = x;
        if (xisnan(x))
            return x;
        v.w.hi = sign ? 0x80000000u : 0;
        v.w.lo = 0;
        return v.d;
    }
    t = sign ? ceil(x) : floor(x);
    *ip = t;
    return x - t;
}

double
fmod(double x, double y)
{
    double ax, ay, t, nt;

    if (y == 0.0 || xisnan(x) || xisnan(y) || xisinf(x))
        return xnan();
    if (xisinf(y))
        return x;
    ax = fabs(x);
    ay = fabs(y);
    if (ax < ay)
        return x;
    if (ax == ay)
        return xsignbit(x) ? -0.0 : 0.0;
    while (ax >= ay) {
        t = ay;
        while (t <= ax * 0.5) {
            nt = t * 2.0;
            if (nt > ax)
                break;
            t = nt;
        }
        ax = ax - t;
    }
    return xsignbit(x) ? -ax : ax;
}

static double
xscale(double x, int n)
{
    union xd u;

    if (x == 0.0 || n == 0)
        return x;
    if (n > 1023) {
        x *= 8.98846567431157953865e+307;
        n -= 1023;
        if (n > 1023) {
            x *= 8.98846567431157953865e+307;
            n -= 1023;
            if (n > 1023)
                n = 1023;
        }
    } else if (n < -1022) {
        x *= 2.22507385850720138309e-308;
        n += 1022;
        if (n < -1022) {
            x *= 2.22507385850720138309e-308;
            n += 1022;
            if (n < -1022)
                n = -1022;
        }
    }
    u.d = 1.0;
    u.w.hi = (unsigned int)(n + 1023) << 20;
    u.w.lo = 0;
    return x * u.d;
}

double
exp(double x)
{
    union xd v;
    double r, p, res;
    int k;

    v.d = x;
    if ((v.w.hi & 0x7ff00000u) == 0x7ff00000u) {
        if (v.w.lo != 0 || (v.w.hi & 0xfffffu) != 0)
            return x + x;
        return (v.w.hi & 0x80000000u) ? 0.0 : x;
    }
    if (x > 709.782712893384)
        return xinf(0);
    if (x < -745.1332191019411)
        return 0.0;
    k = (int)(x * 1.4426950408889634074 + (x >= 0.0 ? 0.5 : -0.5));
    r = x - (double)k * 6.93147180369123816490e-01
          - (double)k * 1.90821492927058770002e-10;
    p = 1.0 / 6227020800.0;
    p = p * r + 1.0 / 479001600.0;
    p = p * r + 1.0 / 39916800.0;
    p = p * r + 1.0 / 3628800.0;
    p = p * r + 1.0 / 362880.0;
    p = p * r + 1.0 / 40320.0;
    p = p * r + 1.0 / 5040.0;
    p = p * r + 1.0 / 720.0;
    p = p * r + 1.0 / 120.0;
    p = p * r + 1.0 / 24.0;
    p = p * r + 1.0 / 6.0;
    p = p * r + 0.5;
    res = 1.0 + r + r * r * p;
    return xscale(res, k);
}

double
log(double x)
{
    union xd v;
    double m, s, s2, p;
    int e;

    v.d = x;
    if ((v.w.hi & 0x7ff00000u) == 0x7ff00000u) {
        if (v.w.lo != 0 || (v.w.hi & 0xfffffu) != 0)
            return x + x;
        return (v.w.hi & 0x80000000u) ? xnan() : x;
    }
    if (x < 0.0)
        return xnan();
    if (x == 0.0)
        return xinf(1);
    e = (int)((v.w.hi >> 20) & 0x7ffu) - 1023;
    if (e == -1023) {
        x *= 9007199254740992.0;
        v.d = x;
        e = (int)((v.w.hi >> 20) & 0x7ffu) - 1023 - 53;
    }
    v.w.hi = (v.w.hi & 0x800fffffu) | 0x3ff00000u;   /* m in [1,2) */
    m = v.d;
    if (m > 1.41421356237309510107) {
        m *= 0.5;
        e += 1;
    }
    s = (m - 1.0) / (m + 1.0);
    s2 = s * s;
    p = 1.0 / 17.0;
    p = p * s2 + 1.0 / 15.0;
    p = p * s2 + 1.0 / 13.0;
    p = p * s2 + 1.0 / 11.0;
    p = p * s2 + 1.0 / 9.0;
    p = p * s2 + 1.0 / 7.0;
    p = p * s2 + 1.0 / 5.0;
    p = p * s2 + 1.0 / 3.0;
    p = p * s2 + 1.0;
    return (double)e * 6.93147180369123816490e-01
         + ((double)e * 1.90821492927058770002e-10 + 2.0 * s * p);
}

double
log10(double x)
{
    return log(x) * 4.3429448190325182765e-01;
}

double
pow(double x, double y)
{
    double ax, r, b, acc;
    int yint, neg, yodd, n;

    if (y == 0.0)
        return 1.0;
    if (x == 1.0)
        return 1.0;
    if (xisnan(x) || xisnan(y))
        return xnan();
    neg = xsignbit(x);
    ax = fabs(x);

    if (xisinf(y)) {
        if (ax == 1.0)
            return 1.0;
        if ((ax > 1.0) == (y > 0.0))
            return xinf(0);
        return 0.0;
    }
    if (xisinf(x)) {
        if (x > 0.0)
            return y > 0.0 ? xinf(0) : 0.0;
        yint = (y == floor(y));
        yodd = yint && (fmod(fabs(y), 2.0) == 1.0);
        if (y > 0.0)
            return yodd ? xinf(1) : xinf(0);
        return yodd ? -0.0 : 0.0;
    }
    if (x == 0.0) {
        yint = (y == floor(y));
        yodd = (neg || xsignbit(x)) && yint && (fmod(fabs(y), 2.0) == 1.0);
        if (y > 0.0)
            return (neg && yodd) ? -0.0 : 0.0;
        return (neg && yodd) ? xinf(1) : xinf(0);
    }
    yint = (fabs(y) < 9.007199254740992e15) && (y == floor(y));
    yodd = yint && (fmod(fabs(y), 2.0) == 1.0);
    if (neg && !yint)
        return xnan();
    if (yint && fabs(y) <= 64.0) {
        n = (int)fabs(y);
        b = ax;
        acc = 1.0;
        while (n > 0) {
            if (n & 1)
                acc *= b;
            b *= b;
            n >>= 1;
        }
        r = acc;
        if (neg && yodd)
            r = -r;
        return r;
    }
    r = exp(y * log(ax));
    if (neg && yodd)
        r = -r;
    return r;
}

/* Cody-Waite split of pi/2: PIO2_1 + PIO2_2 + PIO2_2T == pi/2 */
static const double X_PIO2_1 = 1.57079632673412561417e+00;
static const double X_PIO2_2 = 6.07710050630396597660e-11;
static const double X_PIO2_2T = 2.02226624879595063154e-21;

static double
xreduce_pio2(double x, int *q)
{
    double fn, r;
    int n;

    if (x > 1048576.0 || x < -1048576.0)
        x = fmod(x, 6.283185307179586476925286766559);
    n = (int)(x * 0.6366197723675813430755 + (x >= 0.0 ? 0.5 : -0.5));
    fn = (double)n;
    r = x - fn * X_PIO2_1;
    r = r - fn * X_PIO2_2;
    r = r - fn * X_PIO2_2T;
    *q = n;
    return r;
}

static double
xksin(double r)
{
    double z = r * r;
    return r + r * z * (-1.66666666666666324348e-01
        + z * (8.33333333332248946124e-03
        + z * (-1.98412698298579493134e-04
        + z * (2.75573137070700676789e-06
        + z * (-2.50507602534068634195e-08
        + z * 1.58969099521155010221e-10)))));
}

static double
xkcos(double r)
{
    double z = r * r;
    return 1.0 - 0.5 * z + z * z * (4.16666666666666019037e-02
        + z * (-1.38888888888741095749e-03
        + z * (2.48015872894767294178e-05
        + z * (-2.75573143513906633035e-07
        + z * (2.08757232129817482790e-09
        + z * -1.13596475577881948265e-11)))));
}

double
sin(double x)
{
    int q;
    double r;

    if (x == 0.0)
        return x;
    if (xisnan(x) || xisinf(x))
        return xnan();
    r = xreduce_pio2(x, &q);
    q &= 3;
    if (q == 0)
        return xksin(r);
    if (q == 1)
        return xkcos(r);
    if (q == 2)
        return -xksin(r);
    return -xkcos(r);
}

double
cos(double x)
{
    int q;
    double r;

    if (xisnan(x) || xisinf(x))
        return xnan();
    r = xreduce_pio2(x, &q);
    q &= 3;
    if (q == 0)
        return xkcos(r);
    if (q == 1)
        return -xksin(r);
    if (q == 2)
        return -xkcos(r);
    return xksin(r);
}

double
tan(double x)
{
    int q;
    double r, s, c;

    if (xisnan(x) || xisinf(x))
        return xnan();
    r = xreduce_pio2(x, &q);
    s = xksin(r);
    c = xkcos(r);
    q &= 3;
    if (q == 0 || q == 2)
        return s / c;
    return -c / s;
}

static double
xatan_kernel(double z)
{
    double z2 = z * z, term = z, sum = z;
    int k;

    for (k = 3; k <= 39; k += 2) {
        term *= -z2;
        sum += term / (double)k;
    }
    return sum;
}

double
atan(double x)
{
    double a, r;
    int neg;

    if (xisnan(x))
        return x;
    if (xisinf(x))
        return xsignbit(x) ? -1.5707963267948966 : 1.5707963267948966;
    neg = xsignbit(x);
    a = fabs(x);
    if (a <= 0.41421356237309503)
        r = xatan_kernel(a);
    else if (a <= 1.0)
        r = 0.7853981633974483 + xatan_kernel((a - 1.0) / (a + 1.0));
    else
        r = 1.5707963267948966 - atan(1.0 / a);
    return neg ? -r : r;
}

double
atan2(double y, double x)
{
    double r;

    if (xisnan(x) || xisnan(y))
        return x + y;
    if (xisinf(y)) {
        if (xisinf(x)) {
            r = 0.7853981633974483;
            if (x > 0.0)
                return y > 0.0 ? r : -r;
            return y > 0.0 ? 3.14159265358979323846 - r
                           : -(3.14159265358979323846 - r);
        }
        return y > 0.0 ? 1.57079632679489661923 : -1.57079632679489661923;
    }
    if (x > 0.0)
        return atan(y / x);
    if (x < 0.0) {
        r = atan(y / x);
        if (y >= 0.0)
            return r + 3.14159265358979323846;
        return r - 3.14159265358979323846;
    }
    if (y > 0.0)
        return 1.57079632679489661923;
    if (y < 0.0)
        return -1.57079632679489661923;
    return 0.0;
}

double
asin(double x)
{
    double a, t;

    if (xisnan(x))
        return x;
    a = fabs(x);
    if (a > 1.0)
        return xnan();
    if (a == 1.0)
        return xsignbit(x) ? -1.5707963267948966 : 1.5707963267948966;
    t = a / sqrt((1.0 - a) * (1.0 + a));
    t = atan(t);
    return xsignbit(x) ? -t : t;
}

double
acos(double x)
{
    if (xisnan(x))
        return x;
    if (x > 1.0 || x < -1.0)
        return xnan();
    if (x == 1.0)
        return 0.0;
    if (x == -1.0)
        return 3.14159265358979323846;
    return atan2(sqrt((1.0 - x) * (1.0 + x)), x);
}

double
sinh(double x)
{
    double a, e, r, z;
    int neg;

    if (xisnan(x))
        return x;
    neg = xsignbit(x);
    a = fabs(x);
    if (a > 710.0)
        return neg ? xinf(1) : xinf(0);
    if (a < 0.5) {
        z = a * a;
        r = a + a * z * (1.0 / 6.0 + z * (1.0 / 120.0 + z * (1.0 / 5040.0
            + z * (1.0 / 362880.0 + z * (1.0 / 39916800.0
            + z * (1.0 / 6227020800.0))))));
    } else if (a < 22.0) {
        e = exp(a);
        r = 0.5 * (e - 1.0 / e);
    } else {
        r = 0.5 * exp(a);
    }
    return neg ? -r : r;
}

double
cosh(double x)
{
    double a, e, r, z;

    if (xisnan(x))
        return x;
    a = fabs(x);
    if (a > 710.0)
        return xinf(0);
    if (a < 0.5) {
        z = a * a;
        r = 1.0 + z * (0.5 + z * (1.0 / 24.0 + z * (1.0 / 720.0 + z * (1.0 / 40320.0
            + z * (1.0 / 3628800.0 + z * (1.0 / 479001600.0))))));
    } else if (a < 22.0) {
        e = exp(a);
        r = 0.5 * (e + 1.0 / e);
    } else {
        r = 0.5 * exp(a);
    }
    return r;
}

double
tanh(double x)
{
    double a, e, r, z;
    int neg;

    if (xisnan(x))
        return x;
    neg = xsignbit(x);
    a = fabs(x);
    if (a > 22.0)
        return neg ? -1.0 : 1.0;
    if (a < 0.5) {
        z = a * a;
        r = a * (1.0 + z * (-1.0 / 3.0 + z * (2.0 / 15.0 + z * (-17.0 / 315.0
            + z * (62.0 / 2835.0 + z * (-1382.0 / 155925.0 + z * (21844.0 / 6081075.0
            - z * 929569.0 / 638512875.0)))))));
    } else {
        e = exp(2.0 * a);
        r = (e - 1.0) / (e + 1.0);
    }
    return neg ? -r : r;
}

/* keep the IEEE exponent test used by PAL _finite() */
int
finite(double x)
{
    union { double d; unsigned int w[2]; } u;
    u.d = x;
    return (u.w[1] & 0x7ff00000) != 0x7ff00000;
}

/* ---- gmallocHeap::gcleanup / wsbrk (C++ mangled symbols, both namespaces).
   S583: the arena was a fixed 32 MiB mapping; raise it to 256 MiB (lazy
   pages, MMAP_MAXLEN allows 512 MiB) and let gcleanup() reclaim the whole
   arena so the heap can be rebuilt/regrown within one process lifetime. */
extern void *mmap(void *addr, unsigned int len, int prot, int flags, int fd, long off);
/* S583: PAL VirtualAlloc (MEM_COMMIT) commits pages in the GC's reserved
   large-heap range that the gmalloc arena now lives in. */
extern void *VirtualAlloc(void *addr, unsigned int size, unsigned int type, unsigned int prot);

struct gm_arena {
    unsigned char *base;
    unsigned long used;
    unsigned long cap;
    unsigned long committed;	/* page-aligned high-water committed */
    int need_commit;		/* 1 = GC-reserved range, commit on demand */
};
static struct gm_arena gm_arenas[2];
#define GM_ARENA_CAP 0x10000000UL	/* 256 MiB per namespace (was 32 MiB) */
#define GM_PAGE_SIZE 4096UL
static unsigned long gm_align_up(unsigned long v)
{
    return (v + GM_PAGE_SIZE - 1UL) & ~(GM_PAGE_SIZE - 1UL);
}
static void *gm_brk(int k, void *self, long size)
{
    struct gm_arena *a = &gm_arenas[k];
    unsigned char *sb = 0;
    unsigned long sc = 0;

    /* WKS::gmallocHeap::Init stores the GC lheap base/size at these offsets
       (gAddressBase/gAllocatedSize).  Use that reserved GC range so large
       objects stay inside g_lowest_address..g_highest_address and are
       covered by the write barrier's card table. */
    if (k == 0 && self != 0) {
        sb = *(unsigned char **)((char *)self + 0x460);
        sc = *(unsigned long *)((char *)self + 0x464);
    }
    if (sb != 0 && sc != 0) {
        if (a->base != sb || a->cap != sc) {
            a->base = sb;
            a->used = 0;
            a->cap = sc;
            a->committed = 0;
            a->need_commit = 1;
        }
    } else if (a->base == 0) {
        void *p = mmap((void *)0, GM_ARENA_CAP, 0x1 | 0x2, 0x1000 | 0x2, -1, 0);
        if (p == (void *)-1)
            return (void *)-1;
        a->base = (unsigned char *)p;
        a->used = 0;
        a->cap = GM_ARENA_CAP;
        a->committed = GM_ARENA_CAP;
        a->need_commit = 0;
    }
    if (size > 0) {
        unsigned long need = (unsigned long)size;
        if (need > a->cap - a->used)
            return (void *)-1;
        if (a->need_commit) {
            unsigned long endp = gm_align_up(a->used + need);
            if (endp > a->committed) {
                unsigned long startp = a->committed;
                if (VirtualAlloc(a->base + startp, (unsigned int)(endp - startp),
                                 0x1000, 0x04) == 0)
                    return (void *)-1;
                a->committed = endp;
            }
        }
        {
            unsigned char *q = a->base + a->used;
            a->used += need;
            return (void *)q;
        }
    }
    if (size < 0) {
        unsigned long d = (unsigned long)(-size);
        if (d > a->used)
            return (void *)-1;
        a->used -= d;
        return (void *)(a->base + a->used);
    }
    return (void *)(a->base + a->used);
}
void *wsbrk__11gmallocHeapFl(void *self, long size) { return gm_brk(1, self, size); }
void gcleanup__11gmallocHeapFv(void *self)
{
    struct gm_arena *a = &gm_arenas[1];
    (void)self;
    if (a->base != 0)
        a->used = 0;		/* reclaim arena for a fresh heap */
}
void *wsbrk__Q2_3WKS11gmallocHeapFl(void *self, long size) { return gm_brk(0, self, size); }
void gcleanup__Q2_3WKS11gmallocHeapFv(void *self)
{
    struct gm_arena *a = &gm_arenas[0];
    (void)self;
    if (a->base != 0)
        a->used = 0;
}

/* ---- alloca: gcc expands __builtin_alloca inline ---- */
void *alloca(unsigned int n) { return __builtin_alloca(n); }
