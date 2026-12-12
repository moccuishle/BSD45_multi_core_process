/*
 * mkdir(1) - create directories.
 *
 * -p follows the 4.4BSD-Lite2 usr/src/bin/mkdir build() walk (skip the
 * leading '/', ignore a trailing one).  One difference from that snapshot:
 * the final component is created here too and an existing directory is not
 * an error, which is the POSIX 1003.2 -p contract ("no error if existing").
 * Scripts inside the guest run `mkdir -p` again after a reboot, when the
 * directories are already on the JLFS, and must not fail.
 *
 * -m is not implemented: the root filesystem has no setmode/getmode object.
 */
#include <sys/stat.h>
#include <sys/types.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

static int
build(const char *path)
{
	struct stat sb;
	mode_t numask = 0, oumask = 0;
	int first = 1, last;
	char buf[256];
	char ch, *p;
	size_t len;

	len = strlen(path);
	if (len == 0 || len >= sizeof(buf)) {
		fprintf(stderr, "mkdir: %s: path too long\n", path);
		return (1);
	}
	strcpy(buf, path);
	/* Ignore trailing slashes, but keep a lone "/". */
	while (len > 1 && buf[len - 1] == '/')
		buf[--len] = '\0';

	p = buf;
	if (p[0] == '/')		/* Skip leading '/'. */
		++p;
	for (;; ++p) {
		if (p[0] != '/' && p[0] != '\0')
			continue;
		last = (p[0] == '\0');
		ch = p[0];
		p[0] = '\0';
		if (buf[0] != '\0') {
			if (first) {
				/*
				 * POSIX 1003.2: create missing parents as if
				 * with "mkdir -p -m $(umask -S),u+wx
				 * $(dirname dir)".  Change the umask rather
				 * than chmod'ing afterwards.
				 */
				oumask = umask(0);
				numask = oumask & ~(S_IWUSR | S_IXUSR);
				(void)umask(numask);
				first = 0;
			}
			if (stat(buf, &sb)) {
				if (mkdir(buf, S_IRWXU | S_IRWXG |
				    S_IRWXO) < 0 && errno != EEXIST) {
					fprintf(stderr, "mkdir: %s: %s\n", buf,
					    strerror(errno));
					(void)umask(oumask);
					return (1);
				}
			}
		}
		p[0] = ch;
		if (last)
			break;
	}
	if (!first)
		(void)umask(oumask);
	return (0);
}

int
main(int argc, char **argv)
{
	int i, rc = 0, pflag = 0;

	for (i = 1; i < argc; i++) {
		if (strcmp(argv[i], "-p") == 0) {
			pflag = 1;
			continue;
		}
		if (argv[i][0] == '-') {
			fprintf(stderr, "usage: mkdir [-p] dir ...\n");
			return (1);
		}
		break;
	}
	if (i >= argc) {
		fprintf(stderr, "usage: mkdir [-p] dir ...\n");
		return (1);
	}
	for (; i < argc; i++) {
		if (pflag) {
			if (build(argv[i]))
				rc = 1;
			continue;
		}
		if (mkdir(argv[i], 0777) < 0) {
			fprintf(stderr, "mkdir: %s: %s\n", argv[i],
			    strerror(errno));
			rc = 1;
		}
	}
	return (rc);
}
