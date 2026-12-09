/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */


/* 作用：控制台设备描述符，登记控制台探测/初始化函数与字符读写接口 */
struct consdev {
	/* cn_probe：函数指针：控制台：探测回调（体系结构相关代码回调） */
	int	(*cn_probe)();	/* probe hardware and fill in consdev info */
	/* cn_init：函数指针：控制台：初始化（体系结构相关代码回调） */
	int	(*cn_init)();	/* turn on as console */
	/* cn_getc：函数指针：控制台：读字符（体系结构相关代码回调） */
	int	(*cn_getc)();	/* kernel getchar interface */
	/* cn_putc：函数指针：控制台：写字符（体系结构相关代码回调） */
	int	(*cn_putc)();	/* kernel putchar interface */
	/* tty/cn_tp：控制终端；控制台：终端指针 */
	struct	tty *cn_tp;	/* tty structure for console device */
	/* dev_t/cn_dev：设备号：t；控制台：设备号 */
	dev_t	cn_dev;		/* major/minor of device */
	/* cn_pri：控制台：优先级 */
	short	cn_pri;		/* pecking order; the higher the better */
};

/* values for cn_pri - reflect our policy for console selection */
#define	CN_DEAD		0	/* device doesn't exist */
#define CN_NORMAL	1	/* device exists but is nothing special */
#define CN_INTERNAL	2	/* "internal" bit-mapped display */
#define CN_REMOTE	3	/* serial interface with remote bit set */

/* XXX */
#define	CONSMAJOR	0

#ifdef KERNEL
extern	struct consdev constab[];
extern	struct consdev *cn_tab;
extern	struct tty *cn_tty;
#endif
