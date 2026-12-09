/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * Definitions for the kernel part of DVMRP,
 * a Distance-Vector Multicast Routing Protocol.
 * (See RFC-1075.)
 *
 * Written by David Waitzman, BBN Labs, August 1988.
 * Modified by Steve Deering, Stanford, February 1989.
 *
 * MROUTING 1.0
 */


/*
 * DVMRP-specific setsockopt commands.
 */
#define	DVMRP_INIT	100
#define	DVMRP_DONE	101
#define	DVMRP_ADD_VIF	102
#define	DVMRP_DEL_VIF	103
#define	DVMRP_ADD_LGRP	104
#define	DVMRP_DEL_LGRP	105
#define	DVMRP_ADD_MRT	106
#define	DVMRP_DEL_MRT	107


/*
 * Types and macros for handling bitmaps with one bit per virtual interface.
 */
#define	MAXVIFS 32
typedef u_long vifbitmap_t;
typedef u_short vifi_t;		/* type of a vif index */

#define	VIFM_SET(n, m)		((m) |= (1 << (n)))
#define	VIFM_CLR(n, m)		((m) &= ~(1 << (n)))
#define	VIFM_ISSET(n, m)	((m) & (1 << (n)))
#define	VIFM_CLRALL(m)		((m) = 0x00000000)
#define	VIFM_COPY(mfrom, mto)	((mto) = (mfrom))
#define	VIFM_SAME(m1, m2)	((m1) == (m2))


/*
 * Agument structure for DVMRP_ADD_VIF.
 * (DVMRP_DEL_VIF takes a single vifi_t argument.)
 */
/* 作用：虚拟接口控制消息 */
struct vifctl {
	/* vifi_t/vifc_vifi：网络协议栈字段 vifi_t（类型 vifi_t）；网络协议栈字段 vifc_vifi（类型 vifi_t） */
	vifi_t	    vifc_vifi;	    	/* the index of the vif to be added */
	/* u_char/vifc_flags：网络协议栈字段 u_char（类型 u_char）；vifc：标志位集合 */
	u_char	    vifc_flags;     	/* VIFF_ flags defined below */
	/* u_char/vifc_threshold：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 vifc_threshold（类型 u_char） */
	u_char	    vifc_threshold; 	/* min ttl required to forward on vif */
	/* in_addr/vifc_lcl_addr：in：地址；vifc：lcl：地址 */
	struct	in_addr vifc_lcl_addr;	/* local interface address */
	/* in_addr/vifc_rmt_addr：in：地址；vifc：rmt：地址 */
	struct	in_addr vifc_rmt_addr;	/* remote address (tunnels only) */
};

#define	VIFF_TUNNEL	0x1		/* vif represents a tunnel end-point */


/*
 * Argument structure for DVMRP_ADD_LGRP and DVMRP_DEL_LGRP.
 */
/* 作用：组播组成员关系控制消息 */
struct lgrplctl {
	/* vifi_t/lgc_vifi：网络协议栈字段 vifi_t（类型 vifi_t）；网络协议栈字段 lgc_vifi（类型 vifi_t） */
	vifi_t	lgc_vifi;
	/* in_addr/lgc_gaddr：in：地址；网络协议栈字段 lgc_gaddr（类型 struct） */
	struct	in_addr lgc_gaddr;
};


/*
 * Argument structure for DVMRP_ADD_MRT.
 * (DVMRP_DEL_MRT takes a single struct in_addr argument, containing origin.)
 */
/* 作用：组播路由控制消息 */
struct mrtctl {
	/* in_addr/mrtc_origin：in：地址；网络协议栈字段 mrtc_origin（类型 struct） */
	struct	in_addr mrtc_origin;	/* subnet origin of multicasts */
	/* in_addr/mrtc_originmask：in：地址；网络协议栈字段 mrtc_originmask（类型 struct） */
	struct	in_addr mrtc_originmask; /* subnet mask for origin */
	/* vifi_t/mrtc_parent：网络协议栈字段 vifi_t（类型 vifi_t）；mrtc：父节点 */
	vifi_t	mrtc_parent;    	/* incoming vif */
	/* vifbitmap_t/mrtc_children：网络协议栈字段 vifbitmap_t（类型 vifbitmap_t）；mrtc：子节点链表 */
	vifbitmap_t mrtc_children;	/* outgoing children vifs */
	/* vifbitmap_t/mrtc_leaves：网络协议栈字段 vifbitmap_t（类型 vifbitmap_t）；网络协议栈字段 mrtc_leaves（类型 vifbitmap_t） */
	vifbitmap_t mrtc_leaves;	/* subset of outgoing children vifs */
};


#ifdef KERNEL

/*
 * The kernel's virtual-interface structure.
 */
/* 作用：组播虚拟接口状态 */
struct vif {
	/* u_char/v_flags：网络协议栈字段 u_char（类型 u_char）；vnode：标志位集合 */
	u_char	v_flags;		/* VIFF_ flags defined above */
	/* u_char/v_threshold：网络协议栈字段 u_char（类型 u_char）；vnode：threshold */
	u_char	v_threshold;		/* min ttl required to forward on vif */
	/* in_addr/v_lcl_addr：in：地址；vnode：lcl：地址 */
	struct	in_addr v_lcl_addr;	/* local interface address */
	/* in_addr/v_rmt_addr：in：地址；vnode：rmt：地址 */
	struct	in_addr v_rmt_addr;	/* remote address (tunnels only) */
	/* ifnet/v_ifp：网络协议栈字段 ifnet（类型 struct）；vnode：网络接口指针 */
	struct	ifnet  *v_ifp;		/* pointer to interface */
	/* in_addr/v_lcl_grps：in：地址；vnode：lcl：grps */
	struct	in_addr *v_lcl_grps;	/* list of local grps (phyints only) */
	/* v_lcl_grps_max：vnode：lcl：grps：最大值 */
	int	v_lcl_grps_max;		/* malloc'ed number of v_lcl_grps */
	/* v_lcl_grps_n：vnode：lcl：grps：n */
	int	v_lcl_grps_n;		/* used number of v_lcl_grps */
	/* u_long/v_cached_group：u：超长名称计数；vnode：cached：group */
	u_long	v_cached_group;		/* last grp looked-up (phyints only) */
	/* v_cached_result：vnode：cached：结果 */
	int	v_cached_result;	/* last look-up result (phyints only) */
};

/*
 * The kernel's multicast route structure.
 */
/* 作用：组播路由表条目 */
struct mrt {
	/* in_addr/mrt_origin：in：地址；网络协议栈字段 mrt_origin（类型 struct） */
	struct	in_addr mrt_origin;	/* subnet origin of multicasts */
	/* in_addr/mrt_originmask：in：地址；网络协议栈字段 mrt_originmask（类型 struct） */
	struct	in_addr mrt_originmask;	/* subnet mask for origin */
	/* vifi_t/mrt_parent：网络协议栈字段 vifi_t（类型 vifi_t）；mrt：父节点 */
	vifi_t	mrt_parent;    		/* incoming vif */
	/* vifbitmap_t/mrt_children：网络协议栈字段 vifbitmap_t（类型 vifbitmap_t）；mrt：子节点链表 */
	vifbitmap_t mrt_children;	/* outgoing children vifs */
	/* vifbitmap_t/mrt_leaves：网络协议栈字段 vifbitmap_t（类型 vifbitmap_t）；网络协议栈字段 mrt_leaves（类型 vifbitmap_t） */
	vifbitmap_t mrt_leaves;		/* subset of outgoing children vifs */
	/* mrt/mrt_next：网络协议栈字段 mrt（类型 struct）；mrt：指向下一个节点 */
	struct	mrt *mrt_next;		/* forward link */
};


#define	MRTHASHSIZ	64
#if (MRTHASHSIZ & (MRTHASHSIZ - 1)) == 0	  /* from sys:route.h */
#define	MRTHASHMOD(h)	((h) & (MRTHASHSIZ - 1))
#else
#define	MRTHASHMOD(h)	((h) % MRTHASHSIZ)
#endif

/*
 * The kernel's multicast routing statistics.
 */
/* 作用：组播路由统计 */
struct mrtstat {
	/* u_long/mrts_mrt_lookups：u：超长名称计数；网络协议栈字段 mrts_mrt_lookups（类型 u_long） */
	u_long	mrts_mrt_lookups;	/* # multicast route lookups */
	/* u_long/mrts_mrt_misses：u：超长名称计数；网络协议栈字段 mrts_mrt_misses（类型 u_long） */
	u_long	mrts_mrt_misses;	/* # multicast route cache misses */
	/* u_long/mrts_grp_lookups：u：超长名称计数；网络协议栈字段 mrts_grp_lookups（类型 u_long） */
	u_long	mrts_grp_lookups;	/* # group address lookups */
	/* u_long/mrts_grp_misses：u：超长名称计数；网络协议栈字段 mrts_grp_misses（类型 u_long） */
	u_long	mrts_grp_misses;	/* # group address cache misses */
	/* u_long/mrts_no_route：u：超长名称计数；网络协议栈字段 mrts_no_route（类型 u_long） */
	u_long	mrts_no_route;		/* no route for packet's origin */
	/* u_long/mrts_bad_tunnel：u：超长名称计数；网络协议栈字段 mrts_bad_tunnel（类型 u_long） */
	u_long	mrts_bad_tunnel;	/* malformed tunnel options */
	/* u_long/mrts_cant_tunnel：u：超长名称计数；网络协议栈字段 mrts_cant_tunnel（类型 u_long） */
	u_long	mrts_cant_tunnel;	/* no room for tunnel options */
	/* u_long/mrts_wrong_if：u：超长名称计数；mrts：wrong：网络接口 */
	u_long	mrts_wrong_if;		/* arrived on the wrong interface */
};


int	ip_mrouter_cmd __P((int, struct socket *, struct mbuf *));
int	ip_mrouter_done __P((void));

#endif /* KERNEL */
