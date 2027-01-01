/*
 * nettest3.c - S590 external network regression for BSD45 (e1000 + ARP + NAT).
 *
 * Tests the real VMware e1000 path configured by the kernel as
 * 192.168.75.100/24 with gateway 192.168.75.2 (VMnet8 NAT):
 *   - ext.dns_udp: UDP DNS query to the NAT gateway DNS proxy
 *   - ext.tcp_host: TCP echo to the host VMnet8 adapter (192.168.75.1)
 *   - ext.tcp_nat_internet: TCP HTTP request to 1.1.1.1:80 through NAT
 */
#include <sys/types.h>
#include <sys/time.h>
#include <sys/socket.h>
#include <sys/fcntl.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

static int failures;

static void
chk(const char *name, int ok)
{
	if (ok) {
		printf("NETTEST3 PASS %s\n", name);
	} else {
		printf("NETTEST3 FAIL %s errno=%d\n", name, errno);
		failures++;
	}
	fflush(stdout);
}

static void
make_addr(struct sockaddr_in *sa, unsigned int ip_host, int port)
{
	memset(sa, 0, sizeof(*sa));
	sa->sin_len = sizeof(*sa);
	sa->sin_family = AF_INET;
	sa->sin_port = htons((unsigned short)port);
	sa->sin_addr.s_addr = htonl(ip_host);
}

static int
connect_timeout(unsigned int ip_host, int port, int secs, int *soerrp)
{
	struct sockaddr_in sa;
	struct timeval tv;
	fd_set wset;
	int s, fl, r, err, elen;

	s = socket(AF_INET, SOCK_STREAM, 0);
	if (s < 0)
		return (-1);
	fl = fcntl(s, F_GETFL, 0);
	if (fl < 0 || fcntl(s, F_SETFL, fl | O_NONBLOCK) < 0) {
		close(s);
		return (-1);
	}
	make_addr(&sa, ip_host, port);
	r = connect(s, (struct sockaddr *)&sa, sizeof(sa));
	if (r < 0 && errno != EINPROGRESS) {
		if (soerrp)
			*soerrp = errno;
		close(s);
		return (-1);
	}
	if (r < 0) {
		FD_ZERO(&wset);
		FD_SET(s, &wset);
		tv.tv_sec = secs;
		tv.tv_usec = 0;
		r = select(s + 1, NULL, &wset, NULL, &tv);
		if (r <= 0) {
			if (soerrp)
				*soerrp = (r == 0) ? ETIMEDOUT : errno;
			close(s);
			return (-1);
		}
	}
	err = 0;
	elen = sizeof(err);
	if (getsockopt(s, SOL_SOCKET, SO_ERROR, &err, &elen) < 0)
		err = errno;
	if (err != 0) {
		if (soerrp)
			*soerrp = err;
		close(s);
		return (-1);
	}
	if (soerrp)
		*soerrp = 0;
	return (s);
}

static int
wait_readable(int fd, int secs)
{
	struct timeval tv;
	fd_set rset;

	FD_ZERO(&rset);
	FD_SET(fd, &rset);
	tv.tv_sec = secs;
	tv.tv_usec = 0;
	return (select(fd + 1, &rset, NULL, NULL, &tv));
}

static void
test_dns_udp(const char *name, unsigned int ip_host)
{
	unsigned char q[64], rbuf[256];
	struct sockaddr_in dst, from;
	int s, qn, n, flen;
	char label[48];
	static const unsigned char qname[] = {
		7, 'e', 'x', 'a', 'm', 'p', 'l', 'e', 3, 'c', 'o', 'm', 0
	};

	s = socket(AF_INET, SOCK_DGRAM, 0);
	if (s < 0) {
		sprintf(label, "%s.socket", name);
		chk(label, 0);
		return;
	}
	memset(q, 0, sizeof(q));
	q[0] = 0x12; q[1] = 0x34;	/* ID */
	q[2] = 0x01; q[3] = 0x00;	/* RD */
	q[4] = 0x00; q[5] = 0x01;	/* QDCOUNT=1 */
	qn = 12;
	memcpy(q + qn, qname, sizeof(qname));
	qn += sizeof(qname);
	q[qn++] = 0x00; q[qn++] = 0x01;	/* QTYPE A */
	q[qn++] = 0x00; q[qn++] = 0x01;	/* QCLASS IN */
	make_addr(&dst, ip_host, 53);
	if (sendto(s, q, qn, 0, (struct sockaddr *)&dst, sizeof(dst)) != qn) {
		sprintf(label, "%s.send", name);
		chk(label, 0);
		close(s);
		return;
	}
	sprintf(label, "%s.send", name);
	chk(label, 1);
	n = wait_readable(s, 5);
	if (n <= 0) {
		sprintf(label, "%s.recv", name);
		chk(label, 0);
		close(s);
		return;
	}
	flen = sizeof(from);
	n = recvfrom(s, rbuf, sizeof(rbuf), 0, (struct sockaddr *)&from,
	    &flen);
	sprintf(label, "%s.recv", name);
	chk(label, n >= 12 && rbuf[0] == 0x12 && rbuf[1] == 0x34 &&
	    (rbuf[2] & 0x80) != 0);
	close(s);
}

static void
test_tcp_host(void)
{
	int s, err, n;
	char buf[16];

	s = connect_timeout(0xc0a84b01UL, 18080, 5, &err);	/* 192.168.75.1 */
	if (s < 0) {
		errno = err;
		chk("ext.tcp_host.connect", 0);
		return;
	}
	chk("ext.tcp_host.connect", 1);
	if (send(s, "PING\n", 5, 0) != 5) {
		chk("ext.tcp_host.send", 0);
		close(s);
		return;
	}
	chk("ext.tcp_host.send", 1);
	n = wait_readable(s, 5);
	if (n <= 0) {
		chk("ext.tcp_host.recv", 0);
		close(s);
		return;
	}
	n = recv(s, buf, sizeof(buf), 0);
	chk("ext.tcp_host.recv", n == 5 && memcmp(buf, "PONG\n", 5) == 0);
	close(s);
}

static void
test_tcp_nat(unsigned int ip_host, int port, const char *name, int http)
{
	static const char req[] =
	    "HEAD / HTTP/1.0\r\nHost: one.one.one.one\r\n\r\n";
	int s, err, n;
	char buf[128];
	char label[64];

	s = connect_timeout(ip_host, port, 5, &err);
	sprintf(label, "%s.connect", name);
	if (s < 0) {
		errno = err;
		chk(label, 0);
		return;
	}
	chk(label, 1);
	if (http) {
		if (send(s, req, (int)strlen(req), 0) != (int)strlen(req)) {
			sprintf(label, "%s.send", name);
			chk(label, 0);
			close(s);
			return;
		}
		sprintf(label, "%s.send", name);
		chk(label, 1);
		n = wait_readable(s, 5);
		if (n <= 0) {
			sprintf(label, "%s.recv", name);
			chk(label, 0);
			close(s);
			return;
		}
		n = recv(s, buf, sizeof(buf), 0);
		sprintf(label, "%s.recv", name);
		chk(label, n >= 5 && memcmp(buf, "HTTP/", 5) == 0);
	}
	close(s);
}

int
main(void)
{
	printf("NETTEST3 start\n");
	fflush(stdout);
	test_dns_udp("ext.dns_gw", 0xc0a84b02UL);	/* 192.168.75.2 */
	test_dns_udp("ext.dns_public", 0x08080808UL);	/* 8.8.8.8 via NAT */
	test_tcp_host();
	test_tcp_nat(0x08080808UL, 53, "ext.tcp_nat_dns", 0);	/* 8.8.8.8:53 */
	test_tcp_nat(0x01010101UL, 80, "ext.tcp_nat_http", 1);	/* 1.1.1.1:80 */
	printf("NETTEST3 %s failures=%d\n", failures ? "FAIL" : "PASS",
	    failures);
	fflush(stdout);
	return (failures ? 1 : 0);
}
