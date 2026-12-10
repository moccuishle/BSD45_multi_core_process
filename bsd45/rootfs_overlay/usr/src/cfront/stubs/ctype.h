/* ctype.h for the cross build of cfront 2.0.
 *
 * cfront 1.2's incl/ctype.h #includes "/usr/include/ctype.h" by absolute
 * path, which does not exist here.  The macros below are the v7 ones, which
 * match the 257 byte _ctype[] table that libexec/cfront_rt.c provides, so the
 * C that cfront emits works against the guest runtime.
 */
#ifndef CTYPEH
#define CTYPEH

extern char _ctype[];

#define _U	01
#define _L	02
#define _N	04
#define _S	010
#define _P	020
#define _C	040
#define _B	0100
#define _X	0200

#define isalpha(c)	((_ctype+1)[c]&(_U|_L))
#define isupper(c)	((_ctype+1)[c]&_U)
#define islower(c)	((_ctype+1)[c]&_L)
#define isdigit(c)	((_ctype+1)[c]&_N)
#define isxdigit(c)	((_ctype+1)[c]&(_N|_X))
#define isspace(c)	((_ctype+1)[c]&_S)
#define ispunct(c)	((_ctype+1)[c]&_P)
#define isalnum(c)	((_ctype+1)[c]&(_U|_L|_N))
#define isprint(c)	((_ctype+1)[c]&(_P|_U|_L|_N|_B))
#define isgraph(c)	((_ctype+1)[c]&(_P|_U|_L|_N))
#define iscntrl(c)	((_ctype+1)[c]&_C)
#define isascii(c)	((unsigned)(c)<=0177)
#define toascii(c)	((c)&0177)
#define _toupper(c)	((c)-'a'+'A')
#define _tolower(c)	((c)-'A'+'a')

#endif
