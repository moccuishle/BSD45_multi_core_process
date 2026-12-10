# ifndef lint
static char *sccsid ="@(#)local2.c	1.0 (BSD45) i386";
# endif

/*
 * Machine dependent half of the i386 second pass.
 *
 * The instruction templates live in table.c; this file implements the
 * primitive operations they (and the pcc framework) ask for:
 *
 *	adrput/acon/adrcon	operand printing (AT&T syntax)
 *	sconv			C conversions and argument pushing
 *	zzzcode			the "Z<letter>" escape sequences
 *	gencall			the cdecl call sequence
 *	cbgen			conditional branches
 *	optim2			i386 specific tree clean-up
 */

# include "pass2.h"
# include <ctype.h>

# define putstr(s)	fputs((s), stdout)

# ifdef FORT
int ftlab1, ftlab2;
# endif

/*ARGSUSED*/
where(c){
	fprintf( stderr, "%s, line %d: ", filename, lineno );
	}

lineid( l, fn ) char *fn; {
	/* identify line l and file fn */
	printf( "\t# line %d, file %s\n", l, fn );
	}

/*
 * End of the prologue.  The frame is allocated here because in a one
 * pass compiler the size of the frame is only known once the whole
 * function has been seen; bfcode() emits a jump over the body into
 * this code, which then falls through into the body proper.
 */
eobl2(){
	register OFFSZ spoff;	/* offset from stack pointer */
#ifndef FORT
	extern int ftlab1, ftlab2;
#endif

	spoff = maxoff;
	if( spoff >= AUTOINIT ) spoff -= AUTOINIT;
	spoff /= SZCHAR;
	SETOFF(spoff,4);
#ifndef FORT
	printf( "L%d:\n", ftlab1);
	if( spoff != 0 )
		printf( "	subl	$%ld,%%esp\n", spoff );
	printf( "	jmp	L%d\n", ftlab2);
#endif
	maxargs = -1;
	}

struct hoptab { int opmask; char * opstring; } ioptab[] = {

	PLUS,	"add",
	MINUS,	"sub",
	MUL,	"imul",
	DIV,	"idiv",
	OR,	"or",
	ER,	"xor",
	AND,	"and",
	-1, ""    };

hopcode( f, o ){
	/* output the appropriate string from the above table */

	register struct hoptab *q;

	if(asgop(o))
		o = NOASG o;
	for( q = ioptab;  q->opmask>=0; ++q ){
		if( q->opmask == o ){
			printf( "%s%c", q->opstring, tolower(f));
			return;
			}
		}
	cerror( "no hoptab for %s", opst[o] );
	}

char *
rnames[] = {  /* keyed to register number tokens */
	"%eax", "%ecx", "%edx", "%ebx",
	"%esp", "%ebp", "%esi", "%edi",
	};

/* the 8 and 16 bit names of the registers; only %eax/%ecx/%edx are ever
 * handed out by the allocator, the rest are here to keep the indexing
 * in range should a non-allocatable register show up */
char *
rnamesb[] = { "%al", "%cl", "%dl", "%bl", "%bl", "%bl", "%bl", "%bl" };
char *
rnamesw[] = { "%ax", "%cx", "%dx", "%bx", "%bx", "%bx", "%bx", "%bx" };

int rstatus[] = {
	SAREG|STAREG, SAREG|STAREG, SAREG|STAREG, 0,
	0, SAREG, 0, 0,
	};

tlen(p) NODE *p;
{
	switch(p->in.type) {
		case CHAR:
		case UCHAR:
			return(1);

		case SHORT:
		case USHORT:
			return(SZSHORT/SZCHAR);

		case DOUBLE:
			return(SZDOUBLE/SZCHAR);

		default:
			return(SZINT/SZCHAR);
		}
}

mixtypes(p, q) NODE *p, *q;
{
	register TWORD tp, tq;

	tp = p->in.type;
	tq = q->in.type;

	return( (tp==FLOAT || tp==DOUBLE) !=
		(tq==FLOAT || tq==DOUBLE) );
}

prtype(n) NODE *n;
{
	switch (n->in.type)
		{

		case DOUBLE:
			putchar('d');
			return;

		case FLOAT:
			putchar('f');
			return;

		case LONG:
		case ULONG:
		case INT:
		case UNSIGNED:
			putchar('l');
			return;

		case SHORT:
		case USHORT:
			putchar('w');
			return;

		case CHAR:
		case UCHAR:
			putchar('b');
			return;

		default:
			if ( !ISPTR( n->in.type ) ) cerror("zzzcode- bad type");
			else {
				putchar('l');
				return;
				}
		}
}

/*
 * Print an operand of sub-word width.  Register operands have to use
 * the %al/%ax style names, memory operands print normally.
 */
prsub( n, width ) register NODE *n; int width;
{
	if( n->in.op != REG ){
		adrput( n );
		return;
		}
	putstr( width == 1 ? rnamesb[n->tn.rval] : rnamesw[n->tn.rval] );
}

/*
 * Load the value of n (of type ty) into a 32 bit register, extending
 * it as required.  "dst" is a register number.
 */
static
ldwide( n, dst ) register NODE *n; int dst;
{
	register TWORD ty = n->in.type;
	int uns = ISUNSIGNED( ty );

	if( ty == FLOAT || ty == DOUBLE ){
		cerror( "floating point not supported" );
		return;
		}
	/*
	 * An immediate constant is already a full 32 bit value: movsbl/movzbl
	 * need a memory operand, so "movsbl $0,%ebx" would not even assemble.
	 */
	if( n->in.op == ICON ){
		printf( "\tmovl\t" );
		adrput( n );
		printf( ",%s\n", rnames[dst] );
		return;
		}
	switch( tlen( n ) ){
	case 1:
		printf( "\t%s\t", uns ? "movzbl" : "movsbl" );
		prsub( n, 1 );
		printf( ",%s\n", rnames[dst] );
		break;
	case 2:
		printf( "\t%s\t", uns ? "movzwl" : "movswl" );
		prsub( n, 2 );
		printf( ",%s\n", rnames[dst] );
		break;
	default:
		if( n->in.op == REG && n->tn.rval == dst )
			break;
		printf( "\tmovl\t" );
		adrput( n );
		printf( ",%s\n", rnames[dst] );
		break;
		}
}

/*
 * Store the 32 bit register src into the lvalue l, truncating it to
 * the width of l's type.
 */
static
stwide( l, src ) register NODE *l; int src;
{
	switch( tlen( l ) ){
	case 1:
		printf( "\tmovb\t" );
		putstr( rnamesb[src] );
		putchar( ',' );
		adrput( l );
		putchar( '\n' );
		break;
	case 2:
		printf( "\tmovw\t" );
		putstr( rnamesw[src] );
		putchar( ',' );
		adrput( l );
		putchar( '\n' );
		break;
	default:
		if( l->in.op == REG && l->tn.rval == src )
			break;
		printf( "\tmovl\t%s,", rnames[src] );
		adrput( l );
		putchar( '\n' );
		break;
		}
}

zzzcode( p, c ) register NODE *p; {
	register int m;
	int val;

	switch( c ){

	case 'N':  /* logical ops, turned into 0-1 */
		/* use register given by register 1 */
		cbgen( 0, m=getlab(), 'I' );
		deflab( p->bn.label );
		printf( "\tmovl	$0,%s\n", rnames[getlr( p, '1' )->tn.rval] );
		deflab( m );
		return;

	case 'P':
		cbgen( p->in.op, p->bn.label, c );
		return;

	case 'A':
	case 'V':
		sconv( p, c == 'V' );
		return;

	case 'c':	/* assignment whose value is wanted in the condition codes */
		{
		register NODE *l;
		int dst, ty;

		sconv( p, 0 );
		l = (p->in.op == ASSIGN) ? getlr( p, 'L' ) : resc;
		dst = (l->in.op == REG) ? l->tn.rval : EBX;
		ty = tlen( l );
		if( ty == 1 )
			printf( "\ttestb\t%s,%s\n", rnamesb[dst], rnamesb[dst] );
		else if( ty == 2 )
			printf( "\ttestw\t%s,%s\n", rnamesw[dst], rnamesw[dst] );
		else
			printf( "\ttestl\t%s,%s\n", rnames[dst], rnames[dst] );
		return;
		}

	case 'C':	/* number of bytes pushed for the call */
		{
		extern int gc_numbytes;
		extern int xdebug;

		if (xdebug) printf("->%d<-",gc_numbytes);

		printf( "%d", gc_numbytes );
		return;
		}

	case 'X':	/* set condition codes from AL op AR */
		{
		/*
		 * The i386 cannot compare two memory operands, and a byte
		 * or word has to be widened first (the branches do not go
		 * through sconv), so the left hand side is always loaded
		 * into %ebx unless it already is a full register.
		 */
		register NODE *l, *r;
		register int dst, lw;

		l = p->in.left;
		r = p->in.right;
		lw = tlen( l );

		if( lw == 4 && l->in.op == REG ){
			dst = l->tn.rval;
			}
		else if( lw == 4 ){
			printf( "\tmovl	" );
			adrput( l );
			printf( ",%s\n", rnames[EBX] );
			dst = EBX;
			}
		else {
			ldwide( l, EBX );
			dst = EBX;
			}
		if( tlen( r ) != 4 && r->in.op != ICON ){
			/* widen the right hand side first: ldwide() emits a
			 * complete instruction line of its own, so it must not
			 * be called in the middle of the cmpl we are printing */
			ldwide( r, ESI );
			printf( "\tcmpl	%s,%s\n", rnames[ESI], rnames[dst] );
			}
		else {
			printf( "\tcmpl	" );
			adrput( r );
			printf( ",%s\n", rnames[dst] );
			}
		return;
		}

	case 'Y':	/* AND for condition codes */
		{
		/*
		 * As with ZX, a byte or word operand must be widened on its
		 * own: "movl" on a char leaf reads the three bytes that
		 * follow it, so "if (b_short & -2)" would test its
		 * neighbours as well.
		 */
		register NODE *l, *r;
		register int dst, lw;

		l = p->in.left;
		r = p->in.right;
		lw = tlen( l );

		if( lw == 4 && l->in.op == REG ){
			dst = l->tn.rval;
			}
		else if( lw == 4 ){
			printf( "\tmovl\t" );
			adrput( l );
			printf( ",%s\n", rnames[EBX] );
			dst = EBX;
			}
		else {
			ldwide( l, EBX );
			dst = EBX;
			}
		if( tlen( r ) != 4 && r->in.op != ICON ){
			ldwide( r, ESI );
			printf( "\tandl\t%s,%s\n", rnames[ESI], rnames[dst] );
			}
		else {
			printf( "\tandl\t" );
			adrput( r );
			printf( ",%s\n", rnames[dst] );
			}
		return;
		}

	case 'x':	/* compare AL against zero, with the width of AL */
		{
		register NODE *l;
		int ty;

		l = getlr( p, 'L' );
		ty = tlen( l );
		if( l->in.op == ICON ){	/* "cmp $0,$imm" does not assemble */
			printf( "\tmovl\t" );
			adrput( l );
			printf( ",%s\n\tcmpl\t$0,%s\n", rnames[EAX], rnames[EAX] );
			return;
			}
		printf( "\tcmp%c	$0,", ty == 1 ? 'b' : ty == 2 ? 'w' : 'l' );
		if( ty == 4 )
			adrput( l );
		else
			prsub( l, ty );
		putchar( '\n' );
		return;
		}

	case 'D':	/* INCR/DECR, value wanted */
	case 'E':	/* INCR/DECR, for effect only */
		{
		register NODE *l, *r;
		int ty;
		char *op;

		l = p->in.left;
		r = p->in.right;
		op = p->in.op == INCR ? "addl" : "subl";
		ty = tlen( l );

		if( c == 'E' && r->in.op == ICON && r->tn.lval == 1 ){
			printf( "\t%s%c	", p->in.op == INCR ? "inc" : "dec",
				ty == 1 ? 'b' : ty == 2 ? 'w' : 'l' );
			if( ty == 4 ) adrput( l );
			else prsub( l, ty );
			putchar( '\n' );
			return;
			}
		if( c == 'E' ){
			printf( "\t%s%c	", p->in.op == INCR ? "add" : "sub",
				ty == 1 ? 'b' : ty == 2 ? 'w' : 'l' );
			if( r->in.op == ICON ){
				adrcon( r->tn.lval );	/* prints the leading $ itself */
				}
			else
				prsub( r, ty );
			putchar( ',' );
			if( ty == 4 ) adrput( l );
			else prsub( l, ty );
			putchar( '\n' );
			return;
			}
		/* value needed: do it in %ebx, store back, leave the OLD value
		 * (post increment!) in A1.  i++ used to leave the new value in
		 * A1, so "if( i++ )" with i == 0 looked true, and cfront's
		 * "if( in_error++ )" fired on the very first error. */
		ldwide( l, EBX );
		if( resc[0].tn.rval != EBX )
			printf( "\tmovl	%s,%s\n", rnames[EBX],
				rnames[resc[0].tn.rval] );
		printf( "\t%s	", op );
		if( r->in.op == ICON ){
			printf( "$" );
			printf( CONFMT, r->tn.lval );
			printf( ",%s\n", rnames[EBX] );
			}
		else {
			adrput( r );
			printf( ",%s\n", rnames[EBX] );
			}
		stwide( l, EBX );
		return;
		}

	case 'K':	/* shift; result into A1, or in place for <<= */
		{
		register NODE *l, *r;
		int ty, uns, dst, asg;
		char *op;

		l = p->in.left;
		r = p->in.right;
		ty = tlen( l );
		uns = ISUNSIGNED( l->in.type );
		asg = asgop( p->in.op );
		if( p->in.op == LS || p->in.op == ASG LS )
			op = "shl";
		else if( uns )
			op = "shr";
		else
			op = "sar";
		dst = asg ? 0 : resc[0].tn.rval;

		if( r->in.op == ICON ){
			if( asg ){
				printf( "\t%s%c	$", op, 'l' );
				printf( CONFMT, r->tn.lval );
				putchar( ',' );
				adrput( l );
				putchar( '\n' );
				}
			else {
				printf( "\tmovl	" );
				adrput( l );
				printf( ",%s\n", rnames[dst] );
				printf( "\t%s%c	$", op, 'l' );
				printf( CONFMT, r->tn.lval );
				printf( ",%s\n", rnames[dst] );
				}
			return;
			}
		/* variable count: value in %ebx, count in %cl */
		printf( "\tmovl	" );
		adrput( l );
		printf( ",%s\n", rnames[EBX] );
		printf( "\tmovl	" );
		adrput( r );
		printf( ",%s\n", rnames[ECX] );
		printf( "\t%s%c	%%cl,%s\n", op, 'l', rnames[EBX] );
		if( asg )
			stwide( l, EBX );
		else
			printf( "\tmovl	%s,%s\n", rnames[EBX], rnames[dst] );
		return;
		}

	case 'Q':	/* DIV/MOD and their assignment forms */
		{
		register NODE *l, *r;
		int uns, ismod, isasg;

		l = p->in.left;
		r = p->in.right;
		uns = ISUNSIGNED( l->in.type );
		ismod = (p->in.op == MOD || p->in.op == ASG MOD);
		isasg = asgop( p->in.op );

		/* the divisor must not live in %eax or %edx, nor be an
		 * immediate (x86 divide takes no immediate operand) */
		if( r->in.op == REG && (r->tn.rval == EAX || r->tn.rval == EDX) ){
			printf( "\tmovl	%s,%s\n", rnames[r->tn.rval], rnames[EBX] );
			}
		else if( r->in.op == ICON ){
			printf( "\tmovl	$" );
			printf( CONFMT, r->tn.lval );
			printf( ",%s\n", rnames[EBX] );
			}
		if( l->in.op != REG || l->tn.rval != EAX ){
			printf( "\tmovl	" );
			adrput( l );
			printf( ",%s\n", rnames[EAX] );
			}
		if( uns )
			printf( "\tmovl	$0,%s\n", rnames[EDX] );
		else
			printf( "\tcltd\n" );
		printf( "\t%s	", uns ? "divl" : "idivl" );
		if( r->in.op == REG && (r->tn.rval == EAX || r->tn.rval == EDX) )
			putstr( rnames[EBX] );
		else if( r->in.op == ICON )
			putstr( rnames[EBX] );
		else
			adrput( r );
		putchar( '\n' );
		if( isasg ){
			printf( "\tmovl	%s,", rnames[ismod ? EDX : EAX] );
			adrput( l );
			putchar( '\n' );
			}
		else {
			if( resc[0].tn.rval != (ismod ? EDX : EAX) )
				printf( "\tmovl	%s,%s\n", rnames[ismod ? EDX : EAX],
					rnames[resc[0].tn.rval] );
			}
		return;
		}

	case 'M':	/* MOD of two raw operands, value in A1 */
		{
		register NODE *l, *r;
		int uns;

		l = p->in.left;
		r = p->in.right;
		uns = ISUNSIGNED( l->in.type );
		if( r->in.op == REG && (r->tn.rval == EAX || r->tn.rval == EDX) )
			printf( "\tmovl	%s,%s\n", rnames[r->tn.rval], rnames[EBX] );
		else if( r->in.op == ICON ){
			printf( "\tmovl	$" );
			printf( CONFMT, r->tn.lval );
			printf( ",%s\n", rnames[EBX] );
			}
		if( l->in.op != REG || l->tn.rval != EAX ){
			printf( "\tmovl	" );
			adrput( l );
			printf( ",%s\n", rnames[EAX] );
			}
		if( uns ) printf( "\tmovl	$0,%s\n", rnames[EDX] );
		else printf( "\tcltd\n" );
		printf( "\t%s	", uns ? "divl" : "idivl" );
		if( r->in.op == REG && (r->tn.rval == EAX || r->tn.rval == EDX) )
			putstr( rnames[EBX] );
		else if( r->in.op == ICON )
			putstr( rnames[EBX] );
		else
			adrput( r );
		printf( "\n\tmovl	%s,%s\n", rnames[EDX], rnames[resc[0].tn.rval] );
		return;
		}

	case 'S':  /* structure assignment / structure argument */
		stasg(p);
		break;

	case 'B':	/* assignment form of a binary op: AL is an lvalue */
		{
		register NODE *l, *r;
		int rmem;

		l = p->in.left;
		r = p->in.right;
		rmem = !(r->in.op == REG || r->in.op == ICON);

		if( p->in.op == ASG MUL && l->in.op != REG ){
			/* imul can only write to a register, so a memory
			 * destination has to be done through %ebx */
			printf( "\tmovl\t" );
			adrput( l );
			printf( ",%s\n", rnames[EBX] );
			printf( "\timull\t" );
			adrput( r );
			printf( ",%s\n", rnames[EBX] );
			printf( "\tmovl\t%s,", rnames[EBX] );
			adrput( l );
			putchar( '\n' );
			return;
			}
		if( l->in.op != REG && rmem ){
			/* the i386 has no mem-to-mem form */
			printf( "\tmovl\t" );
			adrput( r );
			printf( ",%s\n\t", rnames[EBX] );
			hopcode( 'L', p->in.op );
			printf( "\t%s,", rnames[EBX] );
			adrput( l );
			putchar( '\n' );
			return;
			}
		putchar( '\t' );
		hopcode( 'L', p->in.op );
		putchar( '\t' );
		adrput( r );
		putchar( ',' );
		adrput( l );
		putchar( '\n' );
		return;
		}

	case 'W':	/* += and friends applied to a sub-word lvalue */
		{
		register NODE *l, *r;

		l = p->in.left;
		r = p->in.right;
		ldwide( l, EBX );
		hopcode( 'L', p->in.op );
		printf( "\t" );
		if( r->in.op == ICON ){
			printf( "$" );
			printf( CONFMT, r->tn.lval );
			printf( ",%s\n", rnames[EBX] );
			}
		else {
			adrput( r );
			printf( ",%s\n", rnames[EBX] );
			}
		stwide( l, EBX );
		printf( "\tmovl	%s,%s\n", rnames[EBX], rnames[resc[0].tn.rval] );
		return;
		}

	default:
		cerror( "illegal zzzcode" );
		}
	}

/*
 * Copy a structure.  On the i386 this is a "rep movsb" with %esi/%edi
 * as source and destination, which is what a C library memcpy would do
 * anyway; %esi and %edi are never handed out by the register allocator.
 */
stasg(p)
	register NODE *p;
{
	register NODE *l, *r;
	register size;

	if( p->in.op == STASG ){
		l = p->in.left;
		r = p->in.right;
		}
	else if( p->in.op == STARG ){  /* store an arg into a temporary */
		r = p->in.left;
		l = NIL;
		}
	else {
		cerror( "STASG bad" );
		return;
		}

	if( r->in.op == ICON ) r->in.op = NAME;
	else if( r->in.op == REG ) r->in.op = OREG;
	else if( r->in.op != OREG && r->in.op != NAME ) cerror( "STASG-r" );

	size = p->stn.stsize;
	if( size <= 0 || size > 65535 )
		cerror("structure size <=0 or >65535");

	if( l == NIL ){
		/* push the structure onto the argument stack */
		printf( "\tsubl	$%d,%%esp\n", (size+3)&~3 );
		}

	if( size <= 4 ){
		/* the i386 has no mem-to-mem move, so small structures are
		 * copied through %ebx (a scratch register the allocator never
		 * hands out) */
		char *op;
		if( size == 4 )
			op = "movl";
		else if( size == 2 )
			op = "movw";
		else if( size == 1 )
			op = "movb";
		else
			goto bytes;

		if( r->in.op != REG || r->tn.rval != EBX ){
			printf( "\t%s\t", op );
			adrput( r );
			if( size == 4 )
				printf( ",%s\n", rnames[EBX] );
			else if( size == 2 )
				printf( ",%s\n", rnamesw[EBX] );
			else
				printf( ",%s\n", rnamesb[EBX] );
			}
		if( l == NIL )
			printf( "\t%s\t%s,(%%esp)\n", op,
				size == 4 ? rnames[EBX] :
				size == 2 ? rnamesw[EBX] : rnamesb[EBX] );
		else if( l->in.op != REG || l->tn.rval != EBX ){
			printf( "\t%s\t%s,", op,
				size == 4 ? rnames[EBX] :
				size == 2 ? rnamesw[EBX] : rnamesb[EBX] );
			adrput( l );
			putchar( '\n' );
			}
		return;
		}

bytes:
	printf( "\tleal	" );
	adrput( r );
	printf( ",%s\n", rnames[ESI] );
	if( l == NIL )
		printf( "\tmovl	%%esp,%s\n", rnames[EDI] );
	else {
		printf( "\tleal	" );
		adrput( l );
		printf( ",%s\n", rnames[EDI] );
		}
	printf( "\tmovl	$%d,%s\n", size, rnames[ECX] );
	printf( "\tcld\n\trep\n\tmovsb\n" );

	if( r->in.op == NAME ) r->in.op = ICON;
	else if( r->in.op == OREG ) r->in.op = REG;
	}

NODE *makearg( ty ) int ty; {
	register NODE *p;

	/* build a "-(sp)" style operand: an OREG based on the stack
	 * pointer with a zero offset, which is what the FORARG paths
	 * expect to write into */
	p = talloc();
	p->in.op = OREG;
	p->in.type = INCREF(ty);
	p->tn.rval = ESP;
	p->tn.lval = 0;
	p->in.name = "";
	return( p );
	}

/*
 * Conversions.  Instead of the elaborate VAX machine instruction
 * selection we simply widen the source into a full 32 bit register
 * (with the right sign extension) and then store it back with the
 * width of the destination.  That is correct for every integer
 * conversion, including the punning ones, because the extension is
 * what C requires and the store does the truncation.
 */
sconv( p, forarg ) register NODE *p; {
	register NODE *l, *r;
	int m, val;

	if (xdebug) eprint(p, 0, &val, &val);

	if (p->in.op == ASSIGN){
		l = getlr(p, 'L');
		r = getlr(p, 'R');
		}
	else if (p->in.op == SCONV) {
		m = p->in.type;
		if (forarg)
			l = makearg( m );
		else {
			l = resc;
			l->in.type = m;
			}
		r = getlr(p, 'L');
		if( r->in.op == ICON ){
			/* constants are converted by the front end */
			}
		}
	else {		/* OPLTYPE */
		m = INT;
		if (forarg)
			l = makearg( m );
		else {
			l = resc;
			l->in.type = m;
			}
		r = getlr(p, 'L');
		}

	if( r->in.type == FLOAT || r->in.type == DOUBLE ||
	    l->in.type == FLOAT || l->in.type == DOUBLE ){
		cerror( "floating point not supported" );
		if (forarg) tfree(l);
		return;
		}

	/* widen the source into a register: the destination itself when it
	 * already is a register, %ebx otherwise */
	{
	int dst = (l->in.op == REG) ? l->tn.rval : EBX;

	ldwide( r, dst );

	if( forarg ){
		printf( "\tpushl	%s\n", rnames[dst] );
		tfree( l );
		return;
		}
	if( l->in.op != REG )
		stwide( l, dst );
	}
	}

/* collapsible() is not used by the i386 backend but the framework
 * references it from nowhere else; kept out. */

rmove( rt, rs, t ) TWORD t; {
	printf( "\tmovl	%s,%s\n", rnames[rs], rnames[rt] );
	}

struct respref
respref[] = {
	INTAREG|INTBREG,	INTAREG|INTBREG,
	INAREG|INBREG,	INAREG|INBREG|SOREG|STARREG|STARNM|SNAME|SCON,
	INTEMP,	INTEMP,
	FORARG,	FORARG,
	INTEMP,	INTAREG|INAREG|INTBREG|INBREG|SOREG|STARREG|STARNM,
	0,	0 };

setregs(){ /* set up temporary registers */
	fregs = 3;	/* %eax, %ecx and %edx */
	}

/*ARGSUSED*/
rewfld( p ) NODE *p; {
	return(1);
	}

/*ARGSUSED*/
callreg(p) NODE *p; {
	return( EAX );
	}

/*ARGSUSED*/
base( p ) register NODE *p; {
	return( -1 );
	}

/*ARGSUSED*/
offset( p, tyl ) register NODE *p; int tyl; {
	return( -1 );
	}

/*ARGSUSED*/
makeor2( p, q, b, o ) register NODE *p, *q; register int b, o; {
	cerror( "makeor2 called" );
	}

canaddr( p ) NODE *p; {
	register int o = p->in.op;

	if( o==NAME || o==REG || o==ICON || o==OREG ||
	    (o==UNARY MUL && shumul(p->in.left)) ) return(1);
	return(0);
	}

flshape( p ) NODE *p; {
	register int o = p->in.op;

	return( o == REG || o == NAME || o == ICON || o == OREG );
	}

/* INTEMP shapes must not contain any temporary registers */
shtemp( p ) register NODE *p; {
	int r;

	if( p->in.op == STARG ) p = p->in.left;

	switch (p->in.op) {
	case REG:
		return( !istreg(p->tn.rval) );
	case OREG:
		r = p->tn.rval;
		return( !istreg(r) );
	case UNARY MUL:
		p = p->in.left;
		return( p->in.op != UNARY MUL && shtemp(p) );
		}

	if( optype( p->in.op ) != LTYPE ) return(0);
	return(1);
	}

shumul( p ) register NODE *p; {
	extern int xdebug;

	if (xdebug) {
		int val;
		printf("shumul:\n");
		eprint(p, 0, &val, &val);
		}

	/*
	 * Only "*(register)" can be expressed directly in AT&T syntax.
	 * Everything else (a pointer sitting in memory, an offset, ...)
	 * has to be turned into an OREG first, which the framework does
	 * by calling offstar() when this returns 0.
	 */
	if( p->in.op == REG ) return( STARNM );

	return( 0 );
	}

adrcon( val ) CONSZ val; {
	putchar( '$' );
	printf( CONFMT, val );
	}

conput( p ) register NODE *p; {
	switch( p->in.op ){

	case ICON:
		acon( p );
		return;

	case REG:
		putstr( rnames[p->tn.rval] );
		return;

	default:
		cerror( "illegal conput" );
		}
	}

/*ARGSUSED*/
insput( p ) NODE *p; {
	cerror( "insput" );
	}

upput( p, size ) NODE *p; int size; {
	cerror( "upput" );
	}

adrput( p ) register NODE *p; {
	register int r;
	/* output an address, with offsets, from p */

	if( p->in.op == FLD ){
		p = p->in.left;
		}
	switch( p->in.op ){

	case NAME:
		acon( p );
		return;

	case ICON:
		/* addressable value of the constant */
		putchar( '$' );
		acon( p );
		return;

	case REG:
		putstr( rnames[p->tn.rval] );
		return;

	case OREG:
		r = p->tn.rval;
		if( p->tn.lval != 0 || p->in.name[0] != '\0' ){
			acon( p );
			}
		printf( "(%s)", rnames[r] );
		return;

	case UNARY MUL:
		/* indirect through a register.  AT&T has no '*' marker for
		 * memory operands, only for indirect jumps and calls, and
		 * no memory-indirect addressing mode either; anything that
		 * is not "*(%reg)" is turned into an OREG by offstar(). */
		if( p->in.left->in.op == REG ){
			printf( "(%s)", rnames[p->in.left->tn.rval] );
			}
		else if( p->in.left->in.op == OREG &&
			 p->in.left->tn.lval == 0 ){
			printf( "(%s)", rnames[p->in.left->tn.rval] );
			}
		else {
			cerror( "adrput: bad indirect" );
			}
		return;

	default:
		cerror( "illegal address" );
		return;

		}

	}

acon( p ) register NODE *p; { /* print out a constant */

	if( p->in.name[0] == '\0' )
		printf( CONFMT, p->tn.lval);
	else {
		putstr( p->in.name );
		if( p->tn.lval != 0 ) {
			putchar( '+' );
			printf( CONFMT, p->tn.lval );
			}
		}
	}

genscall( p, cookie ) register NODE *p; {
	/* structure valued call */
	return( gencall( p, cookie ) );
	}

/* tbl */
int gc_numbytes;
/* tbl */

/*ARGSUSED*/
gencall( p, cookie ) register NODE *p; {
	/* generate the call given by p */
	register NODE *p1;
	register int temp, temp1;
	register int m;
	int stbuf = 0;

	if( p->in.right ) temp = argsize( p->in.right );
	else temp = 0;

	if( p->in.op == STCALL || p->in.op == UNARY STCALL ){
		/* the caller supplies a buffer for the returned structure
		 * and passes its address as a hidden first argument */
		if( p->stn.stsize > temp ) temp1 = p->stn.stsize;
		else temp1 = temp;
		stbuf = freetemp( (p->stn.stsize + (SZINT/SZCHAR) - 1) / (SZINT/SZCHAR) );
		temp += SZINT/SZCHAR;
		}

	if( p->in.right ){ /* make temp node, put offset in, and generate args */
		genargs( p->in.right );
		}

	if( stbuf ){
		/* leftmost argument: address of the return buffer */
		printf( "\tleal	%d(%%ebp),%s\n", BITOOR(stbuf), rnames[EAX] );
		printf( "\tpushl	%s\n", rnames[EAX] );
		}

	p1 = p->in.left;
	if( p1->in.op != ICON ){
		if( p1->in.op != REG ){
			if( p1->in.op != OREG ){
				if( p1->in.op != NAME ){
					order( p1, INAREG );
					}
				}
			}
		}

/* tbl
	setup gc_numbytes so reference to ZC works */

	gc_numbytes = temp;
/* tbl */

	p->in.op = UNARY CALL;
	m = match( p, INTAREG|INTBREG );

	return(m != MDONE);
	}

/* tbl */
char *
ccbranches[] = {
	"e",	/* EQ */
	"ne",	/* NE */
	"le",	/* LE */
	"l",	/* LT */
	"ge",	/* GE */
	"g",	/* GT */
	"be",	/* ULE */
	"b",	/* ULT */
	"ae",	/* UGE */
	"a",	/* UGT */
	};
/* tbl */

/*ARGSUSED*/
cbgen( o, lab, mode ) { /*   printf conditional and unconditional branches */

	if( o != 0 && ( o < EQ || o > UGT ) )
		cerror( "bad conditional branch: %s", opst[o] );
	printf( "	j%s	L%d\n", o == 0 ? "mp" : ccbranches[o-EQ], lab );
	}

nextcook( p, cookie ) NODE *p; {
	/* we have failed to match p with cookie; try another */
	if( cookie == FORREW ) return( 0 );  /* hopeless! */
	if( !(cookie&(INTAREG|INTBREG)) ) return( INTAREG|INTBREG );
	if( !(cookie&INTEMP) && asgop(p->in.op) ) return( INTEMP|INAREG|INTAREG|INTBREG|INBREG );
	return( FORREW );
	}

/*ARGSUSED*/
lastchance( p, cook ) NODE *p; {
	/* forget it! */
	return(0);
	}

optim2( p ) register NODE *p; {
	/* do local tree transformations and optimizations */

	int o;
	int i, mask;
	register NODE *l, *r;

	switch( o = p->in.op ){

	case ASG PLUS:
	case ASG MINUS:
	case ASG MUL:
	case ASG OR:
		/* reduce the range of a constant rhs to the type of lhs */
		l = p->in.left;
		r = p->in.right;
		if( tlen(l) < SZINT/SZCHAR &&
		    r->in.op==ICON && r->in.name[0]==0 ){
			mask = (1 << tlen(l) * SZCHAR) - 1;
			if( r->tn.lval & (mask & ~(mask >> 1)) )
				r->tn.lval |= ~mask;
			else
				r->tn.lval &= mask;
			}
		break;

	case LT:
	case LE:
	case GT:
	case GE:
	case ULT:
	case ULE:
	case UGT:
	case UGE:
	case EQ:
	case NE:
		/*
		 * The i386 cannot compare an immediate against anything
		 * but a register, so constants are kept on the right.
		 */
		r = p->in.right;
		l = p->in.left;
		if( r->in.op == ICON && r->in.name[0] == 0 &&
		    l->in.op != ICON ){
			break;
			}
		if( l->in.op == ICON && r->in.op != ICON ){
			p->in.left = r;
			p->in.right = l;
			switch( o ){
			case LT: p->in.op = GT; break;
			case GT: p->in.op = LT; break;
			case LE: p->in.op = GE; break;
			case GE: p->in.op = LE; break;
			case ULT: p->in.op = UGT; break;
			case UGT: p->in.op = ULT; break;
			case ULE: p->in.op = UGE; break;
			case UGE: p->in.op = ULE; break;
				}
			}
		break;

	case AND:
		/* commute so that constants live on the right */
		if( (l = p->in.left)->in.op == ICON && l->in.name[0] == 0 ){
			p->in.left = p->in.right;
			p->in.right = l;
			}
		break;

	case SCONV:
		l = p->in.left;
		if( mixtypes(p, l) ) return;
		if( l->in.op == PCONV )
			return;
		if( (l->in.op == CALL || l->in.op == UNARY CALL) &&
		    l->in.type != INT && l->in.type != UNSIGNED )
			return;

		/* Only trust it to get it right if the size is the same */
		if( tlen(p) != tlen(l) )
			return;

		/* clobber conversion */
		l->in.type = p->in.type;
		ncopy( p, l );
		l->in.op = FREE;

		break;

	case ASSIGN:
		/*
		 * Conversions are equivalent to assignments;
		 * when the two operations are combined, we can
		 * sometimes zap the conversion.
		 */
		r = p->in.right;
		l = p->in.left;
		if ( r->in.op == SCONV &&
		     !mixtypes(l, r) &&
		     l->in.op != FLD &&
		     tlen(l) == tlen(r) ) {
				p->in.right = r->in.left;
				r->in.op = FREE;
			}
		break;

	case RS:
	case ASG RS:
	case LS:
	case ASG LS:
		/* pick up degenerate shifts */
		l = p->in.left;
		r = p->in.right;
		if( !(r->in.op == ICON && r->tn.name[0] == '\0') )
			break;
		i = r->tn.lval;
		if( i < 0 ){
			if( o == LS || o == ASG LS )
				p->in.op = o = (o == LS ? RS : ASG RS);
			else
				p->in.op = o = (o == RS ? LS : ASG LS);
			i = -i;
			r->tn.lval = i;
			}
		if( o == LS || o == ASG LS ){
			if( i < SZINT )
				break;
			}
		else {
			if( i < tlen(l) * SZCHAR )
				break;
			}
		/* shift count >= width: result is zero */
		if( !asgop( o ) )
			if( tshape(l, SAREG|SNAME|SCON|SOREG|STARNM) ) {
				tfree(l);
				ncopy(p, r);
				r->in.op = FREE;
				p->tn.lval = 0;
				}
			else {
				p->in.op = COMOP;
				r->tn.lval = 0;
				}
		else {
			p->in.op = ASSIGN;
			r->tn.lval = 0;
			}
		break;
		}
	}

degenerate(p) register NODE *p; {
	return( 0 );
	}

/* added by jwf */
struct functbl {
	int fop;
	TWORD ftype;
	char *func;
	} opfunc[] = {
	DIV,		TANY,	"udiv",
	MOD,		TANY,	"urem",
	ASG DIV,	TANY,	"audiv",
	ASG MOD,	TANY,	"aurem",
	0,	0,	0 };

hardops(p)  register NODE *p; {
	/* change hard to do operators into function calls.
	 * Not needed on the i386: the hardware does signed and
	 * unsigned divide directly, and there are no register
	 * pairs to worry about. */
	return;
	}

zappost(p) NODE *p; {
	/* look for ++ and -- operators and remove them */

	register int o, ty;
	register NODE *q;
	o = p->in.op;
	ty = optype( o );

	switch( o ){

	case INCR:
	case DECR:
			q = p->in.left;
			p->in.right->in.op = FREE;  /* zap constant */
			ncopy( p, q );
			q->in.op = FREE;
			return;

		}

	if( ty == BITYPE ) zappost( p->in.right );
	if( ty != LTYPE ) zappost( p->in.left );
}

fixpre(p) NODE *p; {

	register int o, ty;
	o = p->in.op;
	ty = optype( o );

	switch( o ){

	case ASG PLUS:
			p->in.op = PLUS;
			break;
	case ASG MINUS:
			p->in.op = MINUS;
			break;
		}

	if( ty == BITYPE ) fixpre( p->in.right );
	if( ty != LTYPE ) fixpre( p->in.left );
}

/*ARGSUSED*/
NODE * addroreg(l) NODE *l;
{
	cerror("address of OREG taken");
	/*NOTREACHED*/
}



# ifndef ONEPASS
main( argc, argv ) char *argv[]; {
	return( mainp2( argc, argv ) );
	}
# endif

strip(p) register NODE *p; {
	NODE *q;

	/* strip nodes off the top when no side effects occur */
	for( ; ; ) {
		switch( p->in.op ) {
		case SCONV:			/* remove lint tidbits */
			q = p->in.left;
			ncopy( p, q );
			q->in.op = FREE;
			break;
		/* could probably add a few more here */
		default:
			return;
			}
		}
	}

myreader(p) register NODE *p; {
	strip( p );		/* strip off operations with no side effects */
	canon( p );		/* expands r-vals for fields */
	walkf( p, hardops );	/* convert ops to function calls */
	walkf( p, optim2 );
	}
