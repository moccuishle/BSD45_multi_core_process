/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * This structure is used for the management of descriptors.  It may be
 * shared by multiple processes.
 *
 * A process is initially started out with NDFILE descriptors stored within
 * this structure, selected to be enough for typical applications based on
 * the historical limit of 20 open files (and the usage of descriptors by
 * shells).  If these descriptors are exhausted, a larger descriptor table
 * may be allocated, up to a process' resource limit; the internal arrays
 * are then unused.  The initial expansion is set to NDEXTENT; each time
 * it runs out, it is doubled until the resource limit is reached. NDEXTENT
 * should be selected to be the biggest multiple of OFILESIZE (see below)
 * that will fit in a power-of-two sized piece of memory.
 */
#define NDFILE		20
#define NDEXTENT	50		/* 250 bytes in 256-byte alloc. */ 

/* 作用：进程文件描述符表 */
struct filedesc {
	/* file/fd_ofiles：文件指针；文件描述符：ofiles */
	struct	file **fd_ofiles;	/* file structures for open files */
	/* fd_ofileflags：文件描述符：ofileflags */
	char	*fd_ofileflags;		/* per-process open file flags */
	/* vnode/fd_cdir：系统接口定义字段 vnode（类型 struct）；文件描述符：cdir */
	struct	vnode *fd_cdir;		/* current directory */
	/* vnode/fd_rdir：系统接口定义字段 vnode（类型 struct）；文件描述符：rdir */
	struct	vnode *fd_rdir;		/* root directory */
	/* fd_nfiles：文件描述符：nfiles */
	int	fd_nfiles;		/* number of open files allocated */
	/* u_short/fd_lastfile：系统接口定义字段 u_short（类型 u_short）；文件描述符：lastfile */
	u_short	fd_lastfile;		/* high-water mark of fd_ofiles */
	/* u_short/fd_freefile：系统接口定义字段 u_short（类型 u_short）；文件描述符：freefile */
	u_short	fd_freefile;		/* approx. next free file */
	/* u_short/fd_cmask：系统接口定义字段 u_short（类型 u_short）；文件描述符：cmask */
	u_short	fd_cmask;		/* mask for file creation */
	/* u_short/fd_refcnt：系统接口定义字段 u_short（类型 u_short）；文件描述符：引用计数 */
	u_short	fd_refcnt;		/* reference count */
};

/*
 * Basic allocation of descriptors:
 * one of the above, plus arrays for NDFILE descriptors.
 */
/* 作用：小数量文件描述符的静态存储区 */
struct filedesc0 {
	/* filedesc/fd_fd：系统接口定义字段 filedesc（类型 struct）；文件描述符：文件描述符 */
	struct	filedesc fd_fd;
	/*
	 * These arrays are used when the number of open files is
	 * <= NDFILE, and are then pointed to by the pointers above.
	 */
	/* file/fd_dfiles/NDFILE：文件指针；文件描述符：dfiles；系统接口定义字段 NDFILE（类型 struct） */
	struct	file *fd_dfiles[NDFILE];
	/* fd_dfileflags/NDFILE：文件描述符：dfileflags；系统接口定义字段 NDFILE（类型 char） */
	char	fd_dfileflags[NDFILE];
};

/*
 * Per-process open flags.
 */
#define	UF_EXCLOSE 	0x01		/* auto-close on exec */
#define	UF_MAPPED 	0x02		/* mapped from device */

/*
 * Storage required per open file descriptor.
 */
#define OFILESIZE (sizeof(struct file *) + sizeof(char))

#ifdef KERNEL
/*
 * Kernel global variables and routines.
 */
int	fdalloc __P((struct process *p, int want, int *result));
int	fdavail __P((struct process *p, int n));
int	falloc __P((struct process *p, struct file **resultfp, int *resultfd));
struct	filedesc *fdcopy __P((struct process *p));
void	fdfree __P((struct process *p));
#endif
