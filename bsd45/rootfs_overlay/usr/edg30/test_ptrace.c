#include <stdio.h>
#include <unistd.h>
extern int errno;
extern int __syscall0(int);
extern int __syscall3(int, int, int, int);
int main()
{
    int fds[2], r;
    unsigned t0, dt;
    char b[4];
    errno = 0;
    r = pipe(fds);
    printf("pipe r=%d fds=%d,%d errno=%d\n", r, fds[0], fds[1], errno);
    r = __syscall3(470, fds[0], 1, 0);
    printf("poll empty=%d\n", r);
    t0 = (unsigned)__syscall0(430);
    while (1) {
        dt = (unsigned)__syscall0(430) - t0;
        if (dt >= 10) break;
        __syscall3(444, 0, 0, 0);
    }
    printf("after ticks=%u poll=%d\n", dt, __syscall3(470, fds[0], 1, 0));
    r = (int)write(fds[1], "abcd", 4);
    printf("write=%d\n", r);
    printf("poll data=%d\n", __syscall3(470, fds[0], 1, 0));
    r = (int)read(fds[0], b, 4);
    printf("read r=%d b=%c%c%c%c\n", r, b[0], b[1], b[2], b[3]);
    return 0;
}
