/*
 * Second regression set for the BSD45 pcc i386 backend: the awkward
 * corners.  These are checked by compiling and assembling them (see
 * run.ps1) rather than by executing them.
 */

enum color { RED, GREEN, BLUE };

typedef struct node {
	struct node *next;
	int val;
	char name[8];
} NODE;

struct outer {
	int a;
	struct { int b, c; } in;
	int *p;
	char buf[4];
};

int glob1 = 42;
char glob2 = 'x';
char *msg = "a message";
int vec[4] = { 1, 2, 3, 4 };
int *vp = vec;
NODE nodes[2];

static int counter;

unsigned u1, u2;

int sumvec(p, n) int *p, n;
{
	int i, s;

	s = 0;
	for (i = 0; i < n; i++)
		s += p[i];
	return s;
}

int arith2(p) int *p;
{
	return p[0] * 3 + p[1] / 2 - p[2] % 5;
}

int unsignedcmp(a, b) unsigned a, b;
{
	if (a < b)
		return 1;
	if (a > b)
		return 2;
	return 0;
}

int fptr(a, b) int a, b;
{
	int (*f)();

	f = arith2;
	return (*f)(a) + b;
}

int casttest(p) char *p;
{
	int x;
	long l;
	unsigned u;

	x = (int) p[0];
	l = (long) x;
	u = (unsigned) l;
	return (int) (char) u;
}

int nodewalk(p) NODE *p;
{
	int s;

	for (s = 0; p; p = p->next)
		s += p->val;
	return s;
}

int outertest(p) struct outer *p;
{
	return p->a + p->in.b + p->in.c + *p->p + p->buf[1];
}

int gototest(n) int n;
{
	int i, s;

	i = s = 0;
again:
	if (i >= n)
		goto done;
	s += i;
	i++;
	goto again;
done:
	return s;
}

int statictest()
{
	static int called;

	called++;
	return called;
}

int enumtest(c) int c;
{
	switch (c) {
	case RED: return 1;
	case GREEN: return 2;
	case BLUE: return 3;
	}
	return 0;
}

char *strs[3] = { "one", "two", "three" };

int stridx(i) int i; { return strs[i][0]; }

int condchain(a, b, c) int a, b, c;
{
	return a ? (b ? 1 : 2) : (c ? 3 : 4);
}

int bitops(a, b) unsigned a, b;
{
	return (a & b) | (a ^ b) | ~a;
}

int nottest(a) int a; { return !a; }

int negidx(p, i) int *p, i; { return p[-i]; }

int nested() { return sumvec(vec, 4) + glob1 + counter; }
