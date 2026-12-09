/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 *	Header file for pageout daemon.
 */

/*
 *	Exported data structures.
 */

extern int	vm_pages_needed;	/* should be some "event" structure */
simple_lock_data_t	vm_pages_needed_lock;


/*
 *	Exported routines.
 */

/*
 *	Signal pageout-daemon and wait for it.
 */

#define	VM_WAIT		{ \
			simple_lock(&vm_pages_needed_lock); \
			thread_wakeup(&vm_pages_needed); \
			thread_sleep(&cnt.v_free_count, \
				&vm_pages_needed_lock, FALSE); \
			}
#ifdef KERNEL
void		 vm_pageout __P((void));
void		 vm_pageout_scan __P((void));
void		 vm_pageout_page __P((vm_page_t, vm_object_t));
void		 vm_pageout_cluster __P((vm_page_t, vm_object_t));

/* ================= split from kernel/sys/usermode.c (S534) ================= */
int reclaim_watermark(void);
int zcomp_reclaim(int n);

#endif
