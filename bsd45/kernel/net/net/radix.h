/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

#ifndef _RADIX_H_
#define	_RADIX_H_

/*
 * Radix search tree node layout.
 */

/* 作用：radix 树（PATRICIA trie）节点，用于路由表查找 */
struct radix_node {
	/* radix_mask/rn_mklist：radix：位掩码；网络协议栈字段 rn_mklist（类型 struct） */
	struct	radix_mask *rn_mklist;	/* list of masks contained in subtree */
	/* radix_node/rn_p：网络协议栈字段 radix_node（类型 struct）；rn：指针 */
	struct	radix_node *rn_p;	/* parent */
	/* rn_b：网络协议栈字段 rn_b（类型 short） */
	short	rn_b;			/* bit offset; -1-index(netmask) */
	/* rn_bmask：网络协议栈字段 rn_bmask（类型 char） */
	char	rn_bmask;		/* node: mask for bit test*/
	/* u_char/rn_flags：网络协议栈字段 u_char（类型 u_char）；rn：标志位集合 */
	u_char	rn_flags;		/* enumerated next */
#define RNF_NORMAL	1		/* leaf contains normal route */
#define RNF_ROOT	2		/* leaf is root leaf for tree */
#define RNF_ACTIVE	4		/* This node is alive (for rtfree) */
	union {
		/* 作用：匿名结构体，用于把相关字段组合成一个局部数据单位 */
		struct {			/* leaf only data: */
			/* caddr_t/rn_Key：网络协议栈字段 caddr_t（类型 caddr_t）；网络协议栈字段 rn_Key（类型 caddr_t） */
			caddr_t	rn_Key;	/* object of search */
			/* caddr_t/rn_Mask：网络协议栈字段 caddr_t（类型 caddr_t）；网络协议栈字段 rn_Mask（类型 caddr_t） */
			caddr_t	rn_Mask;	/* netmask, if present */
			/* radix_node/rn_Dupedkey：网络协议栈字段 radix_node（类型 struct）；网络协议栈字段 rn_Dupedkey（类型 struct） */
			struct	radix_node *rn_Dupedkey;
		} rn_leaf;
		/* 作用：匿名结构体，用于把相关字段组合成一个局部数据单位 */
		struct {			/* node only data: */
			/* rn_Off：网络协议栈字段 rn_Off（类型 int） */
			int	rn_Off;		/* where to start compare */
			/* radix_node/rn_L：网络协议栈字段 radix_node（类型 struct）；网络协议栈字段 rn_L（类型 struct） */
			struct	radix_node *rn_L;/* progeny */
			/* radix_node/rn_R：网络协议栈字段 radix_node（类型 struct）；网络协议栈字段 rn_R（类型 struct） */
			struct	radix_node *rn_R;/* progeny */
		}rn_node;
	}		rn_u;
#ifdef RN_DEBUG
	int rn_info;
	/* radix_node/rn_twin：网络协议栈字段 radix_node（类型 struct）；网络协议栈字段 rn_twin（类型 struct） */
	struct radix_node *rn_twin;
	/* radix_node/rn_ybro：网络协议栈字段 radix_node（类型 struct）；网络协议栈字段 rn_ybro（类型 struct） */
	struct radix_node *rn_ybro;
#endif
};

#define rn_dupedkey rn_u.rn_leaf.rn_Dupedkey
#define rn_key rn_u.rn_leaf.rn_Key
#define rn_mask rn_u.rn_leaf.rn_Mask
#define rn_off rn_u.rn_node.rn_Off
#define rn_l rn_u.rn_node.rn_L
#define rn_r rn_u.rn_node.rn_R

/*
 * Annotations to tree concerning potential routes applying to subtrees.
 */

extern struct radix_mask {
	short	rm_b;			/* bit offset; -1-index(netmask) */
	char	rm_unused;		/* cf. rn_bmask */
	u_char	rm_flags;		/* cf. rn_flags */
	struct	radix_mask *rm_mklist;	/* more masks to try */
	union	{
		caddr_t	rmu_mask;		/* the mask */
		struct	radix_node *rmu_leaf;	/* for normal routes */
	}	rm_rmu;
	int	rm_refs;		/* # of references to this struct */
} *rn_mkfreelist;

#define rm_mask rm_rmu.rmu_mask
#define rm_leaf rm_rmu.rmu_leaf		/* extra field would make 32 bytes */

#define MKGet(m) {\
	if (rn_mkfreelist) {\
		m = rn_mkfreelist; \
		rn_mkfreelist = (m)->rm_mklist; \
	} else \
		R_Malloc(m, struct radix_mask *, sizeof (*(m))); }\

#define MKFree(m) { (m)->rm_mklist = rn_mkfreelist; rn_mkfreelist = (m);}

/* 作用：radix 树头，管理根、掩码列表与操作函数 */
struct radix_node_head {
	/* radix_node/rnh_treetop：网络协议栈字段 radix_node（类型 struct）；网络协议栈字段 rnh_treetop（类型 struct） */
	struct	radix_node *rnh_treetop;
	/* rnh_addrsize：网络协议栈字段 rnh_addrsize（类型 int） */
	int	rnh_addrsize;		/* permit, but not require fixed keys */
	/* rnh_pktsize：网络协议栈字段 rnh_pktsize（类型 int） */
	int	rnh_pktsize;		/* permit, but not require fixed keys */
	/* rnh_addaddr：函数指针：rnh_addaddr（网络协议栈回调） */
	struct	radix_node *(*rnh_addaddr)	/* add based on sockaddr */
		__P((void *v, void *mask,
		     struct radix_node_head *head, struct radix_node nodes[]));
	/* rnh_addpkt：函数指针：rnh_addpkt（网络协议栈回调） */
	struct	radix_node *(*rnh_addpkt)	/* add based on packet hdr */
		__P((void *v, void *mask,
		     struct radix_node_head *head, struct radix_node nodes[]));
	/* rnh_deladdr：函数指针：rnh_deladdr（网络协议栈回调） */
	struct	radix_node *(*rnh_deladdr)	/* remove based on sockaddr */
		__P((void *v, void *mask, struct radix_node_head *head));
	/* rnh_delpkt：函数指针：rnh_delpkt（网络协议栈回调） */
	struct	radix_node *(*rnh_delpkt)	/* remove based on packet hdr */
		__P((void *v, void *mask, struct radix_node_head *head));
	/* rnh_matchaddr：函数指针：rnh_matchaddr（网络协议栈回调） */
	struct	radix_node *(*rnh_matchaddr)	/* locate based on sockaddr */
		__P((void *v, struct radix_node_head *head));
	/* rnh_lookup：函数指针：rnh_lookup（网络协议栈回调） */
	struct	radix_node *(*rnh_lookup)	/* locate based on sockaddr */
		__P((void *v, void *mask, struct radix_node_head *head));
	/* rnh_matchpkt：函数指针：rnh_matchpkt（网络协议栈回调） */
	struct	radix_node *(*rnh_matchpkt)	/* locate based on packet hdr */
		__P((void *v, struct radix_node_head *head));
	/* rnh_walktree：函数指针：rnh_walktree（网络协议栈回调） */
	int	(*rnh_walktree)			/* traverse tree */
		__P((struct radix_node_head *head, int (*f)(), void *w));
	/* radix_node/rnh_nodes：网络协议栈字段 radix_node（类型 struct）；网络协议栈字段 rnh_nodes（类型 struct） */
	struct	radix_node rnh_nodes[3];	/* empty tree for common case */
};


#ifndef KERNEL
#define Bcmp(a, b, n) bcmp(((char *)(a)), ((char *)(b)), (n))
#define Bcopy(a, b, n) bcopy(((char *)(a)), ((char *)(b)), (unsigned)(n))
#define Bzero(p, n) bzero((char *)(p), (int)(n));
#define R_Malloc(p, t, n) (p = (t) malloc((unsigned int)(n)))
#define Free(p) free((char *)p);
#else
#define Bcmp(a, b, n) bcmp(((caddr_t)(a)), ((caddr_t)(b)), (unsigned)(n))
#define Bcopy(a, b, n) bcopy(((caddr_t)(a)), ((caddr_t)(b)), (unsigned)(n))
#define Bzero(p, n) bzero((caddr_t)(p), (unsigned)(n));
#define R_Malloc(p, t, n) (p = (t) malloc((unsigned long)(n), M_RTABLE, M_DONTWAIT))
#define Free(p) free((caddr_t)p, M_RTABLE);
#endif /*KERNEL*/

void	 rn_init __P((void));
int	 rn_inithead __P((void **, int));
int	 rn_refines __P((void *, void *));
int	 rn_walktree __P((struct radix_node_head *, int (*)(), void *));
struct radix_node
	 *rn_addmask __P((void *, int, int)),
	 *rn_addroute __P((void *, void *, struct radix_node_head *,
			struct radix_node [2])),
	 *rn_delete __P((void *, void *, struct radix_node_head *)),
	 *rn_insert __P((void *, struct radix_node_head *, int *,
			struct radix_node [2])),
	 *rn_match __P((void *, struct radix_node_head *)),
	 *rn_newpair __P((void *, int, struct radix_node[2])),
	 *rn_search __P((void *, struct radix_node *)),
	 *rn_search_m __P((void *, struct radix_node *, void *));

#endif /* _RADIX_H_ */
