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

int select(int nfds, void *r, void *w, void *e, void *tv) { return -1; }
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
int finite(double x) { return 0; }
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
   guest gcc prepends '_' to C names, so write the mangled name without its
   leading underscore.  gmheap.cpp implements these only with Windows virtual
   memory APIs; the allocator fails allocation cleanly until an mmap-based
   wsbrk is ported. */
void gcleanup__11gmallocHeapFv(void *self) { (void)self; }
void *wsbrk__11gmallocHeapFl(void *self, long size) { (void)self; (void)size; return (void *)-1; }
void gcleanup__Q2_3WKS11gmallocHeapFv(void *self) { (void)self; }
void *wsbrk__Q2_3WKS11gmallocHeapFl(void *self, long size) { (void)self; (void)size; return (void *)-1; }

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
