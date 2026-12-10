/*
 * Host side driver for the ccom.i386 regression tests.
 *
 * The functions under test are produced by the pcc i386 backend and
 * assembled with GAS; this driver is built by the host compiler and
 * checks the results, so a code generation bug shows up as a wrong
 * number here instead of having to boot a kernel.
 */

#include <stdio.h>

struct pt { int x, y; };

extern int add(int, int);
extern int sub(int, int);
extern int mul(int, int);
extern int quo(int, int);
extern int rem(int, int);
extern int fib(int);
extern int loops(void);
extern int whiles(void);
extern int arrtest(int, int);
extern int gtest(int);
extern int chartest(int);
extern int shorttest(int);
extern int unsdiv(unsigned, unsigned);
extern int unsmod(unsigned, unsigned);
extern int cond(int, int);
extern int logic(int, int);
extern int sw(int);
extern int structtest(void);
extern int structarg(struct pt);
extern int structret(int, int);
extern int ptrtest(int *);
extern int strtest(void);
extern int shift(int, int);
extern int negtest(int);
extern int inctest(void);
extern int bitfld(void);
extern int charops(int);
extern int maxof(int, int);
extern int dotest(int);
extern int cmp3(int, int, int);

static int fails;

static void chk(const char *what, int got, int want)
{
	if (got != want) {
		printf("FAIL %-22s got %7d want %7d\n", what, got, want);
		fails++;
	}
}

int main(void)
{
	struct pt p;
	int v;
	int q[3];

	setvbuf(stdout, NULL, _IONBF, 0);

	chk("add(3,4)", add(3, 4), 7);
	chk("sub(3,4)", sub(3, 4), -1);
	chk("mul(7,6)", mul(7, 6), 42);
	chk("quo(84,4)", quo(84, 4), 21);
	chk("rem(85,4)", rem(85, 4), 1);
	chk("quo(-20,3)", quo(-20, 3), -6);
	chk("rem(-20,3)", rem(-20, 3), -2);
	chk("fib(15)", fib(15), 610);
	chk("loops()", loops(), 45);
	chk("whiles()", whiles(), 5);
	chk("arrtest(3,9)", arrtest(3, 9), 9);
	chk("gtest(77)", gtest(77), 77);
	chk("chartest(-3)", chartest(-3), -3);
	chk("shorttest(1000)", shorttest(1000), 1001);
	chk("unsdiv(4000000000,3)", unsdiv(4000000000U, 3), 1333333333);
	chk("unsmod(4000000000,3)", unsmod(4000000000U, 3), 1);
	chk("cond(5,3)", cond(5, 3), 3);
	chk("logic(1,1)", logic(1, 1), 1);
	chk("logic(3,0)", logic(3, 0), 1);
	chk("logic(2,0)", logic(2, 0), 0);
	chk("sw(1)", sw(1), 10);
	chk("sw(2)", sw(2), 20);
	chk("sw(5)", sw(5), 50);
	chk("sw(7)", sw(7), 99);
	chk("structtest()", structtest(), 34);
	p.x = 8;
	p.y = 9;
	chk("structarg()", structarg(p), 89);
	chk("structret(6,7)", structret(6, 7), 42 + 'q');
	v = 0;
	chk("ptrtest(&v)", ptrtest(&v), 7);
	chk("ptrtest var", v, 7);
	chk("strtest()", strtest(), 'e');
	chk("shift(5,3)", shift(5, 3), (5 << 3) | (5 >> 1));
	chk("negtest(6)", negtest(6), -6 + ~6);
	chk("inctest()", inctest(), 21);
	chk("bitfld()", bitfld(), 517);
	chk("charops(200)", charops(200), 0);	/* 200 truncates to -56 */
	chk("charops(10)", charops(10), 0);
	chk("maxof(3,9)", maxof(3, 9), 9);
	chk("dotest(4)", dotest(4), 6);
	chk("cmp3(1,2,3)", cmp3(1, 2, 3), 1);
	chk("cmp3(1,2,2)", cmp3(1, 2, 2), 2);
	chk("cmp3(9,2,2)", cmp3(9, 2, 2), 2);
	chk("cmp3(3,1,2)", cmp3(3, 1, 2), 3);

	q[0] = 1;
	q[1] = 2;
	q[2] = 3;

	if (fails == 0)
		printf("pcc i386 backend: all tests passed\n");
	else
		printf("pcc i386 backend: %d test(s) FAILED\n", fails);
	return fails != 0;
}
