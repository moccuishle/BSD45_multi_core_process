/*
 * vfs_aio.h - split out of kernel/sys/usermode.c (S534).
 */
#ifndef _VFS_AIO_H_
#define _VFS_AIO_H_

struct process;
struct sysregs;
struct kthread;
struct pmap_pte;
struct kiocb;
struct file;
struct pipe;

void aio_user_init(void);
void aio_complete_kiocb(struct kiocb *ki, int r);
void aio_proc_exit(struct process *p);
void aio_kbuf_probe(struct kiocb *ki);
int aio_submit_sys(int fd, int op, unsigned ubuf, unsigned len, unsigned off);
int aio_wait_sys(int token, struct sysregs *r);
int aio_poll_sys(int token);
int uring_setup_sys(unsigned entries);
int uring_enter_sys(unsigned to_submit, int wait, struct sysregs *r);
int uring_teardown_sys(void);

#endif /* _VFS_AIO_H_ */
