/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * Ioctl definitions for file (vnode) disk pseudo-device.
 */

#define FDISKFILE	"/etc/fdisks"	/* default config file */

struct vn_ioctl {
	char	*vn_file;	/* pathname of file to mount */
	int	vn_size;	/* (returned) size of disk */
};

/*
 * Before you can use a unit, it must be configured with VNIOCSET.
 * The configuration persists across opens and closes of the device;
 * an VNIOCCLR must be used to reset a configuration.  An attempt to
 * VNIOCSET an already active unit will return EBUSY.
 */
#define VNIOCSET	_IOWR('F', 0, struct vn_ioctl)	/* enable disk */
#define VNIOCCLR	_IOW('F', 1, struct vn_ioctl)	/* disable disk */
