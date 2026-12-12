/*
 * rm(1) - remove files and (with -r) directory trees.
 *
 * Exercises unlink(2)/rmdir(2) plus the S7 opendir/readdir path when
 * recursing.  The ISO9660 root is read-only, so rm on /bin gives EROFS.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <unistd.h>
#include <errno.h>

static int recursive;
static int force;

static int
rmone(const char *path)
{
	DIR *d;
	struct dirent *de;
	char sub[256];
	int rc = 0;

	if (!recursive) {
		if (unlink(path) == 0)
			return (0);
		if (force)		/* -f: silently ignore missing files */
			return (0);
		printf("rm: %s: %s\n", path, strerror(errno));
		return (1);
	}
	d = opendir(path);
	if (d == 0) {
		if (unlink(path) == 0)
			return (0);
		if (force && errno == ENOENT)
			return (0);
		printf("rm: %s: %s\n", path, strerror(errno));
		return (1);
	}
	while ((de = readdir(d)) != 0) {
		if (strcmp(de->d_name, ".") == 0 || strcmp(de->d_name, "..") == 0)
			continue;
		snprintf(sub, sizeof(sub), "%s/%s", path, de->d_name);
		rc |= rmone(sub);
	}
	closedir(d);
	if (rmdir(path) != 0) {
		printf("rm: %s: %s\n", path, strerror(errno));
		return (1);
	}
	return (rc);
}

int
main(int argc, char **argv)
{
	int i, rc = 0, n = 0;
	char *p;

	for (i = 1; i < argc; i++) {
		if (argv[i][0] == '-' && argv[i][1] != '\0') {
			for (p = argv[i] + 1; *p; p++) {
				if (*p == 'r' || *p == 'R')
					recursive = 1;
				else if (*p == 'f')
					force = 1;
				else {
					printf("usage: rm [-f] [-r] file ...\n");
					return (1);
				}
			}
			continue;
		}
		rc |= rmone(argv[i]);
		n++;
	}
	if (n == 0 && !force) {
		printf("usage: rm [-f] [-r] file ...\n");
		return (1);
	}
	return (rc);
}
