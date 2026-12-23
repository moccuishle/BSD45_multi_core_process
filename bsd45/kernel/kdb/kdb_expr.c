/*
 * kdb_expr.c - expression parser (from 4.3-Reno sys/kdb/kdb_expr.c).
 * i386 port: no VAX local-variable/stab support; everything else kept.
 */
#include "kdb.h"

unsigned	kdbdot;
unsigned	kdbdotinc;
unsigned	kdbadrval;
int		kdbadrflg;
unsigned	kdbcntval;
int		kdbcntflg;
unsigned	kdbexpv;
long		kdbditto;
char		kdbisymbol[1024];
char		*kdblp;
char		kdblastc, kdbpeekc;

extern const char *kdbBADSYM, *kdbBADVAR, *kdbBADKET, *kdbBADSYN;
extern const char *kdbNOCFN, *kdbNOADR, *kdbBADLOC;

static long
kdbround(long a, long b)
{
	long w;

	if (b == 0)
		return (a);
	w = (a / b) * b;
	if (a != w)
		w += b;
	return (w);
}

int
kdbexpr(int a)
{
	int rc;
	long lhs;

	(void)kdbrdc();
	kdblp--;
	rc = kdbterm(a);

	while (rc) {
		lhs = kdbexpv;
		switch ((int)kdbreadchar()) {
		case '+':
			(void)kdbterm(a | 1);
			kdbexpv += (unsigned)lhs;
			break;
		case '-':
			(void)kdbterm(a | 1);
			kdbexpv = (unsigned)lhs - kdbexpv;
			break;
		case '#':
			(void)kdbterm(a | 1);
			kdbexpv = (unsigned)kdbround(lhs, (long)kdbexpv);
			break;
		case '*':
			(void)kdbterm(a | 1);
			kdbexpv *= (unsigned)lhs;
			break;
		case '%':
			(void)kdbterm(a | 1);
			if (kdbexpv != 0)
				kdbexpv = (unsigned)lhs / kdbexpv;
			else
				kdbexpv = 0;
			break;
		case '&':
			(void)kdbterm(a | 1);
			kdbexpv &= (unsigned)lhs;
			break;
		case '|':
			(void)kdbterm(a | 1);
			kdbexpv |= (unsigned)lhs;
			break;
		case ')':
			if ((a & 2) == 0)
				kdberror(kdbBADKET);
			/* FALLTHROUGH */
		default:
			kdblp--;
			return (rc);
		}
	}
	return (rc);
}

int
kdbterm(int a)
{

	switch ((int)kdbreadchar()) {
	case '*':
		(void)kdbterm(a | 1);
		kdbexpv = kdbchkget((kdb_addr_t)kdbexpv, KDB_DSP);
		return (1);
	case '@':
		(void)kdbterm(a | 1);
		kdbexpv = kdbchkget((kdb_addr_t)kdbexpv, KDB_ISP);
		return (1);
	case '-':
		(void)kdbterm(a | 1);
		kdbexpv = (unsigned)(-(long)kdbexpv);
		return (1);
	case '~':
		(void)kdbterm(a | 1);
		kdbexpv = ~kdbexpv;
		return (1);
	case '#':
		(void)kdbterm(a | 1);
		kdbexpv = !kdbexpv;
		return (1);
	case '(':
		(void)kdbexpr(2);
		if (*kdblp != ')')
			kdberror(kdbBADSYN);
		kdblp++;
		return (1);
	}
	kdblp--;
	return (kdbitem(a));
}

int
kdbitem(int a)
{
	int base, d, regptr;
	char savc;
	unsigned symval;

	(void)kdbreadchar();
	if (kdbsymchar(0)) {
		kdbreadsym();
		if (kdblastc == '.') {
			/* local variable lookup would follow; not on i386 */
			kdberror(kdbNOCFN);
		} else if (kdblookup(kdbisymbol, &symval) == 0)
			kdberror(kdbBADSYM);
		else
			kdbexpv = symval;
		kdblp--;
		return (1);
	}
	if (kdbgetnum())
		return (1);
	switch ((int)kdblastc) {
	case '.':
		(void)kdbreadchar();
		if (kdbsymchar(0)) {
			kdberror(kdbBADLOC);
		} else
			kdbexpv = kdbdot;
		kdblp--;
		break;
	case '"':
		kdbexpv = (unsigned)kdbditto;
		break;
	case '+':
		kdbexpv = (unsigned)kdbinkdot(kdbdotinc);
		break;
	case '^':
		kdbexpv = (unsigned)kdbinkdot(-(long)kdbdotinc);
		break;
	case '<':
		savc = kdbrdc();
		if ((regptr = kdbgetreg(savc)) != -1) {
			/* kdbgetreg walks the remaining register name; the
			 * returned "pointer" is the field offset encoded as
			 * a pointer value from kdbreglist - see print.c */
			kdbexpv = *(unsigned *)(unsigned)regptr;
		} else if ((base = kdbvarchk(savc)) != -1)
			kdbexpv = kdbvar[base];
		else
			kdberror(kdbBADVAR);
		break;
	case '\'':
		d = 4;
		kdbexpv = 0;
		while (kdbquotchar()) {
			if (d--) {
				kdbexpv <<= 8;
				kdbexpv |= (unsigned char)kdblastc;
			} else
				kdberror(kdbBADSYN);
		}
		break;
	default:
		if (a)
			kdberror(kdbNOADR);
		kdblp--;
		return (0);
	}
	return (1);
}

/* service routines for expression reading */
int
kdbgetnum(void)
{
	int base, d, frpt;

	if (!kdb_isdigit((unsigned char)kdblastc))
		return (0);
	base = kdbradix;
	if (base < 0)
		base = -base;
	kdbexpv = 0;
	while (base > 10 ? kdb_isxdigit((unsigned char)kdblastc) :
	    kdb_isdigit((unsigned char)kdblastc)) {
		unsigned m = KDB_MAXINT / (unsigned)base;

		if (kdbexpv > m)
			kdbexpv = (kdbexpv - m) * (unsigned)base + m * (unsigned)base;
		else
			kdbexpv *= (unsigned)base;
		if ((d = kdbconvdig((unsigned char)kdblastc)) >= base || d < 0)
			kdberror(kdbBADSYN);
		kdbexpv += (unsigned)d;
		(void)kdbreadchar();
		if (kdbexpv == 0) {
			if (kdblastc == 'x' || kdblastc == 'X') {
				base = 16;
				(void)kdbreadchar();
			} else if (kdblastc == 't' || kdblastc == 'T') {
				base = 10;
				(void)kdbreadchar();
			} else if (kdblastc == 'o' || kdblastc == 'O') {
				base = 8;
				(void)kdbreadchar();
			}
		}
	}
	if (kdblastc == '.' && (base == 10 || kdbexpv == 0)) {
		frpt = 0;
		base = 10;
		while (kdb_isdigit((unsigned char)kdbreadchar())) {
			if (frpt)
				continue;
			frpt++;
			if (kdblastc - '0' >= 5)
				kdbexpv++;
		}
	}
	kdbpeekc = kdblastc;
	return (1);
}

void
kdbreadsym(void)
{
	char *p;

	p = kdbisymbol;
	do {
		if (p < &kdbisymbol[sizeof(kdbisymbol) - 1])
			*p++ = kdblastc;
		(void)kdbreadchar();
	} while (kdbsymchar(1));
	*p = 0;
}

int
kdbconvdig(int c)
{

	if (kdb_isdigit(c))
		return (c - '0');
	if (c >= 'a' && c <= 'f')
		return (c - 'a' + 10);
	if (c >= 'A' && c <= 'F')
		return (c - 'A' + 10);
	return (-1);
}

int
kdbsymchar(int dig)
{

	if (kdblastc == '\\') {
		(void)kdbreadchar();
		return (1);
	}
	if (kdblastc == '~')
		return (0);
	return (kdb_isalpha((unsigned char)kdblastc) || kdblastc == '_' ||
	    (dig && kdb_isdigit((unsigned char)kdblastc)) ||
	    kdblastc == '.');
}

int
kdbvarchk(int name)
{

	if (kdb_isdigit(name))
		return (name - '0');
	if (kdb_isalpha(name)) {
		if (name >= 'a' && name <= 'z')
			return (name - 'a' + 10);
		return (name - 'A' + 10);
	}
	return (-1);
}

int
kdbeqsym(const char *s1, const char *s2, int c)
{

	if (kdbstreq(s1, s2))
		return (1);
	if (s1[0] == c && kdbstreq(s1 + 1, s2))
		return (1);
	return (0);
}

int
kdbstreq(const char *s1, const char *s2)
{

	while (*s1 == *s2++) {
		if (*s1++ == '\0')
			return (1);
	}
	return (0);
}
