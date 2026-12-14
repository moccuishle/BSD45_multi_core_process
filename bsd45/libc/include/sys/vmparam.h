/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * <sys/vmparam.h> - machine-dependent virtual memory parameters, reachable
 * under its 4.4BSD name.  The values themselves live in
 * <machine/<arch>/vmparam.h>; this file only picks the port, which is what the
 * 4.4BSD include tree did with a `machine' symlink (we cannot ship a symlink in
 * a JLFS image, so the selection is a #if).
 * 中文：<sys/vmparam.h>——按 4.4BSD 的名字取机器相关的虚存参数。参数值本身在
 * <machine/<arch>/vmparam.h>；本文件只负责选端口，这正是 4.4BSD 用 `machine'
 * 符号链接做的事（JLFS 镜像里放不了符号链接，所以用 #if 选）。
 *
 * Needed by SSCLI's PAL misc/sysinfo.c: it fills
 * SYSTEM_INFO.lpMaximumApplicationAddress from VM_MAXUSER_ADDRESS, and without
 * this header the only alternative is PAL's
 * `#error The maximum application address is not known on this platform.'.
 */

#ifndef _SYS_VMPARAM_H_
#define	_SYS_VMPARAM_H_

#if defined(__i386__) || defined(i386)
#include <machine/i386/vmparam.h>
#else
/*
 * LP64 ports (amd64): user space ends just below the canonical address hole.
 * The kernel maps the user stack top there, so this is the same value the
 * kernel's own arch/amd64 layout uses.
 */
#define	USRSTACK		0x00007ffffffff000UL
#define	VM_MAXUSER_ADDRESS	0x00007ffffffff000UL
#endif

#endif /* !_SYS_VMPARAM_H_ */