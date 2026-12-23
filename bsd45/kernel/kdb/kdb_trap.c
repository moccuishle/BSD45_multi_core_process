/*
 * kdb_trap.c - debugger command loop and non-local exit (from Reno kdb_trap.c).
 */
#include "kdb.h"

extern const char *kdbNOEOR;
extern int kdblastcom;

static label_t kdbjmpbuf;
unsigned kdb_savemode;
const char *kdberrflg;
unsigned kdbvar[36];
int kdbmkfault;
unsigned kdbmaxoff = KDB_MAXOFF;

void
kdb_resume(int mode)
{

	kdb_savemode = (unsigned)mode;
	longjmp(&kdbjmpbuf, 1);
}

void
kdberror(const char *msg)
{

	kdberrflg = msg ? msg : "error";
	kdb_resume(KDB_ERROR);
}

void
kdbchkerr(void)
{

	if (kdberrflg || kdbmkfault)
		kdberror(kdberrflg ? kdberrflg : "fault");
}

/*
 * Main command loop.  Returns KDB_CONTIN / KDB_SINGLE / KDB_PANIC when the
 * user asks to resume execution.  The caller (kdb_machdep.c) then applies the
 * mode to the saved context.
 */
int
kdb_main(int type, int code)
{

	kdbvar[kdbvarchk('t')] = (unsigned)type;
	kdbvar[kdbvarchk('c')] = (unsigned)code;
	kdbdot = kdb_regs.eip;	/* Reno kdb(): dot starts at current PC */
	if (kdbexecuting)
		kdb_disarm();
	kdbexecuting = 0;

	kdbprintc('\n');
	kdbprinttrap(type, code);
	if (type > 0) {
		kdbprintf("stopped at%16t");
		kdbprintpc();
	}
	for (;;) {
		if (setjmp(&kdbjmpbuf) != 0) {
			if (kdb_savemode != KDB_ERROR)
				return ((int)kdb_savemode);
			/* error exit: print message and reprompt */
		}
		kdbflushbuf();
		if (kdberrflg) {
			kdbprintf("%s\n", kdberrflg);
			kdberrflg = 0;
		}
		if (kdbmkfault) {
			kdbmkfault = 0;
			kdbprintc('\n');
		}
		kdbwrite("kdb> ", 5);
		kdblp = 0;
		(void)kdbrdc();
		kdblp--;
		(void)kdbcommand((char *)0, kdblastcom);
		if (kdblp && kdblastc != '\n')
			kdberror(kdbNOEOR);
	}
}
