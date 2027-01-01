/*
 * netstress.c - concurrent loopback TCP/UDP stress test for BSD45.
 *
 * Runs NWORK independent worker processes.  Each worker repeats ROUNDS:
 *   - TCP: listen/connect/accept echo of 32 KB with payload verification
 *   - UDP: request/reply datagram with payload verification
 * Listener ports are ephemeral (port 0) and SO_REUSEADDR is exercised across
 * rounds, so TIME_WAIT/port reuse and parallel socket activity are covered.
 */
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

#define NWORK	6
#define ROUNDS	10
#define TCPSZ	32768
#define UDPSZ	1500

static char tx[TCPSZ];
static char rx[TCPSZ];

static void
fill_pattern(char *p, int len, int seed)
{
	int i;

	for (i = 0; i < len; i++)
		p[i] = (char)((i * 7 + seed * 13 + (i >> 8)) & 0xff);
}

static int
check_pattern(char *p, int len, int seed)
{
	int i;

	for (i = 0; i < len; i++)
		if ((unsigned char)p[i] !=
		    (unsigned char)((i * 7 + seed * 13 + (i >> 8)) & 0xff))
			return (-1);
	return (0);
}

static int
tcp_round(int round)
{
	struct sockaddr_in la, from;
	int l, c, a, pid, len, n, total, st, seed, one = 1;
	char *buf;

	seed = round + 1;
	fill_pattern(tx, TCPSZ, seed);
	l = socket(AF_INET, SOCK_STREAM, 0);
	if (l < 0)
		return (-1);
	setsockopt(l, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one));
	memset(&la, 0, sizeof(la));
	la.sin_len = sizeof(la);
	la.sin_family = AF_INET;
	la.sin_port = 0;
	la.sin_addr.s_addr = htonl(0x7f000001UL);
	if (bind(l, (struct sockaddr *)&la, sizeof(la)) < 0) {
		close(l);
		return (-1);
	}
	len = sizeof(la);
	if (getsockname(l, (struct sockaddr *)&la, &len) < 0 ||
	    listen(l, 8) < 0) {
		close(l);
		return (-1);
	}
	pid = fork();
	if (pid < 0) {
		close(l);
		return (-1);
	}
	if (pid == 0) {
		int alen = sizeof(from);
		int i, bad = 0;

		a = accept(l, (struct sockaddr *)&from, &alen);
		if (a < 0)
			_exit(2);
		buf = (char *)malloc(TCPSZ);
		if (buf == 0)
			_exit(3);
		total = 0;
		while (total < TCPSZ) {
			n = recv(a, buf + total, TCPSZ - total, 0);
			if (n <= 0)
				_exit(4);
			total += n;
		}
		for (i = 0; i < TCPSZ; i++)
			if ((unsigned char)buf[i] !=
			    (unsigned char)((i * 7 + seed * 13 +
			    (i >> 8)) & 0xff))
				bad++;
		if (bad)
			_exit(5);
		total = 0;
		while (total < TCPSZ) {
			n = send(a, buf + total, TCPSZ - total, 0);
			if (n <= 0)
				_exit(6);
			total += n;
		}
		close(a);
		close(l);
		free(buf);
		_exit(0);
	}
	close(l);
	c = socket(AF_INET, SOCK_STREAM, 0);
	if (c < 0)
		return (-1);
	if (connect(c, (struct sockaddr *)&la, sizeof(la)) < 0) {
		close(c);
		return (-1);
	}
	total = 0;
	while (total < TCPSZ) {
		n = send(c, tx + total, TCPSZ - total, 0);
		if (n <= 0) {
			close(c);
			return (-1);
		}
		total += n;
	}
	total = 0;
	while (total < TCPSZ) {
		n = recv(c, rx + total, TCPSZ - total, 0);
		if (n <= 0) {
			close(c);
			return (-1);
		}
		total += n;
	}
	close(c);
	if (waitpid(pid, &st, 0) != pid || !WIFEXITED(st) ||
	    WEXITSTATUS(st) != 0)
		return (-1);
	if (check_pattern(rx, TCPSZ, seed) != 0)
		return (-1);
	return (0);
}

static int
udp_round(int round)
{
	struct sockaddr_in sa, ca, from;
	int s, c, pid, len, n, st, seed;
	char buf[UDPSZ];
	char out[UDPSZ];

	seed = round + 1;
	fill_pattern(out, UDPSZ, seed);
	s = socket(AF_INET, SOCK_DGRAM, 0);
	if (s < 0)
		return (-1);
	memset(&sa, 0, sizeof(sa));
	sa.sin_len = sizeof(sa);
	sa.sin_family = AF_INET;
	sa.sin_port = 0;
	sa.sin_addr.s_addr = htonl(0x7f000001UL);
	if (bind(s, (struct sockaddr *)&sa, sizeof(sa)) < 0) {
		close(s);
		return (-1);
	}
	len = sizeof(sa);
	if (getsockname(s, (struct sockaddr *)&sa, &len) < 0) {
		close(s);
		return (-1);
	}
	pid = fork();
	if (pid < 0) {
		close(s);
		return (-1);
	}
	if (pid == 0) {
		int flen = sizeof(from);

		n = recvfrom(s, buf, UDPSZ, 0, (struct sockaddr *)&from, &flen);
		if (n != UDPSZ)
			_exit(2);
		if (check_pattern(buf, UDPSZ, seed) != 0)
			_exit(3);
		if (sendto(s, buf, UDPSZ, 0, (struct sockaddr *)&from, flen) !=
		    UDPSZ)
			_exit(4);
		close(s);
		_exit(0);
	}
	close(s);
	c = socket(AF_INET, SOCK_DGRAM, 0);
	if (c < 0)
		return (-1);
	if (sendto(c, out, UDPSZ, 0, (struct sockaddr *)&sa, sizeof(sa)) !=
	    UDPSZ) {
		close(c);
		return (-1);
	}
	len = sizeof(ca);
	n = recvfrom(c, buf, UDPSZ, 0, (struct sockaddr *)&ca, &len);
	close(c);
	if (waitpid(pid, &st, 0) != pid || !WIFEXITED(st) ||
	    WEXITSTATUS(st) != 0)
		return (-1);
	if (n != UDPSZ || check_pattern(buf, UDPSZ, seed) != 0)
		return (-1);
	return (0);
}

int
main(void)
{
	int pids[NWORK], i, st, failed = 0;

	printf("NETSTRESS start workers=%d rounds=%d tcp=%d udp=%d\n",
	    NWORK, ROUNDS, TCPSZ, UDPSZ);
	fflush(stdout);
	for (i = 0; i < NWORK; i++) {
		pid_t pid = fork();

		if (pid < 0) {
			printf("NETSTRESS FAIL fork worker %d errno=%d\n", i,
			    errno);
			return (1);
		}
		if (pid == 0) {
			int r;

			for (r = 0; r < ROUNDS; r++) {
				if (tcp_round(r) != 0) {
					printf("NETSTRESS worker %d tcp round %d FAIL errno=%d\n",
					    i, r, errno);
					fflush(stdout);
					_exit(10);
				}
				if (udp_round(r) != 0) {
					printf("NETSTRESS worker %d udp round %d FAIL errno=%d\n",
					    i, r, errno);
					fflush(stdout);
					_exit(11);
				}
				printf("NETSTRESS worker %d round %d ok\n",
				    i, r);
				fflush(stdout);
			}
			printf("NETSTRESS worker %d ok\n", i);
			fflush(stdout);
			_exit(0);
		}
		pids[i] = pid;
	}
	for (i = 0; i < NWORK; i++) {
		if (waitpid(pids[i], &st, 0) != pids[i] || !WIFEXITED(st) ||
		    WEXITSTATUS(st) != 0) {
			printf("NETSTRESS FAIL worker %d status=%x\n", i, st);
			failed++;
		}
	}
	if (failed) {
		printf("NETSTRESS FAIL count=%d\n", failed);
		return (1);
	}
	printf("NETSTRESS PASS\n");
	return (0);
}
