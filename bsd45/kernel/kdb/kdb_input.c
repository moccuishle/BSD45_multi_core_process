/*
 * kdb_input.c - command line input and editing (from 4.3-Reno).
 */
#include "kdb.h"

char	kdbline[KDB_LINSIZ];
char	*kdblp;
char	kdbpeekc;
char	kdblastc = KDB_EOR;

int
kdbeol(int c)
{

	return (c == KDB_EOR || c == ';');
}

int
kdbrdc(void)
{

	do {
		(void)kdbreadchar();
	} while (kdblastc == KDB_SP || kdblastc == KDB_TB);
	return (kdblastc);
}

int
kdbreadchar(void)
{
	static const char erase[] = "\b \b";

	if (kdblp == 0) {
		kdblp = kdbline;
		do {
			*kdblp = (char)kdbreadc();
			if (kdbmkfault)
				kdberror((const char *)0);
			switch (*kdblp) {
			case KDB_CTRL('h'):
			case 0177:
				if (kdblp > kdbline) {
					kdbwrite(erase, 3);
					kdblp--;
				}
				break;
			case KDB_CTRL('u'):
				while (kdblp > kdbline) {
					kdbwrite(erase, 3);
					kdblp--;
				}
				break;
			case KDB_CTRL('r'):
				kdbwrite("^R\n", 3);
				if (kdblp > kdbline)
					kdbwrite(kdbline, kdblp - kdbline);
				break;
			case KDB_CTRL('w'):
				if (kdblp <= kdbline)
					break;
				do {
					if (!kdb_isspace((unsigned char)kdblp[-1]))
						goto erasenb;
					kdbwrite(erase, 3);
				} while (--kdblp > kdbline);
			erasenb:
				while (kdblp > kdbline &&
				    !kdb_isspace((unsigned char)kdblp[-1])) {
					kdbwrite(erase, 3);
					kdblp--;
				}
				break;
			default:
				kdbecho(*kdblp);
				kdblp++;
				break;
			}
		} while (kdblp == kdbline || kdblp[-1] != KDB_EOR);
		*kdblp = 0;
		kdblp = kdbline;
	}
	if ((kdblastc = kdbpeekc) != 0)
		kdbpeekc = 0;
	else if ((kdblastc = *kdblp) != 0)
		kdblp++;
	return (kdblastc);
}

void
kdbecho(int c)
{
	char buf[2];

	if (c == 0177 || (c < KDB_SP && c != KDB_TB && c != KDB_EOR)) {
		buf[0] = '^';
		buf[1] = c ^ 0100;
		kdbwrite(buf, 2);
	} else {
		buf[0] = (char)c;
		kdbwrite(buf, 1);
	}
}

int
kdbnextchar(void)
{

	if (kdbeol(kdbrdc())) {
		kdblp--;
		return (0);
	}
	return (kdblp ? (unsigned char)kdblastc : kdblastc);
}

int
kdbquotchar(void)
{

	if (kdbreadchar() == '\\')
		return ((unsigned char)kdbreadchar());
	if (kdblastc == '\'')
		return (0);
	return ((unsigned char)kdblastc);
}

void
kdbgetformat(char *deformat)
{
	char *fptr;
	int quote;

	fptr = deformat;
	quote = 0;
	while (quote ? kdbreadchar() != KDB_EOR : !kdbeol(kdbreadchar())) {
		if (fptr < deformat + 400)
			*fptr++ = kdblastc;
		if (kdblastc == '"')
			quote = ~quote;
	}
	kdblp--;
	if (fptr != deformat)
		*fptr = '\0';
}
