/*
 * cfront_rt.c - the v7 style C runtime that cfront 1.0 expects.
 *
 * cfront was generated from C++ sources written for a PDP-11/VAX libc:
 *
 *	struct _iobuf { int _cnt; char *_ptr; char *_base; char _flag; char _file; }
 *	extern struct _iobuf _iob[20];		stdin/stdout/stderr + 17 files
 *	extern char _ctype[];			isalpha() and friends index _ctype[c+1]
 *
 * its lexer uses the getc()/putc() macros, which poke at the FILE structure
 * directly, so the 4.4BSD stdio (a completely different __sFILE layout, with
 * __srefill/__sflush instead of _filbuf/_flsbuf) cannot serve it.  The whole
 * stdio layer the compiler uses is therefore supplied here, on top of the
 * BSD45 libc read/write/open/close primitives.  Everything else - sbrk,
 * strcmp, strcpy, strlen, exit - comes from libc.
 */
#include <stdarg.h>

/* ---- BSD45 libc primitives (same names the libc objects define) ------ */

int	read(int, void *, unsigned);
int	write(int, const void *, unsigned);
int	open(const char *, int, ...);
int	close(int);
void	exit(int);

/* cfront 1.2 calls calloc() when it makes its name tables; the libc subset
 * in the guest has only malloc, so build it here. */
void	*memset(void *, int, unsigned);
void	*malloc(unsigned);

void *
calloc(unsigned n, unsigned sz)
	{
	unsigned t = n * sz;
	char *p = malloc(t);

	if (p) memset(p, 0, t);
	return p;
	}

/* ------------------------------------------------------------ the FILE */

#define BUFSIZ		1024
#define NFILE		20

#define _IOREAD		0001
#define _IOWRT		0002
#define _IONBF		0004
#define _IOMYBUF	0010
#define _IOEOF		0020
#define _IOERR		0040
#define _IOLBF		0100

struct _iobuf {
	int	_cnt;
	char *	_ptr;
	char *	_base;
	char	_flag;
	char	_file;
};

static char filebuf[NFILE][BUFSIZ];

/* stderr is unbuffered, exactly as in v7, so diagnostics appear at once */
struct _iobuf _iob[NFILE] = {
	{ 0, filebuf[0], filebuf[0], _IOREAD, 0 },
	{ 0, filebuf[1], filebuf[1], _IOWRT,  1 },
	{ 0, filebuf[2], filebuf[2], _IOWRT | _IONBF, 2 },
	};

/* one character of pushback per stream, used when the buffer is empty */
static int	pbc[NFILE];
static char	pbv[NFILE];

static int
fdslot(struct _iobuf *f)
{
	if (f >= &_iob[0] && f < &_iob[NFILE])
		return ((int)(f - _iob));
	return (-1);
}

static void
flushio(struct _iobuf *f)
{
	int n;

	if (f->_flag & _IONBF) {
		f->_cnt = 0;
		return;
	}
	n = f->_ptr - f->_base;
	if (n > 0)
		write(f->_file, f->_base, (unsigned)n);
	f->_ptr = f->_base;
	f->_cnt = BUFSIZ;
}

int
_flsbuf(int c, struct _iobuf *f)
{
	int n;

	if (f->_flag & _IONBF) {
		char ch = (char)c;

		write(f->_file, &ch, 1);
		return (c & 0377);
	}
	if (f->_base == 0)
		return (-1);
	n = f->_ptr - f->_base;
	if (n > 0)
		write(f->_file, f->_base, (unsigned)n);
	f->_ptr = f->_base;
	f->_cnt = BUFSIZ;
	*f->_ptr++ = (char)c;
	f->_cnt--;
	return (c & 0377);
}

int
_filbuf(struct _iobuf *f)
{
	int s, n;

	s = fdslot(f);
	if (s >= 0 && pbc[s]) {
		pbc[s] = 0;
		return (pbv[s] & 0377);
	}
	if (f->_flag & _IONBF) {
		unsigned char ch;

		if (read(f->_file, &ch, 1) != 1) {
			f->_flag |= _IOEOF;
			return (-1);
		}
		return (ch);
	}
	n = read(f->_file, f->_base, BUFSIZ);
	if (n <= 0) {
		f->_flag |= _IOEOF;
		f->_cnt = 0;
		f->_ptr = f->_base;
		return (-1);
	}
	f->_ptr = f->_base;
	f->_cnt = n - 1;
	return ((unsigned char)*f->_ptr++);
}

static void
putch(struct _iobuf *f, int c)
{
	if (f->_cnt > 0) {
		*f->_ptr++ = (char)c;
		f->_cnt--;
		return;
	}
	_flsbuf(c, f);
}

static int
getch(struct _iobuf *f)
{
	int s = fdslot(f);

	if (s >= 0 && pbc[s]) {
		pbc[s] = 0;
		return (pbv[s]);
	}
	if (f->_cnt > 0) {
		f->_cnt--;
		return ((unsigned char)*f->_ptr++);
	}
	return (_filbuf(f));
}

/* ------------------------------------------------------- fopen/calls */

struct _iobuf *
fopen(const char *name, const char *mode)
{
	int flags, fd, i;

	switch (*mode) {
	case 'r':
		flags = (mode[1] == '+') ? 2 : 0;			/* O_RDWR : O_RDONLY */
		break;
	case 'w':
		flags = 0x600 | ((mode[1] == '+') ? 2 : 1);	/* O_CREAT|O_TRUNC */
		break;
	case 'a':
		flags = 0x200 | 0x8 | ((mode[1] == '+') ? 2 : 1);	/* O_APPEND */
		break;
	default:
		return (0);
	}

	fd = open(name, flags, 0666);
	if (fd < 0)
		return (0);

	for (i = 3; i < NFILE; i++)
		if (_iob[i]._flag == 0)
			break;
	if (i == NFILE) {
		close(fd);
		return (0);
	}
	_iob[i]._cnt = 0;
	_iob[i]._ptr = filebuf[i];
	_iob[i]._base = filebuf[i];
	_iob[i]._flag = (*mode == 'r' ? _IOREAD : _IOWRT) | _IOMYBUF;
	_iob[i]._file = (char)fd;
	return (&_iob[i]);
}

int
fclose(struct _iobuf *f)
{
	int s;

	if (f == 0 || (s = fdslot(f)) < 0)
		return (-1);
	if (f->_flag & _IOWRT)
		flushio(f);
	close(f->_file);
	f->_flag = 0;
	f->_cnt = 0;
	pbc[s] = 0;
	return (0);
}

int
fputs(const char *s, struct _iobuf *f)
{
	while (*s)
		putch(f, *s++);
	return (0);
}

int
fflush(struct _iobuf *f)
{
	int i;

	if (f != 0) {
		flushio(f);
		return (0);
	}
	for (i = 0; i < NFILE; i++)
		if (_iob[i]._flag & _IOWRT)
			flushio(&_iob[i]);
	return (0);
}

int
setbuf(struct _iobuf *f, char *buf)
{
	if (f == 0)
		return (0);
	f->_cnt = 0;
	if (buf == 0) {
		f->_flag |= _IONBF;
		f->_base = f->_ptr = 0;
	} else {
		f->_flag &= ~_IONBF;
		f->_base = f->_ptr = buf;
	}
	return (0);
}

int
ungetc(int c, struct _iobuf *f)
{
	int s;

	if (c < 0)
		return (-1);
	if (f->_flag & _IOREAD) {
		if (f->_ptr > f->_base) {
			--f->_ptr;
			++f->_cnt;
			return (c);
		}
		s = fdslot(f);
		if (s >= 0) {
			pbv[s] = (char)c;
			pbc[s] = 1;
			return (c);
		}
	}
	return (-1);
}

/* ------------------------------------------------------------ printf */

struct sink {
	struct _iobuf *	f;
	char *		p;
};

static void
emit(struct sink *s, int c)
{
	if (s->p)
		*s->p++ = (char)c;
	else
		putch(s->f, c);
}

static int
padout(struct sink *s, const char *p, int len, int width, int left, char fill)
{
	int n = 0, k;

	if (!left)
		for (k = len; k < width; k++) {
			emit(s, fill);
			n++;
		}
	for (k = 0; k < len; k++) {
		emit(s, p[k]);
		n++;
	}
	if (left)
		for (k = len; k < width; k++) {
			emit(s, ' ');
			n++;
		}
	return (n);
}

static int
utostr(unsigned v, int base, int upper, char *e)
{
	static const char low[] = "0123456789abcdef";
	static const char up[] = "0123456789ABCDEF";
	const char *digits = upper ? up : low;
	char *p = e;

	do {
		*--p = digits[v % base];
		v /= base;
	} while (v);
	return ((int)(e - p));
}

static int
vfmt(struct sink *s, const char *fmt, va_list ap)
{
	int n = 0;

	for (; *fmt; fmt++) {
		char buf[32];
		char *p;
		const char *str;
		unsigned uv;
		int len, width, left, zero, neg, base, upper;

		if (*fmt != '%') {
			emit(s, *fmt);
			n++;
			continue;
		}
		fmt++;
		if (*fmt == '%') {
			emit(s, '%');
			n++;
			continue;
		}
		left = zero = width = 0;
		for (; *fmt; fmt++) {
			if (*fmt == '-')
				left = 1;
			else if (*fmt == '0')
				zero = 1;
			else
				break;
		}
		while (*fmt >= '0' && *fmt <= '9')
			width = width * 10 + (*fmt++ - '0');
		if (*fmt == 'l' || *fmt == 'h')
			/* i386: int and long are the same width */
			fmt++;
		if (*fmt == 0)
			break;
		switch (*fmt) {
		case 'c':
			buf[0] = (char)va_arg(ap, int);
			n += padout(s, buf, 1, width, left, ' ');
			break;
		case 's':
			str = va_arg(ap, const char *);
			if (str == 0)
				str = "(null)";
			for (len = 0; str[len]; len++)
				;
			n += padout(s, str, len, width, left, ' ');
			break;
		case 'd':
		case 'i':
			uv = (unsigned)va_arg(ap, int);
			neg = 0;
			if ((int)uv < 0) {
				neg = 1;
				uv = (unsigned)(-(int)uv);
			}
			p = buf + sizeof(buf);
			len = utostr(uv, 10, 0, p);
			p -= len;
			if (neg)
				*--p = '-';
			n += padout(s, p, len + neg, width, left, zero ? '0' : ' ');
			break;
		case 'u':
			uv = (unsigned)va_arg(ap, int);
			base = 10;
			upper = 0;
			goto unum;
		case 'o':
			uv = (unsigned)va_arg(ap, int);
			base = 8;
			upper = 0;
			goto unum;
		case 'x':
			uv = (unsigned)va_arg(ap, int);
			base = 16;
			upper = 0;
			goto unum;
		case 'X':
			uv = (unsigned)va_arg(ap, int);
			base = 16;
			upper = 1;
		unum:
			p = buf + sizeof(buf);
			len = utostr(uv, base, upper, p);
			p -= len;
			n += padout(s, p, len, width, left, zero ? '0' : ' ');
			break;
		default:
			emit(s, '%');
			emit(s, *fmt);
			n += 2;
			break;
		}
	}
	return (n);
}

int
fprintf(struct _iobuf *f, const char *fmt, ...)
{
	struct sink s;
	va_list ap;
	int n;

	s.f = f;
	s.p = 0;
	va_start(ap, fmt);
	n = vfmt(&s, fmt, ap);
	va_end(ap);
	return (n);
}

int
sprintf(char *str, const char *fmt, ...)
{
	struct sink s;
	va_list ap;
	int n;

	s.f = 0;
	s.p = str;
	va_start(ap, fmt);
	n = vfmt(&s, fmt, ap);
	va_end(ap);
	*s.p = 0;
	return (n);
}

/* cfront 2.0 uses printf() for its debug traces (dcl2.c, norm2.c) */
int
printf(const char *fmt, ...)
{
	struct sink s;
	va_list ap;
	int n;

	s.f = &_iob[1];
	s.p = 0;
	va_start(ap, fmt);
	n = vfmt(&s, fmt, ap);
	va_end(ap);
	return (n);
}

int
strncmp(const char *a, const char *b, unsigned n)
{
	while (n--) {
		if (*a != *b)
			return ((unsigned char)*a - (unsigned char)*b);
		if (*a == 0)
			return (0);
		a++;
		b++;
	}
	return (0);
}

int
vsprintf(char *str, const char *fmt, va_list ap)
{
	struct sink s;
	int n;

	s.f = 0;
	s.p = str;
	n = vfmt(&s, fmt, ap);
	*s.p = 0;
	return (n);
}

/* ------------------------------------------------------------ scanf */

static int
isspace_(int c)
{
	return (c == ' ' || c == '\t' || c == '\n' || c == '\v' ||
	    c == '\f' || c == '\r');
}

int
fscanf(struct _iobuf *f, const char *fmt, ...)
{
	va_list ap;
	const char *p;
	int assigned, c, width, n, any, v, sign;
	char *s;

	va_start(ap, fmt);
	assigned = 0;
	for (p = fmt; *p; p++) {
		if (isspace_(*p)) {
			while ((c = getch(f)) != -1 && isspace_(c))
				;
			if (c != -1)
				ungetc(c, f);
			continue;
		}
		if (*p != '%') {
			if ((c = getch(f)) == -1)
				break;
			if (c != *p) {
				ungetc(c, f);
				break;
			}
			continue;
		}
		p++;
		width = 0;
		while (*p >= '0' && *p <= '9')
			width = width * 10 + (*p++ - '0');
		if (*p == 'l')
			p++;
		switch (*p) {
		case 's':
			s = va_arg(ap, char *);
			n = 0;
			c = getch(f);
			while (c != -1 && !isspace_(c) && (width == 0 || n < width)) {
				s[n++] = (char)c;
				c = getch(f);
			}
			if (c != -1)
				ungetc(c, f);
			s[n] = '\0';
			if (n == 0)
				goto done;
			assigned++;
			break;

		case 'd':
			do {
				c = getch(f);
			} while (c != -1 && isspace_(c));
			sign = 1;
			if (c == '-') {
				sign = -1;
				c = getch(f);
			} else if (c == '+')
				c = getch(f);
			v = 0;
			any = 0;
			while (c >= '0' && c <= '9') {
				v = v * 10 + (c - '0');
				any = 1;
				c = getch(f);
			}
			if (c != -1)
				ungetc(c, f);
			if (!any)
				goto done;
			*va_arg(ap, int *) = v * sign;
			assigned++;
			break;

		case 'c':
			s = va_arg(ap, char *);
			c = getch(f);
			if (c == -1)
				goto done;
			*s = (char)c;
			assigned++;
			break;

		default:
			goto done;
		}
	}
done:
	va_end(ap);
	return (assigned);
}

/* ------------------------------------------------------------ exit/time */

static void
flushall(void)
{
	int i;

	for (i = 0; i < NFILE; i++)
		if (_iob[i]._flag & _IOWRT)
			flushio(&_iob[i]);
}

/* cfront's own exit() (lib/exit..c) is renamed to cf_exit and excluded from
 * the link; this one writes out the stdio buffers and then does a real
 * libc exit() */
void
cf_exit(int code)
{
	flushall();
	exit(code);
}

/* cfront prints "start time"/"stop time" with -t only; a fixed epoch is
 * plenty and keeps the timezone code out of the image (time() comes from
 * libc_sys.c) */
char *
ctime(const long *tp)
{
	static char s[] = "Thu Jan  1 00:00:00 1970\n";

	return (s);
}

/* libc_sys.c references yywrap() from its getopt-era code */
int
yywrap(void)
{
	return (1);
}

/* ------------------------------------------------------------ ctype */

/* v7 table: _U 01, _L 02, _N 04, _S 010, _P 020, _C 040, _B 0100, _X 0200 */
char _ctype[257] = {
	/*   0 */	0x00, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x28, 0x28, 0x28, 0x28, 0x28, 0x20,
	/*  16 */	0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20,
	/*  32 */	0x20, 0x48, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
	/*  48 */	0x10, 0x84, 0x84, 0x84, 0x84, 0x84, 0x84, 0x84, 0x84, 0x84, 0x84, 0x10, 0x10, 0x10, 0x10, 0x10,
	/*  64 */	0x10, 0x10, 0x81, 0x81, 0x81, 0x81, 0x81, 0x81, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
	/*  80 */	0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x10, 0x10, 0x10, 0x10,
	/*  96 */	0x10, 0x10, 0x82, 0x82, 0x82, 0x82, 0x82, 0x82, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02,
	/* 112 */	0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x10, 0x10, 0x10, 0x10,
	/* 128 */	0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	/* 144 */	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	/* 160 */	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	/* 176 */	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	/* 192 */	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	/* 208 */	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	/* 224 */	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	/* 240 */	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	/* 256 */	0x00,
};
