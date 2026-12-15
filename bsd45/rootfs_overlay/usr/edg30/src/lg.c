/*
 * lg.c - the two 64-bit compiler helper routines gcc 2.3.3 expects from
 * libgcc.a (the guest's /usr/lib/libgcc.a is only a placeholder):
 *
 *   __cmpdi2      compare two signed long long values (returns 0/1/2)
 *   __fixunsdfdi  convert double to unsigned long long
 *
 * Needed once EDG's defines.h switched TYPE_FOR_AN_INTEGER_VALUE to a real
 * 64-bit type (LONG_LONG_ALLOWED 1): float_pt.o references both.
 * Written with 32-bit halves on purpose so it needs no libgcc helpers of
 * its own.
 */
typedef unsigned long long u64;
typedef long long s64;
union dbits { double d; unsigned int w[2]; };
union o64 { u64 v; unsigned int w[2]; };

u64
__fixunsdfdi(double a)
{
	union dbits u;
	union o64 o;
	unsigned int hi, lo, mh, ml, rh, rl, sh;
	int e;

	u.d = a;
	hi = u.w[1];
	lo = u.w[0];
	if (hi >> 31) {
		o.w[0] = 0;
		o.w[1] = 0;
		return o.v;
	}
	e = (int)((hi >> 20) & 0x7ff) - 1023;
	mh = (hi & 0xfffff) | 0x100000;
	ml = lo;
	if (e < 0) {
		o.w[0] = 0;
		o.w[1] = 0;
		return o.v;
	}
	if (e >= 64) {
		o.w[0] = ~0u;
		o.w[1] = ~0u;
		return o.v;
	}
	if (e >= 52) {
		sh = (unsigned)(e - 52);
		if (sh == 0) {
			rh = mh;
			rl = ml;
		} else {
			rh = (mh << sh) | (ml >> (32 - sh));
			rl = ml << sh;
		}
	} else {
		sh = (unsigned)(52 - e);
		if (sh < 32) {
			rl = (ml >> sh) | (mh << (32 - sh));
			rh = mh >> sh;
		} else {
			rl = mh >> (sh - 32);
			rh = 0;
		}
	}
	o.w[0] = rl;
	o.w[1] = rh;
	return o.v;
}

int
__cmpdi2(s64 a, s64 b)
{
	union { s64 v; unsigned int w[2]; } ua, ub;

	ua.v = a;
	ub.v = b;
	if ((int)ua.w[1] < (int)ub.w[1])
		return 0;
	if ((int)ua.w[1] > (int)ub.w[1])
		return 2;
	if (ua.w[0] < ub.w[0])
		return 0;
	if (ua.w[0] > ub.w[0])
		return 2;
	return 1;
}
