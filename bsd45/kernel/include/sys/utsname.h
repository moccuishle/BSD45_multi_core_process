/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

#ifndef	_SYS_UTSNAME_H
#define	_SYS_UTSNAME_H

/* 作用：系统名称与版本信息 */
struct utsname {
	/* sysname：系统接口定义字段 sysname（类型 char） */
	char	sysname[256];	/* Name of this OS. */
	/* nodename：系统接口定义字段 nodename（类型 char） */
	char	nodename[256];	/* Name of this network node. */
	/* release：系统接口定义字段 release（类型 char） */
	char	release[256];	/* Release level. */
	/* version：系统接口定义字段 version（类型 char） */
	char	version[256];	/* Version level. */
	/* machine：系统接口定义字段 machine（类型 char） */
	char	machine[256];	/* Hardware type. */
};

#include <sys/cdefs.h>

__BEGIN_DECLS
int	uname __P((struct utsname *));
__END_DECLS

#endif	/* !_SYS_UTSNAME_H */
