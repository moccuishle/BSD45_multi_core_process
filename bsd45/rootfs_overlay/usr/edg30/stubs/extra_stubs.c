/*
 * extra_stubs.c - link-gate stubs for symbols missing on BSD45.
 *
 * Compiled directly by the guest gcc 2.3.3 as C (no headers, so no // comment
 * surprises and no prototype conflicts).  Each function keeps the calling
 * convention and return width the callers expect.  The POSIX/socket/math
 * entries below are intentionally minimal; BSD45 guest libc does not provide
 * them yet.  Replace individual entries with real implementations as the
 * runtime brings those features up.
 */

/* ---- S577: kernel syscall entry points used by select() ---- */
extern int __syscall0(int n);
extern int __syscall3(int n, int a, int b, int c);

/* ---- process / libc gaps ---- */
int socket(int a, int b, int c) { return -1; }
int bind(int s, void *addr, int len) { return -1; }
int listen(int s, int backlog) { return -1; }
int accept(int s, void *addr, int *len) { return -1; }
int connect(int s, void *addr, int len) { return -1; }
int send(int s, void *buf, int len, int flags) { return -1; }
int recv(int s, void *buf, int len, int flags) { return -1; }
int sendto(int s, void *buf, int len, int flags, void *addr, int alen) { return -1; }
int recvfrom(int s, void *buf, int len, int flags, void *addr, int *alen) { return -1; }
int getsockopt(int s, int level, int optname, void *optval, int *optlen) { return -1; }
int setsockopt(int s, int level, int optname, void *optval, int optlen) { return -1; }
int shutdown(int s, int how) { return -1; }
int getsockname(int s, void *addr, int *len) { return -1; }
int getpeername(int s, void *addr, int *len) { return -1; }
int gethostname(char *name, int len) { if (len > 0) name[0] = 0; return -1; }
void *gethostbyname(const char *name) { return (void *)0; }
void *gethostbyaddr(const char *addr, int len, int type) { return (void *)0; }
unsigned int inet_addr(const char *cp) { return 0xffffffffu; }
int h_errno = 0;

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
int waitpid(int pid, int *status, int options) { return -1; }
int sched_yield(void) { return 0; }
int mkfifo(const char *path, int mode) { return -1; }
long ptrace(int req, int pid, void *addr, int data) { return -1; }
void sync(void) {}
int putenv(const char *s) { return -1; }
char *realpath(const char *path, char *resolved) { return (char *)0; }
char *setlocale(int category, const char *locale) { return (char *)"C"; }
int toupper(int c) { return (c >= 'a' && c <= 'z') ? c - 32 : c; }
char *strtok_r(char *s, const char *delim, char **save) { return (char *)0; }
char *ctime_r(const void *timep, char *buf) { buf[0] = 0; return buf; }
void *localtime_r(const void *timep, void *result) { return result; }
void *localeconv(void) { static char zero[32]; return zero; }
int fgetpos(void *fp, void *pos) { return -1; }
int fsetpos(void *fp, const void *pos) { return -1; }
int getw(void *fp) { return -1; }
int putw(int w, void *fp) { return -1; }
int mbtowc(unsigned short *pwc, const char *s, int n) { return -1; }
int wctomb(char *s, unsigned short wc) { return -1; }
int getcontext(void *ucp) { return -1; }
void srand48(long seed) {}
long mrand48(void) { return 0; }
long mrand48_fallback(void) { return 0; }

/* ---- math gaps (correct ABI widths) ---- */
double ceil(double x) { return x; }
double floor(double x) { return x; }
double fmod(double x, double y) { return 0.0; }
/* PAL _finite() calls finite(); returning 0 made csc reject every float
   literal (CS0594 FloatOverflow), so test the IEEE exponent bits instead. */
int finite(double x)
{
    union { double d; unsigned int w[2]; } u;
    u.d = x;
    return (u.w[1] & 0x7ff00000) != 0x7ff00000;
}
double acos(double x) { return 0.0; }
double asin(double x) { return 0.0; }
double atan(double x) { return 0.0; }
double atan2(double y, double x) { return 0.0; }
double exp(double x) { return 0.0; }
double log(double x) { return 0.0; }
double log10(double x) { return 0.0; }
double pow(double x, double y) { return 0.0; }
double modf(double x, double *ip) { *ip = x; return 0.0; }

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

int GetFileInformationByHandle(void *hFile, void *lpInfo)
{
    return 0;
}

/* ---- gmallocHeap::gcleanup / wsbrk (C++ mangled symbols, both namespaces).
   gmheap.cpp only implements these under #ifdef WIN32 (ClrVirtualAlloc), so
   on BSD45 the GC's dlmalloc MORECORE has no definition.  Provide a real
   arena-backed emulation of sbrk: mmap one 32 MiB private anonymous region
   per heap namespace and hand out contiguous growth (size > 0) or shrink
   (size < 0).  guest gcc prepends '_' to C names, so write the mangled name
   without its leading underscore. */
extern void *mmap(void *addr, unsigned int len, int prot, int flags, int fd, long off);

struct gm_arena { unsigned char *base; unsigned long used; unsigned long cap; };
static struct gm_arena gm_arenas[2];
#define GM_ARENA_CAP 0x02000000UL	/* 32 MiB per namespace */
static void *gm_brk(int k, long size)
{
    struct gm_arena *a = &gm_arenas[k];
    if (a->base == 0) {
        void *p = mmap((void *)0, GM_ARENA_CAP, 0x1 | 0x2, 0x1000 | 0x2, -1, 0);
        if (p == (void *)-1)
            return (void *)-1;
        a->base = (unsigned char *)p;
        a->used = 0;
        a->cap = GM_ARENA_CAP;
    }
    if (size > 0) {
        if (size > (long)(a->cap - a->used))
            return (void *)-1;
        {
            unsigned char *q = a->base + a->used;
            a->used += (unsigned long)size;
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
void *wsbrk__11gmallocHeapFl(void *self, long size) { (void)self; return gm_brk(1, size); }
void gcleanup__11gmallocHeapFv(void *self) { (void)self; }
void *wsbrk__Q2_3WKS11gmallocHeapFl(void *self, long size) { (void)self; return gm_brk(0, size); }
void gcleanup__Q2_3WKS11gmallocHeapFv(void *self) { (void)self; }

/* ---- math gaps referenced by classlibnative/float and vm ---- */
double fabs(double x) { return x < 0.0 ? -x : x; }
double sqrt(double x) { return x > 0.0 ? x : 0.0; }
double sin(double x) { (void)x; return 0.0; }
double cos(double x) { (void)x; return 1.0; }
double tan(double x) { (void)x; return 0.0; }
double sinh(double x) { (void)x; return 0.0; }
double cosh(double x) { (void)x; return 1.0; }
double tanh(double x) { (void)x; return 0.0; }

/* ---- ctype gap ---- */
int isdigit(int c) { return c >= '0' && c <= '9'; }

/* ---- alloca: gcc expands __builtin_alloca inline ---- */
void *alloca(unsigned int n) { return __builtin_alloca(n); }

/* ---- pthread gaps used by PAL (single-threaded link-gate stubs) ---- */
int pthread_attr_init(void *a) { (void)a; return 0; }
int pthread_attr_destroy(void *a) { (void)a; return 0; }
int pthread_attr_getstacksize(void *a, unsigned int *s) { (void)a; if (s) *s = 0; return 0; }
int pthread_attr_setstacksize(void *a, unsigned int s) { (void)a; (void)s; return 0; }
int pthread_cond_timedwait(void *c, void *m, void *t) { (void)c; (void)m; (void)t; return 0; }
int pthread_getschedparam(void *t, int *p, void *s) { (void)t; if (p) *p = 0; (void)s; return 0; }
int pthread_setschedparam(void *t, int p, void *s) { (void)t; (void)p; (void)s; return 0; }
int pthread_suspend(void *t) { (void)t; return 0; }
int pthread_continue(void *t) { (void)t; return 0; }
void pthread_cleanup_push(void *a, void *b) { (void)a; (void)b; }
void pthread_cleanup_pop(int a) { (void)a; }
