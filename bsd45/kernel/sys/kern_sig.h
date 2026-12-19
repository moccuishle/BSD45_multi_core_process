/*
 * kern_sig.h - split out of kernel/sys/usermode.c (S534).
 */
#ifndef _KERN_SIG_H_
#define _KERN_SIG_H_

struct process;
struct sysregs;
struct kthread;
struct pmap_pte;
struct kiocb;
struct file;
struct pipe;

void sig_send(struct process *p, int sig);
void sig_send_pgrp(int pgrp, int sig);
void sig_deliver(struct process *p, struct sysregs *r);
void ptrace_stop_current(struct sysregs *r, int sig);
int ptrace_trap(struct sysregs *r, int sig);

#endif /* _KERN_SIG_H_ */
