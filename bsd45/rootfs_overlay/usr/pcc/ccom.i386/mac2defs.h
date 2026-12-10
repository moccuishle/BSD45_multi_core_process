/*	mac2defs.h	-- i386 version (BSD45)	*/

/*
 * i386 registers as seen by the pcc second pass.
 *
 * Only %eax, %ecx and %edx take part in the register allocator; the
 * remaining registers are either dedicated (%ebp frame pointer, %esp
 * stack pointer) or kept out of the allocation pool (%ebx, %esi, %edi
 * are used as scratch inside individual machine sequences only).
 */

/*
 * Scratch / value registers (the "A" registers of the pcc model)
 */
#define EAX	0
#define ECX	1
#define EDX	2

/*
 * Registers outside the allocation pool
 */
#define EBX	3
#define ESP	4
#define EBP	5
#define ESI	6
#define EDI	7

/* the return value register, used by order.c's rallo() */
#define R0	EAX

#define REGSZ	8
#define TMPREG	EBP		/* register used to address temporaries */

extern	int fregs;
extern	int maxargs;

#define BYTEOFF(x)	((x)&03)
#define wdal(k)		(BYTEOFF(k)==0)		/* word aligned */
#define BITOOR(x)	((x)>>3)		/* bit offset to byte offset */

/*
 * Macros used in store():
 */
#define STOARG(p)
#define STOFARG(p)
#define STOSTARG(p)
#define genfcall(a,b)	gencall(a,b)

/*
 * Short routines that are called an awful lot.
 */
#define	szty(t)	((t) == DOUBLE ? 2 : 1)
#define	shltype(o, p) \
	((o) == REG || (o) == NAME || (o) == ICON || (o) == OREG)
#define	ncopy(q, p)	((q)->in = (p)->in)

#define MYREADER(p) myreader(p)
int	optim2();

/* This indicates there are no additional special shapes, see match.c */
#define special(a, b)	0
