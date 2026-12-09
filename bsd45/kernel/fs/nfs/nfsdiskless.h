/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */


#ifndef _NFS_NFSDISKLESS_H_
#define _NFS_NFSDISKLESS_H_

/*
 * Structure that must be initialized for a diskless nfs client.
 * This structure is used by nfs_mountroot() to set up the root and swap
 * vnodes plus do a partial ifconfig(8) and route(8) so that the critical net
 * interface can communicate with the server.
 * The primary bootstrap is expected to fill in the appropriate fields before
 * starting the kernel. Whether or not the swap area is nfs mounted is
 * determined by the value in swdevt[0]. (equal to NODEV --> swap over nfs)
 * Currently only works for AF_INET protocols.
 * NB: All fields are stored in net byte order to avoid hassles with
 * client/server byte ordering differences.
 */

/*
 * I have defined a new structure that can handle an NFS Version 3 file handle
 * but the kernel still expects the old Version 2 one to be provided. The
 * changes required in nfs_vfsops.c for using the new are documented there in
 * comments. (I felt that breaking network booting code by changing this
 * structure would not be prudent at this time, since almost all servers are
 * still Version 2 anyhow.)
 */
/* 作用：NFSv3 无盘启动配置 */
struct nfsv3_diskless {
	/* ifaliasreq/myif：文件系统字段 ifaliasreq（类型 struct）；文件系统字段 myif（类型 struct） */
	struct ifaliasreq myif;			/* Default interface */
	/* sockaddr_in/mygateway：文件系统字段 sockaddr_in（类型 struct）；文件系统字段 mygateway（类型 struct） */
	struct sockaddr_in mygateway;		/* Default gateway */
	/* nfs_args/swap_args：NFS：参数；swap：参数 */
	struct nfs_args	swap_args;		/* Mount args for swap file */
	/* swap_fhsize：文件系统字段 swap_fhsize（类型 int） */
	int		swap_fhsize;		/* Size of file handle */
	/* u_char/swap_fh/NFSX_V3FHMAX：文件系统字段 u_char（类型 u_char）；文件系统字段 swap_fh（类型
	 * u_char）；文件系统字段 NFSX_V3FHMAX（类型 u_char）
	 */
	u_char		swap_fh[NFSX_V3FHMAX];	/* Swap file's file handle */
	/* sockaddr_in/swap_saddr：文件系统字段 sockaddr_in（类型 struct）；文件系统字段 swap_saddr（类型 struct） */
	struct sockaddr_in swap_saddr;		/* Address of swap server */
	/* swap_hostnam/MNAMELEN：文件系统字段 swap_hostnam（类型 char）；文件系统字段 MNAMELEN（类型 char） */
	char		swap_hostnam[MNAMELEN];	/* Host name for mount pt */
	/* swap_nblks：文件系统字段 swap_nblks（类型 int） */
	int		swap_nblks;		/* Size of server swap file */
	/* ucred/swap_ucred：文件系统字段 ucred（类型 struct）；文件系统字段 swap_ucred（类型 struct） */
	struct ucred	swap_ucred;		/* Swap credentials */
	/* nfs_args/root_args：NFS：参数；root：参数 */
	struct nfs_args	root_args;		/* Mount args for root fs */
	/* root_fhsize：文件系统字段 root_fhsize（类型 int） */
	int		root_fhsize;		/* Size of root file handle */
	/* u_char/root_fh/NFSX_V3FHMAX：文件系统字段 u_char（类型 u_char）；文件系统字段 root_fh（类型
	 * u_char）；文件系统字段 NFSX_V3FHMAX（类型 u_char）
	 */
	u_char		root_fh[NFSX_V3FHMAX];	/* File handle of root dir */
	/* sockaddr_in/root_saddr：文件系统字段 sockaddr_in（类型 struct）；文件系统字段 root_saddr（类型 struct） */
	struct sockaddr_in root_saddr;		/* Address of root server */
	/* root_hostnam/MNAMELEN：文件系统字段 root_hostnam（类型 char）；文件系统字段 MNAMELEN（类型 char） */
	char		root_hostnam[MNAMELEN];	/* Host name for mount pt */
	/* root_time：root：时间戳 */
	long		root_time;		/* Timestamp of root fs */
	/* my_hostnam/MAXHOSTNAMELEN：文件系统字段 my_hostnam（类型 char）；文件系统字段 MAXHOSTNAMELEN（类型 char） */
	char		my_hostnam[MAXHOSTNAMELEN]; /* Client host name */
};

/* 作用：无盘启动 NFS 配置 */
struct nfs_diskless {
	/* ifaliasreq/myif：文件系统字段 ifaliasreq（类型 struct）；文件系统字段 myif（类型 struct） */
	struct ifaliasreq myif;			/* Default interface */
	/* sockaddr_in/mygateway：文件系统字段 sockaddr_in（类型 struct）；文件系统字段 mygateway（类型 struct） */
	struct sockaddr_in mygateway;		/* Default gateway */
	/* nfs_args/swap_args：NFS：参数；swap：参数 */
	struct nfs_args	swap_args;		/* Mount args for swap file */
	/* u_char/swap_fh/NFSX_V2FH：文件系统字段 u_char（类型 u_char）；文件系统字段 swap_fh（类型
	 * u_char）；文件系统字段 NFSX_V2FH（类型 u_char）
	 */
	u_char		swap_fh[NFSX_V2FH];	/* Swap file's file handle */
	/* sockaddr_in/swap_saddr：文件系统字段 sockaddr_in（类型 struct）；文件系统字段 swap_saddr（类型 struct） */
	struct sockaddr_in swap_saddr;		/* Address of swap server */
	/* swap_hostnam/MNAMELEN：文件系统字段 swap_hostnam（类型 char）；文件系统字段 MNAMELEN（类型 char） */
	char		swap_hostnam[MNAMELEN];	/* Host name for mount pt */
	/* swap_nblks：文件系统字段 swap_nblks（类型 int） */
	int		swap_nblks;		/* Size of server swap file */
	/* ucred/swap_ucred：文件系统字段 ucred（类型 struct）；文件系统字段 swap_ucred（类型 struct） */
	struct ucred	swap_ucred;		/* Swap credentials */
	/* nfs_args/root_args：NFS：参数；root：参数 */
	struct nfs_args	root_args;		/* Mount args for root fs */
	/* u_char/root_fh/NFSX_V2FH：文件系统字段 u_char（类型 u_char）；文件系统字段 root_fh（类型
	 * u_char）；文件系统字段 NFSX_V2FH（类型 u_char）
	 */
	u_char		root_fh[NFSX_V2FH];	/* File handle of root dir */
	/* sockaddr_in/root_saddr：文件系统字段 sockaddr_in（类型 struct）；文件系统字段 root_saddr（类型 struct） */
	struct sockaddr_in root_saddr;		/* Address of root server */
	/* root_hostnam/MNAMELEN：文件系统字段 root_hostnam（类型 char）；文件系统字段 MNAMELEN（类型 char） */
	char		root_hostnam[MNAMELEN];	/* Host name for mount pt */
	/* root_time：root：时间戳 */
	long		root_time;		/* Timestamp of root fs */
	/* my_hostnam/MAXHOSTNAMELEN：文件系统字段 my_hostnam（类型 char）；文件系统字段 MAXHOSTNAMELEN（类型 char） */
	char		my_hostnam[MAXHOSTNAMELEN]; /* Client host name */
};

#endif
