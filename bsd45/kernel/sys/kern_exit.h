/*
 * kern_exit.h - split out of kernel/sys/usermode.c (S534).
 */
#ifndef _KERN_EXIT_H_
#define _KERN_EXIT_H_

struct process;
struct sysregs;
struct kthread;
struct pmap_pte;
struct kiocb;
struct file;
struct pipe;

int addrspace_quiesce(struct process *p);
void proc_exit(int code);
int do_wait4(int want, unsigned statusp, int options, struct sysregs *r);

#endif /* _KERN_EXIT_H_ */
