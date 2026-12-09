/*
 * kern_lock.h - split out of kernel/sys/usermode.c (S534).
 */
#ifndef _KERN_LOCK_H_
#define _KERN_LOCK_H_

struct process;
struct sysregs;
struct kthread;
struct pmap_pte;
struct kiocb;
struct file;
struct pipe;

void kern_enter(void);
void kern_leave(void);
int kern_concurrent_now(void);
int kern_concurrent_peak(void);
void kern_concurrency_print(void);
int syscall_bkl_free(unsigned n);
int syscall_bkl_free_path(unsigned n, struct sysregs *r);
void bkl_set_type(int t);
int bkl_get_type(void);
void bkl_stats_print(void);
void smp_bkl_enter(void);
void smp_bkl_exit(void);
int smp_bkl_held(void);
void smp_bkl_init(void);
int smp_bkl_owner_dbg(void);
int smp_bkl_depth_dbg(void);
void smp_bkl_drop(void);
int smp_bkl_try_drop(void);

#endif /* _KERN_LOCK_H_ */
