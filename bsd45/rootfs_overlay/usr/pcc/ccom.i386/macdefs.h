/*	macdefs.h	-- i386 version (BSD45)	*/

/*
 * Machine dependent definitions for the Intel 80386 running the
 * BSD45 kernel.  This backend is written from scratch against the
 * Reno pcc pass2 framework (see ../../mip/pass2.h); it targets
 * AT&T/GAS assembler syntax and the usual 32 bit SysV C conventions
 * (arguments on the stack, callee-pops-nothing, %ebp frame pointer).
 */

#ifndef _MACDEFS_
#define	_MACDEFS_

/*
 * Build an integer from a character string constant.  The i386 is
 * little endian, so the first character of "ab" ends up in the least
 * significant byte (i.e. 'ab' == 0x6261), which is the same value the
 * native compiler produces.
 */
#define makecc(val,i)	\
	((i) < 4 ? (lastcon = (CONSZ)(((lastcon) & ~(0xffL<<(8*(i)))) | \
		((((CONSZ)(val))&0xffL)<<(8*(i))))) : (lastcon))

#define ARGINIT		64	/* first argument lives at 8(%ebp)	*/
#define AUTOINIT	0	/* first automatic lives at 0(%ebp)	*/

/*
 * Storage space requirements
 */
#define SZCHAR		8
#define SZINT		32
#define SZFLOAT		32
#define SZDOUBLE	64
#define SZLONG		32
#define SZSHORT		16
#define SZPOINT		32

/*
 * Alignment constraints
 */
#define ALCHAR		8
#define ALINT		32
#define ALFLOAT		32
#define ALDOUBLE	32
#define ALLONG		32
#define ALSHORT		16
#define ALPOINT		32
#define ALSTRUCT	8
#define ALSTACK		32

typedef	long	CONSZ;		/* size in which constants are converted */
typedef	unsigned long	U_CONSZ;/* unsigned version of the above */
typedef	long	OFFSZ;		/* size in which offsets are kept */

#define CONFMT	"%ld"		/* format for printing constants */
#define LABFMT	"L%d"		/* format for printing labels */

#define CCTRANS(x) x		/* character set macro */

/*
 * Register cookies for stack pointer and argument pointer.
 * Both automatics and arguments are addressed off %ebp, so the two
 * are the same register here; the offsets differ in sign.
 */
#define STKREG	5		/* %ebp -- frame pointer */
#define ARGREG	5		/* %ebp -- arguments live above it */

/*
 * There are no callee-saved registers we are willing to hand out as
 * register variables yet, so disable them by making the range empty.
 */
#define MINRVAR	0
#define MAXRVAR	(-1)

#define BACKAUTO		/* automatics grow down from %ebp */
#define BACKTEMP		/* temporaries grow down from %ebp */

/*
 * RTOLBYTES is the pcc convention that byte 0 of a word is the one at
 * the lowest address -- true for any little endian machine.  It makes
 * sub-word parameters sit at the start of their 4 byte slot and makes
 * bit fields count their offset from the least significant bit.
 */
#define RTOLBYTES

/*
 * Assembler capabilities.  We deliberately do *not* define FIELDOPS
 * (the i386 has no field insert/extract), ASSTRINGS (byte strings are
 * emitted explicitly), STABDOT or LCOMM.
 */

#define ENUMSIZE(high,low) INT	/* enums are always stored in full int */

#define FIXDEF(p) if (!nerrors) outstab(p); else
#define FIXARG(p) if (!nerrors) fixarg(p); else
#define FIXSTRUCT(p,q) if (!nerrors) outstruct(p,q); else

#ifndef ncopy
#define	ncopy(q, p)	((q)->in = (p)->in)
#endif

#define aobeg()
#define aocode(p)
#define aoend()

#define	PRTDCON			/* use machine-specific prtdcon routine */
extern	prtdcon();

#endif
