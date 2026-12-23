/*
 * kdb.h - BSD45 i386 kernel debugger (ported from 4.3-Reno sys/kdb).
 */

#ifndef _KDB_H_
#define _KDB_H_

#include <sys/param.h>
#include <sys/types.h>

/* Do not include <sys/systm.h> here: it has no multiple-include guard and
 * callers such as arch/i386/kdb_machdep.c include it themselves. */

typedef unsigned int kdb_addr_t;
struct trapframe;

int setjmp(label_t *);
void longjmp(label_t *, int);

/* access spaces */
#define KDB_RD		0
#define KDB_WT		1
#define KDB_NSP		0
#define KDB_ISP		1
#define KDB_DSP		2
#define KDB_STAR	4

/* symbol classes */
#define KDB_NSYM	0
#define KDB_DSYM	1
#define KDB_ISYM	1

/* breakpoint flags */
#define KDB_BKPT_SET	1
#define KDB_BKPT_EXEC	2

/* resume modes */
#define KDB_ERROR	1
#define KDB_NEXT	6
#define KDB_SINGLE	7
#define KDB_CONTIN	8
#define KDB_PANIC	9

#define KDB_LINSIZ	256
#define KDB_MAXOFF	65535
#define KDB_MAXPOS	80
#define KDB_MAXLIN	256
#define KDB_LOBYTE	0377
#define KDB_STRIP	0177
#define KDB_SP		' '
#define KDB_TB		'\t'
#define KDB_EOR		'\n'
#define KDB_CTRL(c)	((c) & 037)
#define KDB_MAXINT	0x7fffffff

#define kdb_isdigit(x)	((x) >= '0' && (x) <= '9')
#define kdb_isxdigit(c)	(kdb_isdigit(c) || ((c) >= 'a' && (c) <= 'f') || ((c) >= 'A' && (c) <= 'F'))
#define kdb_isalpha(c)	(((c) >= 'a' && (c) <= 'z') || ((c) >= 'A' && (c) <= 'Z'))
#define kdb_isspace(c)	((c) == ' ' || (c) == '\t' || (c) == '\n')
#define kdb_toupper(c)	(((c) >= 'a' && (c) <= 'z') ? (c) - 32 : (c))

/* saved register context (i386) */
struct kdb_regs {
	unsigned eax, ecx, edx, ebx;
	unsigned esp, ebp, esi, edi;
	unsigned eip, eflags;
	unsigned cs, ss, ds, es, fs, gs;
	unsigned trapno, err, cr2;
};
extern struct kdb_regs kdb_regs;

#define KDB_SURE_DOT	0

struct kdb_symhdr {
	unsigned magic;
	unsigned count;
	unsigned stroff;
	unsigned strsize;
};
#define KDB_SYM_MAGIC	0x4b444253

struct kdb_syment {
	unsigned addr;
	unsigned nameoff;
	unsigned char type;
	unsigned char len;
	unsigned short pad;
};

struct kdb_reglist {
	const char *name;
	unsigned *ptr;
};

typedef struct kdb_bkpt {
	kdb_addr_t loc;
	kdb_addr_t ins;
	short count;
	short initcnt;
	short flag;
	char comm[64];
	struct kdb_bkpt *next;
} KDB_BKPT, *KDB_BKPTR;

/* globals shared by the generic kdb modules */
extern unsigned kdbdot, kdbdotinc, kdbadrval, kdbcntval, kdbexpv;
extern int kdbadrflg, kdbcntflg, kdbradix, kdbmkfault;
extern const char *kdberrflg;
extern char kdbisymbol[1024];
extern char kdblastc, kdbpeekc;
extern char *kdblp;
extern char kdbline[KDB_LINSIZ];
extern unsigned kdbvar[36];
extern unsigned kdbmaxoff;
extern long kdbmaxpos;
extern long kdbditto;
extern unsigned kdb_savemode;
extern unsigned kdb_stepping, kdb_step_over;
extern volatile int kdb_in_probe;
extern const struct kdb_reglist kdbreglist[];
extern char kdb_symdata[];
extern int kdblastcom;
extern int kdbexecuting;
extern const char *kdbBADCOM, *kdbBADEQ, *kdbNOMATCH, *kdbBADVAR;
extern const char *kdbBADSYM, *kdbBADKET, *kdbBADSYN, *kdbNOADR;
extern const char *kdbNOBKPT, *kdbSZBKPT, *kdbEXBKPT, *kdbBADMOD;
extern const char *kdbBADRAD, *kdbADWRAP, *kdbNOEOR, *kdbNOCFN, *kdbBADLOC;

/* output */
void kdbprintf(const char *fmt, ...);
void kdbprintc(int c);
void kdbflushbuf(void);
int kdbcharpos(void);
void kdbwrite(const char *cp, int len);
void kdbendline(void);
long kdbinkdot(long incr);

/* input */
int kdbrdc(void);
int kdbreadchar(void);
int kdbnextchar(void);
int kdbquotchar(void);
void kdbgetformat(char *def);
int kdbeol(int c);
void kdbecho(int c);

/* expression */
int kdbexpr(int a);
int kdbterm(int a);
int kdbitem(int a);
int kdbgetnum(void);
void kdbreadsym(void);
int kdbconvdig(int c);
int kdbsymchar(int dig);
int kdbvarchk(int name);
int kdbeqsym(const char *s1, const char *s2, int c);
int kdbstreq(const char *s1, const char *s2);

/* symbols */
char *kdblookup(const char *name, unsigned *val);
int kdbfindsym(unsigned val, int type, const char **name, unsigned *addr);
void kdbpsymoff(unsigned v, int type, const char *s);
void kdbvalpr(unsigned v, int idsp);
void kdb_symdump(void);
int kdb_sym_is_text(unsigned v);
unsigned kdb_sym_count(void);

/* format */
void kdbscanform(long icount, char *ifp, int itype, int ptype);
char *kdbexform(int fcount, char *ifp, int itype, int ptype);
unsigned kdbget(kdb_addr_t addr, int space);
void kdbput(kdb_addr_t addr, int space, unsigned v);
unsigned kdbchkget(kdb_addr_t addr, int space);
unsigned kdbbchkget(kdb_addr_t addr, int space);

/* command / run control */
int kdbcommand(char *buf, int defcom);
void kdbsubpcs(int modif);
void kdbprinttrace(int modif);
void kdbprintregs(int c);
void kdbprintpc(void);
int kdbgetreg(int regnam);
KDB_BKPTR kdbscanbkpt(kdb_addr_t addr);
void kdbdelbp(void);
void kdbsetbp(void);
void kdb_arm(void);
void kdb_disarm(void);
void kdbprintins(int idsp, unsigned ins);
void kdbprinttrap(long type, long code);
void kdbprintbanner(void);
void kdb_resume(int mode);
void kdberror(const char *msg);
void kdbchkerr(void);

/* entry points */
int kdb_main(int type, int code);
int kdb_trap(struct trapframe *tf);
int kdb_fault_recover(void);
void kdb_panic_entry(void);
void kdb_enter(void);
void kdb_loop_halt(struct trapframe *tf);

/* machine dependent */
unsigned kdbpeek(kdb_addr_t addr);
void kdbpoke(kdb_addr_t addr, unsigned v);
int kdbreadc(void);
int kdb_serial_putc(int c);

#endif /* _KDB_H_ */
