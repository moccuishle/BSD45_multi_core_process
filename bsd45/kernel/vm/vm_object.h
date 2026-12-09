/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 *	Virtual memory object module definitions.
 */

#ifndef	_VM_OBJECT_
#define	_VM_OBJECT_

#include <vm/vm_page.h>
#include <vm/vm_pager.h>

/*
 *	Types defined:
 *
 *	vm_object_t		Virtual memory object.
 */

/* 作用：虚拟内存对象，抽象页缓存与后备存储 */
struct vm_object {
	/* pglist/memq：虚拟内存管理字段 pglist（类型 struct）；虚拟内存管理字段 memq（类型 struct） */
	struct pglist		memq;		/* Resident memory */
	/* TAILQ_ENTRY/vm_object/object_list：虚拟内存管理字段 TAILQ_ENTRY（类型
	 * TAILQ_ENTRY(vm_object)）；虚拟内存：虚拟内存对象；虚拟内存对象：链表
	 */
	TAILQ_ENTRY(vm_object)	object_list;	/* list of all objects */
	/* flags：虚拟内存管理字段 u_short（类型 u_short）；标志位集合 */
	u_short			flags;		/* see below */
	/* u_short/paging_in_progress：虚拟内存管理字段 u_short（类型 u_short）；虚拟内存管理字段
	 * paging_in_progress（类型 u_short）
	 */
	u_short			paging_in_progress; /* Paging (in or out) so
						    don't collapse or destroy */
	/* simple_lock_data_t/Lock：simple：锁：数据区：t；虚拟内存管理字段 Lock（类型 simple_lock_data_t） */
	simple_lock_data_t	Lock;		/* Synchronization */
	/* ref_count：引用计数：计数 */
	int			ref_count;	/* How many refs?? */
	/* vm_size_t/size：虚拟内存：对象/缓冲区大小：t；对象/缓冲区大小 */
	vm_size_t		size;		/* Object size */
	/* resident_page_count：驻留页数：页指针：计数 */
	int			resident_page_count;
						/* number of resident pages */
	/* vm_object/copy：虚拟内存：虚拟内存对象；写时复制标记 */
	struct vm_object	*copy;		/* Object that holds copies of
						   my changed pages */
	/* vm_pager_t/pager：虚拟内存：pager：t；虚拟内存管理字段 pager（类型 vm_pager_t） */
	vm_pager_t		pager;		/* Where to get data */
	/* vm_offset_t/paging_offset：虚拟内存：对象内偏移：t；paging：对象内偏移 */
	vm_offset_t		paging_offset;	/* Offset into paging space */
	/* vm_object/shadow：虚拟内存：虚拟内存对象；影子对象 */
	struct vm_object	*shadow;	/* My shadow */
	/* vm_offset_t/shadow_offset：虚拟内存：对象内偏移：t；影子对象：对象内偏移 */
	vm_offset_t		shadow_offset;	/* Offset in shadow */
	/* TAILQ_ENTRY/vm_object/cached_list：虚拟内存管理字段 TAILQ_ENTRY（类型
	 * TAILQ_ENTRY(vm_object)）；虚拟内存：虚拟内存对象；cached：链表
	 */
	TAILQ_ENTRY(vm_object)	cached_list;	/* for persistence */
};
/*
 * Flags
 */
#define OBJ_CANPERSIST	0x0001	/* allow to persist */
#define OBJ_INTERNAL	0x0002	/* internally created object */
#define OBJ_ACTIVE	0x0004	/* used to mark active objects */

TAILQ_HEAD(vm_object_hash_head, vm_object_hash_entry);

/* 作用：虚拟内存对象哈希表中的条目 */
struct vm_object_hash_entry {
	/* TAILQ_ENTRY/vm_object_hash_entry/hash_links：虚拟内存子系统字段 TAILQ_ENTRY（类型
	 * TAILQ_ENTRY(vm_object_hash_entry)）；虚拟内存：虚拟内存对象：hash：链表条目；虚拟内存子系统
	 * 字段 hash_links（类型 TAILQ_ENTRY(vm_object_hash_entry)）
	 */
	TAILQ_ENTRY(vm_object_hash_entry)  hash_links;	/* hash chain links */
	/* vm_object_t/object：虚拟内存：虚拟内存对象：t；虚拟内存对象 */
	vm_object_t			   object;	/* object represented */
};

typedef struct vm_object_hash_entry	*vm_object_hash_entry_t;

#ifdef	KERNEL
TAILQ_HEAD(object_q, vm_object);

struct object_q	vm_object_cached_list;	/* list of objects persisting */
int		vm_object_cached;	/* size of cached list */
simple_lock_data_t	vm_cache_lock;	/* lock for object cache */

struct object_q	vm_object_list;		/* list of allocated objects */
long		vm_object_count;	/* count of all objects */
simple_lock_data_t	vm_object_list_lock;
					/* lock for object list and count */

vm_object_t	kernel_object;		/* the single kernel object */
vm_object_t	kmem_object;

#define	vm_object_cache_lock()		simple_lock(&vm_cache_lock)
#define	vm_object_cache_unlock()	simple_unlock(&vm_cache_lock)
#endif /* KERNEL */

#define	vm_object_lock_init(object)	simple_lock_init(&(object)->Lock)
#define	vm_object_lock(object)		simple_lock(&(object)->Lock)
#define	vm_object_unlock(object)	simple_unlock(&(object)->Lock)
#define	vm_object_lock_try(object)	simple_lock_try(&(object)->Lock)
#define	vm_object_sleep(event, object, interruptible) \
			thread_sleep((event), &(object)->Lock, (interruptible))

#ifdef KERNEL
vm_object_t	 vm_object_allocate __P((vm_size_t));
void		 vm_object_cache_clear __P((void));
void		 vm_object_cache_trim __P((void));
boolean_t	 vm_object_coalesce __P((vm_object_t, vm_object_t,
		    vm_offset_t, vm_offset_t, vm_offset_t, vm_size_t));
void		 vm_object_collapse __P((vm_object_t));
void		 vm_object_copy __P((vm_object_t, vm_offset_t, vm_size_t,
		    vm_object_t *, vm_offset_t *, boolean_t *));
void		 vm_object_deactivate_pages __P((vm_object_t));
void		 vm_object_deallocate __P((vm_object_t));
void		 vm_object_enter __P((vm_object_t, vm_pager_t));
void		 vm_object_init __P((vm_size_t));
vm_object_t	 vm_object_lookup __P((vm_pager_t));
boolean_t	 vm_object_page_clean __P((vm_object_t,
		    vm_offset_t, vm_offset_t, boolean_t, boolean_t));
void		 vm_object_page_remove __P((vm_object_t,
		    vm_offset_t, vm_offset_t));
void		 vm_object_pmap_copy __P((vm_object_t,
		    vm_offset_t, vm_offset_t));
void		 vm_object_pmap_remove __P((vm_object_t,
		    vm_offset_t, vm_offset_t));
void		 vm_object_print __P((vm_object_t, boolean_t));
void		 vm_object_reference __P((vm_object_t));
void		 vm_object_remove __P((vm_pager_t));
void		 vm_object_setpager __P((vm_object_t,
		    vm_pager_t, vm_offset_t, boolean_t));
void		 vm_object_shadow __P((vm_object_t *,
		    vm_offset_t *, vm_size_t));
void		 vm_object_terminate __P((vm_object_t));
#endif
#endif /* _VM_OBJECT_ */
