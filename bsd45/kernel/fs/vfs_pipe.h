/*
 * vfs_pipe.h - split out of kernel/sys/usermode.c (S534).
 */
#ifndef _VFS_PIPE_H_
#define _VFS_PIPE_H_

struct process;
struct sysregs;
struct kthread;
struct pmap_pte;
struct kiocb;
struct file;
struct pipe;

struct pipe * pipe_alloc(void);
void pipe_table_init(void);
void pipe_addref(struct pipe *pp, int rw);
int ipc_deliver_waiter(unsigned port, const struct ipc_msg *m);
void ipc_fail_waiters(unsigned port);
void pipe_wake_reader_locked(struct pipe *pp, int eof);
void pipe_wake_writer_locked(struct pipe *pp, int epipe);
void pipe_wait_cancel(struct process *p);
void pipe_tcb_wait_cancel(struct kthread *t);
int pipe_poll(int pidx, int rw, int block, struct sysregs *r);

#endif /* _VFS_PIPE_H_ */
