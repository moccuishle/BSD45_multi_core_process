/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * Structure per communications domain.
 */

/*
 * Forward structure declarations for function prototypes [sic].
 */
struct	mbuf;

/* 作用：协议域（地址族），登记该域的协议与初始化函数 */
struct	domain {
	/* dom_family：dom：地址族 */
	int	dom_family;		/* AF_xxx */
	/* dom_name：dom：名称字符串 */
	char	*dom_name;
	/* dom_init：函数指针：dom：初始化（系统接口定义回调） */
	void	(*dom_init)		/* initialize domain data structures */
		__P((void));
	/* dom_externalize：函数指针：dom_externalize（系统接口定义回调） */
	int	(*dom_externalize)	/* externalize access rights */
		__P((struct mbuf *));
	/* dom_dispose：函数指针：dom_dispose（系统接口定义回调） */
	int	(*dom_dispose)		/* dispose of internalized rights */
		__P((struct mbuf *));
	/* protosw/dom_protosw/dom_protoswNPROTOSW：系统接口定义字段 protosw（类型
	 * struct）；系统接口定义字段 dom_protosw（类型 struct）；系统接口定义字段
	 * dom_protoswNPROTOSW（类型 struct）
	 */
	struct	protosw *dom_protosw, *dom_protoswNPROTOSW;
	/* domain/dom_next：协议域；dom：指向下一个节点 */
	struct	domain *dom_next;
	/* dom_rtattach：函数指针：dom_rtattach（系统接口定义回调） */
	int	(*dom_rtattach)		/* initialize routing table */
		__P((void **, int));
	/* dom_rtoffset：系统接口定义字段 dom_rtoffset（类型 int） */
	int	dom_rtoffset;		/* an arg to rtattach, in bits */
	/* dom_maxrtkey：系统接口定义字段 dom_maxrtkey（类型 int） */
	int	dom_maxrtkey;		/* for routing layer */
};

#ifdef KERNEL
struct	domain *domains;
#endif
