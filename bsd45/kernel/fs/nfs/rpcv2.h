/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */


#ifndef _NFS_RPCV2_H_
#define _NFS_RPCV2_H_

/*
 * Definitions for Sun RPC Version 2, from
 * "RPC: Remote Procedure Call Protocol Specification" RFC1057
 */

/* Version # */
#define	RPC_VER2	2

/* Authentication */
#define	RPCAUTH_NULL	0
#define	RPCAUTH_UNIX	1
#define	RPCAUTH_SHORT	2
#define RPCAUTH_KERB4	4
#define	RPCAUTH_NQNFS	300000
#define	RPCAUTH_MAXSIZ	400
#define	RPCVERF_MAXSIZ	12	/* For Kerb, can actually be 400 */
#define	RPCAUTH_UNIXGIDS 16

/*
 * Constants associated with authentication flavours.
 */
#define RPCAKN_FULLNAME	0
#define RPCAKN_NICKNAME	1

/* Rpc Constants */
#define	RPC_CALL	0
#define	RPC_REPLY	1
#define	RPC_MSGACCEPTED	0
#define	RPC_MSGDENIED	1
#define	RPC_PROGUNAVAIL	1
#define	RPC_PROGMISMATCH	2
#define	RPC_PROCUNAVAIL	3
#define	RPC_GARBAGE	4		/* I like this one */
#define	RPC_MISMATCH	0
#define	RPC_AUTHERR	1

/* Authentication failures */
#define	AUTH_BADCRED	1
#define	AUTH_REJECTCRED	2
#define	AUTH_BADVERF	3
#define	AUTH_REJECTVERF	4
#define	AUTH_TOOWEAK	5		/* Give em wheaties */

/* Sizes of rpc header parts */
#define	RPC_SIZ		24
#define	RPC_REPLYSIZ	28

/* RPC Prog definitions */
#define	RPCPROG_MNT	100005
#define	RPCMNT_VER1	1
#define	RPCMNT_MOUNT	1
#define	RPCMNT_DUMP	2
#define	RPCMNT_UMOUNT	3
#define	RPCMNT_UMNTALL	4
#define	RPCMNT_EXPORT	5
#define	RPCMNT_NAMELEN	255
#define	RPCMNT_PATHLEN	1024
#define	RPCPROG_NFS	100003

/*
 * Structures used for RPCAUTH_KERB4.
 */
/* 作用：NFS 相关的 nfsrpc_fullverf 结构 */
struct nfsrpc_fullverf {
	/* u_long/t1：u：超长名称计数；文件系统字段 t1（类型 u_long） */
	u_long		t1;
	/* u_long/t2：u：超长名称计数；文件系统字段 t2（类型 u_long） */
	u_long		t2;
	/* u_long/w2：u：超长名称计数；文件系统字段 w2（类型 u_long） */
	u_long		w2;
};

/* 作用：NFS 相关的 nfsrpc_fullblock 结构 */
struct nfsrpc_fullblock {
	/* u_long/t1：u：超长名称计数；文件系统字段 t1（类型 u_long） */
	u_long		t1;
	/* u_long/t2：u：超长名称计数；文件系统字段 t2（类型 u_long） */
	u_long		t2;
	/* u_long/w1：u：超长名称计数；文件系统字段 w1（类型 u_long） */
	u_long		w1;
	/* u_long/w2：u：超长名称计数；文件系统字段 w2（类型 u_long） */
	u_long		w2;
};

/* 作用：NFS 相关的 nfsrpc_nickverf 结构 */
struct nfsrpc_nickverf {
	/* u_long/kind：u：超长名称计数；文件系统字段 kind（类型 u_long） */
	u_long			kind;
	/* nfsrpc_fullverf/verf：文件系统字段 nfsrpc_fullverf（类型 struct）；文件系统字段 verf（类型 struct） */
	struct nfsrpc_fullverf	verf;
};

/*
 * and their sizes in bytes.. If sizeof (struct nfsrpc_xx) != these
 * constants, well then things will break in mount_nfs and nfsd.
 */
#define RPCX_FULLVERF	12
#define RPCX_FULLBLOCK	16
#define RPCX_NICKVERF	16

#ifdef NFSKERB
XXX
#else
typedef u_char			NFSKERBKEY_T[2];
typedef u_char			NFSKERBKEYSCHED_T[2];
#endif
#define NFS_KERBSRV	"rcmd"		/* Kerberos Service for NFS */
#define NFS_KERBTTL	(30 * 60)	/* Credential ttl (sec) */
#define NFS_KERBCLOCKSKEW (5 * 60)	/* Clock skew (sec) */
#define NFS_KERBW1(t)	(*((u_long *)(&((t).dat[((t).length + 3) & ~0x3]))))
#endif
