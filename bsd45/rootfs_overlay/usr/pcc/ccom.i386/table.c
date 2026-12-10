#ifndef lint
static char *sccsid ="@(#)table.c	1.0 (BSD45) i386";
#endif lint

/*
 * The i386 instruction selection table.
 *
 * Each entry is tried in order by match(); the first one whose operator
 * class, shapes and types match wins, and its cstring is expanded by
 * expand() in ../../mip/match.c.  The escape sequences used here are:
 *
 *	AL AR A1	operand of left / right / first scratch register
 *	CL		the constant in the left operand
 *	Z?		machine specific action, see zzzcode() in local2.c
 *	M N H S		bit field mask / complement mask / shift / size
 *	O?		opcode mnemonic from the hoptab (addl, subl, ...)
 *
 * The assembler syntax is AT&T (source, destination; %registers).
 */

# include "pass2.h"

# define AWD SNAME|SOREG|SCON|STARNM|STARREG
# define LEAF SAREG|AWD
/* a source operand the i386 can use directly: registers, immediates and
   simple indirects, but *not* plain memory (no mem-to-mem operands) */
# define AVAL SCON|SAREG|STARNM
# define ANYSIGNED TPOINT|TINT|TLONG|TSHORT|TCHAR
# define ANYUSIGNED TUNSIGNED|TULONG|TUSHORT|TUCHAR
# define ANYFIXED ANYSIGNED|ANYUSIGNED
# define TWORD TINT|TUNSIGNED|TPOINT|TLONG|TULONG

struct optab  table[] = {

	/* the following entry is to fix a problem with
	   the manner that the first pass handles the
	   type of a shift expression                 */
PCONV,	INAREG|INTAREG,
	SAREG|AWD,	TINT|TUNSIGNED,
	SANY,	TPOINT,
		NAREG|NASL,	RLEFT,
		"",

/* take care of redundant conversions introduced by reclaim() */
SCONV,	INTAREG,
	STAREG,	TWORD,
	SANY,	TWORD,
		0,	RLEFT,
		"",

SCONV,	INTAREG|FORCC,
	SAREG|AWD,	TANY,
	SANY,	TANY,
		NAREG|NASL,	RESC1|RESCC,
		"ZA\n",

SCONV,	FORARG,
	SAREG|AWD,	TANY,
	SANY,	TANY,
		NAREG|NASL,	RNULL,
		"ZV\n",

INIT,	FOREFF,
	SCON,	TANY,
	SANY,	TWORD,
		0,	RNOP,
		"\t.long\tCL\n",

INIT,	FOREFF,
	SCON,	TANY,
	SANY,	TSHORT|TUSHORT,
		0,	RNOP,
		"\t.word\tCL\n",

INIT,	FOREFF,
	SCON,	TANY,
	SANY,	TCHAR|TUCHAR,
		0,	RNOP,
		"\t.byte\tCL\n",

GOTO,	FOREFF,
	SNAME|SOREG,	TANY,
	SANY,	TANY,
		0,	RNOP,
		"\tjmp\t*AL\n",

GOTO,	FOREFF,
	SAREG,	TANY,
	SANY,	TANY,
		0,	RNOP,
		"\tjmp\t*AL\n",

STARG,	FORARG,
	SCON|SOREG,	TANY,
	SANY,	TANY,
		0,	RNULL,
		"ZS\n",

STASG,	FOREFF,
	SNAME|SOREG,	TANY,
	SCON|SAREG,	TANY,
		0,	RNOP,
		"ZS\n",

STASG,	INAREG,
	SNAME|SOREG,	TANY,
	SCON|SAREG,	TANY,
		NAREG,	RESC1,
		"ZS\n\tmovl\tAR,A1\n",

/* comparisons: the i386 cannot compare two memory operands, so the
   left hand side is forced into a register by ZX when necessary */
OPLOG,	FORCC,
	LEAF,	ANYFIXED,
	LEAF,	ANYFIXED,
		0,	RESCC,
		"ZX\nZP\n",

CCODES,	INAREG|INTAREG,
	SANY,	TANY,
	SANY,	TANY,
		NAREG,	RESC1,
		"\tmovl\t$1,A1\nZN\n",

UNARY CALL,	INTAREG,
	SCON,	TANY,
	SANY,	TANY,
		NAREG|NASL,	RESC1,
		"\tcall\tCL\n\taddl\t$ZC,%esp\n",

UNARY CALL,	INTAREG,
	SAREG,	TANY,
	SANY,	TANY,
		NAREG|NASL,	RESC1,
		"\tcall\t*AL\n\taddl\t$ZC,%esp\n",

UNARY CALL,	INAREG|INTAREG,
	SNAME,	TANY,
	SANY,	TANY,
		NAREG|NASL,	RESC1,
		"\tcall\t*AL\n\taddl\t$ZC,%esp\n",

UNARY CALL,	INAREG|INTAREG,
	SOREG,	TANY,
	SANY,	TANY,
		NAREG|NASL,	RESC1,
		"\tcall\t*AL\n\taddl\t$ZC,%esp\n",

/* division and modulo: the operands have to be in %eax/%edx, which
   ZQ takes care of */
DIV,	INAREG|INTAREG|FOREFF|FORCC,
	LEAF,	TWORD|ANYUSIGNED,
	LEAF,	ANYFIXED,
		NAREG,	RESC1|RESCC,
		"ZQ\n",

MOD,	INAREG|INTAREG|FOREFF|FORCC,
	LEAF,	TWORD|ANYUSIGNED,
	LEAF,	ANYFIXED,
		NAREG,	RESC1|RESCC,
		"ZQ\n",

ASG DIV,	INAREG|INTAREG|FOREFF|FORCC,
	LEAF,	TWORD|ANYUSIGNED,
	LEAF,	ANYFIXED,
		0,	RLEFT|RESCC,
		"ZQ\n",

ASG MOD,	INAREG|INTAREG|FOREFF|FORCC,
	LEAF,	TWORD|ANYUSIGNED,
	LEAF,	ANYFIXED,
		0,	RLEFT|RESCC,
		"ZQ\n",

/* shifts: the count has to be in %cl, see ZK */
LS,	INAREG|INTAREG|FORCC,
	LEAF,	TWORD,
	LEAF,	ANYFIXED,
		NAREG,	RESC1|RESCC,
		"ZK\n",

RS,	INAREG|INTAREG|FORCC,
	LEAF,	TWORD|TUNSIGNED|TULONG,
	LEAF,	ANYFIXED,
		NAREG,	RESC1|RESCC,
		"ZK\n",

ASG LS,	INAREG|INTAREG|FOREFF|FORCC,
	LEAF,	TWORD,
	LEAF,	ANYFIXED,
		0,	RLEFT|RESCC,
		"ZK\n",

ASG RS,	INAREG|INTAREG|FOREFF|FORCC,
	LEAF,	TWORD|TUNSIGNED|TULONG,
	LEAF,	ANYFIXED,
		0,	RLEFT|RESCC,
		"ZK\n",

INCR,	FOREFF,
	SNAME|SOREG|SAREG,	TANY,
	SCON|SNAME,	TANY,
		0,	RLEFT,
		"ZE\n",

DECR,	FOREFF,
	SNAME|SOREG|SAREG,	TANY,
	SCON|SNAME,	TANY,
		0,	RLEFT,
		"ZE\n",

INCR,	INAREG|INTAREG,
	SNAME|SOREG|SAREG,	TANY,
	SCON|SNAME,	TANY,
		NAREG,	RESC1,
		"ZD\n",

DECR,	INAREG|INTAREG,
	SNAME|SOREG|SAREG,	TANY,
	SCON|SNAME,	TANY,
		NAREG,	RESC1,
		"ZD\n",

/* an assignment whose value is only needed in the condition codes, e.g.
   while( c = *s++ ): i386 mov does not touch the flags (the VAX MOV of the
   "ZA" rule does), so a compare has to be emitted after the store.  Zc does
   the store and then tests the result. */
ASSIGN,	FORCC,
	LEAF,	TANY,
	LEAF,	TANY,
		0,	RLEFT|RESCC,
		"Zc\n",

ASSIGN,	INAREG|FOREFF|FORCC,
	LEAF,	TANY,
	LEAF,	TANY,
		0,	RLEFT|RESCC,
		"ZA\n",

/* assignment to a bit field: read/modify/write with two masks */
ASSIGN,	INAREG|FOREFF|FORCC,
	SFLD,	TANY,
	LEAF,	ANYFIXED,
		NAREG,	RESC1|RESCC,
		"\tmovl\tAR,A1\n\tshll\t$H,A1\n\tandl\tM,A1\n\tandl\tN,AL\n\torl\tA1,AL\n",

/* += etc. on a byte or word sized lvalue; ZW widens, operates and
   stores back, leaving the result in A1 */
ASG OPSIMP,	INAREG|FOREFF|FORCC,
	LEAF,	TCHAR|TUCHAR|TSHORT|TUSHORT,
	LEAF,	ANYFIXED,
		NAREG,	RLEFT|RESC1|RESCC,
		"ZW\n",

ASG OPSIMP,	INAREG|FOREFF|FORCC,
	LEAF,	TWORD,
	LEAF,	ANYFIXED,
		0,	RLEFT|RESCC,
		"ZB\n",

/* a constant multiplier cannot be used with a memory destination */
ASG OPMUL,	INAREG|FOREFF|FORCC,
	LEAF,	TWORD,
	SCON,	ANYFIXED,
		NAREG,	RLEFT|RESC1|RESCC,
		"\tmovl\tAL,A1\n\timull\tAR,A1\n\tmovl\tA1,AL\n",

ASG OPMUL,	INAREG|FOREFF|FORCC,
	LEAF,	TWORD,
	LEAF,	ANYFIXED,
		0,	RLEFT|RESCC,
		"ZB\n",

ASG PLUS,	INAREG|FOREFF|FORCC,
	LEAF,	TWORD,
	SONE,	TANY,
		0,	RLEFT|RESCC,
		"\tincl\tAL\n",

ASG MINUS,	INAREG|FOREFF|FORCC,
	LEAF,	TWORD,
	SONE,	TANY,
		0,	RLEFT|RESCC,
		"\tdecl\tAL\n",

OPSIMP,	INAREG|INTAREG|FORCC,
	STAREG,	TWORD,
	LEAF,	ANYFIXED,
		0,	RLEFT|RESCC,
		"\tOL\tAR,AL\n",

OPSIMP,	INAREG|INTAREG|FORCC,
	LEAF,	TWORD,
	LEAF,	ANYFIXED,
		NAREG,	RESC1|RESCC,
		"\tmovl\tAL,A1\n\tOL\tAR,A1\n",

OPMUL,	INAREG|INTAREG|FORCC,
	STAREG,	TWORD,
	LEAF,	ANYFIXED,
		0,	RLEFT|RESCC,
		"\tOL\tAR,AL\n",

OPMUL,	INAREG|INTAREG|FORCC,
	LEAF,	TWORD,
	LEAF,	ANYFIXED,
		NAREG,	RESC1|RESCC,
		"\tmovl\tAL,A1\n\tOL\tAR,A1\n",

AND,	FORCC,
	LEAF,	TWORD|ANYFIXED,
	LEAF,	ANYFIXED,
		0,	RESCC,
		"ZY\n",

/*
 * The operand shape must be something adrput() can print (a register, a
 * name, a constant, an offset base or "*(reg)").  With SANY a dereference
 * that has no simple address - e.g. -p[i].m, which is
 * -(*(i*8 + (ebp+16) + 4)) - matched and the action printed "movl AL,A1",
 * after which adrput() reported "bad indirect" (cfront 2.0 print2.c).
 * With the restricted shape pcc rewrites/orders the operand into a register
 * first.  中文：操作数形状必须能由 adrput 打出来（寄存器/名字/常数/基址/
 * *(reg)）。用 SANY 时，形如 -p[i].m（即 -(*(i*8+(ebp+16)+4))）这种没有简单
 * 地址的解引用也会命中，动作里的 "movl AL,A1" 让 adrput 报 bad indirect
 * （cfront 2.0 print2.c）。限制形状后 pcc 会先把操作数算进寄存器。
 */
UNARY MINUS,	INAREG|INTAREG|FORCC,
	SAREG|SNAME|SCON|SOREG|STARNM,	TWORD,
	SANY,	TANY,
		NAREG,	RESC1|RESCC,
		"\tmovl\tAL,A1\n\tnegl\tA1\n",

COMPL,	INAREG|INTAREG|FORCC,
	SAREG|SNAME|SCON|SOREG|STARNM,	TWORD,
	SANY,	TANY,
		NAREG,	RESC1|RESCC,
		"\tmovl\tAL,A1\n\tnotl\tA1\n",

OPLEAF,	FOREFF,
	SANY,	TANY,
	SAREG|AWD,	TANY,
		0,	RLEFT,
		"",

OPLTYPE,	INAREG|INTAREG,
	SANY,	TANY,
	SANY,	TANY,
		NAREG|NASR,	RESC1,
		"ZA\n",

/* a leaf whose value is only wanted in the condition codes: compare it
   against zero.  The compare must use the width of the leaf - "cmpl $0,x"
   on a char reads the three bytes after it as well, which is how a
   bit(b_long) next to bit(b_short) in cfront's struct basetype made
   "if( b_long )" look like "if( b_long && b_short )" */
OPLTYPE,	FORCC,
	SANY,	TANY,
	SANY,	TANY,
		0,	RESCC,
		"Zx\n",

OPLTYPE,	FORARG,
	SANY,	TANY,
	SANY,	TANY,
		0,	RNULL,
		"ZV\n",

/* a value that has to be spilled to a temporary (for instance the
   result of a nested call) */
REG,	INTEMP,
	SANY,	TANY,
	SAREG,	TANY,
		NTEMP,	RESC1,
		"	movl	AR,A1\n",

OREG,	INTEMP,
	SANY,	TANY,
	SOREG,	TANY,
		NTEMP,	RESC1,
		"	movl	AR,A1\n",

	/* Default actions for hard trees ... */

# define DF(x) FORREW,SANY,TANY,SANY,TANY,REWRITE,x,""

UNARY MUL, DF( UNARY MUL ),

INCR, DF(INCR),

DECR, DF(INCR),

ASSIGN, DF(ASSIGN),

STASG, DF(STASG),

FLD, DF(FLD),

OPLEAF, DF(NAME),

OPLOG,	FORCC,
	SANY,	TANY,
	SANY,	TANY,
		REWRITE,	BITYPE,
		"",

OPLOG,	DF(NOT),

COMOP, DF(COMOP),

INIT, DF(INIT),

OPUNARY, DF(UNARY MINUS),

ASG OPANY, DF(ASG PLUS),

OPANY, DF(BITYPE),

FREE,	FREE,	FREE,	FREE,	FREE,	FREE,	FREE,	FREE,	"help; I'm in trouble\n" };

