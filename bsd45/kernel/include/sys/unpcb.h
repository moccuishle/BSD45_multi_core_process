/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * Protocol control block for an active
 * instance of a UNIX internal protocol.
 *
 * A socket may be associated with an vnode in the
 * file system.  If so, the unp_vnode pointer holds
 * a reference count to this vnode, which should be irele'd
 * when the socket goes away.
 *
 * A socket may be connected to another socket, in which
 * case the control block of the socket to which it is connected
 * is given by unp_conn.
 *
 * A socket may be referenced by a number of sockets (e.g. several
 * sockets may be connected to a datagram socket.)  These sockets
 * are in a linked list starting with unp_refs, linked through
 * unp_nextref and null-terminated.  Note that a socket may be referenced
 * by a number of other sockets and may also reference a socket (not
 * necessarily one which is referencing it).  This generates
 * the need for unp_refs and unp_nextref to be separate fields.
 *
 * Stream sockets keep copies of receive sockbuf sb_cc and sb_mbcnt
 * so that changes in the sockbuf may be computed to modify
 * back pressure on the sender accordingly.
 */
/* 作用：系统接口定义中使用的 unpcb 结构，字段含义见各成员注释 */
struct	unpcb {
	/* socket/unp_socket：系统接口定义字段 socket（类型 struct）；系统接口定义字段 unp_socket（类型 struct） */
	struct	socket *unp_socket;	/* pointer back to socket */
	/* vnode/unp_vnode：系统接口定义字段 vnode（类型 struct）；系统接口定义字段 unp_vnode（类型 struct） */
	struct	vnode *unp_vnode;	/* if associated with file */
	/* ino_t/unp_ino：inode 号：t；unp：inode 号 */
	ino_t	unp_ino;		/* fake inode number */
	/* unpcb/unp_conn：系统接口定义字段 unpcb（类型 struct）；系统接口定义字段 unp_conn（类型 struct） */
	struct	unpcb *unp_conn;	/* control block of connected socket */
	/* unpcb/unp_refs：系统接口定义字段 unpcb（类型 struct）；unp：引用计数 */
	struct	unpcb *unp_refs;	/* referencing socket linked list */
	/* unpcb/unp_nextref：系统接口定义字段 unpcb（类型 struct）；系统接口定义字段 unp_nextref（类型 struct） */
	struct 	unpcb *unp_nextref;	/* link in unp_refs list */
	/* mbuf/unp_addr：系统接口定义字段 mbuf（类型 struct）；unp：地址 */
	struct	mbuf *unp_addr;		/* bound address of socket */
	/* unp_cc：系统接口定义字段 unp_cc（类型 int） */
	int	unp_cc;			/* copy of rcv.sb_cc */
	/* unp_mbcnt：系统接口定义字段 unp_mbcnt（类型 int） */
	int	unp_mbcnt;		/* copy of rcv.sb_mbcnt */
};

#define	sotounpcb(so)	((struct unpcb *)((so)->so_pcb))
