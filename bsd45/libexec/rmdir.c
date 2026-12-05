/*
 * rmdir(1) - remove directories (pairs with mkdir(1)).
 *
 * Why this exists: kernel/fs/tmpfs.c learned to refuse a non-empty directory
 * (S477), but the userland had no way to reach that code, so the check could not
 * be exercised from the shell.  This program is the smallest thing that can
 * execute it, and it also gives the system the missing half of mkdir(1).
 */
#include <sys/stat.h>
#include <sys/types.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>

int
main(int argc, char **argv)
{
	int i, rc = 0;

	if (argc < 2) {
		fprintf(stderr, "usage: rmdir dir ...\n");
		return (1);
	}
	for (i = 1; i < argc; i++) {
		if (rmdir(argv[i]) < 0) {
			fprintf(stderr, "rmdir: %s: %s\n", argv[i],
			    strerror(errno));
			rc = 1;
		}
	}
	return (rc);
}
