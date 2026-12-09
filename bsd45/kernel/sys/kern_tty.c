/*
 * kern_tty.c - split out of kernel/sys/usermode.c (S534).
 * 由 usermode.c 按 4.5BSD 模块拆分，逻辑与拆分前逐行等价。
 */
#include <sys/um_private.h>


/* ---------------------------------------------------------------- signals */

int	console_fg_pgrp = 1;


/*
 * Canonical console input for fd 0: echo, erase (BS/DEL), kill (^U),
 * word-erase (^W) and EOF (^D on an empty line).
 */
/* 中文：控制台 fd 0 的规范输入：回显并处理退格、^U 清行、^W 清词、^D EOF，以及 ^C/^Z/^\ 向前台进程组发信号 */
/* EN: Canonical console input for fd 0: echo with backspace, ^U kill-line, ^W kill-word, ^D
 * EOF and ^C/^Z/^\ signals to the foreground pgrp
 */
int
console_read(char *buf, unsigned len)
{
	unsigned i = 0;
	int c;

	while (i < len - 1) {
		/*
		 * §7.2.1 item 6: poll for a character with the BKL released.
		 *
		 * This loop can spin for as long as the user takes to type,
		 * and it used to spin holding the BKL -- on SMP a shell
		 * waiting at a prompt starved every other CPU for the whole
		 * idle period.  The keyboard ring needs no new lock to make
		 * this safe: pccngetc() already runs under spltty(), which
		 * masks the keyboard IRQ for the duration of the sgetc(), so
		 * the ring's head/tail can never be observed half updated.
		 * Everything that does need the BKL -- the line-discipline
		 * buffer, the echo and the ^C/^Z/^\ signal delivery to the
		 * foreground pgrp -- happens after smp_bkl_enter() below.
		 * 中文：§7.2.1 第 6 条：等按键时放掉 BKL。这个循环可能停到用户敲键
		 * 为止，原来一直持着 BKL，SMP 下一个停在提示符的空闲 shell 会把其它
		 * 核全饿死。键盘环形缓冲不需要新锁：pccngetc() 本来就在 spltty() 里
		 * 做 sgetc()，取字符期间键盘 IRQ 被屏蔽，head/tail 不会被看到半更新。
		 * 真正需要 BKL 的部分（行规程缓冲、回显、向台前进程组发 ^C/^Z/^\）
		 * 都在 smp_bkl_enter() 之后。
		 */
		smp_bkl_drop();
		/*
		 * S438: stamp *after* the drop.  smp_bkl_drop() ends in
		 * smp_bkl_exit(), which clears this CPU's breadcrumb on the way
		 * out of the kernel body - stamping before it would erase the
		 * very fact we want to see ("this CPU is not stuck, it is
		 * polling the keyboard"), and the idle dump showed `where 0`
		 * for a CPU that was plainly spinning in here.
		 * 中文：必须在放锁*之后*写面包屑。smp_bkl_drop() 最终走
		 * smp_bkl_exit()，而后者会在离开内核体时清掉本核的面包屑——放在
		 * 前面写等于立刻自我擦除，空闲转储于是对一个明明在这里自旋等键的核
		 * 显示 `where 0`。
		 */
		SCHED_WHERE(5);		/* waiting for a key, BKL released */
		do {
			c = cngetc();
		} while (c == 0);
		smp_bkl_enter();
		SCHED_WHERE(2);
		if (c == '\r' || c == '\n') {
			cnputc('\n');
			buf[i++] = '\n';
			break;
		}
		if (c == '\b' || c == 0x7f) {
			if (i > 0) {
				i--;
				cnputc('\b');
				cnputc(' ');
				cnputc('\b');
			}
			continue;
		}
		if (c == 0x15) {		/* ^U: kill line */
			while (i > 0) {
				i--;
				cnputc('\b');
				cnputc(' ');
				cnputc('\b');
			}
			continue;
		}
		if (c == 0x17) {		/* ^W: kill word */
			while (i > 0 && (buf[i - 1] == ' ' || buf[i - 1] == '\t')) {
				i--;
				cnputc('\b');
				cnputc(' ');
				cnputc('\b');
			}
			while (i > 0 && buf[i - 1] != ' ' && buf[i - 1] != '\t') {
				i--;
				cnputc('\b');
				cnputc(' ');
				cnputc('\b');
			}
			continue;
		}
		if (c == 0x04)			/* ^D: EOF on an empty line */
			break;
		if (c == 0x03) {		/* ^C: SIGINT to the foreground pgrp */
			cnputc('^');
			cnputc('C');
			cnputc('\n');
			sig_send_pgrp(console_fg_pgrp, SIGINT);
			return (-EINTR);
		}
		if (c == 0x1a) {		/* ^Z: SIGTSTP */
			cnputc('^');
			cnputc('Z');
			cnputc('\n');
			sig_send_pgrp(console_fg_pgrp, SIGTSTP);
			return (-EINTR);
		}
		if (c == 0x1c) {		/* ^\: SIGQUIT */
			cnputc('^');
			cnputc('\\');
			cnputc('\n');
			sig_send_pgrp(console_fg_pgrp, SIGQUIT);
			return (-EINTR);
		}
		if (c < 0x20 && c != '\t')
			continue;
		cnputc(c);
		buf[i++] = c;
	}
	return ((int)i);
}


/*
 * Termios for the console.  There is no real UART line discipline: the
 * console is always in canonical mode with echo, which is exactly what
 * isatty(3)/sh want to see.
 */
/* 中文：控制台 termios 处理：get 时填充规范模式+回显的 termios 结构，set 时接受但忽略（标志固定） */
/* EN: Console termios handling: on get fill a canonical+echo termios struct; on set accept but
 * ignore since flags are fixed
 */
int
console_termios(unsigned arg, int get)
{
	struct termios *t = (struct termios *)arg;

	if (!user_ok(arg, sizeof(*t)))
		return (-EFAULT);
	if (get) {
		bzero(t, sizeof(*t));
		t->c_iflag = ICRNL | IXON;
		t->c_oflag = OPOST | ONLCR;
		t->c_cflag = CS8 | CREAD | CLOCAL | B9600;
		t->c_lflag = ICANON | ECHO | ECHOE | ISIG | IEXTEN;
		t->c_cc[VINTR] = 3;
		t->c_cc[VEOF] = 4;
		t->c_cc[VERASE] = 0x7f;
		t->c_cc[VKILL] = 0x15;
		t->c_cc[VSTART] = 0x11;
		t->c_cc[VSTOP] = 0x13;
		t->c_cc[VSUSP] = 0x1a;
		t->c_cc[VMIN] = 1;
		t->c_cc[VTIME] = 0;
	}
	/* TIOCSETA*: accept and ignore, the console flags are fixed */
	return (0);
}
