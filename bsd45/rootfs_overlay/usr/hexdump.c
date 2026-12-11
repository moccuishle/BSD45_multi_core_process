/* hexdump.c - 打印文件指定区间的十六进制（guest 里没有 od/xxd），
 * 只用 open/lseek/read/write，不依赖 printf。
 * 用法: hd file [off] [len]   （off/len 为十进制） */
extern int open (const char *, int, ...);
extern long lseek (int, long, int);
extern int read (int, void *, int);
extern int write (int, const void *, int);
extern int close (int);

static char buf[512];
static const char hex[] = "0123456789abcdef";

static unsigned long
num (const char *s)
{
	unsigned long v = 0;

	while (*s >= '0' && *s <= '9')
		v = v * 10 + (unsigned long) (*s++ - '0');
	return v;
}

int
main (int argc, char **argv)
{
	int fd, n, i;
	unsigned long off = 0, len = 64;

	if (argc < 2) {
		write (2, "usage: hd file [off] [len]\n", 27);
		return 1;
	}
	if (argc > 2)
		off = num (argv[2]);
	if (argc > 3)
		len = num (argv[3]);
	if (len > sizeof buf)
		len = sizeof buf;

	fd = open (argv[1], 0);
	if (fd < 0) {
		write (2, "hd: cannot open\n", 16);
		return 1;
	}
	lseek (fd, (long) off, 0);
	n = read (fd, buf, (int) len);
	if (n <= 0) {
		write (2, "hd: read failed\n", 17);
		return 1;
	}
	for (i = 0; i < n; i++) {
		char o[3];

		o[0] = hex[((unsigned char) buf[i] >> 4) & 15];
		o[1] = hex[(unsigned char) buf[i] & 15];
		o[2] = ((i & 15) == 15 || i == n - 1) ? '\n' : ' ';
		write (1, o, 3);
	}
	close (fd);
	return 0;
}
