/* win32compat.c - 宿主兼容垫片（gcc-2.3.3 宿主构建用）
 *
 * gcc-2.3.3 来自 4.4BSD-Lite2，假定宿主编译器/libc 提供 BSD 字符串函数
 * （index/rindex/bcmp/bcopy/bzero）、getwd()、sbrk() 与 environ 符号。
 * mingw-w64 的 CRT 没有这些名字，链接 cc1 时全部是 undefined reference。
 * 这个文件只在宿主构建里被链进 cc1，不进入 guest 的源码树语义。
 */
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <direct.h>

/* 崩溃定位辅助：把 Windows 异常地址打出来，配合 -Wl,-Map 的 cc1.map
   就能确定是哪个函数出的问题。正式二进制里保留也无害（只在崩溃时打印）。 */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

static LONG WINAPI
cc1_exception_filter (EXCEPTION_POINTERS *ep)
{
    fprintf (stderr,
        "cc1: FATAL exception 0x%08lx at address 0x%08lx (image base 0x%08lx)\n",
        (unsigned long) ep->ExceptionRecord->ExceptionCode,
        (unsigned long) ep->ExceptionRecord->ExceptionAddress,
        (unsigned long) (size_t) GetModuleHandle (NULL));
    fflush (stderr);
    return (EXCEPTION_EXECUTE_HANDLER);
}

__attribute__((constructor)) static void
cc1_install_filter (void)
{
    SetUnhandledExceptionFilter (cc1_exception_filter);
}

/* cccp.c（gcc-2.3.3 的独立 cpp）把 errno 当作普通全局变量
   （extern int errno;），并直接用 sys_nerr / sys_errlist 打印错误；
   mingw 的 errno 是 (*_errno()) 宏、也没有 sys_errlist。这里补上符号，
   sys_nerr 置 0 让 cccp 走"不认识的 errno"分支（只影响错误措辞）。 */
#undef errno
#undef sys_nerr
#undef sys_errlist
int errno;
int sys_nerr = 0;
char *sys_errlist[] = { (char *) 0 };

char *index (const char *s, int c);
char *rindex (const char *s, int c);
int bcmp (const void *a, const void *b, size_t n);
void bcopy (const void *src, void *dst, size_t n);
void bzero (void *p, size_t n);
char *getwd (char *buf);
void *sbrk (int delta);

/* sbrk(0) 只在 toplev.c 的 -fprint-mem 诊断里用来取"堆顶"，返回 0 即可。 */
void *
sbrk (int delta)
{
    (void) delta;
    return ((void *) 0);
}

/* toplev.c 用 &environ 做数据段基址，只作显示用。
   mingw-w64 的头文件把 environ 映射到 __p__environ()，先撤销这个映射。 */
#undef environ
char **environ = (char **) 0;

char *
index (const char *s, int c)
{
    return ((char *) strchr (s, c));
}

char *
rindex (const char *s, int c)
{
    return ((char *) strrchr (s, c));
}

int
bcmp (const void *a, const void *b, size_t n)
{
    return (memcmp (a, b, n));
}

void
bcopy (const void *src, void *dst, size_t n)
{
    if (n)
        memmove (dst, src, n);
}

void
bzero (void *p, size_t n)
{
    if (n)
        memset (p, 0, n);
}

/* getpwd.c 用 getwd(buf)，buf 是它自己的 PATH_MAX 缓冲区。 */
char *
getwd (char *buf)
{
    return (_getcwd (buf, 4096));
}
