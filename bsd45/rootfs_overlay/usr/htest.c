/* htest.c - S574: does the guest header view actually work?
 * Includes the headers a real tool (make, mkisofs) needs and touches one
 * function from each, so a missing prototype or a broken struct shows up as a
 * compile error instead of a silent wrong-code bug.
 * 中文：验证客机 /usr/include 能不能用：把 make 需要的头全 include 一遍，
 * 每个头里各调一个函数，缺原型/结构体不对就会在编译期暴露。
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/types.h>
#include <sys/stat.h>

int
main(int argc, char **argv)
{
	DIR *d;
	struct dirent *de;
	struct stat st;
	FILE *f;
	char buf[64];
	int n;

	(void)argv;
	printf("htest: argc=%d sizeof(struct stat)=%d\n", argc,
	    (int)sizeof(struct stat));
	if (stat("/usr/include", &st) == 0)
		printf("htest: /usr/include mode=%o\n", (unsigned)st.st_mode);
	else
		printf("htest: stat failed errno=%d\n", errno);
	d = opendir("/usr/include");
	n = 0;
	if (d != NULL) {
		while ((de = readdir(d)) != NULL)
			n++;
		closedir(d);
	}
	printf("htest: /usr/include entries=%d\n", n);
	f = fopen("/usr/include/stdio.h", "r");
	if (f == NULL) {
		printf("htest: cannot open stdio.h errno=%d\n", errno);
		return (1);
	}
	if (fgets(buf, sizeof(buf), f) != NULL) {
		buf[strcspn(buf, "\n")] = 0;
		printf("htest: stdio.h first line: %s\n", buf);
	}
	fclose(f);
	printf("htest: strcmp=%d isdigit=%d\n", strcmp("a", "b"),
	    isdigit('7') != 0);
	return (0);
}