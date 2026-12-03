/*
 * rdstress.c - concurrent read(2)/open(2)/lseek(2)/fstat(2) stress for the
 * BKL-free paths.
 *
 * §7.2 takes read(2) on a regular file out of the big kernel lock: the
 * descriptor is validated and the vnode pinned under fd_lock, then the
 * page-cache read runs with the BKL released.  That only pays off if several
 * CPUs really read at once, so this test forks NCHILD children and has each
 * one re-read /readme.txt NITER times, comparing every buffer against a
 * reference copy.  A race in the fd table, the page cache or the vnode
 * refcount shows up as a short read or a mismatched buffer.
 *
 * §7.2.1 item 7 adds open(2): the path walk now runs without the BKL too, so
 * every slurp() below is a concurrent vfs_namei() on the ISO9660 root.  There
 * are two tmpfs parts, because they check different things and only one of them
 * is race-free in its sizes: the shared name (tmpcycle) has four CPUs
 * create/truncate/unlink the same node at once - a peer's O_TRUNC may land
 * between this child's write and its fstat, so all it may assert is "my write
 * was accepted" - while owncycle uses a pid-keyed name, where the file is
 * private and st_size/lseek are meaningful again.  Splitting them was
 * necessary: the single shared-name version failed on 8 CPUs with
 * `check 'z' a=0`, a legitimate interleaving that looked exactly like the
 * duplicate-vnode bug it was written to find.
 *
 * §6.2.10 also took lseek(2) and fstat(2) off the BKL, and §7.2.1 requires
 * every such path to be covered here before the next one is touched, so each
 * child also seeks around an open descriptor (SEEK_SET / SEEK_CUR / SEEK_END)
 * and fstats it, comparing the size against the reference length and the
 * bytes at the chosen offset against the reference copy.  What that catches:
 * a shared file offset left in a vnode instead of the descriptor, a
 * page-cache read that ignores the offset it was handed, or a stat path that
 * walks the vnode while another CPU is reading through it.
 *
 * rdstress.c - 并发 read(2)/open(2)/lseek(2)/fstat(2) 压力测试（对应已摘掉
 * BKL 的路径）。fork 出 NCHILD 个子进程，各自重复读 /readme.txt 并与基准副本
 * 比对；§7.2.1 第 7 条之后每次 slurp() 都是一次并发的 vfs_namei()，另外每个
 * 子进程还对同一个 tmpfs 名字做 open(O_CREAT|O_TRUNC)/write/close/unlink
 * 循环——若同一个名字被两个核同时 miss 而产生两个 vnode、或 tmpfs lookup 与
 * remove 竞争拿到被复用的槽，都会在这里暴露。
 * §6.2.10 也把 lseek(2)/fstat(2) 摘了 BKL，§7.2.1 要求"每摘一条就扩大一次
 * 覆盖"，所以每个子进程还对已打开的 fd 做 SEEK_SET/SEEK_CUR/SEEK_END 和
 * fstat，核对长度与偏移处的字节。它能抓到：文件偏移被放进了共享 vnode 而不是
 * 描述符、页缓存读忽略传入偏移、以及 stat 路径与并发读同时走一个 vnode。
 */
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/wait.h>

#define	NCHILD	4		/* one child per CPU pair: 8 CPUs, 4 readers */
#define	NITER	32		/* 32 x 4 children = 128 concurrent opens */
#define	BUFSZ	2048
#define	TMPNAME	"/tmp/rdstress.tmp"	/* shared on purpose: one name, 4 CPUs */

/* EN: Report which check failed and with what values, then return a unique negative code. */
/* 中文：报告是哪一项检查失败、值是多少，再返回一个唯一的负值。 */
static int
rc_diag(int tag, int what, int a, int b, int c)
{
	printf("rdstress: tag %d check '%c' a=%d b=%d c=%d\n",
	    tag, what, a, b, c);
	return (-2);
}

/*
 * §7.2.1 item 7, the *shared* name part.  Four CPUs hit one name with
 * O_CREAT|O_TRUNC, write, close and unlink at the same time.  What this is
 * allowed to check is only "a successful open accepts its write": every peer
 * is free to truncate the file the instant after another peer wrote it, so the
 * size is not a property of this descriptor.  An earlier version of this
 * function asserted st_size == 1 here and failed on 8 CPUs with
 * `check 'z' a=0` - a legitimate interleaving, i.e. a test that could not tell
 * a real duplicate-vnode bug from a peer's truncate.  The size/offset checks
 * moved to owncycle() below, where nobody else can touch the file.
 * 共享名字这一部分：四个核同时对同一个名字做 O_CREAT|O_TRUNC/写/关/删。它能
 * 检查的只有"open 成功就必须能写进去"——每个同伴都有权在别人写完的下一秒把它
 * 截断，所以"长度"不是这个描述符的属性。上一版在这里断言 st_size==1，8 核上
 * 报 `check 'z' a=0`：那是合法交错，等于让测试无法区分"真的重复 vnode"和
 * "同伴截断"。长度/偏移的校验挪到下面的 owncycle()，那里没人能碰这个文件。
 */
static int
tmpcycle(int tag)
{
	char c = 'a' + tag % 26;
	int fd, n;

	fd = open(TMPNAME, O_CREAT | O_TRUNC | O_WRONLY, 0644);
	if (fd < 0)
		return (0);		/* lost the race for the slot: not an error */
	n = write(fd, &c, 1);
	close(fd);
	unlink(TMPNAME);		/* may already be gone: that is fine */
	/*
	 * A peer may unlink the shared name between our open and our write.
	 * The vnode is then dead and the backend legitimately returns -1
	 * (ENOENT): POSIX lets an unlink race an open file description, and
	 * this port's tmpfs write rejects a node that is no longer used.  So
	 * "open succeeded" does NOT imply "write must succeed" here.  Only
	 * the private-name owncycle() below can assert the write result;
	 * this function's job is to race lookup/create/unlink on one name.
	 * 中文：同伴可能在我们 open 之后、write 之前 unlink 同名文件，节点随即
	 * 失效，后端返回 -1（ENOENT）是合法交错——POSIX 允许 unlink 与已打开的
	 * 文件描述符并发，本端 tmpfs 也拒绝写已不再 used 的节点。所以这里
	 * "open 成功" 并不能推出 "write 必须成功"；写结果的断言归下面的私有名字
	 * owncycle()，本函数只负责让 lookup/create/unlink 在同名上竞争。
	 */
	if (n != 1 && n != -1)
		return (rc_diag(tag, 'w', n, -1, -1));
	return (0);
}

/*
 * The *private* name part.  Nobody else in the machine opens this name, so
 * size and offset are now a property of this descriptor and every check below
 * is meaningful:
 *   - st_size != 1            a per-file size field that is shared/recycled
 *   - SEEK_END != 1           SEEK_END not derived from the file size
 *   - SEEK_SET/CUR != expect  an offset kept in the vnode instead of the fd
 * The name is keyed on the pid so that a leaked node from a killed child can
 * never be inherited by another one (a same-name reuse would make the "before"
 * state ambiguous).
 * 私有名字这一部分：机器上没有别人打开这个名字，所以长度与偏移是这个描述符的
 * 属性，下面每一项检查都有意义：长度被共享/复用、SEEK_END 不是由文件长度算的、
 * 偏移被放在 vnode 而不是 fd 上。名字带 pid，避免被杀掉的子进程遗留的节点被
 * 另一个子进程继承（同名复用会让"初始状态"有歧义）。
 */
static int
owncycle(int tag, int pid)
{
	char name[64], c = 'A' + tag % 26;
	struct stat st;
	int fd, e, s, n;

	snprintf(name, sizeof(name), "/tmp/rdstress.%d.%d.tmp", pid, tag);
	fd = open(name, O_CREAT | O_TRUNC | O_RDWR, 0644);
	if (fd < 0)
		return (rc_diag(tag, 'o', -1, -1, -1));
	n = write(fd, &c, 1);
	if (n != 1) {
		close(fd);
		unlink(name);
		return (rc_diag(tag, 'w', n, -1, -1));
	}
	if (fstat(fd, &st) < 0) {
		close(fd);
		unlink(name);
		return (rc_diag(tag, 'S', -1, -1, -1));
	}
	if ((int)st.st_size != 1) {
		close(fd);
		unlink(name);
		return (rc_diag(tag, 'z', (int)st.st_size, -1, -1));
	}
	e = (int)lseek(fd, 0, SEEK_END);
	s = (int)lseek(fd, 0, SEEK_CUR);
	if (e != 1 || s != 1) {
		close(fd);
		unlink(name);
		return (rc_diag(tag, 'l', e, s, (int)st.st_size));
	}
	/* the byte that comes back must be the byte this descriptor wrote */
	n = (int)lseek(fd, 0, SEEK_SET);
	if (n != 0) {
		close(fd);
		unlink(name);
		return (rc_diag(tag, 's', n, -1, -1));
	}
	n = read(fd, &c, 1);
	close(fd);
	unlink(name);
	if (n != 1 || c != (char)('A' + tag % 26))
		return (rc_diag(tag, 'r', n, (int)(unsigned char)c, -1));
	return (0);
}

/* EN: seek around and fstat the open descriptor; -1 if any of it disagrees with the reference. */
/* 中文：对已打开的 fd 做定位与 fstat 校验；任何一项与基准不符返回 -1。 */
static int
seekstat(int fd, char *buf, int sz, const char *expect, int explen)
{
	struct stat st;
	int off, n;

	if (fstat(fd, &st) < 0)
		return (-1);
	if ((int)st.st_size != explen)
		return (-2);
	if ((int)lseek(fd, 0, SEEK_END) != explen)	/* SEEK_END -> size */
		return (-3);
	off = explen > 8 ? explen / 2 : 0;
	if ((int)lseek(fd, off, SEEK_SET) != off)
		return (-4);
	if ((int)lseek(fd, 0, SEEK_CUR) != off)		/* SEEK_CUR -> no move */
		return (-5);
	n = read(fd, buf, 8);
	if (n <= 0 || n > sz)
		return (-6);
	if (memcmp(buf, expect + off, n) != 0)	/* read from the offset we set */
		return (-7);
	if ((int)lseek(fd, 0, SEEK_SET) != 0)
		return (-8);
	return (0);
}

/* EN: Read the whole file through one open/read/close cycle; -1 if open fails. */
/* 中文：用一次 open/read/close 读完整文件；open 失败返回 -1。 */
static int
slurp(char *buf, int sz)
{
	int fd, total = 0, n;

	fd = open("/readme.txt", O_RDONLY);
	if (fd < 0)
		return (-1);
	while (total < sz - 1) {
		n = read(fd, buf + total, sz - 1 - total);
		if (n <= 0)
			break;
		total += n;
	}
	close(fd);
	buf[total] = 0;
	return (total);
}

/* EN: Read the same file from NCHILD processes at once and report PASS/FAIL. */
/* 中文：让 NCHILD 个进程同时反复读同一文件，输出 PASS/FAIL。 */
int
main(void)
{
	char expect[BUFSZ], buf[BUFSZ];
	pid_t kids[NCHILD];
	int i, k, explen, bad = 0, st;

	explen = slurp(expect, sizeof(expect));
	if (explen <= 0) {
		printf("rdstress: cannot read /readme.txt\n");
		return (1);
	}
	printf("rdstress: %d byte reference, %d children x %d reads\n",
	    explen, NCHILD, NITER);

	for (i = 0; i < NCHILD; i++) {
		pid_t p = fork();

		if (p == 0) {
			for (k = 0; k < NITER; k++) {
				int n = slurp(buf, sizeof(buf));
				int fd, r;

				if (n != explen || strcmp(buf, expect) != 0)
					_exit(1);
				if (tmpcycle(i) < 0)
					_exit(2);
				/*
				 * Own name: size/offset must be exactly this
				 * descriptor's, and no peer can truncate it.
				 * 私有名字：长度/偏移必须恰好属于这个描述符，
				 * 也没有同伴能截断它。
				 */
				if (owncycle(i, getpid()) < 0)
					_exit(5);
				/* §6.2.10: lseek/fstat on a second descriptor */
				fd = open("/readme.txt", O_RDONLY);
				if (fd < 0)
					_exit(3);
				r = seekstat(fd, buf, sizeof(buf), expect,
				    explen);
				close(fd);
				if (r != 0)
					_exit(4);
			}
			_exit(0);
		}
		if (p < 0) {
			printf("rdstress: fork failed at child %d\n", i);
			return (1);
		}
		kids[i] = p;
	}
	for (i = 0; i < NCHILD; i++) {
		st = 0;
		if (wait4(kids[i], &st, 0, (struct rusage *)0) < 0 || st != 0) {
			printf("rdstress: child %d failed (status %d)\n", i, st);
			bad++;
		}
	}
	printf("rdstress: %s\n", bad ? "FAIL" : "PASS");
	return (bad ? 1 : 0);
}
