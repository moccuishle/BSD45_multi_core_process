/*
 * kdb_command.c - command decoder and breakpoint/resume sub-commands
 * (from 4.3-Reno kdb_command.c / kdb_pcs.c / kdb_runpcs.c).
 */
#include "kdb.h"

extern const char *kdbBADCOM, *kdbBADEQ, *kdbNOMATCH, *kdbBADVAR;
extern const char *kdbNOBKPT, *kdbSZBKPT, *kdbEXBKPT, *kdbBADMOD, *kdbBADSYM;

int kdbexecuting;
char kdbeqformat[512] = "z";
char kdbstformat[512] = "X\"= \"^i";
int kdblastcom = '=';
unsigned kdblocval, kdblocmsk;

#define KDB_MAXBKPT 16
static KDB_BKPT kdbbkpts[KDB_MAXBKPT];
KDB_BKPTR kdbbkpthead;
static int kdb_bp_armed;

void
kdb_arm(void)
{
	KDB_BKPTR bp;
	unsigned w;

	if (kdb_bp_armed)
		return;
	for (bp = kdbbkpthead; bp; bp = bp->next) {
		if (bp->flag) {
			w = kdbget((kdb_addr_t)bp->loc, KDB_ISP);
			bp->ins = w;
			kdbput((kdb_addr_t)bp->loc, KDB_ISP, (w & ~0xffu) | 0xccu);
		}
	}
	kdb_bp_armed = 1;
}

void
kdb_disarm(void)
{
	KDB_BKPTR bp;

	if (!kdb_bp_armed)
		return;
	for (bp = kdbbkpthead; bp; bp = bp->next) {
		if (bp->flag)
			kdbput((kdb_addr_t)bp->loc, KDB_ISP, bp->ins);
	}
	kdb_bp_armed = 0;
}

KDB_BKPTR
kdbscanbkpt(kdb_addr_t addr)
{
	KDB_BKPTR bp;

	for (bp = kdbbkpthead; bp; bp = bp->next)
		if (bp->flag && bp->loc == addr)
			return (bp);
	return (0);
}

static KDB_BKPTR
kdb_alloc_bkpt(void)
{
	int i;

	for (i = 0; i < KDB_MAXBKPT; i++)
		if (kdbbkpts[i].flag == 0 && kdbbkpts[i].next == 0 &&
		    kdbbkpts[i].loc == 0)
			return (&kdbbkpts[i]);
	/* reuse deleted entries first */
	for (i = 0; i < KDB_MAXBKPT; i++)
		if (kdbbkpts[i].flag == 0)
			return (&kdbbkpts[i]);
	return (0);
}

void
kdbsubpcs(int modif)
{
	KDB_BKPTR bkptr;
	char *comptr;
	int check, runmode;

	runmode = KDB_CONTIN;
	switch (modif) {
	case 'd':
	case 'D':
		if ((bkptr = kdbscanbkpt(kdbdot)) != 0) {
			if (kdb_bp_armed)
				kdbput((kdb_addr_t)bkptr->loc, KDB_ISP, bkptr->ins);
			bkptr->flag = 0;
			return;
		}
		kdberror(kdbNOBKPT);
		break;
	case 'b':
	case 'B':
		if ((bkptr = kdbscanbkpt(kdbdot)) != 0) {
			/* already set: just update count/command */
		} else {
			bkptr = kdb_alloc_bkpt();
			if (bkptr == 0)
				kdberror(kdbSZBKPT);
			bkptr->next = kdbbkpthead;
			kdbbkpthead = bkptr;
		}
		bkptr->loc = kdbdot;
		bkptr->initcnt = bkptr->count = (short)(kdbcntval ? kdbcntval : 1);
		bkptr->flag = KDB_BKPT_SET;
		/* remember anything after ":b" as a comment */
		check = 62;
		comptr = bkptr->comm;
		(void)kdbrdc();
		kdblp--;
		do {
			*comptr++ = (char)kdbreadchar();
		} while (check-- && kdblastc != KDB_EOR);
		*comptr = 0;
		kdblp--;
		if (check <= 0)
			kdberror(kdbEXBKPT);
		/* do not arm now: only arm on resume */
		return;
	case 's':
	case 'S':
		runmode = KDB_SINGLE;
		break;
	case 'c':
	case 'C':
		runmode = KDB_CONTIN;
		break;
	case 'k':
	case 'K':
		kdb_resume(KDB_PANIC);
		break;
	default:
		kdberror(kdbBADMOD);
	}
	kdb_resume(runmode);
}

int
kdbcommand(char *buf, int defcom)
{
	int itype, ptype, modifier, regptr;
	int longpr, eqcom;
	char wformat[1], savc;
	unsigned w, savdot;
	char *savlp;
	int c;

	savlp = kdblp;
	if (buf) {
		if (*buf == KDB_EOR)
			return (0);
		kdblp = buf;
	}

	do {
		kdbadrflg = kdbexpr(0);
		if (kdbadrflg) {
			kdbdot = kdbexpv;
			kdbditto = kdbdot;
		}
		kdbadrval = kdbdot;
		c = kdbrdc();
		kdbcntflg = (c == ',' && kdbexpr(0));
		if (kdbcntflg)
			kdbcntval = kdbexpv;
		else {
			kdbcntval = 1;
			kdblp--;
		}
		if (kdbeol(kdbrdc())) {
			if (!kdbadrflg)
				kdbdot = kdbinkdot(kdbdotinc);
			kdblp--;
			kdblastcom = defcom;
		} else
			kdblastcom = kdblastc;
		switch (kdblastcom & KDB_STRIP) {
		case '/':
			itype = KDB_DSP;
			ptype = KDB_DSYM;
			goto trystar;
		case '=':
			itype = KDB_NSP;
			ptype = 0;
			goto trypr;
		case '?':
			itype = KDB_ISP;
			ptype = KDB_ISYM;
			/* FALLTHROUGH */
		trystar:
			if (kdbrdc() == '*')
				kdblastcom |= 0200;
			else
				kdblp--;
			if (kdblastcom & 0200) {
				itype |= KDB_STAR;
				ptype = (KDB_DSYM + KDB_ISYM) - ptype;
			}
		trypr:
			longpr = 0;
			eqcom = (kdblastcom == '=');
			switch (c = kdbrdc()) {
			case 'L':
				longpr = 1;
				/* FALLTHROUGH */
			case 'l':
				if (eqcom)
					kdberror(kdbBADEQ);
				kdbdotinc = (longpr ? 4 : 2);
				savdot = kdbdot;
				(void)kdbexpr(1);
				kdblocval = kdbexpv;
				if (kdbexpr(0))
					kdblocmsk = kdbexpv;
				else
					kdblocmsk = ~0u;
				if (!longpr) {
					kdblocmsk &= 0xffff;
					kdblocval &= 0xffff;
				}
				for (;;) {
					w = kdbget(kdbdot, itype);
					if (kdberrflg || kdbmkfault ||
					    (w & kdblocmsk) == kdblocval)
						break;
					kdbdot = kdbinkdot(kdbdotinc);
				}
				if (kdberrflg) {
					kdbdot = savdot;
					kdberrflg = kdbNOMATCH;
					break;
				}
				kdbpsymoff(kdbdot, ptype, "");
				break;
			case 'W':
				longpr = 1;
				/* FALLTHROUGH */
			case 'w':
				if (eqcom)
					kdberror(kdbBADEQ);
				wformat[0] = (char)c;
				(void)kdbexpr(1);
				do {
					savdot = kdbdot;
					kdbpsymoff(kdbdot, ptype, ":%16t");
					(void)kdbexform(1, wformat, itype, ptype);
					kdberrflg = 0;
					kdbdot = savdot;
					if (longpr)
						kdbput(kdbdot, itype, kdbexpv);
					else {
						w = kdbget(kdbdot, itype);
						w = (w & ~0xffffu) | (kdbexpv & 0xffffu);
						kdbput(kdbdot, itype, w);
					}
					savdot = kdbdot;
					kdbprintf("=%8t");
					(void)kdbexform(1, wformat, itype, ptype);
					kdbprintc(KDB_EOR);
				} while (kdbexpr(0) && kdberrflg == 0);
				kdbdot = savdot;
				kdbchkerr();
				break;
			default:
				kdblp--;
				kdbgetformat(eqcom ? kdbeqformat : kdbstformat);
				if (!eqcom)
					kdbpsymoff(kdbdot, ptype, ":%16t");
				kdbscanform((long)kdbcntval,
				    (eqcom ? kdbeqformat : kdbstformat), itype, ptype);
				break;
			}
			break;
		case '>':
			kdblastcom = 0;
			savc = (char)kdbrdc();
			if ((regptr = kdbgetreg(savc)) != -1)
				*(unsigned *)(unsigned)regptr = kdbdot;
			else if ((modifier = kdbvarchk(savc)) != -1)
				kdbvar[modifier] = kdbdot;
			else
				kdberror(kdbBADVAR);
			break;
		case '$':
			kdblastcom = 0;
			kdbprinttrace(kdbnextchar());
			break;
		case ':':
			if (kdbexecuting)
				break;
			kdbexecuting = 1;
			kdbsubpcs(kdbnextchar());
			kdbexecuting = 0;
			kdblastcom = 0;
			break;
		case '\0':
			break;
		default:
			kdberror(kdbBADCOM);
		}
		kdbflushbuf();
	} while (kdbrdc() == ';');
	if (buf)
		kdblp = savlp;
	else
		kdblp--;
	return (kdbadrflg && kdbdot != 0);
}
