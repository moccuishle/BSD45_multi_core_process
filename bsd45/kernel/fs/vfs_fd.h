/*
 * vfs_fd.h - split out of kernel/sys/usermode.c (S534).
 */
#ifndef _VFS_FD_H_
#define _VFS_FD_H_

struct process;
struct sysregs;
struct kthread;
struct pmap_pte;
struct kiocb;
struct file;
struct pipe;

struct qspinlock * fd_lock_of(struct process *p);
struct qspinlock * fd_slot_lock(struct process *p, int fd);
int fd_alloc(struct file *f);
int fd_alloc_vnode(struct vnode *vp, int rw, unsigned off, int flags);
void fd_close_common(int fd, int bklfree);
void fd_close(int fd);
void fd_ref(struct kfd *fp);

#endif /* _VFS_FD_H_ */
