/*
 * vfs_stat.h - split out of kernel/sys/usermode.c (S534).
 */
#ifndef _VFS_STAT_H_
#define _VFS_STAT_H_

struct process;
struct sysregs;
struct kthread;
struct pmap_pte;
struct kiocb;
struct file;
struct pipe;

void fill_stat(unsigned mode, unsigned size, unsigned *sb);

#endif /* _VFS_STAT_H_ */
