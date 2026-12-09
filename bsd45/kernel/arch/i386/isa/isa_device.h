/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * ISA Bus Autoconfiguration
 */

/*
 * Per device structure.
 */
/* 作用：ISA 设备实例信息 */
struct isa_device {
	/* isa_driver/id_driver：体系结构相关代码字段 isa_driver（类型 struct）；标识符：driver */
	struct	isa_driver *id_driver;
	/* id_iobase：标识符：iobase */
	short	id_iobase;	/* base i/o address */
	/* id_irq：标识符：irq */
	short	id_irq;		/* interrupt request */
	/* id_drq：标识符：drq */
	short	id_drq;		/* DMA request */
	/* caddr_t/id_maddr：体系结构相关代码字段 caddr_t（类型 caddr_t）；标识符：maddr */
	caddr_t id_maddr;	/* physical i/o memory address on bus (if any)*/
	/* id_msize：标识符：msize */
	int	id_msize;	/* size of i/o memory */
	/* id_intr：函数指针：标识符：中断（体系结构相关代码回调） */
	int	(*id_intr)();	/* interrupt interface routine */
	/* id_unit：标识符：设备单元号 */
	int	id_unit;	/* unit number */
	/* id_scsiid：标识符：scsiid */
	int	id_scsiid;	/* scsi id if needed */
	/* id_alive：标识符：alive */
	int	id_alive;	/* device is present */
};

/*
 * Per-driver structure.
 *
 * Each device driver defines entries for a set of routines
 * as well as an array of types which are acceptable to it.
 * These are used at boot time by the configuration program.
 */
/* 作用：ISA 设备驱动描述 */
struct isa_driver {
	/* probe：函数指针：探测回调（体系结构相关代码回调） */
	int	(*probe)();		/* test whether device is present */
	/* attach：函数指针： attaching 初始化（体系结构相关代码回调） */
	int	(*attach)();		/* setup driver for a device */
	/* name：名称字符串 */
	char	*name;			/* device name */
};

extern struct isa_device isa_devtab_bio[], isa_devtab_tty[], isa_devtab_net[],
		isa_devtab_null[];
