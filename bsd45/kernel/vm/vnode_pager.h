/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

#ifndef	_VNODE_PAGER_
#define	_VNODE_PAGER_	1

/*
 * VNODE pager private data.
 */
/* 作用：vnode 分页器状态，把文件页映射到内存 */
struct vnpager {
	/* vnp_flags：vnp：标志位集合 */
	int		vnp_flags;	/* flags */
	/* vnode/vnp_vp：虚拟内存子系统字段 vnode（类型 struct）；vnp：vnode 指针 */
	struct vnode	*vnp_vp;	/* vnode */
	/* vm_size_t/vnp_size：虚拟内存：对象/缓冲区大小：t；vnp：对象/缓冲区大小 */
	vm_size_t	vnp_size;	/* vnode current size */
};
typedef struct vnpager	*vn_pager_t;

#define VN_PAGER_NULL	((vn_pager_t)0)

#define	VNP_PAGING	0x01		/* vnode used for pageout */
#define VNP_CACHED	0x02		/* vnode is cached */

#endif	/* _VNODE_PAGER_ */
