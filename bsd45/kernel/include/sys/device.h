/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

#ifndef _SYS_DEVICE_H_
#define	_SYS_DEVICE_H_

/*
 * Minimal device structures.
 * Note that all ``system'' device types are listed here.
 */
enum devclass {
	DV_DULL,		/* generic, no special info */
	DV_CPU,			/* CPU (carries resource utilization) */
	DV_DISK,		/* disk drive (label, etc) */
	DV_IFNET,		/* network interface */
	DV_TAPE,		/* tape device */
	DV_TTY			/* serial line interface (???) */
};

/* 作用：内核设备对象 */
struct device {
	/* devclass/dv_class：系统接口定义字段 devclass（类型 enum）；系统接口定义字段 dv_class（类型 enum） */
	enum	devclass dv_class;	/* this device's classification */
	/* device/dv_next：系统接口定义字段 device（类型 struct）；dv：指向下一个节点 */
	struct	device *dv_next;	/* next in list of all */
	/* cfdata/dv_cfdata：系统接口定义字段 cfdata（类型 struct）；系统接口定义字段 dv_cfdata（类型 struct） */
	struct	cfdata *dv_cfdata;	/* config data that found us */
	/* dv_unit：dv：设备单元号 */
	int	dv_unit;		/* device unit number */
	/* dv_xname：系统接口定义字段 dv_xname（类型 char） */
	char	dv_xname[16];		/* external name (name + unit) */
	/* device/dv_parent：系统接口定义字段 device（类型 struct）；dv：父节点 */
	struct	device *dv_parent;	/* pointer to parent device */
};

/* `event' counters (use zero or more per device instance, as needed) */
/* 作用：事件计数器（按名称挂载的内核统计） */
struct evcnt {
	/* evcnt/ev_next：系统接口定义字段 evcnt（类型 struct）；ev：指向下一个节点 */
	struct	evcnt *ev_next;		/* linked list */
	/* device/ev_dev：系统接口定义字段 device（类型 struct）；ev：设备号 */
	struct	device *ev_dev;		/* associated device */
	/* ev_count：ev：计数 */
	int	ev_count;		/* how many have occurred */
	/* ev_name：ev：名称字符串 */
	char	ev_name[8];		/* what to call them (systat display) */
};

/*
 * Configuration data (i.e., data placed in ioconf.c).
 */
/* 作用：设备配置数据（定位已配置设备实例） */
struct cfdata {
	/* cfdriver/cf_driver：系统接口定义字段 cfdriver（类型 struct）；系统接口定义字段 cf_driver（类型 struct） */
	struct	cfdriver *cf_driver;	/* config driver */
	/* cf_unit：cf：设备单元号 */
	short	cf_unit;		/* unit number */
	/* cf_fstate：系统接口定义字段 cf_fstate（类型 short） */
	short	cf_fstate;		/* finding state (below) */
	/* cf_loc：系统接口定义字段 cf_loc（类型 int） */
	int	*cf_loc;		/* locators (machine dependent) */
	/* cf_flags：cf：标志位集合 */
	int	cf_flags;		/* flags from config */
	/* cf_parents：系统接口定义字段 cf_parents（类型 short） */
	short	*cf_parents;		/* potential parents */
	/* cf_ivstubs：系统接口定义字段 cf_ivstubs（类型 void） */
	void	(**cf_ivstubs)();	/* config-generated vectors, if any */
};
#define FSTATE_NOTFOUND	0	/* has not been found */
#define	FSTATE_FOUND	1	/* has been found */
#define	FSTATE_STAR	2	/* duplicable */

typedef int (*cfmatch_t) __P((struct device *, struct cfdata *, void *));

/*
 * `configuration' driver (what the machine-independent autoconf uses).
 * As devices are found, they are applied against all the potential matches.
 * The one with the best match is taken, and a device structure (plus any
 * other data desired) is allocated.  Pointers to these are placed into
 * an array of pointers.  The array itself must be dynamic since devices
 * can be found long after the machine is up and running.
 */
/* 作用：设备驱动配置描述 */
struct cfdriver {
	/* cd_devs：CD-ROM：devs */
	void	**cd_devs;		/* devices found */
	/* cd_name：CD-ROM：名称字符串 */
	char	*cd_name;		/* device name */
	/* cfmatch_t/cd_match：系统接口定义字段 cfmatch_t（类型 cfmatch_t）；CD-ROM：match */
	cfmatch_t cd_match;		/* returns a match level */
	/* cd_attach：函数指针：CD-ROM： attaching 初始化（系统接口定义回调） */
	void	(*cd_attach) __P((struct device *, struct device *, void *));
	/* devclass/cd_class：系统接口定义字段 devclass（类型 enum）；CD-ROM：class */
	enum	devclass cd_class;	/* device classification */
	/* size_t/cd_devsize：对象/缓冲区大小：t；CD-ROM：devsize */
	size_t	cd_devsize;		/* size of dev data (for malloc) */
	/* cd_aux：CD-ROM：aux */
	void	*cd_aux;		/* additional driver, if any */
	/* cd_ndevs：CD-ROM：ndevs */
	int	cd_ndevs;		/* size of cd_devs array */
};

/*
 * Configuration printing functions, and their return codes.  The second
 * argument is NULL if the device was configured; otherwise it is the name
 * of the parent device.  The return value is ignored if the device was
 * configured, so most functions can return UNCONF unconditionally.
 */
typedef int (*cfprint_t) __P((void *, char *));
#define	QUIET	0		/* print nothing */
#define	UNCONF	1		/* print " not configured\n" */
#define	UNSUPP	2		/* print " not supported\n" */

/*
 * Pseudo-device attach information (function + number of pseudo-devs).
 */
/* 作用：系统接口定义中使用的 pdevinit 结构，字段含义见各成员注释 */
struct pdevinit {
	/* pdev_attach：函数指针：pdev： attaching 初始化（系统接口定义回调） */
	void	(*pdev_attach) __P((int));
	/* pdev_count：pdev：计数 */
	int	pdev_count;
};

struct	device *alldevs;	/* head of list of all devices */
struct	evcnt *allevents;	/* head of list of all events */

struct cfdata *config_search __P((cfmatch_t, struct device *, void *));
struct cfdata *config_rootsearch __P((cfmatch_t, char *, void *));
int config_found __P((struct device *, void *, cfprint_t));
int config_rootfound __P((char *, void *));
void config_attach __P((struct device *, struct cfdata *, void *, cfprint_t));
void evcnt_attach __P((struct device *, const char *, struct evcnt *));
#endif /* !_SYS_DEVICE_H_ */
