/* hello.c - main translation unit for the in-guest make self-test.
 * Deliberately uses real headers so this also proves the staged
 * /usr/include view works from a makefile-driven build.
 * 中文：这个自测程序故意用真头文件，顺带验证铺进 ISO 的 /usr/include。
 */
#include <stdio.h>

extern int util_add(int a, int b);
extern void util_banner(const char *who);

int
main(int argc, char **argv)
{
	int n;

	n = util_add(20, 22);
	util_banner("make self-test");
	printf("hello from a makefile: 20 + 22 = %d (argc=%d)\n", n, argc);
	if (argc > 1)
		printf("argv[1] = %s\n", argv[1]);
	return (0);
}