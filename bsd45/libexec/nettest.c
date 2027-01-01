/* nettest.c - loopback UDP/TCP smoke test for the BSD45 network stack. */
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

static int failures;

static void
fail(const char *what)
{
	printf("NETTEST FAIL: %s (errno=%d)\n", what, errno);
	failures++;
}

static int
make_any(struct sockaddr_in *sin)
{
	memset(sin, 0, sizeof(*sin));
	sin->sin_len = sizeof(*sin);
	sin->sin_family = AF_INET;
	sin->sin_port = 0;
	sin->sin_addr.s_addr = htonl(0x7f000001UL);
	return (0);
}

static int
udp_test(void)
{
	int s1, s2, n, len, port;
	struct sockaddr_in a1, a2, from;
	char buf[2048];
	char big[1200];
	int i, bad;

	s1 = socket(AF_INET, SOCK_DGRAM, 0);
	if (s1 < 0) { fail("udp socket1"); return (-1); }
	make_any(&a1);
	if (bind(s1, (struct sockaddr *)&a1, sizeof(a1)) < 0) {
		fail("udp bind");
		close(s1);
		return (-1);
	}
	len = sizeof(a1);
	if (getsockname(s1, (struct sockaddr *)&a1, &len) < 0) {
		fail("udp getsockname");
		close(s1);
		return (-1);
	}
	port = (int)ntohs(a1.sin_port);
	if (port <= 0 || a1.sin_family != AF_INET) {
		fail("udp local port");
		close(s1);
		return (-1);
	}
	printf("NETTEST udp bound port %d\n", port);

	s2 = socket(AF_INET, SOCK_DGRAM, 0);
	if (s2 < 0) { fail("udp socket2"); close(s1); return (-1); }
	make_any(&a2);
	if (bind(s2, (struct sockaddr *)&a2, sizeof(a2)) < 0) {
		fail("udp bind2");
		close(s1); close(s2);
		return (-1);
	}
	len = sizeof(a2);
	if (getsockname(s2, (struct sockaddr *)&a2, &len) < 0) {
		fail("udp getsockname2");
		close(s1); close(s2);
		return (-1);
	}

	memset(big, 0x5a, sizeof(big));
	for (i = 0; i < (int)sizeof(big); i++)
		big[i] = (char)(i & 0xff);
	n = sendto(s2, big, sizeof(big), 0, (struct sockaddr *)&a1,
	    sizeof(a1));
	if (n != (int)sizeof(big)) {
		fail("udp sendto");
		close(s1); close(s2);
		return (-1);
	}
	len = sizeof(from);
	memset(&from, 0, sizeof(from));
	n = recvfrom(s1, buf, sizeof(buf), 0, (struct sockaddr *)&from, &len);
	if (n != (int)sizeof(big)) {
		fail("udp recvfrom len");
		close(s1); close(s2);
		return (-1);
	}
	bad = 0;
	for (i = 0; i < n; i++)
		if ((unsigned char)buf[i] != (unsigned char)(i & 0xff))
			bad++;
	if (bad || len != (int)sizeof(struct sockaddr_in) ||
	    from.sin_family != AF_INET || from.sin_port != a2.sin_port) {
		fail("udp payload/peer");
		close(s1); close(s2);
		return (-1);
	}
	n = sendto(s1, "udp-reply", 9, 0, (struct sockaddr *)&from, len);
	if (n != 9) { fail("udp reply send"); close(s1); close(s2); return (-1); }
	len = sizeof(from);
	n = recvfrom(s2, buf, sizeof(buf), 0, (struct sockaddr *)&from, &len);
	if (n != 9 || memcmp(buf, "udp-reply", 9) != 0) {
		fail("udp reply recv");
		close(s1); close(s2);
		return (-1);
	}
	printf("NETTEST udp ok (%d bytes + reply)\n", (int)sizeof(big));
	close(s1);
	close(s2);
	return (0);
}

static int
tcp_basic(void)
{
	int l, c, a, n, len;
	struct sockaddr_in la, ca, peer0, peer1;
	char b[64];
	int one = 1;
	int alen;

	l = socket(AF_INET, SOCK_STREAM, 0);
	if (l < 0) { fail("tcp listen socket"); return (-1); }
	(void)setsockopt(l, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one));
	make_any(&la);
	if (bind(l, (struct sockaddr *)&la, sizeof(la)) < 0) {
		fail("tcp bind");
		close(l);
		return (-1);
	}
	if (listen(l, 8) < 0) { fail("tcp listen"); close(l); return (-1); }
	len = sizeof(la);
	if (getsockname(l, (struct sockaddr *)&la, &len) < 0) {
		fail("tcp getsockname");
		close(l);
		return (-1);
	}
	printf("NETTEST tcp listen port %d\n", (int)ntohs(la.sin_port));

	c = socket(AF_INET, SOCK_STREAM, 0);
	if (c < 0) { fail("tcp client socket"); close(l); return (-1); }
	if (connect(c, (struct sockaddr *)&la, sizeof(la)) < 0) {
		fail("tcp connect");
		close(c); close(l);
		return (-1);
	}
	alen = sizeof(peer0);
	a = accept(l, (struct sockaddr *)&peer0, &alen);
	if (a < 0) { fail("tcp accept"); close(c); close(l); return (-1); }

	len = sizeof(ca);
	if (getsockname(c, (struct sockaddr *)&ca, &len) < 0) {
		fail("tcp getsockname c");
	} else {
		len = sizeof(peer1);
		if (getpeername(a, (struct sockaddr *)&peer1, &len) < 0 ||
		    peer1.sin_port != ca.sin_port ||
		    peer1.sin_addr.s_addr != ca.sin_addr.s_addr)
			fail("tcp peer addr");
	}

	if (send(c, "tcp-hello", 9, 0) != 9)
		fail("tcp send");
	memset(b, 0, sizeof(b));
	n = recv(a, b, 9, 0);
	if (n != 9 || memcmp(b, "tcp-hello", 9) != 0)
		fail("tcp recv");

	if (send(a, "tcp-world", 9, 0) != 9)
		fail("tcp send2");
	memset(b, 0, sizeof(b));
	n = recv(c, b, 9, 0);
	if (n != 9 || memcmp(b, "tcp-world", 9) != 0)
		fail("tcp recv2");

	if (shutdown(a, 1) < 0)
		fail("tcp shutdown");
	n = recv(c, b, sizeof(b), 0);
	if (n != 0)
		fail("tcp eof");

	close(a);
	close(c);
	close(l);
	printf("NETTEST tcp basic done failures=%d\n", failures);
	return (failures ? -1 : 0);
}

#define	BIGLEN	131072

static int
tcp_bulk(void)
{
	int l, c, a, n, len, got, i, bad;
	struct sockaddr_in la;
	unsigned char *tx, *rx;
	pid_t pid;
	int status;

	tx = (unsigned char *)malloc(BIGLEN);
	rx = (unsigned char *)malloc(BIGLEN);
	if (tx == 0 || rx == 0) { fail("tcp bulk malloc"); return (-1); }
	for (i = 0; i < BIGLEN; i++)
		tx[i] = (unsigned char)((i * 31 + (i >> 8)) & 0xff);

	l = socket(AF_INET, SOCK_STREAM, 0);
	if (l < 0) { fail("tcp bulk listen socket"); return (-1); }
	make_any(&la);
	if (bind(l, (struct sockaddr *)&la, sizeof(la)) < 0 ||
	    listen(l, 8) < 0) {
		fail("tcp bulk bind/listen");
		close(l);
		return (-1);
	}
	len = sizeof(la);
	if (getsockname(l, (struct sockaddr *)&la, &len) < 0) {
		fail("tcp bulk getsockname");
		close(l);
		return (-1);
	}
	printf("NETTEST bulk listening port %d\n", (int)ntohs(la.sin_port));
	fflush(stdout);
	pid = fork();
	if (pid < 0) { fail("tcp bulk fork"); close(l); return (-1); }
	if (pid == 0) {
		int alen = sizeof(struct sockaddr_in);
		struct sockaddr_in from;
		int total = 0, w;

		printf("NETTEST bulk child enter\n");
		fflush(stdout);
		a = accept(l, (struct sockaddr *)&from, &alen);
		printf("NETTEST bulk child accept=%d errno=%d\n", a, errno);
		fflush(stdout);
		if (a < 0) _exit(2);
		while (total < BIGLEN) {
			n = recv(a, rx + total, BIGLEN - total, 0);
			if (n <= 0) { printf("NETTEST bulk child recv=%d errno=%d\n", n, errno); fflush(stdout); _exit(3); }
			total += n;
		}
		printf("NETTEST bulk child received all\n");
		fflush(stdout);
		bad = 0;
		for (i = 0; i < BIGLEN; i++)
			if (rx[i] != tx[i])
				bad++;
		if (bad) _exit(4);
		total = 0;
		while (total < BIGLEN) {
			w = send(a, rx + total, BIGLEN - total, 0);
			if (w <= 0) _exit(5);
			total += w;
		}
		close(a);
		_exit(0);
	}
	printf("NETTEST bulk parent pid=%d\n", (int)pid);
	fflush(stdout);
	close(l);
	/* child inherited tx/rx copies; parent still has l open; l is shared */
	c = socket(AF_INET, SOCK_STREAM, 0);
	if (c < 0) { fail("tcp bulk client socket"); return (-1); }
	if (connect(c, (struct sockaddr *)&la, sizeof(la)) < 0) {
		fail("tcp bulk connect");
		close(c);
		return (-1);
	}
	printf("NETTEST bulk parent connected\n");
	fflush(stdout);
	got = 0;
	while (got < BIGLEN) {
		n = send(c, tx + got, BIGLEN - got, 0);
		if (n <= 0) { fail("tcp bulk send"); break; }
		got += n;
	}
	got = 0;
	while (got < BIGLEN) {
		n = recv(c, rx + got, BIGLEN - got, 0);
		if (n <= 0) { fail("tcp bulk recv"); break; }
		got += n;
	}
	bad = 0;
	if (got == BIGLEN) {
		for (i = 0; i < BIGLEN; i++)
			if (rx[i] != tx[i])
				bad++;
	}
	if (bad)
		fail("tcp bulk data");
	close(c);
	waitpid(pid, &status, 0);
	if (!bad && got == BIGLEN)
		printf("NETTEST tcp bulk ok (%d bytes)\n", BIGLEN);
	free(tx);
	free(rx);
	return (failures ? -1 : 0);
}

int
main(void)
{
	printf("NETTEST start\n");
	fflush(stdout);
	udp_test();
	tcp_basic();
	tcp_bulk();
	if (failures == 0)
		printf("NETTEST PASS\n");
	else
		printf("NETTEST FAILED count=%d\n", failures);
	fflush(stdout);
	return (failures ? 1 : 0);
}
