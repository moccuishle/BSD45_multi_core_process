/* util.c - second translation unit for the in-guest make self-test. */

extern int printf(const char *, ...);

int
util_add(int a, int b)
{
	return (a + b);
}

void
util_banner(const char *who)
{
	printf("util: banner from %s\n", who);
}