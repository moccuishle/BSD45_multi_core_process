/*
 * thread_life.h - split out of kernel/sys/usermode.c (S534).
 */
#ifndef _THREAD_LIFE_H_
#define _THREAD_LIFE_H_

struct process;
struct sysregs;
struct kthread;
struct pmap_pte;
struct kiocb;
struct file;
struct pipe;

struct kthread * cur_proc_kthread(void);
void kthread_block_tcb(void *wchan);
void proc_wake(struct process *p);
int thread_create(struct sysregs *r);
void thread_exit_current(int code);
int thread_detach(int tid);
int thread_join(int tid, struct sysregs *r);
int thread_self(void);
void thread_yield(struct sysregs *r);

#endif /* _THREAD_LIFE_H_ */
