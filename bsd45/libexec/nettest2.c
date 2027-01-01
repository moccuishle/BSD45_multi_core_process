/*
 * nettest2.c - S589 network hardening regression for BSD45.
 *
 * Covers multi-fd select/poll blocking, select on TCP read/write readiness,
 * non-blocking connect + SO_ERROR, ECONNREFUSED, SO_REUSEADDR/TIME_WAIT port
 * reuse and the per-process descriptor limit error path.
 */
#include <sys/types.h>
#include <sys/time.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <sys/fcntl.h>
#include <netinet/in.h>
#include <poll.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <syscall_arch.h>

static int failures;

static void
chk(const char *name, int ok)
{
	if (ok) {
		printf("NETTEST2 PASS %s\n", name);
	} else {
		printf("NETTEST2 FAIL %s errno=%d\n", name, errno);
		failures++;
	}
	fflush(stdout);
}

static void
make_addr(struct sockaddr_in *sa, int port)
{
	memset(sa, 0, sizeof(*sa));
	sa->sin_len = sizeof(*sa);
	sa->sin_family = AF_INET;
	sa->sin_port = htons((unsigned short)port);
	sa->sin_addr.s_addr = htonl(0x7f000001UL);
}

static int
bind_any(int s, struct sockaddr_in *sa)
{
	int len = sizeof(*sa);

	make_addr(sa, 0);
	if (bind(s, (struct sockaddr *)sa, sizeof(*sa)) < 0)
		return (-1);
	return (getsockname(s, (struct sockaddr *)sa, &len));
}

static void
test_select_multi(void)
{
	struct sockaddr_in a1, a2, a3, from;
	int u1, u2, u3, n, maxfd, flen;
	fd_set rfds;
	struct timeval tv;
	char buf[32];

	u1 = socket(AF_INET, SOCK_DGRAM, 0);
	u2 = socket(AF_INET, SOCK_DGRAM, 0);
	u3 = socket(AF_INET, SOCK_DGRAM, 0);
	if (u1 < 0 || u2 < 0 || u3 < 0 ||
	    bind_any(u1, &a1) < 0 || bind_any(u2, &a2) < 0 ||
	    bind_any(u3, &a3) < 0) {
		chk("select_multi.setup", 0);
		return;
	}
	chk("select_multi.setup", 1);
	maxfd = u1;
	if (u2 > maxfd) maxfd = u2;
	if (u3 > maxfd) maxfd = u3;

	FD_ZERO(&rfds);
	FD_SET(u1, &rfds);
	FD_SET(u2, &rfds);
	FD_SET(u3, &rfds);
	tv.tv_sec = 0;
	tv.tv_usec = 0;
	n = select(maxfd + 1, &rfds, NULL, NULL, &tv);
	chk("select_multi.idle", n == 0 && !FD_ISSET(u1, &rfds) &&
	    !FD_ISSET(u2, &rfds) && !FD_ISSET(u3, &rfds));

	if (sendto(u2, "u2u1", 4, 0, (struct sockaddr *)&a1, sizeof(a1)) != 4)
		chk("select_multi.send1", 0);
	FD_ZERO(&rfds);
	FD_SET(u1, &rfds);
	FD_SET(u2, &rfds);
	FD_SET(u3, &rfds);
	tv.tv_sec = 1;
	tv.tv_usec = 0;
	n = select(maxfd + 1, &rfds, NULL, NULL, &tv);
	chk("select_multi.ready1", n == 1 && FD_ISSET(u1, &rfds) &&
	    !FD_ISSET(u2, &rfds) && !FD_ISSET(u3, &rfds));
	flen = sizeof(from);
	memset(buf, 0, sizeof(buf));
	n = recvfrom(u1, buf, sizeof(buf), 0, (struct sockaddr *)&from, &flen);
	chk("select_multi.recv1", n == 4 && memcmp(buf, "u2u1", 4) == 0);

	if (sendto(u3, "u3u2", 4, 0, (struct sockaddr *)&a2, sizeof(a2)) != 4)
		chk("select_multi.send2", 0);
	FD_ZERO(&rfds);
	FD_SET(u1, &rfds);
	FD_SET(u2, &rfds);
	FD_SET(u3, &rfds);
	tv.tv_sec = 1;
	tv.tv_usec = 0;
	n = select(maxfd + 1, &rfds, NULL, NULL, &tv);
	chk("select_multi.ready2", n == 1 && !FD_ISSET(u1, &rfds) &&
	    FD_ISSET(u2, &rfds) && !FD_ISSET(u3, &rfds));
	flen = sizeof(from);
	memset(buf, 0, sizeof(buf));
	n = recvfrom(u2, buf, sizeof(buf), 0, (struct sockaddr *)&from, &flen);
	chk("select_multi.recv2", n == 4 && memcmp(buf, "u3u2", 4) == 0);

	/* poll on two of the sockets */
	{
		struct pollfd pf[2];

		pf[0].fd = u1;
		pf[0].events = POLLIN;
		pf[0].revents = 0;
		pf[1].fd = u2;
		pf[1].events = POLLIN;
		pf[1].revents = 0;
		n = poll(pf, 2, 0);
		chk("poll.idle", n == 0 && pf[0].revents == 0 &&
		    pf[1].revents == 0);
		if (sendto(u2, "poll", 4, 0, (struct sockaddr *)&a1,
		    sizeof(a1)) != 4)
			chk("poll.send", 0);
		n = poll(pf, 2, 1000);
		chk("poll.ready", n == 1 && (pf[0].revents & POLLIN) &&
		    pf[1].revents == 0);
		flen = sizeof(from);
		n = recvfrom(u1, buf, sizeof(buf), 0,
		    (struct sockaddr *)&from, &flen);
		chk("poll.recv", n == 4 && memcmp(buf, "poll", 4) == 0);
	}
	close(u1);
	close(u2);
	close(u3);
}

static long
now_ticks(void)
{
	/* syscall 430 returns 10ms scheduler ticks */
	return ((long)__syscall0(430));
}

/*
 * Blocking multi-fd wait: the parent parks in net_poll_wait (486) on two
 * sockets; a forked child sleeps and sends to u1, which must wake the parent.
 * The idle case verifies the kernel timeout path and waiter cleanup.
 */
static void
test_block_wait(void)
{
	struct sockaddr_in a1, a2, from;
	int u1, u2, maxfd, n, flen, st;
	fd_set rfds;
	struct timeval tv;
	char buf[32];
	long t0, dt;
	pid_t pid;

	u1 = socket(AF_INET, SOCK_DGRAM, 0);
	u2 = socket(AF_INET, SOCK_DGRAM, 0);
	if (u1 < 0 || u2 < 0 || bind_any(u1, &a1) < 0 ||
	    bind_any(u2, &a2) < 0) {
		chk("block_wait.setup", 0);
		return;
	}
	maxfd = (u1 > u2) ? u1 : u2;
	chk("block_wait.setup", 1);

	pid = fork();
	if (pid == 0) {
		sleep(1);
		sendto(u2, "wake", 4, 0, (struct sockaddr *)&a1,
		    sizeof(a1));
		_exit(0);
	}
	if (pid < 0) {
		chk("block_wait.fork", 0);
		close(u1);
		close(u2);
		return;
	}
	FD_ZERO(&rfds);
	FD_SET(u1, &rfds);
	FD_SET(u2, &rfds);
	tv.tv_sec = 4;
	tv.tv_usec = 0;
	n = select(maxfd + 1, &rfds, NULL, NULL, &tv);
	chk("block_wait.select_wake", n == 1 && FD_ISSET(u1, &rfds) &&
	    !FD_ISSET(u2, &rfds));
	flen = sizeof(from);
	memset(buf, 0, sizeof(buf));
	n = recvfrom(u1, buf, sizeof(buf), 0, (struct sockaddr *)&from, &flen);
	chk("block_wait.select_recv", n == 4 && memcmp(buf, "wake", 4) == 0);
	waitpid(pid, &st, 0);
	chk("block_wait.child", WIFEXITED(st) && WEXITSTATUS(st) == 0);

	/* idle timeout must actually wait, then clean up all waiter slots */
	FD_ZERO(&rfds);
	FD_SET(u1, &rfds);
	FD_SET(u2, &rfds);
	tv.tv_sec = 0;
	tv.tv_usec = 200000;
	t0 = now_ticks();
	n = select(maxfd + 1, &rfds, NULL, NULL, &tv);
	dt = now_ticks() - t0;
	chk("block_wait.select_timeout", n == 0 && !FD_ISSET(u1, &rfds) &&
	    !FD_ISSET(u2, &rfds) && dt >= 10 && dt < 300);

	/* after timeout wakeups the same set must still work */
	if (sendto(u2, "post", 4, 0, (struct sockaddr *)&a1, sizeof(a1)) != 4)
		chk("block_wait.post_send", 0);
	FD_ZERO(&rfds);
	FD_SET(u1, &rfds);
	FD_SET(u2, &rfds);
	tv.tv_sec = 1;
	tv.tv_usec = 0;
	n = select(maxfd + 1, &rfds, NULL, NULL, &tv);
	chk("block_wait.select_post", n == 1 && FD_ISSET(u1, &rfds));
	flen = sizeof(from);
	n = recvfrom(u1, buf, sizeof(buf), 0, (struct sockaddr *)&from, &flen);
	chk("block_wait.post_recv", n == 4 && memcmp(buf, "post", 4) == 0);

	/* same blocking wakeup through poll() */
	pid = fork();
	if (pid == 0) {
		sleep(1);
		sendto(u2, "pwk", 3, 0, (struct sockaddr *)&a1, sizeof(a1));
		_exit(0);
	}
	if (pid > 0) {
		struct pollfd pf[2];

		pf[0].fd = u1;
		pf[0].events = POLLIN;
		pf[0].revents = 0;
		pf[1].fd = u2;
		pf[1].events = POLLIN;
		pf[1].revents = 0;
		n = poll(pf, 2, 4000);
		chk("block_wait.poll_wake", n == 1 && (pf[0].revents & POLLIN) &&
		    pf[1].revents == 0);
		flen = sizeof(from);
		memset(buf, 0, sizeof(buf));
		n = recvfrom(u1, buf, sizeof(buf), 0,
		    (struct sockaddr *)&from, &flen);
		chk("block_wait.poll_recv", n == 3 && memcmp(buf, "pwk", 3) == 0);
		waitpid(pid, &st, 0);
		chk("block_wait.poll_child", WIFEXITED(st) &&
		    WEXITSTATUS(st) == 0);
	}
	{
		struct pollfd pf[2];

		pf[0].fd = u1;
		pf[0].events = POLLIN;
		pf[0].revents = 0;
		pf[1].fd = u2;
		pf[1].events = POLLIN;
		pf[1].revents = 0;
		t0 = now_ticks();
		n = poll(pf, 2, 200);
		dt = now_ticks() - t0;
		chk("block_wait.poll_timeout", n == 0 && dt >= 10 &&
		    dt < 300);
	}
	close(u1);
	close(u2);
	(void)a2;
}

static void
test_tcp_select(void)
{
	struct sockaddr_in la, pa;
	int l, c, a, len, n, one = 1;
	fd_set set;
	struct timeval tv;
	char b[64];

	l = socket(AF_INET, SOCK_STREAM, 0);
	if (l < 0) { chk("tcp_select.listen_sock", 0); return; }
	setsockopt(l, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one));
	if (bind_any(l, &la) < 0 || listen(l, 8) < 0) {
		chk("tcp_select.listen", 0);
		close(l);
		return;
	}
	c = socket(AF_INET, SOCK_STREAM, 0);
	if (c < 0 || connect(c, (struct sockaddr *)&la, sizeof(la)) < 0) {
		chk("tcp_select.connect", 0);
		close(l);
		return;
	}
	len = sizeof(pa);
	a = accept(l, (struct sockaddr *)&pa, &len);
	if (a < 0) {
		chk("tcp_select.accept", 0);
		close(c);
		close(l);
		return;
	}
	chk("tcp_select.setup", 1);

	FD_ZERO(&set);
	FD_SET(c, &set);
	tv.tv_sec = 0;
	tv.tv_usec = 0;
	n = select(c + 1, NULL, &set, NULL, &tv);
	chk("tcp_select.write", n == 1 && FD_ISSET(c, &set));

	FD_ZERO(&set);
	FD_SET(a, &set);
	tv.tv_sec = 0;
	tv.tv_usec = 0;
	n = select(a + 1, &set, NULL, NULL, &tv);
	chk("tcp_select.read_idle", n == 0 && !FD_ISSET(a, &set));

	memset(b, 'Z', sizeof(b));
	if (send(c, b, sizeof(b), 0) != (int)sizeof(b))
		chk("tcp_select.send", 0);
	FD_ZERO(&set);
	FD_SET(a, &set);
	tv.tv_sec = 1;
	tv.tv_usec = 0;
	n = select(a + 1, &set, NULL, NULL, &tv);
	chk("tcp_select.read_ready", n == 1 && FD_ISSET(a, &set));
	memset(b, 0, sizeof(b));
	n = recv(a, b, sizeof(b), 0);
	chk("tcp_select.recv", n == (int)sizeof(b) && b[0] == 'Z' &&
	    b[63] == 'Z');
	close(a);
	close(c);
	close(l);
}

static void
test_nonblock_connect(void)
{
	struct sockaddr_in la, pa;
	int l, c, a, len, r, fl, one = 1, soerr = -1, olen = sizeof(soerr);
	fd_set wset;
	struct timeval tv;
	char b[8];

	l = socket(AF_INET, SOCK_STREAM, 0);
	if (l < 0) { chk("nb_connect.listen_sock", 0); return; }
	setsockopt(l, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one));
	if (bind_any(l, &la) < 0 || listen(l, 8) < 0) {
		chk("nb_connect.listen", 0);
		close(l);
		return;
	}
	c = socket(AF_INET, SOCK_STREAM, 0);
	if (c < 0) { chk("nb_connect.client_sock", 0); close(l); return; }
	fl = fcntl(c, F_GETFL, 0);
	r = (fl < 0) ? -1 : fcntl(c, F_SETFL, fl | O_NONBLOCK);
	chk("nb_connect.set_nonblock", r == 0);
	r = connect(c, (struct sockaddr *)&la, sizeof(la));
	if (r < 0 && errno == EINPROGRESS) {
		FD_ZERO(&wset);
		FD_SET(c, &wset);
		tv.tv_sec = 1;
		tv.tv_usec = 0;
		r = select(c + 1, NULL, &wset, NULL, &tv);
		chk("nb_connect.select_write", r == 1 && FD_ISSET(c, &wset));
		soerr = -1;
		olen = sizeof(soerr);
		r = getsockopt(c, SOL_SOCKET, SO_ERROR, &soerr, &olen);
		chk("nb_connect.so_error", r == 0 && soerr == 0 && olen == 4);
	} else if (r == 0) {
		chk("nb_connect.immediate", 1);
	} else {
		chk("nb_connect.connect", 0);
	}
	len = sizeof(pa);
	a = accept(l, (struct sockaddr *)&pa, &len);
	chk("nb_connect.accept", a >= 0);
	if (a >= 0) {
		memcpy(b, "nb123", 5);
		r = send(c, b, 5, 0);
		if (r == 5) {
			memset(b, 0, sizeof(b));
			r = recv(a, b, 5, 0);
		}
		chk("nb_connect.echo", r == 5 && memcmp(b, "nb123", 5) == 0);
		close(a);
	}
	close(c);
	close(l);
}

static void
test_refused(void)
{
	struct sockaddr_in sa;
	int s, c, len = sizeof(sa), r;

	s = socket(AF_INET, SOCK_STREAM, 0);
	if (s < 0) { chk("refused.setup", 0); return; }
	make_addr(&sa, 0);
	if (bind(s, (struct sockaddr *)&sa, sizeof(sa)) < 0 ||
	    getsockname(s, (struct sockaddr *)&sa, &len) < 0) {
		chk("refused.bind", 0);
		close(s);
		return;
	}
	close(s);
	c = socket(AF_INET, SOCK_STREAM, 0);
	if (c < 0) { chk("refused.sock", 0); return; }
	errno = 0;
	r = connect(c, (struct sockaddr *)&sa, sizeof(sa));
	chk("refused.econnrefused", r < 0 && errno == ECONNREFUSED);
	close(c);
}

static void
test_timewait_reuse(void)
{
	struct sockaddr_in la, pa;
	int l, c, a, len, one = 1, l2, c2, a2;
	char b[8];

	l = socket(AF_INET, SOCK_STREAM, 0);
	if (l < 0) { chk("tw.listen_sock", 0); return; }
	setsockopt(l, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one));
	if (bind_any(l, &la) < 0 || listen(l, 8) < 0) {
		chk("tw.listen", 0);
		close(l);
		return;
	}
	c = socket(AF_INET, SOCK_STREAM, 0);
	if (c < 0 || connect(c, (struct sockaddr *)&la, sizeof(la)) < 0) {
		chk("tw.connect", 0);
		close(l);
		return;
	}
	len = sizeof(pa);
	a = accept(l, (struct sockaddr *)&pa, &len);
	if (a < 0) { chk("tw.accept", 0); close(c); close(l); return; }
	memcpy(b, "tw00", 4);
	if (send(c, b, 4, 0) != 4 || recv(a, b, 4, 0) != 4) {
		chk("tw.echo", 0);
	}
	close(a);
	close(c);
	close(l);

	l2 = socket(AF_INET, SOCK_STREAM, 0);
	if (l2 < 0) { chk("tw.reuse_sock", 0); return; }
	setsockopt(l2, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one));
	if (bind(l2, (struct sockaddr *)&la, sizeof(la)) < 0 ||
	    listen(l2, 8) < 0) {
		chk("tw.reuse_bind_listen", 0);
		close(l2);
		return;
	}
	chk("tw.reuse_bind_listen", 1);
	c2 = socket(AF_INET, SOCK_STREAM, 0);
	if (c2 < 0 || connect(c2, (struct sockaddr *)&la, sizeof(la)) < 0) {
		chk("tw.reuse_connect", 0);
		close(l2);
		return;
	}
	len = sizeof(pa);
	a2 = accept(l2, (struct sockaddr *)&pa, &len);
	chk("tw.reuse_accept", a2 >= 0);
	if (a2 >= 0) {
		memcpy(b, "tw11", 4);
		if (send(c2, b, 4, 0) != 4 || recv(a2, b, 4, 0) != 4 ||
		    memcmp(b, "tw11", 4) != 0)
			chk("tw.reuse_echo", 0);
		else
			chk("tw.reuse_echo", 1);
		close(a2);
	}
	close(c2);
	close(l2);
}

static void
test_fd_limit(void)
{
	int fds[80], n = 0, i, s, err = 0;

	for (i = 0; i < 80; i++) {
		s = socket(AF_INET, SOCK_DGRAM, 0);
		if (s < 0) {
			err = errno;
			break;
		}
		fds[n++] = s;
	}
	chk("fdlimit.hit", n > 0 && n < 80 && (err == EMFILE || err == ENFILE));
	for (i = 0; i < n; i++)
		close(fds[i]);
	s = socket(AF_INET, SOCK_DGRAM, 0);
	chk("fdlimit.recover", s >= 0);
	if (s >= 0)
		close(s);
}

int
main(void)
{
	printf("NETTEST2 start\n");
	fflush(stdout);
	test_select_multi();
	test_block_wait();
	test_tcp_select();
	test_nonblock_connect();
	test_refused();
	test_timewait_reuse();
	test_fd_limit();
	if (failures == 0)
		printf("NETTEST2 PASS\n");
	else
		printf("NETTEST2 FAILED count=%d\n", failures);
	fflush(stdout);
	return (failures ? 1 : 0);
}
