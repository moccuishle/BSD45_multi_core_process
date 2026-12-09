/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * Interface address, Internet version.  One of these structures
 * is allocated for each interface with an Internet address.
 * The ifaddr structure contains the protocol-independent part
 * of the structure and is assumed to be first.
 */
/* 作用：网络协议栈中使用的 in_ifaddr 结构，字段含义见各成员注释 */
struct in_ifaddr {
	/* ifaddr/ia_ifa：网络协议栈字段 ifaddr（类型 struct）；网络协议栈字段 ia_ifa（类型 struct） */
	struct	ifaddr ia_ifa;		/* protocol-independent info */
#define	ia_ifp		ia_ifa.ifa_ifp
#define ia_flags	ia_ifa.ifa_flags
					/* ia_{,sub}net{,mask} in host order */
	u_long	ia_net;			/* network number of interface */
	/* u_long/ia_netmask：u：超长名称计数；网络协议栈字段 ia_netmask（类型 u_long） */
	u_long	ia_netmask;		/* mask of net part */
	/* u_long/ia_subnet：u：超长名称计数；网络协议栈字段 ia_subnet（类型 u_long） */
	u_long	ia_subnet;		/* subnet number, including net */
	/* u_long/ia_subnetmask：u：超长名称计数；网络协议栈字段 ia_subnetmask（类型 u_long） */
	u_long	ia_subnetmask;		/* mask of subnet part */
	/* in_addr/ia_netbroadcast：in：地址；网络协议栈字段 ia_netbroadcast（类型 struct） */
	struct	in_addr ia_netbroadcast; /* to recognize net broadcasts */
	/* in_ifaddr/ia_next：网络协议栈字段 in_ifaddr（类型 struct）；ia：指向下一个节点 */
	struct	in_ifaddr *ia_next;	/* next in list of internet addresses */
	/* sockaddr_in/ia_addr：网络协议栈字段 sockaddr_in（类型 struct）；ia：地址 */
	struct	sockaddr_in ia_addr;	/* reserve space for interface name */
	/* sockaddr_in/ia_dstaddr：网络协议栈字段 sockaddr_in（类型 struct）；ia：目的地址 */
	struct	sockaddr_in ia_dstaddr; /* reserve space for broadcast addr */
#define	ia_broadaddr	ia_dstaddr
	struct	sockaddr_in ia_sockmask; /* reserve space for general netmask */
	/* in_multi/ia_multiaddrs：网络协议栈字段 in_multi（类型 struct）；网络协议栈字段 ia_multiaddrs（类型 struct） */
	struct	in_multi *ia_multiaddrs; /* list of multicast addresses */
};

/* 作用：网络协议栈中使用的 in_aliasreq 结构，字段含义见各成员注释 */
struct	in_aliasreq {
	/* ifra_name/IFNAMSIZ：ifra：名称字符串；网络协议栈字段 IFNAMSIZ（类型 char） */
	char	ifra_name[IFNAMSIZ];		/* if name, e.g. "en0" */
	/* sockaddr_in/ifra_addr：网络协议栈字段 sockaddr_in（类型 struct）；ifra：地址 */
	struct	sockaddr_in ifra_addr;
	/* sockaddr_in/ifra_broadaddr：网络协议栈字段 sockaddr_in（类型 struct）；网络协议栈字段 ifra_broadaddr（类型 struct） */
	struct	sockaddr_in ifra_broadaddr;
#define ifra_dstaddr ifra_broadaddr
	struct	sockaddr_in ifra_mask;
};
/*
 * Given a pointer to an in_ifaddr (ifaddr),
 * return a pointer to the addr as a sockaddr_in.
 */
#define	IA_SIN(ia) (&(((struct in_ifaddr *)(ia))->ia_addr))

#define IN_LNAOF(in, ifa) \
	((ntohl((in).s_addr) & ~((struct in_ifaddr *)(ifa)->ia_subnetmask))
			

#ifdef	KERNEL
extern	struct	in_ifaddr *in_ifaddr;
extern	struct	ifqueue	ipintrq;		/* ip packet input queue */
void	in_socktrim __P((struct sockaddr_in *));


/*
 * Macro for finding the interface (ifnet structure) corresponding to one
 * of our IP addresses.
 */
#define INADDR_TO_IFP(addr, ifp) \
	/* struct in_addr addr; */ \
	/* struct ifnet *ifp; */ \
{ \
	register struct in_ifaddr *ia; \
\
	for (ia = in_ifaddr; \
	    ia != NULL && IA_SIN(ia)->sin_addr.s_addr != (addr).s_addr; \
	    ia = ia->ia_next) \
		 continue; \
	(ifp) = (ia == NULL) ? NULL : ia->ia_ifp; \
}

/*
 * Macro for finding the internet address structure (in_ifaddr) corresponding
 * to a given interface (ifnet structure).
 */
#define IFP_TO_IA(ifp, ia) \
	/* struct ifnet *ifp; */ \
	/* struct in_ifaddr *ia; */ \
{ \
	for ((ia) = in_ifaddr; \
	    (ia) != NULL && (ia)->ia_ifp != (ifp); \
	    (ia) = (ia)->ia_next) \
		continue; \
}
#endif

/*
 * Internet multicast address structure.  There is one of these for each IP
 * multicast group to which this host belongs on a given network interface.
 * They are kept in a linked list, rooted in the interface's in_ifaddr
 * structure.
 */
/* 作用：网络协议栈中使用的 in_multi 结构，字段含义见各成员注释 */
struct in_multi {
	/* in_addr/inm_addr：in：地址；inm：地址 */
	struct	in_addr inm_addr;	/* IP multicast address */
	/* ifnet/inm_ifp：网络协议栈字段 ifnet（类型 struct）；inm：网络接口指针 */
	struct	ifnet *inm_ifp;		/* back pointer to ifnet */
	/* in_ifaddr/inm_ia：网络协议栈字段 in_ifaddr（类型 struct）；网络协议栈字段 inm_ia（类型 struct） */
	struct	in_ifaddr *inm_ia;	/* back pointer to in_ifaddr */
	/* u_int/inm_refcount：网络协议栈字段 u_int（类型 u_int）；网络协议栈字段 inm_refcount（类型 u_int） */
	u_int	inm_refcount;		/* no. membership claims by sockets */
	/* u_int/inm_timer：网络协议栈字段 u_int（类型 u_int）；网络协议栈字段 inm_timer（类型 u_int） */
	u_int	inm_timer;		/* IGMP membership report timer */
	/* in_multi/inm_next：网络协议栈字段 in_multi（类型 struct）；inm：指向下一个节点 */
	struct	in_multi *inm_next;	/* ptr to next multicast address */
};

#ifdef KERNEL
/*
 * Structure used by macros below to remember position when stepping through
 * all of the in_multi records.
 */
/* 作用：网络协议栈中使用的 in_multistep 结构，字段含义见各成员注释 */
struct in_multistep {
	/* in_ifaddr/i_ia：网络协议栈字段 in_ifaddr（类型 struct）；网络协议栈字段 i_ia（类型 struct） */
	struct in_ifaddr *i_ia;
	/* in_multi/i_inm：网络协议栈字段 in_multi（类型 struct）；网络协议栈字段 i_inm（类型 struct） */
	struct in_multi *i_inm;
};

/*
 * Macro for looking up the in_multi record for a given IP multicast address
 * on a given interface.  If no matching record is found, "inm" returns NULL.
 */
#define IN_LOOKUP_MULTI(addr, ifp, inm) \
	/* struct in_addr addr; */ \
	/* struct ifnet *ifp; */ \
	/* struct in_multi *inm; */ \
{ \
	register struct in_ifaddr *ia; \
\
	IFP_TO_IA((ifp), ia); \
	if (ia == NULL) \
		(inm) = NULL; \
	else \
		for ((inm) = ia->ia_multiaddrs; \
		    (inm) != NULL && (inm)->inm_addr.s_addr != (addr).s_addr; \
		     (inm) = inm->inm_next) \
			 continue; \
}

/*
 * Macro to step through all of the in_multi records, one at a time.
 * The current position is remembered in "step", which the caller must
 * provide.  IN_FIRST_MULTI(), below, must be called to initialize "step"
 * and get the first record.  Both macros return a NULL "inm" when there
 * are no remaining records.
 */
#define IN_NEXT_MULTI(step, inm) \
	/* struct in_multistep  step; */ \
	/* struct in_multi *inm; */ \
{ \
	if (((inm) = (step).i_inm) != NULL) \
		(step).i_inm = (inm)->inm_next; \
	else \
		while ((step).i_ia != NULL) { \
			(inm) = (step).i_ia->ia_multiaddrs; \
			(step).i_ia = (step).i_ia->ia_next; \
			if ((inm) != NULL) { \
				(step).i_inm = (inm)->inm_next; \
				break; \
			} \
		} \
}

#define IN_FIRST_MULTI(step, inm) \
	/* struct in_multistep step; */ \
	/* struct in_multi *inm; */ \
{ \
	(step).i_ia = in_ifaddr; \
	(step).i_inm = NULL; \
	IN_NEXT_MULTI((step), (inm)); \
}

int	in_ifinit __P((struct ifnet *,
	    struct in_ifaddr *, struct sockaddr_in *, int));
struct	in_multi *in_addmulti __P((struct in_addr *, struct ifnet *));
int	in_delmulti __P((struct in_multi *));
void	in_ifscrub __P((struct ifnet *, struct in_ifaddr *));
int	in_control __P((struct socket *, u_long, caddr_t, struct ifnet *));
#endif
