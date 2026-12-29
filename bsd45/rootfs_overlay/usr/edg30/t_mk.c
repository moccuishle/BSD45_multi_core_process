#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
extern int errno;
int main()
{
    char t[256];
    int fd, r;
    int e;
    mkdir("/mnt/tmp/dtest2", 0777);
    strcpy(t, "/mnt/tmp/dtest2/a.txt.XXXXXX");
    errno = 0;
    fd = mkstemp(t);
    e = errno;
    printf("mkstemp fd=%d t=%s errno=%d\n", fd, t, e);
    if (fd >= 0) {
        write(fd, "hi", 2);
        close(fd);
        errno = 0;
        r = rename(t, "/mnt/tmp/dtest2/a.txt");
        e = errno;
        printf("rename r=%d errno=%d\n", r, e);
        errno = 0;
        r = chmod("/mnt/tmp/dtest2/a.txt", 0644);
        e = errno;
        printf("chmod r=%d errno=%d\n", r, e);
    }
    return 0;
}
