/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * Definitions of device driver entry switches
 */

struct buf;
struct process;
struct tty;
struct uio;
struct vnode;

/*
 * Types for d_type.
 */
#define	D_TAPE	1
#define	D_DISK	2
#define	D_TTY	3

/*
 * Block device switch table
 */
/* 作用：块设备开关表 */
struct bdevsw {
	/* d_open：函数指针：d：打开（系统接口定义回调） */
	int	(*d_open)	__P((dev_t dev, int oflags, int devtype,
				     struct process *p));
	/* d_close：函数指针：d：关闭（系统接口定义回调） */
	int	(*d_close)	__P((dev_t dev, int fflag, int devtype,
				     struct process *p));
	/* d_strategy：函数指针：d_strategy（系统接口定义回调） */
	void	(*d_strategy)	__P((struct buf *bp));
	/* d_ioctl：函数指针：d：控制命令（系统接口定义回调） */
	int	(*d_ioctl)	__P((dev_t dev, u_long cmd, caddr_t data,
				     int fflag, struct process *p));
	/* d_dump：函数指针：d：转储（系统接口定义回调） */
	int	(*d_dump)	();	/* parameters vary by architecture */
	/* d_psize：函数指针：d_psize（系统接口定义回调） */
	int	(*d_psize)	__P((dev_t dev));
	/* d_type：d：类型 */
	int	d_type;
};

#ifdef KERNEL
extern struct bdevsw bdevsw[];
#endif

/*
 * Character device switch table
 */
/* 作用：字符设备开关表 */
struct cdevsw {
	/* d_open：函数指针：d：打开（系统接口定义回调） */
	int	(*d_open)	__P((dev_t dev, int oflags, int devtype,
				     struct process *p));
	/* d_close：函数指针：d：关闭（系统接口定义回调） */
	int	(*d_close)	__P((dev_t dev, int fflag, int devtype,
				     struct process *));
	/* d_read：函数指针：d：读（系统接口定义回调） */
	int	(*d_read)	__P((dev_t dev, struct uio *uio, int ioflag));
	/* d_write：函数指针：d：写（系统接口定义回调） */
	int	(*d_write)	__P((dev_t dev, struct uio *uio, int ioflag));
	/* d_ioctl：函数指针：d：控制命令（系统接口定义回调） */
	int	(*d_ioctl)	__P((dev_t dev, u_long cmd, caddr_t data,
				     int fflag, struct process *p));
	/* d_stop：函数指针：d：停止（系统接口定义回调） */
	int	(*d_stop)	__P((struct tty *tp, int rw));
	/* d_reset：函数指针：d：复位（系统接口定义回调） */
	int	(*d_reset)	__P((int uban));	/* XXX */
	/* tty/d_ttys：控制终端；系统接口定义字段 d_ttys（类型 struct） */
	struct	tty *d_ttys;
	/* d_select：函数指针：d_select（系统接口定义回调） */
	int	(*d_select)	__P((dev_t dev, int which, struct process *p));
	/* d_mmap：函数指针：d：内存映射（系统接口定义回调） */
	int	(*d_mmap)	__P(());
	/* d_strategy：函数指针：d_strategy（系统接口定义回调） */
	void	(*d_strategy)	__P((struct buf *bp));
	/* d_type：d：类型 */
	int	d_type;
};

#ifdef KERNEL
extern struct cdevsw cdevsw[];

/* symbolic sleep message strings */
extern char devopn[], devio[], devwait[], devin[], devout[];
extern char devioc[], devcls[];
#endif

/*
 * Line discipline switch table
 */
/* 作用：系统接口定义中使用的 linesw 结构，字段含义见各成员注释 */
struct linesw {
	/* l_open：函数指针：l：打开（系统接口定义回调） */
	int	(*l_open)	__P((dev_t dev, struct tty *tp));
	/* l_close：函数指针：l：关闭（系统接口定义回调） */
	int	(*l_close)	__P((struct tty *tp, int flag));
	/* l_read：函数指针：l：读（系统接口定义回调） */
	int	(*l_read)	__P((struct tty *tp, struct uio *uio,
				     int flag));
	/* l_write：函数指针：l：写（系统接口定义回调） */
	int	(*l_write)	__P((struct tty *tp, struct uio *uio,
				     int flag));
	/* l_ioctl：函数指针：l：控制命令（系统接口定义回调） */
	int	(*l_ioctl)	__P((struct tty *tp, u_long cmd, caddr_t data,
				     int flag, struct process *p));
	/* l_rint：函数指针：l_rint（系统接口定义回调） */
	int	(*l_rint)	__P((int c, struct tty *tp));
	/* l_start：函数指针：l：起始位置（系统接口定义回调） */
	int	(*l_start)	__P((struct tty *tp));
	/* l_modem：函数指针：l_modem（系统接口定义回调） */
	int	(*l_modem)	__P((struct tty *tp, int flag));
};

#ifdef KERNEL
extern struct linesw linesw[];
#endif

/*
 * Swap device table
 */
/* 作用：系统接口定义中使用的 swdevt 结构，字段含义见各成员注释 */
struct swdevt {
	/* dev_t/sw_dev：设备号：t；状态字：设备号 */
	dev_t	sw_dev;
	/* sw_flags：状态字：标志位集合 */
	int	sw_flags;
	/* sw_nblks：状态字：nblks */
	int	sw_nblks;
	/* vnode/sw_vp：系统接口定义字段 vnode（类型 struct）；状态字：vnode 指针 */
	struct	vnode *sw_vp;
};
#define	SW_FREED	0x01
#define	SW_SEQUENTIAL	0x02
#define	sw_freed	sw_flags	/* XXX compat */

#ifdef KERNEL
extern struct swdevt swdevt[];
#endif
