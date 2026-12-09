/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * SVID compatible ipc.h file
 */
#ifndef _SYS_IPC_H_
#define _SYS_IPC_H_

/* 作用：System V IPC 权限信息 */
struct ipc_perm {
	/* ushort/cuid：系统接口定义字段 ushort（类型 ushort）；系统接口定义字段 cuid（类型 ushort） */
	ushort	cuid;	/* creator user id */
	/* ushort/cgid：系统接口定义字段 ushort（类型 ushort）；系统接口定义字段 cgid（类型 ushort） */
	ushort	cgid;	/* creator group id */
	/* ushort/uid：系统接口定义字段 ushort（类型 ushort）；用户 ID */
	ushort	uid;	/* user id */
	/* ushort/gid：系统接口定义字段 ushort（类型 ushort）；组 ID */
	ushort	gid;	/* group id */
	/* ushort/mode：系统接口定义字段 ushort（类型 ushort）；模式/访问权限 */
	ushort	mode;	/* r/w permission */
	/* ushort/seq：系统接口定义字段 ushort（类型 ushort）；序号 */
	ushort	seq;	/* sequence # (to generate unique msg/sem/shm id) */
	/* key_t/key：系统接口定义字段 key_t（类型 key_t）；系统接口定义字段 key（类型 key_t） */
	key_t	key;	/* user specified msg/sem/shm key */
};

/* common mode bits */
#define	IPC_R		00400	/* read permission */
#define	IPC_W		00200	/* write/alter permission */

/* SVID required constants (same values as system 5) */
#define	IPC_CREAT	01000	/* create entry if key does not exist */
#define	IPC_EXCL	02000	/* fail if key exists */
#define	IPC_NOWAIT	04000	/* error if request must wait */

#define	IPC_PRIVATE	(key_t)0 /* private key */

#define	IPC_RMID	0	/* remove identifier */
#define	IPC_SET		1	/* set options */
#define	IPC_STAT	2	/* get options */

#endif /* !_SYS_IPC_H_ */
