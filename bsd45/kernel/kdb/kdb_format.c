/*
 * kdb_format.c - memory/register format engine (from 4.3-Reno kdb_format.c).
 */
#include "kdb.h"

extern const char *kdbBADMOD, *kdbADWRAP;

static void kdbprintesc(int c);

/* Execute format string `ifp' icount times, moving kdbdot. */
void
kdbscanform(long icount, char *ifp, int itype, int ptype)
{
	char *fp;
	const char *nm;
	unsigned sa;
	int fcount, exact;
	long savdot;

	while (icount) {
		fp = ifp;
		savdot = kdbdot;
		exact = (kdbfindsym(kdbdot, ptype, &nm, &sa) == 0);
		if (exact && nm)
			kdbprintf("\n%s:%16t", nm);
		while (*fp && kdberrflg == 0) {
			if (kdb_isdigit((unsigned char)*fp)) {
				fcount = 0;
				while (kdb_isdigit((unsigned char)*fp)) {
					fcount = fcount * 10 + (*fp - '0');
					fp++;
				}
			} else
				fcount = 1;
			if (*fp == 0)
				break;
			fp = kdbexform(fcount, fp, itype, ptype);
		}
		kdbdotinc = kdbdot - savdot;
		kdbdot = savdot;
		if (kdberrflg) {
			if (icount < 0) {
				kdberrflg = 0;
				break;
			}
			kdberror(kdberrflg);
		}
		if (--icount)
			kdbdot = kdbinkdot(kdbdotinc);
		if (kdbmkfault)
			kdberror((const char *)0);
	}
}

char *
kdbexform(int fcount, char *ifp, int itype, int ptype)
{
	unsigned w, wx;
	long savdot;
	char *fp;
	int c, modifier, longpr, wordinc = 4;

	while (fcount > 0) {
		fp = ifp;
		c = (unsigned char)*fp;
		longpr = (c >= 'A' && c <= 'Z') || c == 'f' || c == '4' || c == 'p';
		if (itype != KDB_NSP && *fp != 'a') {
			wx = kdbget(kdbdot, itype);
			w = wx & 0xffff;
		} else {
			wx = w = kdbdot;
			if (itype == KDB_NSP &&
			    (c == 'b' || c == 'B' || c == 'c' || c == 'C' || c == '1'))
				w = wx & 0xff;
		}
		if (kdberrflg)
			return (fp);
		if (kdbmkfault)
			kdberror((const char *)0);
		kdbvar[0] = wx;
		modifier = *fp++;
		/* '^' rewinds by the previous data format's width */
		if (modifier == '^')
			kdbdotinc = wordinc;
		else {
			kdbdotinc = (longpr ? 4 : 2);
			if (modifier != '"' && modifier != '+' && modifier != '-' &&
			    modifier != 'a' && modifier != 'p' && modifier != 't' &&
			    modifier != 'T' && modifier != 'r' && modifier != 'R' &&
			    modifier != 'n' && modifier != 'N' && modifier != KDB_SP &&
			    modifier != KDB_TB)
				wordinc = kdbdotinc;
		}

		if (kdbcharpos() == 0 && modifier != 'a')
			kdbprintf("%16m");
		switch (modifier) {
		case KDB_SP:
		case KDB_TB:
			break;
		case 't':
		case 'T':
			kdbprintf("%T", fcount);
			return (fp);
		case 'r':
		case 'R':
			kdbprintf("%M", fcount);
			return (fp);
		case 'a':
			kdbpsymoff(kdbdot, ptype, ":%16t");
			kdbdotinc = 0;
			break;
		case 'p':
			kdbpsymoff(kdbvar[0], ptype, "%16t");
			break;
		case 'u':
			kdbprintf("%-8u", w);
			break;
		case 'U':
			kdbprintf("%-16U", wx);
			break;
		case 'c':
		case 'C':
			if (modifier == 'C')
				kdbprintesc((int)(w & 0xff));
			else
				kdbprintc((char)(w & 0xff));
			kdbdotinc = 1;
			break;
		case 'b':
		case 'B':
			kdbprintf("%-8o", (w & 0xff));
			kdbdotinc = 1;
			break;
		case '1':
			kdbprintf("%-8R", (w & 0xff));
			kdbdotinc = 1;
			break;
		case 'w':
		case '2':
			kdbprintf("%-8R", w);
			break;
		case 'W':
		case '4':
			kdbprintf("%-16R", wx);
			break;
		case 's':
		case 'S':
			savdot = kdbdot;
			kdbdotinc = 1;
			while ((c = (int)(kdbget(kdbdot, itype) & 0xff)) != 0 &&
			    kdberrflg == 0) {
				kdbdot = kdbinkdot(1);
				if (modifier == 'S')
					kdbprintesc(c);
				else
					kdbprintc(c);
				kdbendline();
			}
			kdbdotinc = kdbdot - savdot + 1;
			kdbdot = savdot;
			break;
		case 'x':
			kdbprintf("%-8x", w);
			break;
		case 'X':
			kdbprintf("%-16X", wx);
			break;
		case 'z':
			kdbprintf("%-8z", w);
			break;
		case 'Z':
			kdbprintf("%-16Z", wx);
			break;
		case 'Y':
			kdbprintf("%-16Y", wx);
			break;
		case 'q':
			kdbprintf("%-8q", w);
			break;
		case 'Q':
			kdbprintf("%-16Q", wx);
			break;
		case 'o':
			kdbprintf("%-8o", w);
			break;
		case 'O':
			kdbprintf("%-16O", wx);
			break;
		case 'i':
		case 'I':
			kdbprintins(itype, wx);
			kdbprintc(KDB_EOR);
			break;
		case 'd':
			kdbprintf("%-8d", w);
			break;
		case 'D':
			kdbprintf("%-16D", wx);
			break;
		case 'n':
		case 'N':
			kdbprintc('\n');
			kdbdotinc = 0;
			break;
		case '"':
			kdbdotinc = 0;
			while (*fp != '"' && *fp)
				kdbprintc((unsigned char)*fp++);
			if (*fp)
				fp++;
			break;
		case '^':
			kdbdot = kdbinkdot(-(long)kdbdotinc * fcount);
			return (fp);
		case '+':
			kdbdot = kdbinkdot(fcount);
			return (fp);
		case '-':
			kdbdot = kdbinkdot(-(long)fcount);
			return (fp);
		default:
			kdberror(kdbBADMOD);
		}
		if (itype != KDB_NSP)
			kdbdot = kdbinkdot(kdbdotinc);
		fcount--;
		kdbendline();
	}
	return (fp);
}

static void
kdbprintesc(int c)
{

	c &= KDB_STRIP;
	if (c == 0177 || c < KDB_SP)
		kdbprintf("^%c", c ^ 0100);
	else
		kdbprintc(c);
}

long
kdbinkdot(long incr)
{
	long newdot;

	newdot = (long)kdbdot + incr;
	if (incr > 0 && newdot < (long)kdbdot)
		kdberror(kdbADWRAP);
	if (incr < 0 && newdot > (long)kdbdot)
		kdberror(kdbADWRAP);
	return (newdot);
}
