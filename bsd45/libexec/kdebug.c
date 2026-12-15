/* kdebug(1) - turn kernel diagnostic prints (KDEBUG) on or off at runtime. */
#include <stdio.h>
#include <string.h>
#include <syscall_arch.h>

#define	SYS_kdebug	448

static int
kdebug_call(int mode)
{
	return (__syscall3(SYS_kdebug, mode, 0, 0));
}

static void
usage(void)
{
	printf("usage: kdebug [on|off|status]\n");
}

int
main(int argc, char **argv)
{
	int old;

	if (argc == 1 || (argc == 2 && strcmp(argv[1], "status") == 0)) {
		old = kdebug_call(-1);		/* query only */
		printf("kdebug: %s\n", old ? "on" : "off");
		return (0);
	}
	if (argc == 2 && strcmp(argv[1], "on") == 0) {
		old = kdebug_call(1);
		printf("kdebug: %s -> on\n", old ? "on" : "off");
		return (0);
	}
	if (argc == 2 && strcmp(argv[1], "off") == 0) {
		old = kdebug_call(0);
		printf("kdebug: %s -> off\n", old ? "on" : "off");
		return (0);
	}
	usage();
	return (2);
}
