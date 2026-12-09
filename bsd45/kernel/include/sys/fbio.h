/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * Frame buffer ioctls (from Sprite, trimmed to essentials for X11).
 */

/*
 * Frame buffer type codes.
 */
#define	FBTYPE_SUN1BW		0	/* multibus mono */
#define	FBTYPE_SUN1COLOR	1	/* multibus color */
#define	FBTYPE_SUN2BW		2	/* memory mono */
#define	FBTYPE_SUN2COLOR	3	/* color w/rasterop chips */
#define	FBTYPE_SUN2GP		4	/* GP1/GP2 */
#define	FBTYPE_SUN5COLOR	5	/* RoadRunner accelerator */
#define	FBTYPE_SUN3COLOR	6	/* memory color */
#define	FBTYPE_MEMCOLOR		7	/* memory 24-bit */
#define	FBTYPE_SUN4COLOR	8	/* memory color w/overlay */

#define	FBTYPE_NOTSUN1		9	/* reserved for customer */
#define	FBTYPE_NOTSUN2		10	/* reserved for customer */
#define	FBTYPE_NOTSUN3		11	/* reserved for customer */

#define	FBTYPE_SUNFAST_COLOR	12	/* accelerated 8bit */
#define	FBTYPE_SUNROP_COLOR	13	/* MEMCOLOR with rop h/w */
#define	FBTYPE_SUNFB_VIDEO	14	/* Simple video mixing */
#define	FBTYPE_RESERVED5	15	/* reserved, do not use */
#define	FBTYPE_RESERVED4	16	/* reserved, do not use */
#define	FBTYPE_RESERVED3	17	/* reserved, do not use */
#define	FBTYPE_RESERVED2	18	/* reserved, do not use */
#define	FBTYPE_RESERVED1	19	/* reserved, do not use */

#define	FBTYPE_LASTPLUSONE	20	/* max number of fbs (change as add) */

/*
 * Frame buffer descriptor as returned by FBIOGTYPE.
 */
/* 作用：系统接口定义中使用的 fbtype 结构，字段含义见各成员注释 */
struct fbtype {
	/* fb_type：fb：类型 */
	int	fb_type;	/* as defined above */
	/* fb_height：fb：高度 */
	int	fb_height;	/* in pixels */
	/* fb_width：fb：宽度 */
	int	fb_width;	/* in pixels */
	/* fb_depth：系统接口定义字段 fb_depth（类型 int） */
	int	fb_depth;	/* bits per pixel */
	/* fb_cmsize：系统接口定义字段 fb_cmsize（类型 int） */
	int	fb_cmsize;	/* size of color map (entries) */
	/* fb_size：fb：对象/缓冲区大小 */
	int	fb_size;	/* total size in bytes */
};
#define	FBIOGTYPE	_IOR('F', 0, struct fbtype)

#ifdef notdef
/*
 * General purpose structure for passing info in and out of frame buffers
 * (used for gp1) -- unsupported.
 */
/* 作用：系统接口定义中使用的 fbinfo 结构，字段含义见各成员注释 */
struct fbinfo {
	/* fb_physaddr：系统接口定义字段 fb_physaddr（类型 int） */
	int	fb_physaddr;	/* physical frame buffer address */
	/* fb_hwwidth：系统接口定义字段 fb_hwwidth（类型 int） */
	int	fb_hwwidth;	/* fb board width */
	/* fb_hwheight：系统接口定义字段 fb_hwheight（类型 int） */
	int	fb_hwheight;	/* fb board height */
	/* fb_addrdelta：系统接口定义字段 fb_addrdelta（类型 int） */
	int	fb_addrdelta;	/* phys addr diff between boards */
	/* u_char/fb_ropaddr：系统接口定义字段 u_char（类型 u_char）；系统接口定义字段 fb_ropaddr（类型 u_char） */
	u_char	*fb_ropaddr;	/* fb virtual addr */
	/* fb_unit：fb：设备单元号 */
	int	fb_unit;	/* minor devnum of fb */
};
#define	FBIOGINFO	_IOR('F', 2, struct fbinfo)
#endif

/*
 * Color map I/O.
 */
/* 作用：系统接口定义中使用的 fbcmap 结构，字段含义见各成员注释 */
struct fbcmap {
	/* index：索引 */
	int	index;		/* first element (0 origin) */
	/* count：计数 */
	int	count;		/* number of elements */
	/* u_char/red：系统接口定义字段 u_char（类型 u_char）；系统接口定义字段 red（类型 u_char） */
	u_char	*red;		/* red color map elements */
	/* u_char/green：系统接口定义字段 u_char（类型 u_char）；系统接口定义字段 green（类型 u_char） */
	u_char	*green;		/* green color map elements */
	/* u_char/blue：系统接口定义字段 u_char（类型 u_char）；系统接口定义字段 blue（类型 u_char） */
	u_char	*blue;		/* blue color map elements */
};
#define	FBIOPUTCMAP	_IOW('F', 3, struct fbcmap)
#define	FBIOGETCMAP	_IOW('F', 4, struct fbcmap)

/*
 * Set/get attributes.
 */
#define	FB_ATTR_NDEVSPECIFIC	8	/* no. of device specific values */
#define	FB_ATTR_NEMUTYPES	4	/* no. of emulation types */

/* 作用：系统接口定义中使用的 fbsattr 结构，字段含义见各成员注释 */
struct fbsattr {
	/* flags：标志位集合 */
	int	flags;			/* flags; see below */
	/* emu_type：emu：类型 */
	int	emu_type;		/* emulation type (-1 if unused) */
	/* dev_specific/FB_ATTR_NDEVSPECIFIC：设备号：specific；系统接口定义字段 FB_ATTR_NDEVSPECIFIC（类型 int） */
	int	dev_specific[FB_ATTR_NDEVSPECIFIC];	/* catchall */
};
#define	FB_ATTR_AUTOINIT	1	/* emulation auto init flag */
#define	FB_ATTR_DEVSPECIFIC	2	/* dev. specific stuff valid flag */

/* 作用：系统接口定义中使用的 fbgattr 结构，字段含义见各成员注释 */
struct fbgattr {
	/* real_type：real：类型 */
	int	real_type;		/* real device type */
	/* owner：所有者 */
	int	owner;			/* PID of owner, 0 if myself */
	/* fbtype/fbtype：系统接口定义字段 fbtype（类型 struct）；系统接口定义字段 fbtype（类型 struct） */
	struct	fbtype fbtype;		/* fbtype info for real device */
	/* fbsattr/sattr：系统接口定义字段 fbsattr（类型 struct）；系统接口定义字段 sattr（类型 struct） */
	struct	fbsattr sattr;		/* see above */
	/* emu_types/FB_ATTR_NEMUTYPES：系统接口定义字段 emu_types（类型 int）；系统接口定义字段 FB_ATTR_NEMUTYPES（类型 int） */
	int	emu_types[FB_ATTR_NEMUTYPES];	/* possible emulations */
						/* (-1 if unused) */
};
/*	FBIOSATTR	_IOW('F', 5, struct fbsattr) -- unsupported */
#define	FBIOGATTR	_IOR('F', 6, struct fbgattr)

/*
 * Video control.
 */
#define	FBVIDEO_OFF		0
#define	FBVIDEO_ON		1

#define	FBIOSVIDEO	_IOW('F', 7, int)
#define	FBIOGVIDEO	_IOR('F', 8, int)

/*
 * Hardware cursor control (for, e.g., CG6).  A rather complex and icky
 * interface that smells like VMS, but there it is....
 */
/* 作用：系统接口定义中使用的 fbcurpos 结构，字段含义见各成员注释 */
struct fbcurpos {
	/* x：X 坐标 */
	short	x;
	/* y：Y 坐标 */
	short	y;
};

/* 作用：系统接口定义中使用的 fbcursor 结构，字段含义见各成员注释 */
struct fbcursor {
	/* set：系统接口定义字段 set（类型 short） */
	short	set;		/* flags; see below */
	/* enable：系统接口定义字段 enable（类型 short） */
	short	enable;		/* nonzero => cursor on, 0 => cursor off */
	/* fbcurpos/pos：系统接口定义字段 fbcurpos（类型 struct）；位置 */
	struct	fbcurpos pos;	/* position on display */
	/* fbcurpos/hot：系统接口定义字段 fbcurpos（类型 struct）；系统接口定义字段 hot（类型 struct） */
	struct	fbcurpos hot;	/* hot-spot within cursor */
	/* fbcmap/cmap：系统接口定义字段 fbcmap（类型 struct）；系统接口定义字段 cmap（类型 struct） */
	struct	fbcmap cmap;	/* cursor color map */
	/* fbcurpos/size：系统接口定义字段 fbcurpos（类型 struct）；对象/缓冲区大小 */
	struct	fbcurpos size;	/* number of valid bits in image & mask */
	/* caddr_t/image：系统接口定义字段 caddr_t（类型 caddr_t）；系统接口定义字段 image（类型 caddr_t） */
	caddr_t	image;		/* cursor image bits */
	/* caddr_t/mask：系统接口定义字段 caddr_t（类型 caddr_t）；位掩码 */
	caddr_t	mask;		/* cursor mask bits */
};
#define	FB_CUR_SETCUR	0x01	/* set on/off (i.e., obey fbcursor.enable) */
#define	FB_CUR_SETPOS	0x02	/* set position */
#define	FB_CUR_SETHOT	0x04	/* set hot-spot */
#define	FB_CUR_SETCMAP	0x08	/* set cursor color map */
#define	FB_CUR_SETSHAPE	0x10	/* set size & bits */
#define	FB_CUR_SETALL	(FB_CUR_SETCUR | FB_CUR_SETPOS | FB_CUR_SETHOT | \
			 FB_CUR_SETCMAP | FB_CUR_SETSHAPE)

/* controls for cursor attributes & shape (including position) */
#define	FBIOSCURSOR	_IOW('F', 24, struct fbcursor)
#define	FBIOGCURSOR	_IOWR('F', 25, struct fbcursor)

/* controls for cursor position only */
#define	FBIOSCURPOS	_IOW('F', 26, struct fbcurpos)
#define	FBIOGCURPOS	_IOW('F', 27, struct fbcurpos)

/* get maximum cursor size */
#define	FBIOGCURMAX	_IOR('F', 28, struct fbcurpos)
