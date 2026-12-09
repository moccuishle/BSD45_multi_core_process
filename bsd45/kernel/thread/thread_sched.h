/*
 * thread_sched.h - split out of kernel/sys/usermode.c (S534).
 */
#ifndef _THREAD_SCHED_H_
#define _THREAD_SCHED_H_

struct process;
struct sysregs;
struct kthread;
struct pmap_pte;
struct kiocb;
struct file;
struct pipe;

int sched_place_cpu(void);
void sched_wake_cpu(int c);
void sched_rq_put(struct kthread *t, int cpu);
void sched_rq_del(struct kthread *t);
void kthread_rq_detach(struct kthread *t);
void sched_rq_sweep(int cid);
void sched_runnable(struct kthread *t, int cpu);
void sched_unrunnable(struct kthread *t, int state);
int sched_running(struct kthread *t, int cpu);
void sched_leave(struct kthread *t, int cpu);
void sched_make_runnable(struct kthread *t);
void sched_percpu_init(int id, unsigned stack_top);
void ap_sched(void);
void proc_sched(void);
void sched_heartbeat(void);
void smp_need_resched(void);
int smp_resched_pending(void);
unsigned sched_cpu_switches(int id);
unsigned sched_cpu_userticks(int id);
unsigned sched_cpu_syscalls(int id);
int sched_interaction_penalty(struct kthread *t);
void sched_tick(struct sysregs *r);
unsigned sched_join_calls(void);
unsigned sched_join_spurious(void);

#endif /* _THREAD_SCHED_H_ */
