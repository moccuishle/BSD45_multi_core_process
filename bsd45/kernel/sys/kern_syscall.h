/*
 * kern_syscall.h - split out of kernel/sys/usermode.c (S534).
 */
#ifndef _KERN_SYSCALL_H_
#define _KERN_SYSCALL_H_

struct process;
struct sysregs;
struct kthread;
struct pmap_pte;
struct kiocb;
struct file;
struct pipe;

int bsd45_syscall(struct sysregs *r);
void syscall_dispatch(struct sysregs *r);
void syscall_gate_init(void);

#endif /* _KERN_SYSCALL_H_ */
