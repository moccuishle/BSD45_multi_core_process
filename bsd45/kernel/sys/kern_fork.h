/*
 * kern_fork.h - split out of kernel/sys/usermode.c (S534).
 */
#ifndef _KERN_FORK_H_
#define _KERN_FORK_H_

struct process;
struct sysregs;
struct kthread;
struct pmap_pte;
struct kiocb;
struct file;
struct pipe;

int do_fork(struct sysregs *r);
int do_vfork(struct sysregs *r);

#endif /* _KERN_FORK_H_ */
