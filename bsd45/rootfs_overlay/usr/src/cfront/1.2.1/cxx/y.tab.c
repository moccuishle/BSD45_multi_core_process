
# line 25 "gram.y"
#include "cfront.h"
#include "size.h"

#define YYMAXDEPTH 300

static cdi = 0;
static Pnlist cd = 0, cd_vec[BLMAX];
static char stmt_seen = 0, stmt_vec[BLMAX];
static Plist tn_vec[BLMAX];

void sig_name(Pname);	// fcts put into norm2.c just to get them out of gram.y
Ptype tok_to_type(TOK);
void memptrdcl(Pname, Pname, Ptype, Pname);

#define lex_unget(x) back = x

#define Ndata(a,b)	b->normalize(Pbase(a),0,0)
#define Ncast(a,b)	b->normalize(Pbase(a),0,1)
#define Nfct(a,b,c)	b->normalize(Pbase(a),Pblock(c),0)
#define Ncopy(n)	(n->base==TNAME)?new name(n->string):n

#define Finit(p)	Pfct(p)->f_init
#define Fargdcl(p,q,r)	Pfct(p)->argdcl(q,r)
#define Freturns(p)	Pfct(p)->returns
#define Vtype(v)	Pvec(v)->typ
#define Ptyp(p)		Pptr(p)->typ

		/* avoid redefinitions */
#undef EOFTOK
#undef ASM
#undef BREAK
#undef CASE
#undef CONTINUE
#undef DEFAULT
#undef DELETE
#undef DO
#undef ELSE
#undef ENUM
#undef FOR
#undef FORTRAN
#undef GOTO
#undef IF
#undef NEW
#undef OPERATOR
#undef RETURN
#undef SIZEOF
#undef SWITCH
#undef THIS
#undef WHILE
#undef LP
#undef RP
#undef LB
#undef RB
#undef REF
#undef DOT	
#undef NOT	
#undef COMPL	
#undef MUL	
#undef AND	
#undef PLUS	
#undef MINUS	
#undef ER	
#undef OR	
#undef ANDAND
#undef OROR
#undef QUEST
#undef COLON
#undef ASSIGN
#undef CM
#undef SM	
#undef LC	
#undef RC
#undef ID
#undef STRING
#undef ICON
#undef FCON	
#undef CCON	
#undef ZERO
#undef ASOP
#undef RELOP
#undef EQUOP
#undef DIVOP
#undef SHIFTOP
#undef ICOP
#undef TYPE
#undef TNAME
#undef EMPTY
#undef NO_ID
#undef NO_EXPR
#undef ELLIPSIS
#undef AGGR
#undef MEM
#undef CAST
#undef ENDCAST
#undef MEMPTR
#undef PR

# line 123 "gram.y"
typedef union  {
	char*	s;
	TOK	t;
	int	i;
	loc	l;
	Pname	pn;
	Ptype	pt;
	Pexpr	pe;
	Pstmt	ps;
	Pbase	pb;
	Pnlist	nl;
	Pslist	sl;
	Pelist	el;
	PP	p;	// fudge: pointer to all class node objects
} YYSTYPE;

# line 139 "gram.y"
extern YYSTYPE yylval, yyval;
extern int yyparse();

Pname syn()
{
ll:
	switch (yyparse()) {
	case 0:		return 0;	// EOF
	case 1:		goto ll;	// no action needed
	default:	return yyval.pn;
	}
}

void look_for_hidden(Pname n, Pname nn)
{
	Pname nx = ktbl->look(n->string,HIDDEN);
	if (nx == 0) error("nonTN%n before ::%n",n,nn);
	nn->n_qualifier = nx;
}
# define EOFTOK 0
# define ASM 1
# define BREAK 3
# define CASE 4
# define CONTINUE 7
# define DEFAULT 8
# define DELETE 9
# define DO 10
# define ELSE 12
# define ENUM 13
# define FOR 16
# define FORTRAN 17
# define GOTO 19
# define IF 20
# define NEW 23
# define OPERATOR 24
# define RETURN 28
# define SIZEOF 30
# define SWITCH 33
# define THIS 34
# define WHILE 39
# define LP 40
# define RP 41
# define LB 42
# define RB 43
# define REF 44
# define DOT 45
# define NOT 46
# define COMPL 47
# define MUL 50
# define AND 52
# define PLUS 54
# define MINUS 55
# define ER 64
# define OR 65
# define ANDAND 66
# define OROR 67
# define QUEST 68
# define COLON 69
# define ASSIGN 70
# define CM 71
# define SM 72
# define LC 73
# define RC 74
# define CAST 113
# define ENDCAST 122
# define MEMPTR 173
# define ID 80
# define STRING 81
# define ICON 82
# define FCON 83
# define CCON 84
# define ZERO 86
# define ASOP 90
# define RELOP 91
# define EQUOP 92
# define DIVOP 93
# define SHIFTOP 94
# define ICOP 95
# define TYPE 97
# define TNAME 123
# define EMPTY 124
# define NO_ID 125
# define NO_EXPR 126
# define ELLIPSIS 155
# define AGGR 156
# define MEM 160
# define PR 175
#define yyclearin yychar = -1
#define yyerrok yyerrflag = 0
extern int yychar;
extern int yyerrflag;
#ifndef YYMAXDEPTH
#define YYMAXDEPTH 150
#endif
YYSTYPE yylval, yyval;
typedef int yytabelem;
# define YYERRCODE 256

# line 1226 "gram.y"


yytabelem yyexca[] ={
-1, 1,
	0, -1,
	-2, 0,
-1, 31,
	71, 21,
	72, 21,
	-2, 20,
-1, 45,
	155, 237,
	-2, 181,
-1, 52,
	155, 237,
	-2, 181,
-1, 231,
	1, 129,
	3, 129,
	4, 129,
	7, 129,
	8, 129,
	9, 129,
	10, 129,
	13, 129,
	16, 129,
	19, 129,
	20, 129,
	23, 129,
	24, 129,
	28, 129,
	30, 129,
	33, 129,
	34, 129,
	39, 129,
	40, 129,
	46, 129,
	47, 129,
	50, 129,
	52, 129,
	54, 129,
	55, 129,
	64, 129,
	65, 129,
	66, 129,
	67, 129,
	68, 129,
	70, 129,
	71, 129,
	72, 129,
	73, 129,
	113, 129,
	80, 129,
	81, 129,
	82, 129,
	83, 129,
	84, 129,
	86, 129,
	90, 129,
	91, 129,
	92, 129,
	93, 129,
	94, 129,
	95, 129,
	97, 129,
	123, 129,
	156, 129,
	160, 129,
	-2, 0,
-1, 258,
	72, 52,
	-2, 102,
-1, 259,
	72, 51,
	-2, 63,
	};
# define YYNPROD 246
# define YYLAST 1573
yytabelem yyact[]={

   133,   388,    46,    44,   140,    17,   171,   233,   144,    63,
    64,   108,   302,   353,   299,   242,    53,    51,   143,   311,
   212,   209,   122,    20,   264,   304,    24,   358,    25,    95,
   170,    10,    21,   207,    36,    24,    14,    25,    53,    51,
   208,   106,   225,    37,   393,   160,    23,   331,   149,    52,
   132,    47,    62,    57,    49,    48,   349,   151,   237,    99,
   150,    96,    53,    51,    53,    51,    28,    23,   301,    22,
    28,    98,    28,   185,    92,   138,   265,   146,    96,    91,
   357,     6,   404,    18,   146,   100,   397,   172,   239,   261,
    22,   153,   329,    24,   161,    25,   234,   245,   261,   210,
   372,   260,   259,    24,    97,    25,   181,    24,   245,    25,
   309,   178,    40,   175,    39,   380,   191,   174,    24,   198,
    25,    97,   308,    38,   224,   214,   215,   216,   217,   218,
   219,   220,   221,   138,   330,   225,   235,   243,    28,   229,
    16,   226,   227,   211,   213,   258,   231,    28,   243,    26,
    34,   223,   244,   208,    34,   173,    19,   422,    26,   386,
   250,   249,    36,   230,   326,   304,    61,   161,   297,    50,
    36,    37,   238,   135,   165,    24,   241,    25,    96,    37,
   241,    28,   139,   268,   269,   270,   271,   272,   273,   274,
   275,   276,   277,   278,   279,   280,   281,   282,   283,   257,
   284,   312,   285,    94,   263,   267,    57,   252,   287,    29,
    96,   294,   295,    29,   286,    29,    26,   300,   179,   303,
     7,    97,    34,   266,    96,   255,    26,   288,   291,     8,
    26,    19,   298,   254,   169,    36,    23,    36,   296,   314,
   131,    26,   211,   305,    37,   320,    37,   131,   241,   319,
   244,   244,    18,    97,   213,   307,    23,   139,   318,    22,
   323,   324,    24,   328,    25,    19,   292,    97,   327,   103,
   104,   146,    18,   289,   228,   177,    23,   313,   240,    22,
   262,    29,    24,   146,    25,   156,   395,   256,   155,   317,
    29,   139,    15,    28,   356,     5,   130,   159,    26,    22,
    54,   336,   343,   130,   337,   346,   300,   340,   341,   303,
   303,   366,    15,   345,   166,   344,   347,   348,   350,   351,
   375,   373,   414,   167,    29,   399,   320,   320,   376,   379,
   377,   245,    56,   381,   374,    61,   342,   339,   136,   293,
    47,    24,    23,    25,    48,   382,   290,   343,    54,   137,
   346,   346,   203,   366,   201,    59,   204,   205,   202,    47,
   338,   345,   390,    48,   392,    22,   384,    45,   321,    47,
   396,   243,   105,    48,   335,    55,   316,    19,    45,   389,
    47,   401,   400,   247,    48,    26,   403,   402,   164,   366,
   406,   366,   236,   366,   176,   411,   136,   102,   154,   366,
   158,   391,   405,   139,   407,    26,   409,   200,    41,   366,
    42,   366,   413,   366,   322,   387,   366,   107,   424,   251,
   366,    28,   417,   426,   418,   421,   420,   315,   428,   423,
   366,   111,   131,   425,    28,   185,    29,   206,   120,   183,
   184,    30,   129,   430,   251,    23,    47,   203,   123,   201,
    48,   204,   205,    43,   117,   118,   415,   412,   113,   394,
   114,    18,   116,   115,    26,    11,   410,   408,    22,   383,
    47,    24,   398,    25,    48,   310,    31,   141,   191,   189,
    45,   134,    47,    58,    60,   101,    48,   145,   130,   127,
   125,   126,   128,    88,   124,   162,   142,   354,    45,   325,
    47,    15,   200,   119,    48,   147,   352,   355,    32,   367,
   364,   163,    93,   368,   365,   107,   371,    27,    19,    28,
    12,   112,   361,   185,     1,   370,   359,   183,   184,   111,
   131,   148,   378,    47,   369,   232,   120,    48,     2,   362,
   129,    45,   157,    47,    13,   360,   123,    48,     0,     0,
     0,     0,   117,   118,     0,     0,   113,     0,   114,     0,
   116,   115,     0,     0,    29,     0,   191,     0,   121,   180,
     0,     0,     0,     0,     0,     0,     0,    29,     0,   231,
   385,   152,     0,     0,     0,     0,   363,   127,   125,   126,
   128,     0,   124,     0,    26,     0,   168,     0,     0,     0,
     0,   119,     0,   147,   180,   355,     0,   367,   364,     0,
     0,   368,   365,   107,   371,     0,     0,    28,   248,   112,
   361,     0,     0,   370,   359,     0,     0,   111,   131,   148,
     0,   185,   369,   186,   120,   183,   184,   362,   129,     0,
     0,     0,     0,   360,   123,   188,   187,   193,   194,   197,
   117,   118,     0,     0,   113,     0,   114,     0,   116,   115,
     0,     0,    29,     0,     0,     0,   121,     0,     4,     9,
     0,     0,   192,   190,   191,   189,     0,   231,     0,     0,
     0,    28,    28,     0,   363,   127,   125,   126,   128,     0,
   124,     0,    23,    23,     0,     0,     0,     0,     0,   119,
     0,   147,     0,     0,     0,     0,     0,     0,    18,    18,
     0,     0,     0,     0,     0,    22,    22,   112,    24,    24,
    25,    25,     0,     0,     0,     0,     0,   148,     0,     0,
   107,     0,     0,     0,    28,     0,     0,     0,    40,     0,
     3,    33,     0,     0,   111,   131,     0,     0,    15,    38,
     0,   120,     0,     0,   185,   129,   186,     0,   183,   184,
    29,   123,     0,     0,   121,    19,    34,   117,   118,     0,
     0,   113,     0,   114,     0,   116,   115,     0,     0,   185,
     0,   186,     0,   183,   184,     0,     0,     0,     0,     0,
     0,    13,    35,   188,   134,   192,   190,   191,   189,     0,
     0,   130,   127,   125,   126,   128,     0,   124,     0,     0,
     0,     0,   107,     0,     0,     0,   119,     0,   147,     0,
   192,   190,   191,   189,    29,    29,   111,   131,     0,     0,
     0,   185,     0,   120,   112,   183,   184,   129,     0,     0,
     0,    26,    26,   123,   148,     0,     0,     0,     0,   117,
   118,     0,     0,   113,     0,   114,     0,   116,   115,     0,
     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     0,     0,   192,   190,   191,   189,   134,    29,     0,     0,
     0,   121,   107,   130,   127,   125,   126,   128,     0,   124,
   185,     0,   186,     0,   183,   184,   111,   131,   119,     0,
   109,     0,     0,   120,   188,   187,   193,   129,     0,     0,
     0,     0,     0,   123,     0,     0,   112,     0,     0,   117,
   118,     0,     0,   113,     0,   114,   110,   116,   115,     0,
     0,   192,   190,   191,   189,     0,     0,     0,     0,     0,
   111,   131,     0,     0,     0,     0,     0,   120,     0,     0,
     0,   129,     0,   130,   127,   125,   126,   128,     0,   124,
   111,   131,     0,   121,   118,     0,     0,   120,   119,   185,
   109,   129,     0,   183,   184,     0,     0,   123,     0,   199,
     0,     0,     0,   117,   118,     0,   112,   113,     0,   114,
     0,   116,   115,     0,     0,     0,   110,   130,   127,   125,
   126,   128,     0,   124,     0,     0,     0,     0,     0,     0,
   192,     0,   191,   189,     0,     0,     0,   130,   127,   125,
   126,   128,     0,   124,   111,   131,     0,     0,     0,     0,
   112,   120,   119,   121,   109,   129,     0,     0,     0,     0,
   110,   123,     0,     0,     0,     0,     0,   117,   118,     0,
   112,   113,     0,   114,     0,   116,   115,     0,     0,   185,
   110,   186,     0,   183,   184,     0,     0,     0,     0,   111,
   131,     0,     0,   188,   187,     0,   120,   121,     0,     0,
   129,   130,   127,   125,   126,   128,   123,   124,   111,   131,
     0,     0,     0,   118,     0,   120,   119,   121,   109,   129,
   192,   190,   191,   189,     0,   123,     0,     0,     0,     0,
     0,   117,   118,     0,   112,   113,     0,   114,     0,   116,
   115,     0,     0,     0,   110,     0,   130,   127,   125,   126,
   128,     0,   124,     0,     0,     0,     0,     0,     0,     0,
     0,   119,     0,     0,     0,   130,   127,   125,   126,   128,
     0,   124,     0,     0,    85,     0,     0,     0,     0,   112,
   119,   121,   109,     0,     0,     0,     0,     0,    84,   110,
     0,     0,     0,     0,     0,     0,     0,     0,   222,     0,
     0,     0,     0,     0,     0,    77,     0,    78,   110,    86,
    87,    79,    80,     0,   429,    67,     0,    68,     0,    65,
    66,     0,     0,   185,     0,   186,   121,   183,   184,    70,
    69,    75,    76,     0,     0,    83,     0,   188,   187,   193,
   194,   197,     0,   182,   196,   121,     0,     0,     0,     0,
     0,     0,     0,     0,     0,    82,    74,    72,    73,    71,
    81,     0,    89,   195,   192,   190,   191,   189,     0,   185,
     0,   186,     0,   183,   184,     0,     0,     0,     0,     0,
     0,     0,     0,   188,   187,   193,   194,   197,    90,   182,
   196,   427,     0,     0,     0,     0,     0,     0,     0,     0,
   185,     0,   186,     0,   183,   184,     0,     0,     0,   195,
   192,   190,   191,   189,   188,   187,   193,   194,   197,   419,
   182,   196,   416,     0,     0,     0,     0,     0,     0,     0,
     0,   185,     0,   186,     0,   183,   184,     0,     0,     0,
   195,   192,   190,   191,   189,   188,   187,   193,   194,   197,
     0,   182,   196,     0,     0,   334,     0,     0,     0,     0,
     0,     0,   185,     0,   186,     0,   183,   184,     0,     0,
     0,   195,   192,   190,   191,   189,   188,   187,   193,   194,
   197,     0,   182,   196,     0,     0,   333,     0,     0,     0,
     0,     0,     0,   185,     0,   186,     0,   183,   184,     0,
     0,     0,   195,   192,   190,   191,   189,   188,   187,   193,
   194,   197,     0,   182,   196,     0,     0,     0,     0,     0,
     0,     0,     0,     0,   185,     0,   186,     0,   183,   184,
     0,     0,     0,   195,   192,   190,   191,   189,   188,   187,
   193,   194,   197,   332,   182,   196,   306,     0,     0,     0,
     0,     0,     0,     0,     0,   185,     0,   186,     0,   183,
   184,     0,     0,     0,   195,   192,   190,   191,   189,   188,
   187,   193,   194,   197,     0,   182,   196,     0,     0,   246,
     0,     0,     0,     0,     0,     0,   185,     0,   186,     0,
   183,   184,     0,     0,     0,   195,   192,   190,   191,   189,
   188,   187,   193,   194,   197,     0,   182,   196,     0,     0,
     0,     0,     0,     0,     0,     0,     0,   185,     0,   186,
     0,   183,   184,     0,     0,     0,   195,   192,   190,   191,
   189,   188,   187,   193,   194,   197,     0,   182,   196,     0,
     0,     0,     0,     0,     0,     0,     0,     0,   185,     0,
   186,     0,   183,   184,     0,     0,     0,   195,   192,   190,
   191,   189,   188,   187,   193,   194,   197,     0,   182,     0,
     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     0,     0,     0,     0,     0,     0,     0,     0,   195,   192,
   190,   191,   189 };
yytabelem yypact[]={

   668, -1000, -1000, -1000, -1000, -1000, -1000, -1000, -1000,   401,
   669,   338, -1000,     9, -1000,   255,   252,   232,   212, -1000,
 -1000, -1000,   -71,  1145,   -18,   -23, -1000, -1000,   130,    -2,
     4,   327,   198, -1000, -1000,     9, -1000, -1000,   303, -1000,
   873,   803, -1000,   280, -1000,   721, -1000,   873,   917, -1000,
 -1000, -1000,   408, -1000,   318,   243,   240, -1000,   440,     9,
   501,     9, -1000, -1000, -1000, -1000, -1000, -1000, -1000, -1000,
 -1000, -1000, -1000, -1000, -1000, -1000, -1000,   359,   254, -1000,
 -1000, -1000, -1000, -1000, -1000, -1000, -1000, -1000,   -24, -1000,
 -1000, -1000, -1000,   421,     7,    82, -1000, -1000, -1000,    44,
   353,   280,   803,    43, -1000,   873,  1478,   937,   312,   397,
    -7,    59,   168,  1001,  1001,  1001,  1001,  1001,  1001,  1001,
  1065,   -19, -1000,   873, -1000, -1000, -1000, -1000, -1000, -1000,
  -118,  1145,   202,  1478,   803,    73, -1000,    56,   669, -1000,
   351,    17,   207, -1000, -1000, -1000,    57,   397,    -7,  1416,
 -1000,   342,   212, -1000, -1000, -1000, -1000,   404, -1000, -1000,
 -1000,   -24, -1000, -1000, -1000,   161,   153, -1000,   218,    22,
    27, -1000,   210,     7, -1000,   -99,   151,    73, -1000, -1000,
   327,  1478,   873,   873,   873,   873,   873,   873,   873,   873,
   873,   873,   873,   873,   873,   873,   873,   873,   312,   873,
 -1000,   873,  1001,   803,   223,   216,   803,   803,   144, -1000,
   168,    53,   -54,   125,   312,   312,   312,   312,   312,   312,
   407,   407,   168, -1000,  1385,    98, -1000, -1000, -1000,    36,
 -1000,   -55,   206, -1000,   803,   387, -1000, -1000,   335,   134,
   803, -1000,   298, -1000,   291,    68, -1000, -1000,   458, -1000,
 -1000,   168, -1000, -1000, -1000, -1000, -1000,    92,   243,   240,
 -1000,     7,   873,    18,    61,   -76, -1000, -1000,  1478,    23,
    23, -1000,   781,   729,   704,   473,   919, -1000,   385,  1009,
   840,  1478,  1478,  1354,  1323,  1292, -1000,   333, -1000,  1001,
  -120, -1000,  1001,  -120,   319,   296, -1000,  1145,   295,   317,
   -24,  1001,   317,   -15,   -15,   -66, -1000, -1000,  1145, -1000,
   604, -1000,    26,    56,   293,   803, -1000,   287, -1000, -1000,
 -1000,   803, -1000,   317,   491,   379, -1000, -1000,  1478, -1000,
 -1000,    42,   873,  1001, -1000, -1000,   312,   312, -1000, -1000,
 -1000, -1000, -1000, -1000,   317,   407, -1000,   317,   428,  1046,
 -1000, -1000,   506, -1000,    87,   375, -1000, -1000, -1000,   339,
   339,   361,   339,   -25, -1000,   217,  1447, -1000, -1000,   873,
     6, -1000, -1000, -1000, -1000,   284, -1000, -1000,   404, -1000,
 -1000,   581,   312,   404, -1000, -1000, -1000,     1,   604,   873,
   604, -1000,   604, -1000,   873, -1000,  1447, -1000,   604, -1000,
 -1000, -1000, -1000, -1000,   281,   444,  1261, -1000,   604, -1000,
   604,  1230,   604,   386,    85,   604, -1000,   873, -1000,   604,
 -1000,   339, -1000, -1000,  1199, -1000, -1000,   873,  1153,   604,
 -1000 };
yytabelem yypgo[]={

     0,   538,   229,   220,    80,   453,   173,   535,     7,   294,
   524,     2,     5,    31,   520,    32,    30,     6,    29,   517,
    23,   512,   511,   114,   508,    36,   465,     8,   506,    27,
    13,   497,   496,     4,     0,    11,    22,    12,    20,    45,
    10,   493,    15,    18,   487,     3,   477,    14,    21,     1,
   140,     9,   475,   472,   467,   466,   459,   457 };
yytabelem yyr1[]={

     0,    10,    10,    10,     1,     1,     1,     1,     1,     2,
     2,     4,     3,     6,     6,     7,     7,     8,     8,     5,
     5,    23,    23,    23,    23,    24,    24,     9,     9,    14,
    14,    14,    14,    13,    13,    13,    13,    13,    15,    15,
    16,    16,    17,    17,    17,    20,    20,    19,    19,    19,
    19,    18,    18,    21,    21,    22,    22,    22,    22,    22,
    22,    22,    22,    25,    25,    25,    25,    51,    51,    51,
    51,    51,    51,    51,    51,    51,    51,    51,    51,    51,
    51,    51,    51,    51,    51,    51,    51,    51,    51,    51,
    50,    50,    50,    50,    26,    26,    26,    26,    26,    26,
    26,    26,    26,    26,    26,    26,    26,    26,    26,    42,
    42,    42,    42,    42,    42,    42,    47,    47,    47,    37,
    37,    37,    37,    37,    39,    39,    28,    28,    49,    52,
    29,    29,    29,    31,    31,    31,    31,    31,    53,    31,
    30,    30,    30,    30,    30,    30,    30,    30,    54,    30,
    30,    55,    30,    56,    30,    57,    30,    33,    32,    32,
    27,    27,    34,    34,    34,    34,    34,    34,    34,    34,
    34,    34,    34,    34,    34,    34,    34,    34,    34,    34,
    34,    34,    35,    35,    35,    35,    35,    35,    35,    35,
    35,    35,    35,    35,    35,    35,    35,    35,    35,    35,
    35,    35,    35,    35,    35,    35,    35,    35,    35,    35,
    35,    35,    35,    35,    35,    36,    36,    36,    36,    36,
    36,    36,    36,    36,    38,    41,    41,    40,    48,    44,
    44,    45,    45,    45,    46,    46,    43,    43,    12,    12,
    12,    12,    12,    11,    11,    11 };
yytabelem yyr2[]={

     0,     3,     3,     3,     3,     3,     3,     3,    11,     9,
     5,    11,     9,     5,     1,     2,     7,     7,     9,     5,
     1,     2,     7,     5,     7,     3,     7,     7,     5,     3,
     3,     2,     2,     2,     5,     5,     5,     5,     9,    11,
     3,     7,     3,     7,     1,     7,     9,     5,     7,    11,
    13,     3,     2,     5,     1,     2,     4,     2,     4,     2,
     2,     5,     7,     3,     5,     5,     5,     2,     2,     2,
     2,     2,     2,     2,     2,     2,     2,     2,     2,     5,
     5,     2,     2,     2,     2,     2,     3,     3,     3,     3,
     4,     4,     7,     7,     5,     5,     9,     9,    13,     2,
     7,     5,     5,     5,     5,     5,     5,     9,     9,     3,
     5,     1,     5,     5,     9,     9,     1,     5,     5,     1,
     5,     5,     9,     9,     1,     5,     5,     3,     7,     1,
     9,     5,     7,     3,     3,     3,     5,     5,     1,    11,
     4,    11,     3,     3,     2,     7,    11,     7,     1,    19,
     7,     1,     9,     1,    11,     1,     9,     3,     3,     7,
     2,     7,     7,     7,     7,     7,     7,     7,     7,     7,
     7,     7,     7,     7,     7,     7,     7,    11,     5,    11,
     2,     1,     9,     9,     5,     9,     5,     9,     5,     5,
     5,     5,     5,     5,     5,     5,     9,     9,     7,     9,
     7,     9,     7,     7,     9,     7,     5,     2,     7,     3,
     3,     3,     3,     3,     3,     3,     7,     7,     5,     9,
     9,     5,     9,     9,     5,     3,     3,     5,     5,     5,
     9,     7,     9,    11,     7,     3,     2,     1,     3,     3,
     5,     5,     3,     7,     5,     3 };
yytabelem yychk[]={

 -1000,   -10,    -1,    72,     0,    -9,    -4,    -3,    -2,     1,
   -13,   -26,   -14,   123,   -25,    80,   -50,   -12,    40,    97,
   -20,   -15,    47,    24,    50,    52,   173,   -19,    13,   156,
    40,   -26,   -24,    72,    97,   123,   -20,   -15,    80,   -23,
    69,    70,    72,    -5,   -45,    40,   -11,    42,    46,    45,
   160,   -45,    40,   -11,    45,   123,    80,   -25,   -26,   123,
   -26,   123,   123,   -51,   -40,    54,    55,    50,    52,    65,
    64,    94,    92,    93,    91,    66,    67,    40,    42,    46,
    47,    95,    90,    70,    23,     9,    44,    45,   -41,    97,
   123,    97,    97,   -21,    73,   -18,    80,   123,    73,   -18,
    81,    -5,    70,    71,    72,    69,   -34,     9,   -35,    97,
   123,    23,   113,    50,    52,    55,    54,    46,    47,    95,
    30,   160,   -36,    40,    86,    82,    83,    81,    84,    34,
    80,    24,   -27,   -34,    73,    -6,    -9,    69,   -13,   123,
   -33,   -46,   -32,   -43,   -27,   -44,   -13,    97,   123,   -34,
   -35,   -33,   173,   -25,    80,    45,    45,    41,    41,    43,
   -39,   -12,    74,   -22,    -9,    -4,    -3,    -2,   175,   -50,
   -16,   -17,    80,    73,    73,    69,    41,    -6,   -27,   -23,
   -26,   -34,    70,    54,    55,    50,    52,    65,    64,    94,
    92,    93,    91,    66,    67,    90,    71,    68,   -35,    42,
    95,    42,    46,    40,    44,    45,    40,    40,   160,   -48,
    40,   -13,   -38,   -13,   -35,   -35,   -35,   -35,   -35,   -35,
   -35,   -35,   113,   -18,   -34,   160,   -51,   -40,    72,   -33,
   -29,    73,    -7,    -8,    40,    80,    41,    41,   155,    71,
    71,   123,   -42,    80,   -12,    40,    43,    41,   -26,   -45,
   -11,    40,   -39,    97,    72,    72,    69,   -18,   123,    80,
    74,    71,    70,   -16,   123,   175,    72,   -29,   -34,   -34,
   -34,   -34,   -34,   -34,   -34,   -34,   -34,   -34,   -34,   -34,
   -34,   -34,   -34,   -34,   -34,   -34,   -35,   -33,   -36,    50,
   123,   -36,    50,   123,   -33,   -33,   -18,    24,   -48,   -47,
   -12,   122,   -37,   -12,    40,   -38,    41,   -18,    24,    74,
   -52,    74,   256,    71,   -33,    40,    41,   155,   -43,   -27,
   -11,    70,   123,   -42,   -42,    41,    72,   -17,   -34,    74,
    73,   123,    69,    43,    43,    41,   -35,   -35,    41,    41,
   -51,   -40,    41,   -11,   -47,   -35,   -11,   -37,   -37,   122,
   -51,   -40,   -28,   -30,   -31,     1,    -9,    -4,   -29,    20,
    39,    16,    33,    80,     4,     8,   -34,     3,     7,    28,
    19,    10,    74,    -8,    41,   -33,    41,   -27,    41,   -45,
    73,   -34,   -35,    41,   -30,    74,    72,    40,   -49,    40,
   -49,    40,   -49,    69,   -56,    69,   -34,    80,   -53,    41,
   -45,   -11,   -45,   -11,    81,   -30,   -34,   -30,   -54,   -30,
   -55,   -34,   -57,   -30,    41,    12,    41,   -30,   -30,    69,
   -30,    39,    72,   -30,   -34,   -30,   -49,    72,   -34,    41,
   -30 };
yytabelem yydef[]={

     0,    -2,     1,     2,     3,     4,     5,     6,     7,     0,
     0,    20,    33,    30,    99,    63,     0,     0,     0,    29,
    31,    32,     0,     0,   238,   239,   242,    54,     0,     0,
     0,    -2,     0,    28,    34,    35,    36,    37,    63,    25,
   181,   181,    10,    14,    94,    -2,   106,   181,   245,    90,
    91,    95,    -2,   105,     0,   102,    63,   101,   103,   104,
     0,     0,    64,    65,    66,    67,    68,    69,    70,    71,
    72,    73,    74,    75,    76,    77,    78,     0,     0,    81,
    82,    83,    84,    85,    86,    87,    88,    89,   124,   225,
   226,   240,   241,     0,    44,     0,    51,    52,    47,     0,
     0,    14,   181,     0,    27,   181,    23,     0,   180,     0,
     0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     0,     0,   207,   181,   209,   210,   211,   212,   213,   214,
   215,     0,     0,   160,   181,     0,    19,     0,     0,    30,
     0,     0,   157,   235,   158,   236,   111,    29,    30,     0,
   244,     0,     0,   100,    63,    92,    93,     0,    79,    80,
   227,   124,    45,    53,    55,    57,    59,    60,     0,     0,
     0,    40,    42,    44,    48,     0,     0,     0,    24,    26,
    21,    22,   181,   181,   181,   181,   181,   181,   181,   181,
   181,   181,   181,   181,   181,   181,   181,   181,   178,   181,
   186,   181,     0,   181,     0,     0,   181,   181,     0,   184,
     0,   116,     0,   119,   188,   189,   190,   191,   192,   193,
   194,   195,     0,   206,     0,     0,   218,   221,     9,     0,
    12,    -2,    13,    15,   181,     0,    96,   231,     0,   237,
   181,    35,   229,   109,   111,   111,   243,    97,     0,   107,
   108,   237,   125,    46,    56,    58,    61,     0,    -2,    -2,
    38,    44,   181,     0,     0,     0,     8,    11,   162,   163,
   164,   165,   166,   167,   168,   169,   170,   171,   172,   173,
   174,   175,   176,     0,     0,     0,   198,     0,   200,     0,
   202,   203,     0,   205,     0,     0,   216,     0,     0,   228,
   116,     0,   224,   119,   119,     0,   208,   217,     0,   161,
   181,   131,     0,     0,     0,   181,   232,     0,   234,   159,
   113,   181,   110,   112,     0,     0,    62,    41,    43,    39,
    49,     0,   181,     0,   197,   199,   201,   204,   182,   183,
   219,   222,   185,   118,   117,   187,   121,   120,     0,   196,
   220,   223,   181,   127,     0,     0,   142,   143,   144,     0,
     0,     0,     0,   215,   153,     0,   133,   134,   135,   181,
     0,   138,   132,    16,    17,     0,   233,   230,     0,    98,
    50,   177,   179,     0,   126,   130,   140,     0,   181,   181,
   181,   148,   181,   151,   181,   155,   136,   137,   181,    18,
   114,   115,   122,   123,     0,   145,     0,   147,   181,   150,
   181,     0,   181,     0,     0,   181,   128,   181,   152,   181,
   156,     0,   141,   146,     0,   154,   139,   181,     0,   181,
   149 };
typedef struct { char *t_name; int t_val; } yytoktype;
#ifndef YYDEBUG
#	define YYDEBUG	0	/* don't allow debugging */
#endif

#if YYDEBUG

yytoktype yytoks[] =
{
	"EOFTOK",	0,
	"ASM",	1,
	"BREAK",	3,
	"CASE",	4,
	"CONTINUE",	7,
	"DEFAULT",	8,
	"DELETE",	9,
	"DO",	10,
	"ELSE",	12,
	"ENUM",	13,
	"FOR",	16,
	"FORTRAN",	17,
	"GOTO",	19,
	"IF",	20,
	"NEW",	23,
	"OPERATOR",	24,
	"RETURN",	28,
	"SIZEOF",	30,
	"SWITCH",	33,
	"THIS",	34,
	"WHILE",	39,
	"LP",	40,
	"RP",	41,
	"LB",	42,
	"RB",	43,
	"REF",	44,
	"DOT",	45,
	"NOT",	46,
	"COMPL",	47,
	"MUL",	50,
	"AND",	52,
	"PLUS",	54,
	"MINUS",	55,
	"ER",	64,
	"OR",	65,
	"ANDAND",	66,
	"OROR",	67,
	"QUEST",	68,
	"COLON",	69,
	"ASSIGN",	70,
	"CM",	71,
	"SM",	72,
	"LC",	73,
	"RC",	74,
	"CAST",	113,
	"ENDCAST",	122,
	"MEMPTR",	173,
	"ID",	80,
	"STRING",	81,
	"ICON",	82,
	"FCON",	83,
	"CCON",	84,
	"ZERO",	86,
	"ASOP",	90,
	"RELOP",	91,
	"EQUOP",	92,
	"DIVOP",	93,
	"SHIFTOP",	94,
	"ICOP",	95,
	"TYPE",	97,
	"TNAME",	123,
	"EMPTY",	124,
	"NO_ID",	125,
	"NO_EXPR",	126,
	"ELLIPSIS",	155,
	"AGGR",	156,
	"MEM",	160,
	"PR",	175,
	"-unknown-",	-1	/* ends search */
};

char * yyreds[] =
{
	"-no such reduction-",
	"ext_def : external_def",
	"ext_def : SM",
	"ext_def : EOFTOK",
	"external_def : data_dcl",
	"external_def : att_fct_def",
	"external_def : fct_def",
	"external_def : fct_dcl",
	"external_def : ASM LP STRING RP SM",
	"fct_dcl : decl ASSIGN initializer SM",
	"fct_dcl : decl SM",
	"att_fct_def : type decl arg_dcl_list base_init block",
	"fct_def : decl arg_dcl_list base_init block",
	"base_init : COLON init_list",
	"base_init : /* empty */",
	"init_list : binit",
	"init_list : init_list CM binit",
	"binit : LP elist RP",
	"binit : ID LP elist RP",
	"arg_dcl_list : arg_dcl_list data_dcl",
	"arg_dcl_list : /* empty */",
	"dl : decl",
	"dl : ID COLON e",
	"dl : COLON e",
	"dl : decl ASSIGN initializer",
	"decl_list : dl",
	"decl_list : decl_list CM dl",
	"data_dcl : type decl_list SM",
	"data_dcl : type SM",
	"tp : TYPE",
	"tp : TNAME",
	"tp : class_dcl",
	"tp : enum_dcl",
	"type : tp",
	"type : type TYPE",
	"type : type TNAME",
	"type : type class_dcl",
	"type : type enum_dcl",
	"enum_dcl : ENUM LC moe_list RC",
	"enum_dcl : ENUM tag LC moe_list RC",
	"moe_list : moe",
	"moe_list : moe_list CM moe",
	"moe : ID",
	"moe : ID ASSIGN e",
	"moe : /* empty */",
	"class_dcl : class_head cl_mem_list RC",
	"class_dcl : class_head cl_mem_list RC TYPE",
	"class_head : AGGR LC",
	"class_head : AGGR tag LC",
	"class_head : AGGR tag COLON TNAME LC",
	"class_head : AGGR tag COLON PR TNAME LC",
	"tag : ID",
	"tag : TNAME",
	"cl_mem_list : cl_mem_list cl_mem",
	"cl_mem_list : /* empty */",
	"cl_mem : data_dcl",
	"cl_mem : att_fct_def SM",
	"cl_mem : att_fct_def",
	"cl_mem : fct_def SM",
	"cl_mem : fct_def",
	"cl_mem : fct_dcl",
	"cl_mem : PR COLON",
	"cl_mem : tn_list tag SM",
	"fname : ID",
	"fname : COMPL TNAME",
	"fname : OPERATOR oper",
	"fname : OPERATOR c_type",
	"oper : PLUS",
	"oper : MINUS",
	"oper : MUL",
	"oper : AND",
	"oper : OR",
	"oper : ER",
	"oper : SHIFTOP",
	"oper : EQUOP",
	"oper : DIVOP",
	"oper : RELOP",
	"oper : ANDAND",
	"oper : OROR",
	"oper : LP RP",
	"oper : LB RB",
	"oper : NOT",
	"oper : COMPL",
	"oper : ICOP",
	"oper : ASOP",
	"oper : ASSIGN",
	"oper : NEW",
	"oper : DELETE",
	"oper : REF",
	"oper : DOT",
	"tn_list : TNAME DOT",
	"tn_list : TNAME MEM",
	"tn_list : tn_list TNAME DOT",
	"tn_list : tn_list ID DOT",
	"decl : decl arg_list",
	"decl : TNAME arg_list",
	"decl : decl LP elist RP",
	"decl : TNAME LP elist RP",
	"decl : TNAME LP MEMPTR decl RP arg_list",
	"decl : fname",
	"decl : ID DOT fname",
	"decl : tn_list fname",
	"decl : tn_list TNAME",
	"decl : ptr decl",
	"decl : ptr TNAME",
	"decl : TNAME vec",
	"decl : decl vec",
	"decl : LP decl RP arg_list",
	"decl : LP decl RP vec",
	"arg_decl : ID",
	"arg_decl : ptr TNAME",
	"arg_decl : /* empty */",
	"arg_decl : ptr arg_decl",
	"arg_decl : arg_decl vec",
	"arg_decl : LP arg_decl RP arg_list",
	"arg_decl : LP arg_decl RP vec",
	"new_decl : /* empty */",
	"new_decl : ptr new_decl",
	"new_decl : new_decl vec",
	"cast_decl : /* empty */",
	"cast_decl : ptr cast_decl",
	"cast_decl : cast_decl vec",
	"cast_decl : LP cast_decl RP arg_list",
	"cast_decl : LP cast_decl RP vec",
	"c_decl : /* empty */",
	"c_decl : ptr c_decl",
	"stmt_list : stmt_list statement",
	"stmt_list : statement",
	"condition : LP e RP",
	"block : LC",
	"block : LC stmt_list RC",
	"block : LC RC",
	"block : LC error RC",
	"simple : e",
	"simple : BREAK",
	"simple : CONTINUE",
	"simple : RETURN e",
	"simple : GOTO ID",
	"simple : DO",
	"simple : DO statement WHILE condition",
	"statement : simple SM",
	"statement : ASM LP STRING RP SM",
	"statement : data_dcl",
	"statement : att_fct_def",
	"statement : block",
	"statement : IF condition statement",
	"statement : IF condition statement ELSE statement",
	"statement : WHILE condition statement",
	"statement : FOR LP",
	"statement : FOR LP statement e SM e RP statement",
	"statement : SWITCH condition statement",
	"statement : ID COLON",
	"statement : ID COLON statement",
	"statement : CASE",
	"statement : CASE e COLON statement",
	"statement : DEFAULT COLON",
	"statement : DEFAULT COLON statement",
	"elist : ex_list",
	"ex_list : initializer",
	"ex_list : ex_list CM initializer",
	"initializer : e",
	"initializer : LC elist RC",
	"e : e ASSIGN e",
	"e : e PLUS e",
	"e : e MINUS e",
	"e : e MUL e",
	"e : e AND e",
	"e : e OR e",
	"e : e ER e",
	"e : e SHIFTOP e",
	"e : e EQUOP e",
	"e : e DIVOP e",
	"e : e RELOP e",
	"e : e ANDAND e",
	"e : e OROR e",
	"e : e ASOP e",
	"e : e CM e",
	"e : e QUEST e COLON e",
	"e : DELETE term",
	"e : DELETE LB e RB term",
	"e : term",
	"e : /* empty */",
	"term : TYPE LP elist RP",
	"term : TNAME LP elist RP",
	"term : NEW new_type",
	"term : NEW LP new_type RP",
	"term : term ICOP",
	"term : CAST cast_type ENDCAST term",
	"term : MUL term",
	"term : AND term",
	"term : MINUS term",
	"term : PLUS term",
	"term : NOT term",
	"term : COMPL term",
	"term : ICOP term",
	"term : SIZEOF term",
	"term : SIZEOF CAST cast_type ENDCAST",
	"term : term LB e RB",
	"term : term NOT term",
	"term : term LP elist RP",
	"term : term REF prim",
	"term : term REF MUL term",
	"term : term REF TNAME",
	"term : term DOT prim",
	"term : term DOT MUL term",
	"term : term DOT TNAME",
	"term : MEM tag",
	"term : prim",
	"term : LP e RP",
	"term : ZERO",
	"term : ICON",
	"term : FCON",
	"term : STRING",
	"term : CCON",
	"term : THIS",
	"prim : ID",
	"prim : TNAME MEM tag",
	"prim : ID MEM tag",
	"prim : OPERATOR oper",
	"prim : TNAME MEM OPERATOR oper",
	"prim : ID MEM OPERATOR oper",
	"prim : OPERATOR c_type",
	"prim : TNAME MEM OPERATOR c_type",
	"prim : ID MEM OPERATOR c_type",
	"cast_type : type cast_decl",
	"c_tp : TYPE",
	"c_tp : TNAME",
	"c_type : c_tp c_decl",
	"new_type : type new_decl",
	"arg_type : type arg_decl",
	"arg_type : type arg_decl ASSIGN initializer",
	"arg_list : LP arg_type_list RP",
	"arg_list : LP arg_type_list ELLIPSIS RP",
	"arg_list : LP arg_type_list CM ELLIPSIS RP",
	"arg_type_list : arg_type_list CM at",
	"arg_type_list : at",
	"at : arg_type",
	"at : /* empty */",
	"ptr : MUL",
	"ptr : AND",
	"ptr : MUL TYPE",
	"ptr : AND TYPE",
	"ptr : MEMPTR",
	"vec : LB e RB",
	"vec : NOT term",
	"vec : NOT",
};
#endif /* YYDEBUG */
/*	@(#)yaccpar	1.9	*/

/*
** Skeleton parser driver for yacc output
*/

/*
** yacc user known macros and defines
*/
#define YYERROR		goto yyerrlab
#define YYACCEPT	return(0)
#define YYABORT		return(1)
#define YYBACKUP( newtoken, newvalue )\
{\
	if ( yychar >= 0 || ( yyr2[ yytmp ] >> 1 ) != 1 )\
	{\
		yyerror( "syntax error - cannot backup" );\
		goto yyerrlab;\
	}\
	yychar = newtoken;\
	yystate = *yyps;\
	yylval = newvalue;\
	goto yynewstate;\
}
#define YYRECOVERING()	(!!yyerrflag)
#ifndef YYDEBUG
#	define YYDEBUG	1	/* make debugging available */
#endif

/*
** user known globals
*/
int yydebug;			/* set to 1 to get debugging */

/*
** driver internal defines
*/
#define YYFLAG		(-1000)

/*
** global variables used by the parser
*/
YYSTYPE yyv[ YYMAXDEPTH ];	/* value stack */
int yys[ YYMAXDEPTH ];		/* state stack */

YYSTYPE *yypv;			/* top of value stack */
int *yyps;			/* top of state stack */

int yystate;			/* current state */
int yytmp;			/* extra var (lasts between blocks) */

int yynerrs;			/* number of errors */
int yyerrflag;			/* error recovery flag */
int yychar;			/* current input token number */



/*
** yyparse - return 0 if worked, 1 if syntax error not recovered from
*/
int
yyparse()
{
	register YYSTYPE *yypvt;	/* top of value stack for $vars */

	/*
	** Initialize externals - yyparse may be called more than once
	*/
	yypv = &yyv[-1];
	yyps = &yys[-1];
	yystate = 0;
	yytmp = 0;
	yynerrs = 0;
	yyerrflag = 0;
	yychar = -1;

	goto yystack;
	{
		register YYSTYPE *yy_pv;	/* top of value stack */
		register int *yy_ps;		/* top of state stack */
		register int yy_state;		/* current state */
		register int  yy_n;		/* internal state number info */

		/*
		** get globals into registers.
		** branch to here only if YYBACKUP was called.
		*/
	yynewstate:
		yy_pv = yypv;
		yy_ps = yyps;
		yy_state = yystate;
		goto yy_newstate;

		/*
		** get globals into registers.
		** either we just started, or we just finished a reduction
		*/
	yystack:
		yy_pv = yypv;
		yy_ps = yyps;
		yy_state = yystate;

		/*
		** top of for (;;) loop while no reductions done
		*/
	yy_stack:
		/*
		** put a state and value onto the stacks
		*/
#if YYDEBUG
		/*
		** if debugging, look up token value in list of value vs.
		** name pairs.  0 and negative (-1) are special values.
		** Note: linear search is used since time is not a real
		** consideration while debugging.
		*/
		if ( yydebug )
		{
			register int yy_i;

			printf( "State %d, token ", yy_state );
			if ( yychar == 0 )
				printf( "end-of-file\n" );
			else if ( yychar < 0 )
				printf( "-none-\n" );
			else
			{
				for ( yy_i = 0; yytoks[yy_i].t_val >= 0;
					yy_i++ )
				{
					if ( yytoks[yy_i].t_val == yychar )
						break;
				}
				printf( "%s\n", yytoks[yy_i].t_name );
			}
		}
#endif /* YYDEBUG */
		if ( ++yy_ps >= &yys[ YYMAXDEPTH ] )	/* room on stack? */
		{
			yyerror( "yacc stack overflow" );
			YYABORT;
		}
		*yy_ps = yy_state;
		*++yy_pv = yyval;

		/*
		** we have a new state - find out what to do
		*/
	yy_newstate:
		if ( ( yy_n = yypact[ yy_state ] ) <= YYFLAG )
			goto yydefault;		/* simple state */
#if YYDEBUG
		/*
		** if debugging, need to mark whether new token grabbed
		*/
		yytmp = yychar < 0;
#endif
		if ( ( yychar < 0 ) && ( ( yychar = yylex() ) < 0 ) )
			yychar = 0;		/* reached EOF */
#if YYDEBUG
		if ( yydebug && yytmp )
		{
			register int yy_i;

			printf( "Received token " );
			if ( yychar == 0 )
				printf( "end-of-file\n" );
			else if ( yychar < 0 )
				printf( "-none-\n" );
			else
			{
				for ( yy_i = 0; yytoks[yy_i].t_val >= 0;
					yy_i++ )
				{
					if ( yytoks[yy_i].t_val == yychar )
						break;
				}
				printf( "%s\n", yytoks[yy_i].t_name );
			}
		}
#endif /* YYDEBUG */
		if ( ( ( yy_n += yychar ) < 0 ) || ( yy_n >= YYLAST ) )
			goto yydefault;
		if ( yychk[ yy_n = yyact[ yy_n ] ] == yychar )	/*valid shift*/
		{
			yychar = -1;
			yyval = yylval;
			yy_state = yy_n;
			if ( yyerrflag > 0 )
				yyerrflag--;
			goto yy_stack;
		}

	yydefault:
		if ( ( yy_n = yydef[ yy_state ] ) == -2 )
		{
#if YYDEBUG
			yytmp = yychar < 0;
#endif
			if ( ( yychar < 0 ) && ( ( yychar = yylex() ) < 0 ) )
				yychar = 0;		/* reached EOF */
#if YYDEBUG
			if ( yydebug && yytmp )
			{
				register int yy_i;

				printf( "Received token " );
				if ( yychar == 0 )
					printf( "end-of-file\n" );
				else if ( yychar < 0 )
					printf( "-none-\n" );
				else
				{
					for ( yy_i = 0;
						yytoks[yy_i].t_val >= 0;
						yy_i++ )
					{
						if ( yytoks[yy_i].t_val
							== yychar )
						{
							break;
						}
					}
					printf( "%s\n", yytoks[yy_i].t_name );
				}
			}
#endif /* YYDEBUG */
			/*
			** look through exception table
			*/
			{
				register int *yyxi = yyexca;

				while ( ( *yyxi != -1 ) ||
					( yyxi[1] != yy_state ) )
				{
					yyxi += 2;
				}
				while ( ( *(yyxi += 2) >= 0 ) &&
					( *yyxi != yychar ) )
					;
				if ( ( yy_n = yyxi[1] ) < 0 )
					YYACCEPT;
			}
		}

		/*
		** check for syntax error
		*/
		if ( yy_n == 0 )	/* have an error */
		{
			/* no worry about speed here! */
			switch ( yyerrflag )
			{
			case 0:		/* new error */
				yyerror( "syntax error" );
				goto skip_init;
			yyerrlab:
				/*
				** get globals into registers.
				** we have a user generated syntax type error
				*/
				yy_pv = yypv;
				yy_ps = yyps;
				yy_state = yystate;
				yynerrs++;
			skip_init:
			case 1:
			case 2:		/* incompletely recovered error */
					/* try again... */
				yyerrflag = 3;
				/*
				** find state where "error" is a legal
				** shift action
				*/
				while ( yy_ps >= yys )
				{
					yy_n = yypact[ *yy_ps ] + YYERRCODE;
					if ( yy_n >= 0 && yy_n < YYLAST &&
						yychk[yyact[yy_n]] == YYERRCODE)					{
						/*
						** simulate shift of "error"
						*/
						yy_state = yyact[ yy_n ];
						goto yy_stack;
					}
					/*
					** current state has no shift on
					** "error", pop stack
					*/
#if YYDEBUG
#	define _POP_ "Error recovery pops state %d, uncovers state %d\n"
					if ( yydebug )
						printf( _POP_, *yy_ps,
							yy_ps[-1] );
#	undef _POP_
#endif
					yy_ps--;
					yy_pv--;
				}
				/*
				** there is no state on stack with "error" as
				** a valid shift.  give up.
				*/
				YYABORT;
			case 3:		/* no shift yet; eat a token */
#if YYDEBUG
				/*
				** if debugging, look up token in list of
				** pairs.  0 and negative shouldn't occur,
				** but since timing doesn't matter when
				** debugging, it doesn't hurt to leave the
				** tests here.
				*/
				if ( yydebug )
				{
					register int yy_i;

					printf( "Error recovery discards " );
					if ( yychar == 0 )
						printf( "token end-of-file\n" );
					else if ( yychar < 0 )
						printf( "token -none-\n" );
					else
					{
						for ( yy_i = 0;
							yytoks[yy_i].t_val >= 0;
							yy_i++ )
						{
							if ( yytoks[yy_i].t_val
								== yychar )
							{
								break;
							}
						}
						printf( "token %s\n",
							yytoks[yy_i].t_name );
					}
				}
#endif /* YYDEBUG */
				if ( yychar == 0 )	/* reached EOF. quit */
					YYABORT;
				yychar = -1;
				goto yy_newstate;
			}
		}/* end if ( yy_n == 0 ) */
		/*
		** reduction by production yy_n
		** put stack tops, etc. so things right after switch
		*/
#if YYDEBUG
		/*
		** if debugging, print the string that is the user's
		** specification of the reduction which is just about
		** to be done.
		*/
		if ( yydebug )
			printf( "Reduce by (%d) \"%s\"\n",
				yy_n, yyreds[ yy_n ] );
#endif
		yytmp = yy_n;			/* value to switch over */
		yypvt = yy_pv;			/* $vars top of value stack */
		/*
		** Look in goto table for next state
		** Sorry about using yy_state here as temporary
		** register variable, but why not, if it works...
		** If yyr2[ yy_n ] doesn't have the low order bit
		** set, then there is no action to be done for
		** this reduction.  So, no saving & unsaving of
		** registers done.  The only difference between the
		** code just after the if and the body of the if is
		** the goto yy_stack in the body.  This way the test
		** can be made before the choice of what to do is needed.
		*/
		{
			/* length of production doubled with extra bit */
			register int yy_len = yyr2[ yy_n ];

			if ( !( yy_len & 01 ) )
			{
				yy_len >>= 1;
				yyval = ( yy_pv -= yy_len )[1];	/* $$ = $1 */
				yy_state = yypgo[ yy_n = yyr1[ yy_n ] ] +
					*( yy_ps -= yy_len ) + 1;
				if ( yy_state >= YYLAST ||
					yychk[ yy_state =
					yyact[ yy_state ] ] != -yy_n )
				{
					yy_state = yyact[ yypgo[ yy_n ] ];
				}
				goto yy_stack;
			}
			yy_len >>= 1;
			yyval = ( yy_pv -= yy_len )[1];	/* $$ = $1 */
			yy_state = yypgo[ yy_n = yyr1[ yy_n ] ] +
				*( yy_ps -= yy_len ) + 1;
			if ( yy_state >= YYLAST ||
				yychk[ yy_state = yyact[ yy_state ] ] != -yy_n )
			{
				yy_state = yyact[ yypgo[ yy_n ] ];
			}
		}
					/* save until reenter driver code */
		yystate = yy_state;
		yyps = yy_ps;
		yypv = yy_pv;
	}
	/*
	** code supplied by user is placed in this switch
	*/
	switch( yytmp )
	{
		
case 1:
# line 308 "gram.y"
{	return 2; } break;
case 2:
# line 309 "gram.y"
{	return 1; } break;
case 3:
# line 310 "gram.y"
{	return 0; } break;
case 4:
# line 314 "gram.y"
{	modified_tn = 0; if (yypvt[-0].pn==0) yyval.i = 1; } break;
case 5:
# line 316 "gram.y"
{	goto mod; } break;
case 6:
# line 318 "gram.y"
{	goto mod; } break;
case 7:
# line 320 "gram.y"
{ mod:	if (modified_tn) {
					restore();
					modified_tn = 0;
				}
			} break;
case 8:
# line 326 "gram.y"
{	Pname n = new name(make_name('A'));
				n->tp = new basetype(ASM,0);
				Pbase(n->tp)->b_name = Pname(yypvt[-2].s);
				yyval.p = n;
			} break;
case 9:
# line 334 "gram.y"
{	error('s',"T ofIdE too complicated (useTdef or leave out theIr)");
				goto fix;
			} break;
case 10:
# line 338 "gram.y"
{	Pname n;
				Ptype t;
			fix:
				if ((n=yypvt[-1].pn) == 0) {
					error("syntax error:TX");
					yyval.p = Ndata(defa_type,n);
				}
				else if ((t=n->tp) == 0) {
					error("TX for%n",n);
					yyval.p = Ndata(defa_type,n);
				}
				else if (t->base==FCT) {
					if (Pfct(t)->returns==0)
						yyval.p = Nfct(defa_type,n,0);
					else
						yyval.p = Ndata(0,n);
				}
				else {
					error("syntax error:TX for%k%n",t->base,n);
					yyval.p = Ndata(defa_type,n);
				}
			} break;
case 11:
# line 364 "gram.y"
{	Pname n = Nfct(yypvt[-4].p,yypvt[-3].pn,yypvt[-0].p);
				Fargdcl(n->tp,name_unlist(yypvt[-2].nl),n);
				Finit(n->tp) = yypvt[-1].pn;
				yyval.p = n;
			} break;
case 12:
# line 372 "gram.y"
{	Pname n = Nfct(defa_type,yypvt[-3].pn,yypvt[-0].p);
				Fargdcl(n->tp,name_unlist(yypvt[-2].nl),n);
				Finit(n->tp) = yypvt[-1].pn;
				yyval.p = n;
			} break;
case 13:
# line 380 "gram.y"
{	yyval.p = yypvt[-0].p; } break;
case 14:
# line 382 "gram.y"
{	yyval.p = 0; } break;
case 16:
# line 387 "gram.y"
{	yyval.pn = yypvt[-0].pn;  yyval.pn->n_list = yypvt[-2].pn; } break;
case 17:
# line 391 "gram.y"
{	yyval.pn = new name;
				yyval.pn->n_initializer = yypvt[-1].pe;
			} break;
case 18:
# line 395 "gram.y"
{	yyval.pn = yypvt[-3].pn;
				yyval.pn->n_initializer = yypvt[-1].pe;
			} break;
case 19:
# line 406 "gram.y"
{	if (yypvt[-0].pn == 0)
					error("badAD");
				else if (yypvt[-0].pn->tp->base == FCT)
					error("FD inAL (%n)",yypvt[-0].pn);
				else if (yypvt[-1].p)
					yypvt[-1].nl->add(yypvt[-0].pn);
				else
					yyval.nl = new nlist(yypvt[-0].pn);
			} break;
case 20:
# line 416 "gram.y"
{	yyval.p = 0; } break;
case 22:
# line 421 "gram.y"
{	yyval.p = yypvt[-2].pn;
				yyval.pn->tp = new basetype(FIELD,yypvt[-0].pn);
		 	} break;
case 23:
# line 425 "gram.y"
{	yyval.p = new name;
				yyval.pn->tp = new basetype(FIELD,yypvt[-0].pn);
			} break;
case 24:
# line 429 "gram.y"
{	Pexpr e = yypvt[-0].pe; 
				if (e == dummy) error("emptyIr");
				yypvt[-2].pn->n_initializer = e; 
			} break;
case 25:
# line 436 "gram.y"
{	if (yypvt[-0].p) yyval.nl = new nlist(yypvt[-0].pn); } break;
case 26:
# line 438 "gram.y"
{	if (yypvt[-2].p)
					if (yypvt[-0].p)
						yypvt[-2].nl->add(yypvt[-0].pn);
					else
						error("DL syntax");
				else {
					if (yypvt[-0].p) yyval.nl = new nlist(yypvt[-0].pn);
					error("DL syntax");
				}
			} break;
case 27:
# line 450 "gram.y"
{ yyval.p = Ndata(yypvt[-2].p,name_unlist(yypvt[-1].nl)); } break;
case 28:
# line 451 "gram.y"
{ yyval.p = yypvt[-1].pb->aggr(); } break;
case 29:
# line 455 "gram.y"
{ yyval.p = new basetype(yypvt[-0].t,0); } break;
case 30:
# line 456 "gram.y"
{ yyval.p = new basetype(TYPE,yypvt[-0].pn); } break;
case 34:
# line 462 "gram.y"
{ yyval.p = yypvt[-1].pb->type_adj(yypvt[-0].t); } break;
case 35:
# line 463 "gram.y"
{ yyval.p = yypvt[-1].pb->name_adj(yypvt[-0].pn); } break;
case 36:
# line 464 "gram.y"
{ yyval.p = yypvt[-1].pb->base_adj(yypvt[-0].pb); } break;
case 37:
# line 465 "gram.y"
{ yyval.p = yypvt[-1].pb->base_adj(yypvt[-0].pb); } break;
case 38:
# line 474 "gram.y"
{ yyval.p = end_enum(0,yypvt[-1].pn); } break;
case 39:
# line 475 "gram.y"
{ yyval.p = end_enum(yypvt[-3].pn,yypvt[-1].pn); } break;
case 40:
# line 479 "gram.y"
{	if (yypvt[-0].p) yyval.nl = new nlist(yypvt[-0].pn); } break;
case 41:
# line 481 "gram.y"
{	if( yypvt[-0].p)
					if (yypvt[-2].p)
						yypvt[-2].nl->add(yypvt[-0].pn);
					else
						yyval.nl = new nlist(yypvt[-0].pn);
			} break;
case 42:
# line 490 "gram.y"
{	yyval.p = yypvt[-0].pn; yyval.pn->tp = moe_type; } break;
case 43:
# line 492 "gram.y"
{	yyval.p = yypvt[-2].pn;
				yyval.pn->tp = moe_type;
				yyval.pn->n_initializer = yypvt[-0].pe;
			} break;
case 44:
# line 497 "gram.y"
{	yyval.p = 0; } break;
case 45:
# line 502 "gram.y"
{	
				ccl->mem_list = name_unlist(yypvt[-1].nl);
				end_cl();
			} break;
case 46:
# line 507 "gram.y"
{	
				ccl->mem_list = name_unlist(yypvt[-2].nl);
				end_cl();
				error("`;' or declaratorX afterCD");
				lex_unget(yypvt[-0].t);
				/* lex_unget($4); but only one unget, sorry */
			} break;
case 47:
# line 517 "gram.y"
{	yyval.p = start_cl(yypvt[-1].t,0,0); } break;
case 48:
# line 519 "gram.y"
{	yyval.p = start_cl(yypvt[-2].t,yypvt[-1].pn,0); } break;
case 49:
# line 521 "gram.y"
{	yyval.p = start_cl(yypvt[-4].t,yypvt[-3].pn,yypvt[-1].pn);
				if (yypvt[-4].t == STRUCT) ccl->pubbase = 1;
			} break;
case 50:
# line 525 "gram.y"
{	
				yyval.p = start_cl(yypvt[-5].t,yypvt[-4].pn,yypvt[-1].pn);
				ccl->pubbase = 1;
			} break;
case 51:
# line 550 "gram.y"
{ yyval.p = yypvt[-0].pn; } break;
case 53:
# line 555 "gram.y"
{	if (yypvt[-0].p) {
					if (yypvt[-1].p)
						yypvt[-1].nl->add_list(yypvt[-0].pn);
					else
						yyval.nl = new nlist(yypvt[-0].pn);
				}
			} break;
case 54:
# line 563 "gram.y"
{	yyval.p = 0; } break;
case 61:
# line 572 "gram.y"
{	yyval.p = new name; yyval.pn->base = yypvt[-1].t; } break;
case 62:
# line 574 "gram.y"
{	Pname n = Ncopy(yypvt[-1].pn);
				n->n_qualifier = yypvt[-2].pn;
				n->base = PUBLIC;
				yyval.p = n;
			} break;
case 63:
# line 597 "gram.y"
{	yyval.p = yypvt[-0].pn; } break;
case 64:
# line 599 "gram.y"
{	yyval.p = Ncopy(yypvt[-0].pn);
				yyval.pn->n_oper = DTOR;
			} break;
case 65:
# line 603 "gram.y"
{	yyval.p = new name(oper_name(yypvt[-0].t));
				yyval.pn->n_oper = yypvt[-0].t;
			} break;
case 66:
# line 607 "gram.y"
{	Pname n = yypvt[-0].pn;
				n->string = "_type";
				n->n_oper = TYPE;
				n->n_initializer = (Pexpr)n->tp;
				n->tp = 0;
				yyval.p = n;
			} break;
case 79:
# line 628 "gram.y"
{	yyval.t = CALL; } break;
case 80:
# line 629 "gram.y"
{	yyval.t = DEREF; } break;
case 86:
# line 635 "gram.y"
{	yyval.t = NEW; } break;
case 87:
# line 636 "gram.y"
{	yyval.t = DELETE; } break;
case 88:
# line 637 "gram.y"
{	yyval.t = REF; } break;
case 89:
# line 638 "gram.y"
{	yyval.t = DOT; } break;
case 92:
# line 643 "gram.y"
{ error("CNs do not nest"); } break;
case 93:
# line 644 "gram.y"
{ error("CNs do not nest"); } break;
case 94:
# line 649 "gram.y"
{	Freturns(yypvt[-0].p) = yypvt[-1].pn->tp;
				yypvt[-1].pn->tp = yypvt[-0].pt;
			} break;
case 95:
# line 653 "gram.y"
{	Pname n = yypvt[-1].pn;
				yyval.p = Ncopy(n);
				if (ccl && strcmp(n->string,ccl->string)) n->hide();
				yyval.pn->n_oper = TNAME;
				Freturns(yypvt[-0].p) = yyval.pn->tp;
				yyval.pn->tp = yypvt[-0].pt;
			} break;
case 96:
# line 665 "gram.y"
{	TOK k = 1;
				Pname l = yypvt[-1].pn;
				if (fct_void && l==0) k = 0;
				yypvt[-3].pn->tp = new fct(yypvt[-3].pn->tp,l,k);
			} break;
case 97:
# line 671 "gram.y"
{	TOK k = 1;
				Pname l = yypvt[-1].pn;
				if (fct_void && l==0) k = 0;
				yyval.p = Ncopy(yypvt[-3].pn);
				yyval.pn->n_oper = TNAME;
				yyval.pn->tp = new fct(0,l,k);
			} break;
case 98:
# line 679 "gram.y"
{	memptrdcl(yypvt[-3].pn,yypvt[-5].pn,yypvt[-0].pt,yypvt[-2].pn);
				yyval.p = yypvt[-2].p;
			} break;
case 100:
# line 684 "gram.y"
{	yyval.p = Ncopy(yypvt[-0].pn);
				yyval.pn->n_qualifier = yypvt[-2].pn;
			} break;
case 101:
# line 688 "gram.y"
{	yyval.p = yypvt[-0].p;
				set_scope(yypvt[-1].pn);
				yyval.pn->n_qualifier = yypvt[-1].pn;
			} break;
case 102:
# line 693 "gram.y"
{	yyval.p = Ncopy(yypvt[-0].pn);
				set_scope(yypvt[-1].pn);
				yyval.pn->n_oper = TNAME;
				yyval.pn->n_qualifier = yypvt[-1].pn;
			} break;
case 103:
# line 699 "gram.y"
{	Ptyp(yypvt[-1].p) = yypvt[-0].pn->tp;
				yypvt[-0].pn->tp = yypvt[-1].pt;
				yyval.p = yypvt[-0].p;
			} break;
case 104:
# line 704 "gram.y"
{	yyval.p = Ncopy(yypvt[-0].pn);
				yyval.pn->n_oper = TNAME;
				yypvt[-0].pn->hide();
				yyval.pn->tp = yypvt[-1].pt;
			} break;
case 105:
# line 710 "gram.y"
{	yyval.p = Ncopy(yypvt[-1].pn);
				yyval.pn->n_oper = TNAME;
				yypvt[-1].pn->hide();
				yyval.pn->tp = yypvt[-0].pt;
			} break;
case 106:
# line 716 "gram.y"
{	Vtype(yypvt[-0].p) = yypvt[-1].pn->tp;
				yypvt[-1].pn->tp = yypvt[-0].pt;
			} break;
case 107:
# line 720 "gram.y"
{	Freturns(yypvt[-0].p) = yypvt[-2].pn->tp;
				yypvt[-2].pn->tp = yypvt[-0].pt;
				yyval.p = yypvt[-2].p;
			} break;
case 108:
# line 725 "gram.y"
{	Vtype(yypvt[-0].p) = yypvt[-2].pn->tp;
				yypvt[-2].pn->tp = yypvt[-0].pt;
				yyval.p = yypvt[-2].p;
			} break;
case 109:
# line 732 "gram.y"
{	yyval.p = yypvt[-0].pn; } break;
case 110:
# line 734 "gram.y"
{	yyval.p = Ncopy(yypvt[-0].pn);
				yyval.pn->n_oper = TNAME;
				yypvt[-0].pn->hide();
				yyval.pn->tp = yypvt[-1].pt;
			} break;
case 111:
# line 740 "gram.y"
{	yyval.p = new name; } break;
case 112:
# line 742 "gram.y"
{	Ptyp(yypvt[-1].p) = yypvt[-0].pn->tp;
				yypvt[-0].pn->tp = (Ptype)yypvt[-1].p;
				yyval.p = yypvt[-0].p;
			} break;
case 113:
# line 747 "gram.y"
{	Vtype(yypvt[-0].p) = yypvt[-1].pn->tp;
				yypvt[-1].pn->tp = (Ptype)yypvt[-0].p;
			} break;
case 114:
# line 751 "gram.y"
{	Freturns(yypvt[-0].p) = yypvt[-2].pn->tp;
				yypvt[-2].pn->tp = (Ptype)yypvt[-0].p;
				yyval.p = yypvt[-2].p;
			} break;
case 115:
# line 756 "gram.y"
{	Vtype(yypvt[-0].p) = yypvt[-2].pn->tp;
				yypvt[-2].pn->tp = (Ptype)yypvt[-0].p;
				yyval.p = yypvt[-2].p;
			} break;
case 116:
# line 763 "gram.y"
{	yyval.p = new name; } break;
case 117:
# line 765 "gram.y"
{	Ptyp(yypvt[-1].p) = yypvt[-0].pn->tp;
				yypvt[-0].pn->tp = (Ptype)yypvt[-1].p;
				yyval.p = yypvt[-0].p;
			} break;
case 118:
# line 770 "gram.y"
{	Vtype(yypvt[-0].p) = yypvt[-1].pn->tp;
				yypvt[-1].pn->tp = (Ptype)yypvt[-0].p;
			} break;
case 119:
# line 776 "gram.y"
{	yyval.p = new name; } break;
case 120:
# line 778 "gram.y"
{	Ptyp(yypvt[-1].p) = yypvt[-0].pn->tp;
				yypvt[-0].pn->tp = (Ptype)yypvt[-1].p;
				yyval.p = yypvt[-0].p;
			} break;
case 121:
# line 783 "gram.y"
{	Vtype(yypvt[-0].p) = yypvt[-1].pn->tp;
				yypvt[-1].pn->tp = (Ptype)yypvt[-0].p;
			} break;
case 122:
# line 787 "gram.y"
{	Freturns(yypvt[-0].p) = yypvt[-2].pn->tp;
				yypvt[-2].pn->tp = yypvt[-0].pt;
				yyval.p = yypvt[-2].p;
			} break;
case 123:
# line 792 "gram.y"
{	Vtype(yypvt[-0].p) = yypvt[-2].pn->tp;
				yypvt[-2].pn->tp = yypvt[-0].pt;
				yyval.p = yypvt[-2].p;
			} break;
case 124:
# line 799 "gram.y"
{	yyval.p = new name; } break;
case 125:
# line 801 "gram.y"
{	Ptyp(yypvt[-1].p) = yypvt[-0].pn->tp;
				yypvt[-0].pn->tp = (Ptype)yypvt[-1].p;
				yyval.p = yypvt[-0].p;
			} break;
case 126:
# line 812 "gram.y"
{	if (yypvt[-0].p)
					if (yypvt[-1].p)
						yypvt[-1].sl->add(yypvt[-0].ps);
					else {
						yyval.sl = new slist(yypvt[-0].ps);
						stmt_seen = 1;
					}
			} break;
case 127:
# line 821 "gram.y"
{	if (yypvt[-0].p) {
					yyval.sl = new slist(yypvt[-0].ps);
					stmt_seen = 1;
				}
			} break;
case 128:
# line 829 "gram.y"
{	yyval.p = yypvt[-1].p;
				if (yyval.pe == dummy) error("empty condition");
				stmt_seen = 1;
			} break;
case 129:
# line 836 "gram.y"
{	cd_vec[cdi] = cd;
				stmt_vec[cdi] = stmt_seen;
				tn_vec[cdi++] = modified_tn;
				cd = 0;
				stmt_seen = 0;
				modified_tn = 0;
			} break;
case 130:
# line 844 "gram.y"
{	Pname n = name_unlist(cd);
				Pstmt ss = stmt_unlist(yypvt[-1].sl);
				yyval.p = new block(yypvt[-3].l,n,ss);
				if (modified_tn) restore();
				cd = cd_vec[--cdi];
				stmt_seen = stmt_vec[cdi];
				modified_tn = tn_vec[cdi];
				if (cdi < 0) error('i',"block level(%d)",cdi);
			} break;
case 131:
# line 854 "gram.y"
{	yyval.p = new block(yypvt[-1].l,0,0); } break;
case 132:
# line 856 "gram.y"
{	yyval.p = new block(yypvt[-2].l,0,0); } break;
case 133:
# line 860 "gram.y"
{	yyval.p = new estmt(SM,curloc,yypvt[-0].pe,0);	} break;
case 134:
# line 862 "gram.y"
{	yyval.p = new stmt(BREAK,yypvt[-0].l,0); } break;
case 135:
# line 864 "gram.y"
{	yyval.p = new stmt(CONTINUE,yypvt[-0].l,0); } break;
case 136:
# line 866 "gram.y"
{	yyval.p = new estmt(RETURN,yypvt[-1].l,yypvt[-0].pe,0); } break;
case 137:
# line 868 "gram.y"
{	yyval.p = new lstmt(GOTO,yypvt[-1].l,yypvt[-0].pn,0); } break;
case 138:
# line 869 "gram.y"
{ stmt_seen=1; } break;
case 139:
# line 870 "gram.y"
{	yyval.p = new estmt(DO,yypvt[-4].l,yypvt[-0].pe,yypvt[-2].ps); } break;
case 141:
# line 875 "gram.y"
{	
				if (stmt_seen)
					yyval.p = new estmt(ASM,curloc,(Pexpr)yypvt[-2].s,0);
				else {
					Pname n = new name(make_name('A'));
					n->tp = new basetype(ASM,(Pname)yypvt[-2].s);
					if (cd)
						cd->add_list(n);
					else
						cd = new nlist(n);
					yyval.p = 0;
				}
			} break;
case 142:
# line 889 "gram.y"
{	Pname n = yypvt[-0].pn;
				if (n)
					if (stmt_seen) {
						yyval.p = new block(n->where,n,0);
						yyval.ps->base = DCL;
					}
					else {
						if (cd)
							cd->add_list(n);
						else
							cd = new nlist(n);
						yyval.p = 0;
					}
			} break;
case 143:
# line 904 "gram.y"
{	Pname n = yypvt[-0].pn;
				lex_unget(RC);
				error(&n->where,"%n's definition is nested (did you forget a ``}''?)",n);
				if (cd)
					cd->add_list(n);
				else
					cd = new nlist(n);
				yyval.p = 0;
			} break;
case 145:
# line 915 "gram.y"
{	yyval.p = new ifstmt(yypvt[-2].l,yypvt[-1].pe,yypvt[-0].ps,0); } break;
case 146:
# line 917 "gram.y"
{	yyval.p = new ifstmt(yypvt[-4].l,yypvt[-3].pe,yypvt[-2].ps,yypvt[-0].ps); } break;
case 147:
# line 919 "gram.y"
{	yyval.p = new estmt(WHILE,yypvt[-2].l,yypvt[-1].pe,yypvt[-0].ps); } break;
case 148:
# line 920 "gram.y"
{ stmt_seen=1; } break;
case 149:
# line 921 "gram.y"
{	yyval.p = new forstmt(yypvt[-8].l,yypvt[-5].ps,yypvt[-4].pe,yypvt[-2].pe,yypvt[-0].ps); } break;
case 150:
# line 923 "gram.y"
{	yyval.p = new estmt(SWITCH,yypvt[-2].l,yypvt[-1].pe,yypvt[-0].ps); } break;
case 151:
# line 924 "gram.y"
{ yyval.p = yypvt[-1].pn; stmt_seen=1; } break;
case 152:
# line 925 "gram.y"
{	Pname n = yypvt[-1].pn;
				yyval.p = new lstmt(LABEL,n->where,n,yypvt[-0].ps);
			} break;
case 153:
# line 928 "gram.y"
{ stmt_seen=1; } break;
case 154:
# line 929 "gram.y"
{	if (yypvt[-2].pe == dummy) error("empty case label");
				yyval.p = new estmt(CASE,yypvt[-4].l,yypvt[-2].pe,yypvt[-0].ps);
			} break;
case 155:
# line 932 "gram.y"
{ stmt_seen=1; } break;
case 156:
# line 933 "gram.y"
{	yyval.p = new stmt(DEFAULT,yypvt[-3].l,yypvt[-0].ps); } break;
case 157:
# line 942 "gram.y"
{	Pexpr e = expr_unlist(yypvt[-0].el);
				while (e && e->e1==dummy) {
					register Pexpr ee2 = e->e2;
					if (ee2) error("EX inEL");
					delete e;
					e = ee2;
				}
				yyval.p = e;
			} break;
case 158:
# line 953 "gram.y"
{	yyval.el = new elist(new expr(ELIST,yypvt[-0].pe,0)); } break;
case 159:
# line 955 "gram.y"
{	yypvt[-2].el->add(new expr(ELIST,yypvt[-0].pe,0)); } break;
case 161:
# line 960 "gram.y"
{	Pexpr e;
				if (yypvt[-1].p)
					e = yypvt[-1].pe;
				else
					e = new expr(ELIST,dummy,0);
				yyval.p = new expr(ILIST,e,0);
			} break;
case 162:
# line 972 "gram.y"
{	binop:	yyval.p = new expr(yypvt[-1].t,yypvt[-2].pe,yypvt[-0].pe); } break;
case 163:
# line 973 "gram.y"
{	goto binop; } break;
case 164:
# line 974 "gram.y"
{	goto binop; } break;
case 165:
# line 975 "gram.y"
{	goto binop; } break;
case 166:
# line 976 "gram.y"
{	goto binop; } break;
case 167:
# line 977 "gram.y"
{	goto binop; } break;
case 168:
# line 978 "gram.y"
{	goto binop; } break;
case 169:
# line 979 "gram.y"
{ 	goto binop; } break;
case 170:
# line 980 "gram.y"
{	goto binop; } break;
case 171:
# line 981 "gram.y"
{	goto binop; } break;
case 172:
# line 982 "gram.y"
{	goto binop; } break;
case 173:
# line 983 "gram.y"
{	goto binop; } break;
case 174:
# line 984 "gram.y"
{	goto binop; } break;
case 175:
# line 985 "gram.y"
{	goto binop; } break;
case 176:
# line 986 "gram.y"
{	goto binop; } break;
case 177:
# line 988 "gram.y"
{	yyval.p = new qexpr(yypvt[-4].pe,yypvt[-2].pe,yypvt[-0].pe); } break;
case 178:
# line 990 "gram.y"
{	yyval.p = new expr(DELETE,yypvt[-0].pe,0); } break;
case 179:
# line 992 "gram.y"
{	yyval.p = new expr(DELETE,yypvt[-0].pe,yypvt[-2].pe); } break;
case 181:
# line 995 "gram.y"
{	yyval.p = dummy; } break;
case 182:
# line 999 "gram.y"
{ 	yyval.p = new texpr(VALUE,tok_to_type(yypvt[-3].t),yypvt[-1].pe); } break;
case 183:
# line 1001 "gram.y"
{	yyval.p = new texpr(VALUE,yypvt[-3].pn->tp,yypvt[-1].pe); } break;
case 184:
# line 1003 "gram.y"
{	Ptype t = yypvt[-0].pn->tp; yyval.p = new texpr(NEW,t,0); } break;
case 185:
# line 1005 "gram.y"
{	Ptype t = yypvt[-1].pn->tp; yyval.p = new texpr(NEW,t,0); } break;
case 186:
# line 1007 "gram.y"
{	yyval.p = new expr(yypvt[-0].t,yypvt[-1].pe,0); } break;
case 187:
# line 1009 "gram.y"
{	yyval.p = new texpr(CAST,yypvt[-2].pn->tp,yypvt[-0].pe); } break;
case 188:
# line 1011 "gram.y"
{	yyval.p = new expr(DEREF,yypvt[-0].pe,0); } break;
case 189:
# line 1013 "gram.y"
{	yyval.p = new expr(ADDROF,0,yypvt[-0].pe); } break;
case 190:
# line 1015 "gram.y"
{	yyval.p = new expr(UMINUS,0,yypvt[-0].pe); } break;
case 191:
# line 1017 "gram.y"
{	yyval.p = new expr(UPLUS,0,yypvt[-0].pe); } break;
case 192:
# line 1019 "gram.y"
{	yyval.p = new expr(NOT,0,yypvt[-0].pe); } break;
case 193:
# line 1021 "gram.y"
{	yyval.p = new expr(COMPL,0,yypvt[-0].pe); } break;
case 194:
# line 1023 "gram.y"
{	yyval.p = new expr(yypvt[-1].t,0,yypvt[-0].pe); } break;
case 195:
# line 1025 "gram.y"
{	yyval.p = new texpr(SIZEOF,0,yypvt[-0].pe); } break;
case 196:
# line 1027 "gram.y"
{	yyval.p = new texpr(SIZEOF,yypvt[-1].pn->tp,0); } break;
case 197:
# line 1029 "gram.y"
{	yyval.p = new expr(DEREF,yypvt[-3].pe,yypvt[-1].pe); } break;
case 198:
# line 1031 "gram.y"
{	yyval.p = new expr(DEREF,yypvt[-2].pe,yypvt[-0].pe); } break;
case 199:
# line 1033 "gram.y"
{	Pexpr ee = yypvt[-1].pe;
				Pexpr e = yypvt[-3].pe;
				if (e->base == NEW)
					e->e1 = ee;
				else
					yyval.p = new call(e,ee);
			} break;
case 200:
# line 1041 "gram.y"
{	yyval.p = new ref(REF,yypvt[-2].pe,yypvt[-0].pn); } break;
case 201:
# line 1043 "gram.y"
{	yyval.p = new expr(REF,yypvt[-3].pe,yypvt[-0].pe); } break;
case 202:
# line 1045 "gram.y"
{	yyval.p = new ref(REF,yypvt[-2].pe,Ncopy(yypvt[-0].pn)); } break;
case 203:
# line 1047 "gram.y"
{	yyval.p = new ref(DOT,yypvt[-2].pe,yypvt[-0].pn); } break;
case 204:
# line 1049 "gram.y"
{	yyval.p = new expr(DOT,yypvt[-3].pe,yypvt[-0].pe); } break;
case 205:
# line 1051 "gram.y"
{	yyval.p = new ref(DOT,yypvt[-2].pe,Ncopy(yypvt[-0].pn)); } break;
case 206:
# line 1053 "gram.y"
{	yyval.p = Ncopy(yypvt[-0].pn);
				yyval.pn->n_qualifier = sta_name;
			} break;
case 208:
# line 1058 "gram.y"
{	yyval.p = yypvt[-1].p; } break;
case 209:
# line 1060 "gram.y"
{	yyval.p = zero; } break;
case 210:
# line 1062 "gram.y"
{	yyval.p = new expr(ICON,0,0);
				yyval.pe->string = yypvt[-0].s;
			} break;
case 211:
# line 1066 "gram.y"
{	yyval.p = new expr(FCON,0,0);
				yyval.pe->string = yypvt[-0].s;
			} break;
case 212:
# line 1070 "gram.y"
{	yyval.p = new expr(STRING,0,0);
				yyval.pe->string = yypvt[-0].s;
			} break;
case 213:
# line 1074 "gram.y"
{	yyval.p = new expr(CCON,0,0);
				yyval.pe->string = yypvt[-0].s;
			} break;
case 214:
# line 1078 "gram.y"
{	yyval.p = new expr(THIS,0,0); } break;
case 215:
# line 1082 "gram.y"
{	yyval.p = yypvt[-0].pn; } break;
case 216:
# line 1084 "gram.y"
{	yyval.p = Ncopy(yypvt[-0].pn);
				yyval.pn->n_qualifier = yypvt[-2].pn;
			} break;
case 217:
# line 1088 "gram.y"
{	yyval.p = Ncopy(yypvt[-0].pn);
				look_for_hidden(yypvt[-2].pn,yyval.pn);
			} break;
case 218:
# line 1092 "gram.y"
{	yyval.p = new name(oper_name(yypvt[-0].t));
				yyval.pn->n_oper = yypvt[-0].t;
			} break;
case 219:
# line 1096 "gram.y"
{	yyval.p = new name(oper_name(yypvt[-0].t));
				yyval.pn->n_oper = yypvt[-0].t;
				yyval.pn->n_qualifier = yypvt[-3].pn;
			} break;
case 220:
# line 1101 "gram.y"
{	yyval.p = new name(oper_name(yypvt[-0].t));
				yyval.pn->n_oper = yypvt[-0].t;
				look_for_hidden(yypvt[-3].pn,yyval.pn);
			} break;
case 221:
# line 1106 "gram.y"
{	yyval.p = yypvt[-0].p;
				sig_name(yyval.pn);
			} break;
case 222:
# line 1110 "gram.y"
{	yyval.p = yypvt[-0].p;
				sig_name(yyval.pn);
				yyval.pn->n_qualifier = yypvt[-3].pn;
			} break;
case 223:
# line 1115 "gram.y"
{	yyval.p = yypvt[-0].p;
				sig_name(yyval.pn);
				look_for_hidden(yypvt[-3].pn,yyval.pn);
			} break;
case 224:
# line 1126 "gram.y"
{	yyval.p = Ncast(yypvt[-1].p,yypvt[-0].pn); } break;
case 225:
# line 1130 "gram.y"
{	yyval.p = new basetype(yypvt[-0].t,0); } break;
case 226:
# line 1132 "gram.y"
{	yyval.p = new basetype(TYPE,yypvt[-0].pn); } break;
case 227:
# line 1136 "gram.y"
{	yyval.p = Ncast(yypvt[-1].p,yypvt[-0].pn); } break;
case 228:
# line 1140 "gram.y"
{	yyval.p = Ncast(yypvt[-1].p,yypvt[-0].pn); } break;
case 229:
# line 1143 "gram.y"
{	yyval.p = Ndata(yypvt[-1].p,yypvt[-0].pn); } break;
case 230:
# line 1145 "gram.y"
{	yyval.p = Ndata(yypvt[-3].p,yypvt[-2].pn);
				yyval.pn->n_initializer = yypvt[-0].pe;
			} break;
case 231:
# line 1151 "gram.y"
{	yyval.p = new fct(0,name_unlist(yypvt[-1].nl),1); } break;
case 232:
# line 1153 "gram.y"
{	yyval.p = new fct(0,name_unlist(yypvt[-2].nl),ELLIPSIS); } break;
case 233:
# line 1155 "gram.y"
{	yyval.p = new fct(0,name_unlist(yypvt[-3].nl),ELLIPSIS); } break;
case 234:
# line 1159 "gram.y"
{	if (yypvt[-0].p)
					if (yypvt[-2].p)
						yypvt[-2].nl->add(yypvt[-0].pn);
					else {
						error("AD syntax");
						yyval.nl = new nlist(yypvt[-0].pn); 
					}
				else
					error("AD syntax");
			} break;
case 235:
# line 1170 "gram.y"
{	if (yypvt[-0].p) yyval.nl = new nlist(yypvt[-0].pn); } break;
case 237:
# line 1176 "gram.y"
{	yyval.p = 0; } break;
case 238:
# line 1181 "gram.y"
{	yyval.p = new ptr(PTR,0); } break;
case 239:
# line 1183 "gram.y"
{	yyval.p = new ptr(RPTR,0); } break;
case 240:
# line 1185 "gram.y"
{	TOK t = yypvt[-0].t;
				switch (t) {
				case VOLATILE:
					error('w',"\"%k\" not implemented (ignored)",t);
					yyval.p = new ptr(PTR,0);
					break;
				default:
					error("syntax error: *%k",t);
				case CONST:
					yyval.p = new ptr(PTR,0,1);
				}
			} break;
case 241:
# line 1198 "gram.y"
{	TOK t = yypvt[-0].t;
				switch (t) {
				case VOLATILE:
					error('w',"\"%k\" not implemented (ignored)",t);
					yyval.p = new ptr(RPTR,0);
					break;
				default:
					error("syntax error: &%k",t);
				case CONST:
					yyval.p = new ptr(RPTR,0,1);
				}
			} break;
case 242:
# line 1211 "gram.y"
{	Pptr p = new ptr(PTR,0);
				p->memof = Pclass(Pbase(yypvt[-0].pn->tp)->b_name->tp);
				yyval.p = p;
			} break;
case 243:
# line 1219 "gram.y"
{	yyval.p = new vec(0,(yypvt[-1].pe!=dummy)?yypvt[-1].pe:0 ); } break;
case 244:
# line 1221 "gram.y"
{	yyval.p = new vec(0,yypvt[-0].pe); } break;
case 245:
# line 1223 "gram.y"
{	yyval.p = new vec(0,0); } break;
	}
	goto yystack;		/* reset registers in driver code */
}
