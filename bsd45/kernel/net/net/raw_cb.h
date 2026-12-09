/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * Raw protocol interface control block.  Used
 * to tie a socket to the generic raw interface.
 */
/* 作用：原始套接字控制块 */
struct rawcb {
	/* rawcb/rcb_next：网络协议栈字段 rawcb（类型 struct）；rcb：指向下一个节点 */
	struct	rawcb *rcb_next;	/* doubly linked list */
	/* rawcb/rcb_prev：网络协议栈字段 rawcb（类型 struct）；rcb：指向前一个节点 */
	struct	rawcb *rcb_prev;
	/* socket/rcb_socket：网络协议栈字段 socket（类型 struct）；网络协议栈字段 rcb_socket（类型 struct） */
	struct	socket *rcb_socket;	/* back pointer to socket */
	/* sockaddr/rcb_faddr：网络协议栈字段 sockaddr（类型 struct）；网络协议栈字段 rcb_faddr（类型 struct） */
	struct	sockaddr *rcb_faddr;	/* destination address */
	/* sockaddr/rcb_laddr：网络协议栈字段 sockaddr（类型 struct）；网络协议栈字段 rcb_laddr（类型 struct） */
	struct	sockaddr *rcb_laddr;	/* socket's address */
	/* sockproto/rcb_proto：网络协议栈字段 sockproto（类型 struct）；rcb：协议号 */
	struct	sockproto rcb_proto;	/* protocol family, protocol */
};

#define	sotorawcb(so)		((struct rawcb *)(so)->so_pcb)

/*
 * Nominal space allocated to a raw socket.
 */
#define	RAWSNDQ		8192
#define	RAWRCVQ		8192

#ifdef KERNEL
struct rawcb rawcb;			/* head of list */

int	 raw_attach __P((struct socket *, int));
void	 raw_ctlinput __P((int, struct sockaddr *));
void	 raw_detach __P((struct rawcb *));
void	 raw_disconnect __P((struct rawcb *));
void	 raw_init __P((void));
void	 raw_input __P((struct mbuf *,
	    struct sockproto *, struct sockaddr *, struct sockaddr *));
int	 raw_usrreq __P((struct socket *,
	    int, struct mbuf *, struct mbuf *, struct mbuf *));
#endif
