/*
 * kdb_print.c - register dump, stack scan, breakpoint list, $ commands.
 */
#include "kdb.h"

extern const char *kdbBADMOD, *kdbBADRAD;
extern KDB_BKPTR kdbbkpthead;
extern const char *kdbbpstate;

static void kdb_stackscan(const char *title);

void
kdbprinttrace(int modif)
{
	int i;
	KDB_BKPTR bkptr;
	const struct kdb_reglist *p;
	unsigned v;

	if (kdbcntflg == 0)
		kdbcntval = (unsigned)-1;
	switch (modif) {
	case 'd':
		if (kdbadrflg) {
			if (kdbadrval < 2 || kdbadrval > 16)
				kdberror(kdbBADRAD);
			kdbradix = (int)kdbadrval;
		}
		kdbprintf("radix=%d", kdbradix);
		break;
	case 'w':
	case 'W':
		kdbprintf("maxpos=%d", kdbmaxpos = (kdbadrflg ? (long)kdbadrval : KDB_MAXPOS));
		break;
	case 's':
	case 'S':
		kdbprintf("maxoff=%d", kdbmaxoff = (kdbadrflg ? kdbadrval : KDB_MAXOFF));
		break;
	case 'V':
		kdbprintf("variables\n");
		for (i = 0; i <= 35; i++) {
			if (kdbvar[i]) {
				kdbprintf("%c = %R\n", (i <= 9 ? '0' : 'a' - 10) + i, kdbvar[i]);
			}
		}
		break;
	case 0:
	case '?':
		kdbprinttrap((long)kdbvar[kdbvarchk('t')], (long)kdbvar[kdbvarchk('c')]);
		/* FALLTHROUGH */
	case 'r':
	case 'R':
		kdbprintregs(modif);
		return;
	case 'c':
	case 'C':
		kdb_stackscan(modif == 'C' ? "stack" : "stack");
		break;
	case 'e':
	case 'E':
		kdb_symdump();
		break;
	case 'b':
	case 'B':
		kdbprintf("breakpoints\ncount%8tbkpt%24tcommand\n");
		for (bkptr = kdbbkpthead; bkptr; bkptr = bkptr->next) {
			if (bkptr->flag) {
				kdbprintf("%-8.8d", bkptr->count);
				kdbpsymoff((unsigned)bkptr->loc, KDB_ISYM, "%24t");
				kdbprintf("%s\n", bkptr->comm);
			}
		}
		break;
	case 'k':
		kdb_resume(KDB_PANIC);
		break;
	default:
		kdberror(kdbBADMOD);
	}
}

void
kdbprintregs(int c)
{
	const struct kdb_reglist *p;
	unsigned v;

	(void)c;
	for (p = kdbreglist; p->name; p++) {
		v = *p->ptr;
		kdbprintf("%-6.6s = %08R  ", p->name, v);
		kdbvalpr(v, (p->ptr == &kdb_regs.eip) ? KDB_ISYM : KDB_DSYM);
		kdbprintc('\n');
	}
	kdbprintpc();
}

int
kdbgetreg(int regnam)
{
	const struct kdb_reglist *p;
	const char *regptr;
	char *olp;

	olp = kdblp;
	for (p = kdbreglist; p->name; p++) {
		regptr = p->name;
		if (regnam == *regptr++) {
			while (*regptr) {
				if (kdbreadchar() != (unsigned char)*regptr)
					break;
				regptr++;
			}
			if (*regptr == 0)
				return ((int)(unsigned)p->ptr);
		}
		kdblp = olp;
	}
	kdblp = olp;
	return (-1);
}

void
kdbprintpc(void)
{

	kdbpsymoff(kdb_regs.eip, KDB_ISYM, ":%16t");
	kdbprintins(KDB_ISP, kdbchkget((kdb_addr_t)kdb_regs.eip, KDB_ISP));
	kdbprintc(KDB_EOR);
}

void
kdbprintins(int idsp, unsigned ins)
{

	(void)idsp;
	kdbprintf("<%x>", ins);
}

static void
kdb_stackscan(const char *title)
{
	unsigned base, off, w;
	const char *name;
	unsigned sa;
	int d, hit;

	base = kdb_regs.esp;
	kdbprintf("%s scan: esp=%R ebp=%R eip=", title, base, kdb_regs.ebp);
	kdbpsymoff(kdb_regs.eip, KDB_ISYM, "\n");
	hit = 0;
	for (off = 0; off < 0x600; off += 4) {
		kdbmkfault = 0;
		kdberrflg = 0;
		w = kdbpeek((kdb_addr_t)(base + off));
		if (kdbmkfault) {
			kdbmkfault = 0;
			break;
		}
		d = kdbfindsym(w, KDB_ISYM, &name, &sa);
		if (name && d < 0x20000 && kdb_sym_is_text(w)) {
			kdbprintf("  [esp+%-3x] %08R ", off, w);
			kdbpsymoff(w, KDB_ISYM, "\n");
			hit++;
			if (hit >= 24)
				break;
		}
	}
	if (hit == 0)
		kdbprintf("  (no text addresses found on stack)\n");
}

void
kdbprintbanner(void)
{

	kdbprintf("kdb (Reno kdb port, BSD45 i386) - type '?' for registers, "
	    "$c stack, $b breakpoints, $r regs\n");
}
