/*
 * vfs_page.h - split out of kernel/sys/usermode.c (S534).
 */
#ifndef _VFS_PAGE_H_
#define _VFS_PAGE_H_

struct process;
struct sysregs;
struct kthread;
struct pmap_pte;
struct kiocb;
struct file;
struct pipe;

unsigned vfs_page_alloc(void);
void vfs_page_free(unsigned pa);
void vfs_page_unmap(unsigned va);
void vfs_page_stats(unsigned *nalloc, unsigned *nfreed, unsigned *ninuse);

#endif /* _VFS_PAGE_H_ */
