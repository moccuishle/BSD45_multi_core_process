/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 *	Virtual memory map module definitions.
 */

#ifndef	_VM_MAP_
#define	_VM_MAP_

/*
 *	Types defined:
 *
 *	vm_map_t		the high-level address map data structure.
 *	vm_map_entry_t		an entry in an address map.
 *	vm_map_version_t	a timestamp of a map, for use with vm_map_lookup
 */

/*
 *	Objects which live in maps may be either VM objects, or
 *	another map (called a "sharing map") which denotes read-write
 *	sharing with other maps.
 */

union vm_map_object {
	struct vm_object	*vm_object;	/* object object */
	struct vm_map		*share_map;	/* share map */
	struct vm_map		*sub_map;	/* belongs to another map */
};

/*
 *	Address map entries consist of start and end addresses,
 *	a VM object (or sharing map) and offset into that object,
 *	and user-exported inheritance and protection information.
 *	Also included is control information for virtual copy operations.
 */
/* 作用：虚拟地址区间描述符（VMA），描述一段映射的起止、权限与后备对象 */
struct vm_map_entry {
	/* vm_map_entry/prev：虚拟内存：map：链表条目；指向前一个节点 */
	struct vm_map_entry	*prev;		/* previous entry */
	/* vm_map_entry/next：虚拟内存：map：链表条目；指向下一个节点 */
	struct vm_map_entry	*next;		/* next entry */
	/* vm_offset_t/start：虚拟内存：对象内偏移：t；起始位置 */
	vm_offset_t		start;		/* start address */
	/* vm_offset_t/end：虚拟内存：对象内偏移：t；结束位置 */
	vm_offset_t		end;		/* end address */
	/* vm_map_object/object：虚拟内存：map：虚拟内存对象；虚拟内存对象 */
	union vm_map_object	object;		/* object I point to */
	/* vm_offset_t/offset：虚拟内存：对象内偏移：t；对象内偏移 */
	vm_offset_t		offset;		/* offset into object */
	/* is_a_map：虚拟内存子系统字段 boolean_t（类型 boolean_t）；is：a.out 头：map */
	boolean_t		is_a_map;	/* Is "object" a map? */
	/* is_sub_map：虚拟内存子系统字段 boolean_t（类型 boolean_t）；虚拟内存子系统字段
	 * is_sub_map（类型 boolean_t）
	 */
	boolean_t		is_sub_map;	/* Is "object" a submap? */
		/* Only in sharing maps: */
	/* copy_on_write：虚拟内存子系统字段 boolean_t（类型 boolean_t）；写时复制标记：on：写 */
	boolean_t		copy_on_write;	/* is data copy-on-write */
	/* needs_copy：虚拟内存子系统字段 boolean_t（类型 boolean_t）；needs：写时复制标记 */
	boolean_t		needs_copy;	/* does object need to be copied */
		/* Only in task maps: */
	/* vm_prot_t/protection：虚拟内存：prot：t；虚拟内存子系统字段 protection（类型 vm_prot_t） */
	vm_prot_t		protection;	/* protection code */
	/* vm_prot_t/max_protection：虚拟内存：prot：t；最大值：protection */
	vm_prot_t		max_protection;	/* maximum protection */
	/* vm_inherit_t/inheritance：虚拟内存：inherit：t；虚拟内存子系统字段 inheritance（类型 vm_inherit_t） */
	vm_inherit_t		inheritance;	/* inheritance */
	/* wired_count：锁定（ wired）页数：计数 */
	int			wired_count;	/* can be paged if = 0 */
};

/*
 *	Maps are doubly-linked lists of map entries, kept sorted
 *	by address.  A single hint is provided to start
 *	searches again from the last successful search,
 *	insertion, or removal.
 */
/* 作用：虚拟地址映射表，管理进程的一段VMA链表 */
struct vm_map {
	/* pmap/pmap：物理地址映射指针；物理地址映射指针 */
	struct pmap *		pmap;		/* Physical map */
	/* lock_data_t/lock：锁：数据区：t；锁 */
	lock_data_t		lock;		/* Lock for map data */
	/* vm_map_entry/header：虚拟内存：map：链表条目；虚拟内存管理字段 header（类型 struct） */
	struct vm_map_entry	header;		/* List of entries */
	/* nentries：虚拟内存管理字段 nentries（类型 int） */
	int			nentries;	/* Number of entries */
	/* vm_size_t/size：虚拟内存：对象/缓冲区大小：t；对象/缓冲区大小 */
	vm_size_t		size;		/* virtual size */
	/* is_main_map：虚拟内存管理字段 boolean_t（类型 boolean_t）；虚拟内存管理字段
	 * is_main_map（类型 boolean_t）
	 */
	boolean_t		is_main_map;	/* Am I a main map? */
	/* ref_count：引用计数：计数 */
	int			ref_count;	/* Reference count */
	/* simple_lock_data_t/ref_lock：simple：锁：数据区：t；引用计数：锁 */
	simple_lock_data_t	ref_lock;	/* Lock for ref_count field */
	/* vm_map_entry_t/hint：虚拟内存：map：链表条目：t；虚拟内存管理字段 hint（类型 vm_map_entry_t） */
	vm_map_entry_t		hint;		/* hint for quick lookups */
	/* simple_lock_data_t/hint_lock：simple：锁：数据区：t；hint：锁 */
	simple_lock_data_t	hint_lock;	/* lock for hint storage */
	/* vm_map_entry_t/first_free：虚拟内存：map：链表条目：t；首项：空闲标记 */
	vm_map_entry_t		first_free;	/* First free space hint */
	/* boolean_t/entries_pageable：虚拟内存管理字段 boolean_t（类型 boolean_t）；虚拟内存管理字段
	 * entries_pageable（类型 boolean_t）
	 */
	boolean_t		entries_pageable; /* map entries pageable?? */
	/* timestamp：虚拟内存管理字段 timestamp（类型 unsigned） */
	unsigned int		timestamp;	/* Version number */
#define	min_offset		header.start
#define max_offset		header.end
};

/*
 *	Map versions are used to validate a previous lookup attempt.
 *
 *	Since lookup operations may involve both a main map and
 *	a sharing map, it is necessary to have a timestamp from each.
 *	[If the main map timestamp has changed, the share_map and
 *	associated timestamp are no longer valid; the map version
 *	does not include a reference for the imbedded share_map.]
 */
/* 作用：匿名结构体，用于把相关字段组合成一个局部数据单位 */
typedef struct {
	/* main_timestamp：虚拟内存子系统字段 main_timestamp（类型 int） */
	int		main_timestamp;
	/* vm_map_t/share_map：虚拟内存：map：t；虚拟内存子系统字段 share_map（类型 vm_map_t） */
	vm_map_t	share_map;
	/* share_timestamp：虚拟内存子系统字段 share_timestamp（类型 int） */
	int		share_timestamp;
} vm_map_version_t;

/*
 *	Macros:		vm_map_lock, etc.
 *	Function:
 *		Perform locking on the data portion of a map.
 */

#include <sys/kprocess.h>	/* XXX for curproc and p_pid */

#define	vm_map_lock_drain_interlock(map) { \
	lockmgr(&(map)->lock, LK_DRAIN|LK_INTERLOCK, \
		&(map)->ref_lock, curproc); \
	(map)->timestamp++; \
}
#ifdef DIAGNOSTIC
#define	vm_map_lock(map) { \
	if (lockmgr(&(map)->lock, LK_EXCLUSIVE, (void *)0, curproc) != 0) { \
		panic("vm_map_lock: failed to get lock"); \
	} \
	(map)->timestamp++; \
}
#else
#define	vm_map_lock(map) { \
	lockmgr(&(map)->lock, LK_EXCLUSIVE, (void *)0, curproc); \
	(map)->timestamp++; \
}
#endif /* DIAGNOSTIC */
#define	vm_map_unlock(map) \
		lockmgr(&(map)->lock, LK_RELEASE, (void *)0, curproc)
#define	vm_map_lock_read(map) \
		lockmgr(&(map)->lock, LK_SHARED, (void *)0, curproc)
#define	vm_map_unlock_read(map) \
		lockmgr(&(map)->lock, LK_RELEASE, (void *)0, curproc)
#define vm_map_set_recursive(map) { \
	simple_lock(&(map)->lk_interlock); \
	(map)->lk_flags |= LK_CANRECURSE; \
	simple_unlock(&(map)->lk_interlock); \
}
#define vm_map_clear_recursive(map) { \
	simple_lock(&(map)->lk_interlock); \
	(map)->lk_flags &= ~LK_CANRECURSE; \
	simple_unlock(&(map)->lk_interlock); \
}
/*
 *	Functions implemented as macros
 */
#define		vm_map_min(map)		((map)->min_offset)
#define		vm_map_max(map)		((map)->max_offset)
#define		vm_map_pmap(map)	((map)->pmap)

/* XXX: number of kernel maps and entries to statically allocate */
#define MAX_KMAP	10
#define	MAX_KMAPENT	500

#ifdef KERNEL
boolean_t	 vm_map_check_protection __P((vm_map_t,
		    vm_offset_t, vm_offset_t, vm_prot_t));
int		 vm_map_copy __P((vm_map_t, vm_map_t, vm_offset_t,
		    vm_size_t, vm_offset_t, boolean_t, boolean_t));
void		 vm_map_copy_entry __P((vm_map_t,
		    vm_map_t, vm_map_entry_t, vm_map_entry_t));
struct pmap;
vm_map_t	 vm_map_create __P((struct pmap *,
		    vm_offset_t, vm_offset_t, boolean_t));
void		 vm_map_deallocate __P((vm_map_t));
int		 vm_map_delete __P((vm_map_t, vm_offset_t, vm_offset_t));
vm_map_entry_t	 vm_map_entry_create __P((vm_map_t));
void		 vm_map_entry_delete __P((vm_map_t, vm_map_entry_t));
void		 vm_map_entry_dispose __P((vm_map_t, vm_map_entry_t));
void		 vm_map_entry_unwire __P((vm_map_t, vm_map_entry_t));
int		 vm_map_find __P((vm_map_t, vm_object_t,
		    vm_offset_t, vm_offset_t *, vm_size_t, boolean_t));
int		 vm_map_findspace __P((vm_map_t,
		    vm_offset_t, vm_size_t, vm_offset_t *));
int		 vm_map_inherit __P((vm_map_t,
		    vm_offset_t, vm_offset_t, vm_inherit_t));
void		 vm_map_init __P((struct vm_map *,
		    vm_offset_t, vm_offset_t, boolean_t));
int		 vm_map_insert __P((vm_map_t,
		    vm_object_t, vm_offset_t, vm_offset_t, vm_offset_t));
int		 vm_map_lookup __P((vm_map_t *, vm_offset_t, vm_prot_t,
		    vm_map_entry_t *, vm_object_t *, vm_offset_t *, vm_prot_t *,
		    boolean_t *, boolean_t *));
void		 vm_map_lookup_done __P((vm_map_t, vm_map_entry_t));
boolean_t	 vm_map_lookup_entry __P((vm_map_t,
		    vm_offset_t, vm_map_entry_t *));
int		 vm_map_pageable __P((vm_map_t,
		    vm_offset_t, vm_offset_t, boolean_t));
int		 vm_map_clean __P((vm_map_t,
		    vm_offset_t, vm_offset_t, boolean_t, boolean_t));
void		 vm_map_print __P((vm_map_t, boolean_t));
int		 vm_map_protect __P((vm_map_t,
		    vm_offset_t, vm_offset_t, vm_prot_t, boolean_t));
void		 vm_map_reference __P((vm_map_t));
int		 vm_map_remove __P((vm_map_t, vm_offset_t, vm_offset_t));
void		 vm_map_simplify __P((vm_map_t, vm_offset_t));
void		 vm_map_simplify_entry __P((vm_map_t, vm_map_entry_t));
void		 vm_map_startup __P((void));
int		 vm_map_submap __P((vm_map_t,
		    vm_offset_t, vm_offset_t, vm_map_t));
#endif

/* ================= split from kernel/sys/usermode.c (S534) ================= */
unsigned switch_pd_for(struct process *p);
int free_address_space(unsigned pdpa, const char *tag);
int as_pending_count(void);
/* S574-B: run one safe point now and return how many were reclaimed. */
int as_pending_drain(void);
/* S574-B: monitor experiment switch; nonzero holds the drain back. */
extern volatile int as_drain_off;
/* S574-B: monitor experiment helper; N injected address-space releases. */
int as_fill_queue(int n);
unsigned user_pd_create(void);
int user_map(unsigned pdpa, unsigned va, unsigned pa);
int user_copy_noswitch(unsigned pdpa, unsigned va, void *kbuf, unsigned n, int touser);
int user_map_prot(unsigned pdpa, unsigned va, unsigned pa, int prot);
int user_map_if_absent(unsigned pdpa, unsigned va, unsigned pa, int prot);
void user_unmap(unsigned pdpa, unsigned va);
void user_map_shared(unsigned pdpa, unsigned va, unsigned pa, int prot);
void user_unmap_shared(unsigned pdpa, unsigned va);
void * user_scratch_window(unsigned pa);
unsigned user_getpa(unsigned pdpa, unsigned va);
struct kvma * vma_alloc(struct process *p);
struct kvma * vma_find(struct process *p, unsigned addr);
int vma_overlaps(struct process *p, unsigned start, unsigned len);
unsigned copy_address_space_cow(unsigned srcpd);
void user_layout_init(void);
int pd_shared_with_other(unsigned pdpa, struct process *self);

#endif /* _VM_MAP_ */
