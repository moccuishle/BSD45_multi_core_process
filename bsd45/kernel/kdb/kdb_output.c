/*
 * kdb_output.c - console output and kdb's formatted print
 * (rewritten from 4.3-Reno sys/kdb/kdb_output.c; same format language).
 */
#include "kdb.h"

/* GCC builtins; the mingw <stdarg.h> is only an include_next stub (see glue.c) */
typedef __builtin_va_list	va_list;
#define	va_start(ap, last)	__builtin_va_start(ap, last)
#define	va_arg(ap, type)	__builtin_va_arg(ap, type)
#define	va_end(ap)		__builtin_va_end(ap)

static int
kdb_strlen(const char *s)
{
	int n = 0;

	while (s[n])
		n++;
	return (n);
}

long	kdbmaxpos = KDB_MAXPOS;
int	kdbradix = 16;
static int kdb_col;

static void kdb_fmtnum(unsigned long v, int base, int is_signed,
    int width, int prec, int left);

void
kdbwrite(const char *cp, int len)
{
	int c;

	while (len-- > 0) {
		c = (unsigned char)*cp++;
		if (c == '\n')
			kdb_serial_putc('\r');
		kdb_serial_putc(c);
	}
}

void
kdbprintc(int c)
{

	if (c == 0)
		return;
	if (c == '\t') {
		do {
			kdbwrite(" ", 1);
			kdb_col++;
		} while (kdb_col & 7);
		return;
	}
	if (c == '\n') {
		kdbwrite("\n", 1);
		kdb_col = 0;
		return;
	}
	if (c == '\b') {
		if (kdb_col > 0)
			kdb_col--;
	} else
		kdb_col++;
	{
		char ch = (char)c;
		kdbwrite(&ch, 1);
	}
}

void
kdbflushbuf(void)
{
}

int
kdbcharpos(void)
{

	return (kdb_col);
}

void
kdbendline(void)
{

	if (kdbmaxpos <= kdb_col)
		kdbwrite("\n", 1), kdb_col = 0;
}

/*
 * Note: unlike the Reno original, which relied on the old K&R
 * "walk the argument list with &a1" trick, this uses true varargs.
 * The format language is the same: %d %u %o %x %q %z %R %D %U %O %Q
 * %X %Z %Y %c %s %t %T %m %M, with optional -left, width and .prec.
 */
void
kdbprintf(const char *fmt, ...)
{
	va_list ap;
	const char *p;
	int c, left, width, prec;
	unsigned long lx;

	va_start(ap, fmt);
	for (p = fmt; *p; p++) {
		if (*p != '%') {
			kdbprintc((unsigned char)*p);
			continue;
		}
		p++;
		left = 0;
		if (*p == '-') {
			left = 1;
			p++;
		}
		width = 0;
		while (kdb_isdigit(*p)) {
			width = width * 10 + (*p - '0');
			p++;
		}
		prec = -1;
		if (*p == '.') {
			p++;
			prec = 0;
			while (kdb_isdigit(*p)) {
				prec = prec * 10 + (*p - '0');
				p++;
			}
		}
		c = *p;
		if (c == 0)
			break;
		/* for-loop advances past the specifier character */

		switch (c) {
		case 'd':
			lx = (unsigned long)(int)va_arg(ap, int);
			goto num_signed;
		case 'D':
			lx = (unsigned long)va_arg(ap, unsigned long);
			goto num_signed;
		case 'q':
			lx = (unsigned long)(int)va_arg(ap, int);
			goto num_signed_oct;
		case 'Q':
			lx = (unsigned long)va_arg(ap, unsigned long);
			goto num_signed_oct;
		case 'z':
			lx = (unsigned long)(int)va_arg(ap, int);
			goto num_signed_hex;
		case 'Z':
			lx = (unsigned long)va_arg(ap, unsigned long);
			goto num_signed_hex;
		case 'u':
			lx = (unsigned long)(unsigned int)va_arg(ap, unsigned int);
			kdb_fmtnum(lx, 10, 0, width, prec, left);
			continue;
		case 'U':
			lx = (unsigned long)va_arg(ap, unsigned long);
			kdb_fmtnum(lx, 10, 0, width, prec, left);
			continue;
		case 'o':
			lx = (unsigned long)(unsigned int)va_arg(ap, unsigned int);
			kdb_fmtnum(lx, 8, 0, width, prec, left);
			continue;
		case 'O':
			lx = (unsigned long)va_arg(ap, unsigned long);
			kdb_fmtnum(lx, 8, 0, width, prec, left);
			continue;
		case 'x':
			lx = (unsigned long)(unsigned int)va_arg(ap, unsigned int);
			kdb_fmtnum(lx, 16, 0, width, prec, left);
			continue;
		case 'X':
		case 'Y':
			lx = (unsigned long)va_arg(ap, unsigned long);
			kdb_fmtnum(lx, 16, 0, width, prec, left);
			continue;
		case 'R':
			lx = (unsigned long)(unsigned int)va_arg(ap, unsigned int);
			kdb_fmtnum(lx, kdbradix < 0 ? -kdbradix : kdbradix,
			    0, width, prec, left);
			continue;
		case 'c':
			c = va_arg(ap, int);
			kdbprintc(c);
			continue;
		case 's': {
			const char *s = va_arg(ap, const char *);
			int n, pad;

			if (s == 0)
				s = "";
			n = kdb_strlen(s);
			if (prec >= 0 && prec < n)
				n = prec;
			pad = width > n ? width - n : 0;
			if (!left)
				while (pad-- > 0)
					kdbprintc(' ');
			while (n-- > 0)
				kdbprintc((unsigned char)*s++);
			if (left)
				while (pad-- > 0)
					kdbprintc(' ');
			continue;
		}
		case 't':
		case 'T': {
			int w = width;

			if (c == 'T')
				w = va_arg(ap, int);
			if (w > 0) {
				w -= kdbcharpos() % w;
				while (w-- > 0)
					kdbprintc(' ');
			}
			continue;
		}
		case 'm':
			while (width-- > 0)
				kdbprintc(' ');
			continue;
		case 'M': {
			int w = va_arg(ap, int);

			while (w-- > 0)
				kdbprintc(' ');
			continue;
		}
		default:
			kdbprintc('%');
			kdbprintc(c);
			continue;
		}
	num_signed:
		kdb_fmtnum(lx, 10, 1, width, prec, left);
		continue;
	num_signed_oct:
		kdb_fmtnum(lx, 8, 1, width, prec, left);
		continue;
	num_signed_hex:
		kdb_fmtnum(lx, 16, 1, width, prec, left);
		continue;
	}
	va_end(ap);
}

static void
kdb_fmtnum(unsigned long v, int base, int is_signed, int width, int prec,
    int left)
{
	char digs[40];
	int n = 0, neg = 0, pad;
	unsigned long u = v;

	if (base < 0)
		base = -base;
	if (base < 2 || base > 16)
		base = 16;
	if (is_signed && (int)v < 0) {
		neg = 1;
		u = (unsigned long)(-(long)(int)v);
	}
	if (u == 0)
		digs[n++] = '0';
	while (u != 0) {
		digs[n++] = "0123456789abcdef"[u % (unsigned)base];
		u /= (unsigned)base;
	}
	while (prec > n)
		digs[n++] = '0';
	if (neg)
		digs[n++] = '-';
	pad = width > n ? width - n : 0;
	if (!left)
		while (pad-- > 0)
			kdbprintc(' ');
	while (n > 0)
		kdbprintc(digs[--n]);
	if (left)
		while (pad-- > 0)
			kdbprintc(' ');
}
