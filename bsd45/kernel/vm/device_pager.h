/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

#ifndef	_DEVICE_PAGER_
#define	_DEVICE_PAGER_	1

/*
 * Device pager private data.
 */
struct devpager {
	struct pglist	devp_pglist;	/* list of pages allocated */
	vm_object_t	devp_object;	/* object representing this device */
};
typedef struct devpager	*dev_pager_t;

#endif	/* _DEVICE_PAGER_ */
