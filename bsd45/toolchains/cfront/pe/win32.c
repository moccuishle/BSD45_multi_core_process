/*
 * win32.c -- minimal BSD style runtime for the pcc built cfront 1.0.
 *
 * cfront 1.0 was written for a PDP-11/VAX style libc:
 *
 *	struct _iobuf { int _cnt; char *_ptr; char *_base; char _flag; char _file; }
 *	extern struct _iobuf _iob[20];		- stdin/stdout/stderr + 17 files
 *	extern char _ctype[];			- isalpha() & co. index _ctype[c+1]
 *	extern char *sbrk();
 *
 * and its lexer uses the getc()/putc() macros, which poke at the FILE
 * structure directly.  The msvcrt FILE has a completely different layout,
 * so the whole stdio layer used by the compiler is reimplemented here on
 * top of the low level _read/_write/_open/_close calls.  The symbols come
 * out with the leading underscore pcc adds to every external name, so the
 * compiler's "_fopen" lands exactly on the fopen() defined below.
 */

#include <stdarg.h>

/* ---- msvcrt low level entry points (names need a leading underscore) -- */

int	read(int, void *, unsigned)		__asm__("_read");
int	write(int, const void *, unsigned)	__asm__("_write");
int	open(const char *, int, ...)		__asm__("_open");
int	close(int)				__asm__("_close");
int	vsprintf(char *, const char *, va_list)	__asm__("_vsprintf");

/* import thunks appear as data symbols:  __imp__<name> */
extern void (*__imp__exit)(int)			__asm__("__imp__exit");

void * __attribute__((stdcall))
	VirtualAlloc(void *, unsigned long, unsigned long, unsigned long);

#define MEM_COMMIT	0x1000
#define MEM_RESERVE	0x2000
#define PAGE_READWRITE	4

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

struct _iobuf _iob[NFILE] = {
	{ 0, filebuf[0], filebuf[0], _IOREAD, 0 },
	{ 0, filebuf[1], filebuf[1], _IOWRT,  1 },
	{ 0, filebuf[2], filebuf[2], _IOWRT,  2 },
	};

/* one character of pushback per stream, used when the buffer is empty */
static int	pbc[NFILE];
static char	pbv[NFILE];

static int
fdslot(struct _iobuf *f)
	{
	if (f >= &_iob[0] && f < &_iob[NFILE]) {
		int n = (int)(f - _iob);
		return (n);
		}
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

struct _iobuf *
fopen(const char *name, const char *mode)
	{
	int flags, fd, i;

	switch (*mode) {
	case 'r':
		flags = 0x8000;
		if (mode[1] == '+')
			flags |= 0x0002;
		break;
	case 'w':
		flags = 0x8000 | 0x0100 | 0x0200 | 0x0001;
		if (mode[1] == '+')
			flags = 0x8000 | 0x0100 | 0x0200 | 0x0002;
		break;
	case 'a':
		flags = 0x8000 | 0x0100 | 0x0008 | 0x0001;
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

static char fmtbuf[1 << 22];

int
fprintf(struct _iobuf *f, const char *fmt, ...)
	{
	va_list ap;
	char *p;

	va_start(ap, fmt);
	vsprintf(fmtbuf, fmt, ap);
	va_end(ap);
	for (p = fmtbuf; *p; p++)
		putch(f, *p);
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
		}
	else {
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

static int
isspace_(int c)
	{
	return (c == ' ' || c == '\t' || c == '\n' || c == '\v' ||
		c == '\f' || c == '\r');
	}

#define MAXSCAN 1024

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
		while (*p >= '0' && *p <= '9') {
			width = width * 10 + (*p - '0');
			p++;
			}
		if (*p == 'l')
			p++;
		switch (*p) {
		case 's':
			s = va_arg(ap, char *);
			n = 0;
			while ((c = getch(f)) != -1 && !isspace_(c) &&
			    (width == 0 || n < width))
				s[n++] = (char)c;
			if (c != -1)
				ungetc(c, f);
			s[n] = '\0';
			if (n == 0)
				goto done;
			assigned++;
			break;

		case 'd':
			while ((c = getch(f)) != -1 && isspace_(c))
				;
			sign = 1;
			if (c == '-') {
				sign = -1;
				c = getch(f);
				}
			else if (c == '+')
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

static void
flushall(void)
	{
	int i;

	for (i = 0; i < NFILE; i++)
		if (_iob[i]._flag & _IOWRT)
			flushio(&_iob[i]);
	}

int atexit(void (*)(void))			__asm__("_atexit");

/* cfront's exit() is redirected here so the stdio buffers above get
 * written out before the process really goes away */
void
cf_exit(int code)
	{
	flushall();
	__imp__exit(code);
	}

/* ------------------------------------------------------------ sbrk */

#define HEAPSIZE 0x40000000UL	/* 1 GB of reserved address space */

static char *	heapbase;
static unsigned long heapused;
static unsigned long heapcommit;

void *
sbrk(long inc)
	{
	unsigned long need, want;
	char *p;

	if (heapbase == 0) {
		heapbase = VirtualAlloc(0, HEAPSIZE, MEM_RESERVE, PAGE_READWRITE);
		if (heapbase == 0)
			return ((void *)-1);
		}
	if (inc <= 0)
		return ((void *)-1);
	need = heapused + (unsigned long)inc;
	if (need > HEAPSIZE)
		return ((void *)-1);
	if (need > heapcommit) {
		want = (need + 0xFFFFFUL) & ~0xFFFFFUL;
		if (want > HEAPSIZE)
			want = HEAPSIZE;
		if (VirtualAlloc(heapbase + heapcommit, want - heapcommit,
		    MEM_COMMIT, PAGE_READWRITE) == 0)
			return ((void *)-1);
		heapcommit = want;
		}
	p = heapbase + heapused;
	heapused = need;
	return (p);
	}

/* ------------------------------------------------------------ ctype */

char _ctype[257];

void trace(int);

static void __attribute__((constructor))
ctinit(void)
	{
	int c;

	write(2, "[C]", 3);
	trace(0);
	for (c = 0; c < 256; c++) {
		int m = 0;

		if (c < 32) {
			m = 0040;			/* _C */
			if (c == '\t' || c == '\n' || c == '\v' ||
			    c == '\f' || c == '\r')
				m |= 0010;		/* _S */
			}
		else if (c == ' ')
			m = 0010 | 0100;		/* _S|_B */
		else if (c >= '0' && c <= '9')
			m = 0004 | 0200;		/* _N|_X */
		else if (c >= 'A' && c <= 'Z')
			m = 0001 | (c <= 'F' ? 0200 : 0);	/* _U|_X */
		else if (c >= 'a' && c <= 'z')
			m = 0002 | (c <= 'f' ? 0200 : 0);	/* _L|_X */
		else if (c == 127)
			m = 0040;			/* _C */
		else if (c > 32 && c < 127)
			m = 0020;			/* _P */
		_ctype[c + 1] = (char)m;
		}
	_ctype[0] = 0;
	atexit(flushall);
	}

/* temporary debugging aid */
void
trace(int n)
	{
	char b[4];
	int fd;

	b[0] = 'T';
	b[1] = (char)('0' + n);
	b[2] = '\n';
	b[3] = 0;
	fd = open("C:\\Users\\Administrator\\Desktop\\cfront\\extract\\trace.log",
	    0x8000 | 0x0100 | 0x0008 | 0x0001, 0666);
	if (fd >= 0) {
		write(fd, b, 3);
		close(fd);
		write(2, "[O]", 3);
		}
	else
		write(2, "[E]", 3);
	}
