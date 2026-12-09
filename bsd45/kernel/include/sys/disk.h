/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * Disk device structures.
 *
 * Note that this is only a preliminary outline.  The final disk structures
 * may be somewhat different.
 */
struct buf;

/* 作用：磁盘设备描述 */
struct dkdevice {
	/* device/dk_dev：系统接口定义字段 device（类型 struct）；磁盘：设备号 */
	struct	device dk_dev;		/* base device */
	/* dkdevice/dk_next：系统接口定义字段 dkdevice（类型 struct）；磁盘：指向下一个节点 */
	struct	dkdevice *dk_next;	/* list of disks; not yet used */
	/* dk_bps：磁盘：bps */
	int	dk_bps;			/* xfer rate: bytes per second */
	/* dk_bopenmask：磁盘：bopenmask */
	int	dk_bopenmask;		/* block devices open */
	/* dk_copenmask：磁盘：copenmask */
	int	dk_copenmask;		/* character devices open */
	/* dk_openmask：磁盘：openmask */
	int	dk_openmask;		/* composite (bopen|copen) */
	/* dk_state：磁盘：状态 */
	int	dk_state;		/* label state   ### */
	/* dk_blkshift：磁盘：blkshift */
	int	dk_blkshift;		/* shift to convert DEV_BSIZE to blks */
	/* dk_byteshift：磁盘：byteshift */
	int	dk_byteshift;		/* shift to convert bytes to blks */
	/* dkdriver/dk_driver：系统接口定义字段 dkdriver（类型 struct）；磁盘：driver */
	struct	dkdriver *dk_driver;	/* pointer to driver */
	/* daddr_t/dk_labelsector：系统接口定义字段 daddr_t（类型 daddr_t）；磁盘：labelsector */
	daddr_t	dk_labelsector;		/* sector containing label */
	/* disklabel/dk_label：系统接口定义字段 disklabel（类型 struct）；磁盘：label */
	struct	disklabel dk_label;	/* label */
};

/* 作用：磁盘驱动描述 */
struct dkdriver {
	/* d_strategy：函数指针：d_strategy（系统接口定义回调） */
	void	(*d_strategy) __P((struct buf *));
#ifdef notyet
	int	(*d_open) __P((dev_t dev, int ifmt, int, struct process *));
	/* d_close：函数指针：d：关闭（系统接口定义回调） */
	int	(*d_close) __P((dev_t dev, int, int ifmt, struct process *));
	/* d_ioctl：函数指针：d：控制命令（系统接口定义回调） */
	int	(*d_ioctl) __P((dev_t dev, u_long cmd, caddr_t data, int fflag,
				struct process *));
	/* d_dump：函数指针：d：转储（系统接口定义回调） */
	int	(*d_dump) __P((dev_t));
	/* d_start：函数指针：d：起始位置（系统接口定义回调） */
	void	(*d_start) __P((struct buf *, daddr_t));
	/* d_mklabel：函数指针：d_mklabel（系统接口定义回调） */
	int	(*d_mklabel) __P((struct dkdevice *));
#endif
};

/* states */
#define	DK_CLOSED	0		/* drive is closed */
#define	DK_WANTOPEN	1		/* drive being opened */
#define	DK_WANTOPENRAW	2		/* drive being opened */
#define	DK_RDLABEL	3		/* label being read */
#define	DK_OPEN		4		/* label read, drive open */
#define	DK_OPENRAW	5		/* open without label */

#ifdef DISKSORT_STATS
/*
 * Stats from disksort().
 */
/* 作用：disksort_stats 的运行统计计数器集合 */
struct disksort_stats {
	/* ds_newhead：数据段寄存器：newhead */
	long	ds_newhead;		/* # new queue heads created */
	/* ds_newtail：数据段寄存器：newtail */
	long	ds_newtail;		/* # new queue tails created */
	/* ds_midfirst：数据段寄存器：midfirst */
	long	ds_midfirst;		/* # insertions into sort list */
	/* ds_endfirst：数据段寄存器：endfirst */
	long	ds_endfirst;		/* # insertions at end of sort list */
	/* ds_newsecond：数据段寄存器：newsecond */
	long	ds_newsecond;		/* # inversions (2nd lists) created */
	/* ds_midsecond：数据段寄存器：midsecond */
	long	ds_midsecond;		/* # insertions into 2nd list */
	/* ds_endsecond：数据段寄存器：endsecond */
	long	ds_endsecond;		/* # insertions at end of 2nd list */
};
#endif

#ifdef KERNEL
void	disksort __P((struct buf *, struct buf *));
char	*readdisklabel __P((struct dkdevice *, int));
int	setdisklabel __P((struct dkdevice *, struct disklabel *));
int	writedisklabel __P((struct dkdevice *, int));
int	diskerr __P((struct dkdevice *, struct buf *, char *, int, int));
#endif
