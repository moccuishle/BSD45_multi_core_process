/*
 * Regression tests for the BSD45 pcc i386 backend.
 *
 * This file is compiled by ccom.i386 (the compiler under test) and
 * linked against driver.c, which is compiled by the host compiler.
 * Everything is plain 32 bit cdecl so the two agree on the ABI.
 */

int g;
char gc;
short gs;
unsigned gu;
int arr[10];

struct pt { int x; int y; };
struct pair { char tag; int val; };

int add(a, b) int a, b; { return a + b; }
int sub(a, b) int a, b; { return a - b; }
int mul(a, b) int a, b; { return a * b; }
int quo(a, b) int a, b; { return a / b; }
int rem(a, b) int a, b; { return a % b; }

int fib(n) int n;
{
	if (n < 2)
		return n;
	return fib(n - 1) + fib(n - 2);
}

int loops()
{
	int i, s;

	s = 0;
	for (i = 0; i < 10; i++)
		s += i;
	return s;
}

int whiles()
{
	int i;

	i = 0;
	while (i < 5)
		i++;
	return i;
}

int arrtest(i, v) int i, v;
{
	arr[i] = v;
	return arr[i] + arr[0];
}

int gtest(v) int v; { g = v; return g; }

int chartest(c) char c; { gc = c; return gc; }

int shorttest(s) short s; { gs = s + 1; return gs; }

int unsdiv(a, b) unsigned a, b; { return a / b; }

int unsmod(a, b) unsigned a, b; { return a % b; }

int cond(a, b) int a, b; { return a < b ? a : b; }

int logic(a, b) int a, b; { return (a && b) || (a == 3); }

int sw(x) int x;
{
	switch (x) {
	case 1: return 10;
	case 2: return 20;
	case 5: return 50;
	default: return 99;
	}
}

int structtest()
{
	struct pt p;

	p.x = 3;
	p.y = 4;
	return p.x * 10 + p.y;
}

int structarg(p) struct pt p; { return p.x * 10 + p.y; }

int structret(a, b) int a, b;
{
	struct pair r;

	r.tag = 'q';
	r.val = a * b;
	return r.tag + r.val;
}

int ptrtest(p) int *p;
{
	*p = 7;
	return *p;
}

int strtest()
{
	char *s;

	s = "hello";
	return s[1];
}

int shift(a, b) int a, b; { return (a << b) | (a >> 1); }

int negtest(a) int a; { return -a + ~a; }

int inctest()
{
	int i;

	i = 5;
	i++;
	--i;
	i += 4;
	i -= 2;
	i *= 3;
	return i;
}

int bitfld()
{
	struct {
		unsigned a : 3;
		unsigned b : 5;
	} f;

	f.a = 5;
	f.b = 17;
	return f.a * 100 + f.b;
}

int charops(c) char c;
{
	char d;

	d = c + 1;
	if (d > 100)
		return 1;
	return 0;
}

int maxof(a, b) int a, b; { return a > b ? a : b; }

int dotest(k) int k;
{
	int i, s;

	s = 0;
	i = 0;
	do {
		s += i;
		i++;
	} while (i < k);
	return s;
}

int cmp3(a, b, c) int a, b, c;
{
	if (a < b && b < c)
		return 1;
	if (a == b || b == c)
		return 2;
	return 3;
}
