/*
 * vfs_lookup.h - split out of kernel/sys/usermode.c (S534).
 */
#ifndef _VFS_LOOKUP_H_
#define _VFS_LOOKUP_H_

struct process;
struct sysregs;
struct kthread;
struct pmap_pte;
struct kiocb;
struct file;
struct pipe;

int open_resolve(const char *path, int flags, struct vnode **vpp);

#endif /* _VFS_LOOKUP_H_ */
