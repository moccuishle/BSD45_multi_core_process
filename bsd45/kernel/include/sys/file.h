/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

#include <sys/fcntl.h>
#include <sys/unistd.h>

#ifdef KERNEL
#include <sys/queue.h>

struct process;
struct uio;

/*
 * Kernel descriptor table.
 * One entry for each open kernel vnode and socket.
 */
/* 作用：打开文件描述，记录文件类型、操作函数与私有数据 */
struct file {
	/* LIST_ENTRY/file/f_list：系统接口定义字段 LIST_ENTRY（类型 LIST_ENTRY(file)）；文件指针；f：链表 */
	LIST_ENTRY(file) f_list;/* list of active files */
	/* f_flag：f：标志位 */
	short	f_flag;		/* see fcntl.h */
#define	DTYPE_VNODE	1	/* file */
#define	DTYPE_SOCKET	2	/* communications endpoint */
	short	f_type;		/* descriptor type */
	/* f_count：f：计数 */
	short	f_count;	/* reference count */
	/* f_msgcount：系统接口定义字段 f_msgcount（类型 short） */
	short	f_msgcount;	/* references from message queue */
	/* ucred/f_cred：系统接口定义字段 ucred（类型 struct）；系统接口定义字段 f_cred（类型 struct） */
	struct	ucred *f_cred;	/* credentials associated with descriptor */
	/* 作用：文件类型操作函数表 */
	struct	fileops {
		/* fo_read：函数指针：fo：读（系统接口定义回调） */
		int	(*fo_read)	__P((struct file *fp, struct uio *uio,
					    struct ucred *cred));
		/* fo_write：函数指针：fo：写（系统接口定义回调） */
		int	(*fo_write)	__P((struct file *fp, struct uio *uio,
					    struct ucred *cred));
		/* fo_ioctl：函数指针：fo：控制命令（系统接口定义回调） */
		int	(*fo_ioctl)	__P((struct file *fp, u_long com,
					    caddr_t data, struct process *p));
		/* fo_select：函数指针：fo_select（系统接口定义回调） */
		int	(*fo_select)	__P((struct file *fp, int which,
					    struct process *p));
		/* fo_close：函数指针：fo：关闭（系统接口定义回调） */
		int	(*fo_close)	__P((struct file *fp, struct process *p));
	} *f_ops;
	/* off_t/f_offset：偏移量：t；f：对象内偏移 */
	off_t	f_offset;
	/* caddr_t/f_data：系统接口定义字段 caddr_t（类型 caddr_t）；f：数据区 */
	caddr_t	f_data;		/* vnode or socket */
};

LIST_HEAD(filelist, file);
extern struct filelist filehead;	/* head of list of open files */
extern int maxfiles;			/* kernel limit on number of open files */
extern int nfiles;			/* actual number of open files */

#endif /* KERNEL */
