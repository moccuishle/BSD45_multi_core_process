/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * Pager routine interface definition.
 * For BSD we use a cleaner version of the internal pager interface.
 */

#ifndef	_VM_PAGER_
#define	_VM_PAGER_

TAILQ_HEAD(pagerlst, pager_struct);

/* 作用：分页器对象，描述一个后备存储来源 */
struct	pager_struct {
	/* TAILQ_ENTRY/pager_struct/pg_list：虚拟内存子系统字段 TAILQ_ENTRY（类型
	 * TAILQ_ENTRY(pager_struct)）；虚拟内存子系统字段 pager_struct（类型
	 * TAILQ_ENTRY(pager_struct)）；pg：链表
	 */
	TAILQ_ENTRY(pager_struct) pg_list;	/* links for list management */
	/* pg_handle：虚拟内存子系统字段 caddr_t（类型 caddr_t）；虚拟内存子系统字段 pg_handle（类型
	 * caddr_t）
	 */
	caddr_t			  pg_handle;	/* ext. handle (vp, dev, fp) */
	/* pg_type：pg：类型 */
	int			  pg_type;	/* type of pager */
	/* pg_flags：pg：标志位集合 */
	int			  pg_flags;	/* flags */
	/* pagerops/pg_ops：虚拟内存子系统字段 pagerops（类型 struct）；虚拟内存子系统字段 pg_ops（类型 struct） */
	struct pagerops		  *pg_ops;	/* pager operations */
	/* pg_data：pg：数据区 */
	void			  *pg_data;	/* private pager data */
};

/* pager types */
#define PG_DFLT		-1
#define	PG_SWAP		0
#define	PG_VNODE	1
#define PG_DEVICE	2

/* flags */
#define PG_CLUSTERGET	1
#define PG_CLUSTERPUT	2

/* 作用：分页器操作函数表 */
struct	pagerops {
	/* pgo_init：函数指针：pgo：初始化（虚拟内存子系统回调） */
	void		(*pgo_init)		/* Initialize pager. */
			    __P((void));
	/* pgo_alloc：函数指针：pgo_alloc（虚拟内存子系统回调） */
	vm_pager_t	(*pgo_alloc)		/* Allocate pager. */
			    __P((caddr_t, vm_size_t, vm_prot_t, vm_offset_t));
	/* pgo_dealloc：函数指针：pgo_dealloc（虚拟内存子系统回调） */
	void		(*pgo_dealloc)		/* Disassociate. */
			    __P((vm_pager_t));
	/* pgo_getpages：函数指针：pgo_getpages（虚拟内存子系统回调） */
	int		(*pgo_getpages)		/* Get (read) page. */
			    __P((vm_pager_t, vm_page_t *, int, boolean_t));
	/* pgo_putpages：函数指针：pgo_putpages（虚拟内存子系统回调） */
	int		(*pgo_putpages)		/* Put (write) page. */
			    __P((vm_pager_t, vm_page_t *, int, boolean_t));
	/* pgo_haspage：函数指针：pgo_haspage（虚拟内存子系统回调） */
	boolean_t  	(*pgo_haspage)		/* Does pager have page? */
			    __P((vm_pager_t, vm_offset_t));
	/* pgo_cluster：函数指针：pgo_cluster（虚拟内存子系统回调） */
	void		(*pgo_cluster)		/* Return range of cluster. */
			    __P((vm_pager_t, vm_offset_t,
				 vm_offset_t *, vm_offset_t *));
};

/*
 * get/put return values
 * OK	 operation was successful
 * BAD	 specified data was out of the accepted range
 * FAIL	 specified data was in range, but doesn't exist
 * PEND	 operations was initiated but not completed
 * ERROR error while accessing data that is in range and exists
 * AGAIN temporary resource shortage prevented operation from happening
 */
#define	VM_PAGER_OK	0
#define	VM_PAGER_BAD	1
#define	VM_PAGER_FAIL	2
#define	VM_PAGER_PEND	3
#define	VM_PAGER_ERROR	4
#define VM_PAGER_AGAIN	5

#ifdef KERNEL
extern struct pagerops *dfltpagerops;

vm_pager_t	 vm_pager_allocate
		    __P((int, caddr_t, vm_size_t, vm_prot_t, vm_offset_t));
vm_page_t	 vm_pager_atop __P((vm_offset_t));
void		 vm_pager_cluster
		    __P((vm_pager_t, vm_offset_t,
			 vm_offset_t *, vm_offset_t *));
void		 vm_pager_clusternull
		    __P((vm_pager_t, vm_offset_t,
			 vm_offset_t *, vm_offset_t *));
void		 vm_pager_deallocate __P((vm_pager_t));
int		 vm_pager_get_pages
		    __P((vm_pager_t, vm_page_t *, int, boolean_t));
boolean_t	 vm_pager_has_page __P((vm_pager_t, vm_offset_t));
void		 vm_pager_init __P((void));
vm_pager_t	 vm_pager_lookup __P((struct pagerlst *, caddr_t));
vm_offset_t	 vm_pager_map_pages __P((vm_page_t *, int, boolean_t));
int		 vm_pager_put_pages
		    __P((vm_pager_t, vm_page_t *, int, boolean_t));
void		 vm_pager_sync __P((void));
void		 vm_pager_unmap_pages __P((vm_offset_t, int));

#define vm_pager_cancluster(p, b)	((p)->pg_flags & (b))

/*
 * XXX compat with old interface
 */
int		 vm_pager_get __P((vm_pager_t, vm_page_t, boolean_t));
int		 vm_pager_put __P((vm_pager_t, vm_page_t, boolean_t));
#endif

#endif	/* _VM_PAGER_ */
