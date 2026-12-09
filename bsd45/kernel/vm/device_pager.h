/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

#ifndef	_DEVICE_PAGER_
#define	_DEVICE_PAGER_	1

/*
 * Device pager private data.
 */
/* 作用：设备分页器状态 */
struct devpager {
	/* pglist/devp_pglist：虚拟内存子系统字段 pglist（类型 struct）；虚拟内存子系统字段 devp_pglist（类型 struct） */
	struct pglist	devp_pglist;	/* list of pages allocated */
	/* vm_object_t/devp_object：虚拟内存：虚拟内存对象：t；devp：虚拟内存对象 */
	vm_object_t	devp_object;	/* object representing this device */
};
typedef struct devpager	*dev_pager_t;

#endif	/* _DEVICE_PAGER_ */
