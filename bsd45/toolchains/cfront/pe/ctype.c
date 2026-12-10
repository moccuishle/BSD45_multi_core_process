/* ctype_shim.c -- v7 ctype table for the host reference build of cfront 1.0.
 * cfront 1.0 (as translated) indexes it as _ctype[c+1] and tests the low
 * bits: _U01 _L02 _N04 _S010 _P020 _C040 _B0100 _X0200.
 */
#include <ctype.h>

char _ctype[257];

static void
init_ctype(void)
	{
	int c, v;

	for (c = -1; c < 256; c++) {
		v = 0;
		if (c >= 0 && c < 128) {
			if (isupper(c)) v |= 01;
			if (islower(c)) v |= 02;
			if (isdigit(c)) v |= 04;
			if (c == ' ' || (c >= 9 && c <= 13)) v |= 010;
			if (ispunct(c)) v |= 020;
			if (iscntrl(c)) v |= 040;
			}
		_ctype[c + 1] = (char)v;
		}
	}

__attribute__((constructor)) static void
ctype_ctor(void)
	{
	init_ctype();
	}
