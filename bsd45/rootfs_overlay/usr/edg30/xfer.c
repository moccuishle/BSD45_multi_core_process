#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

static int read_line(int fd, char *buf, int max)
{
    int n = 0;
    for (;;) {
        char c;
        int r = read(fd, &c, 1);
        if (r < 0)
            return 0;
        if (r == 0)
            continue;
        if (c == '\r')
            continue;
        if (c == '\n')
            break;
        if (n + 1 < max)
            buf[n++] = c;
    }
    buf[n] = 0;
    return 1;
}

static int hexval(char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'a' && c <= 'f')
        return c - 'a' + 10;
    if (c >= 'A' && c <= 'F')
        return c - 'A' + 10;
    return -1;
}

int main(int argc, char **argv)
{
    char line[1024];
    char path[512];
    unsigned int total = 0, done = 0, i;
    int fd, n, hi, lo, pos;

    (void)argc;
    (void)argv;
    write(1, "XFER_READY\n", 11);
    if (!read_line(0, line, sizeof(line)))
        goto fail;
    if (line[0] != 'X' || line[1] != 'F' || line[2] != 'E' || line[3] != 'R' ||
        line[4] != ' ')
        goto fail;
    pos = 5;
    if (line[pos] < '0' || line[pos] > '9')
        goto fail;
    while (line[pos] >= '0' && line[pos] <= '9') {
        total = total * 10 + (unsigned int)(line[pos] - '0');
        pos++;
    }
    if (line[pos] != ' ')
        goto fail;
    pos++;
    n = 0;
    while (line[pos] && n < (int)sizeof(path) - 1)
        path[n++] = line[pos++];
    path[n] = 0;
    if (n == 0 || line[pos] != 0)
        goto fail;

    fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if (fd < 0)
        goto fail;

    while (done < total) {
        char out[256];
        int outn = 0;
        if (!read_line(0, line, sizeof(line))) {
            close(fd);
            goto fail;
        }
        for (i = 0; line[i] && line[i + 1]; i += 2) {
            hi = hexval(line[i]);
            lo = hexval(line[i + 1]);
            if (hi < 0 || lo < 0) {
                close(fd);
                goto fail;
            }
            out[outn++] = (char)((hi << 4) | lo);
            if (outn == (int)sizeof(out)) {
                if (write(fd, out, outn) != outn) {
                    close(fd);
                    goto fail;
                }
                done += (unsigned int)outn;
                outn = 0;
            }
        }
        if (outn > 0) {
            if (write(fd, out, outn) != outn) {
                close(fd);
                goto fail;
            }
            done += (unsigned int)outn;
        }
        if (done > total) {
            close(fd);
            goto fail;
        }
    }
    close(fd);
    write(1, "XFER_DONE\n", 10);
    return 0;

fail:
    write(1, "XFER_ERR\n", 9);
    return 1;
}
