/*
 * kern_proc.h - split out of kernel/sys/usermode.c (S534).
 */
#ifndef _KERN_PROC_H_
#define _KERN_PROC_H_

struct process;
struct sysregs;
struct kthread;
struct pmap_pte;
struct kiocb;
struct file;
struct pipe;

struct kthread * proc_add_thread(struct process *p, int tid);
void proc_table_init(void);
struct process * proc_alloc(void);
void proc_setcomm(struct process *p, const char *path);
struct process * proc_find(int pid);
unsigned proc_pd_by_pid(unsigned pid);
unsigned proc_cur_pid(void);
int proc_children(int pid);
int proc_list_text(char *buf, unsigned len);

#endif /* _KERN_PROC_H_ */
