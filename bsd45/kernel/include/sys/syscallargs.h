/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

#define	syscallarg(x)	union { x datum; register_t pad; }

/* 作用：exit(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct exit_args {
	/* rval：返回值 */
	syscallarg(int) rval;
};

/* 作用：read(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct read_args {
	/* fd：文件描述符 */
	syscallarg(int) fd;
	/* buf：数据缓冲区 */
	syscallarg(char *) buf;
	/* u_int/nbyte：系统调用参数字段 u_int（类型 syscallarg(u_int)）；字节数 */
	syscallarg(u_int) nbyte;
};

/* 作用：write(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct write_args {
	/* fd：文件描述符 */
	syscallarg(int) fd;
	/* buf：数据缓冲区 */
	syscallarg(char *) buf;
	/* u_int/nbyte：系统调用参数字段 u_int（类型 syscallarg(u_int)）；字节数 */
	syscallarg(u_int) nbyte;
};

/* 作用：open(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct open_args {
	/* path：路径名缓冲区 */
	syscallarg(char *) path;
	/* flags：标志位集合 */
	syscallarg(int) flags;
	/* mode：模式/访问权限 */
	syscallarg(int) mode;
};

/* 作用：close(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct close_args {
	/* fd：文件描述符 */
	syscallarg(int) fd;
};

/* 作用：wait4(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct wait4_args {
	/* pid：进程 ID */
	syscallarg(int) pid;
	/* status：状态 */
	syscallarg(int *) status;
	/* options：选项标志 */
	syscallarg(int) options;
	/* rusage/rusage：系统调用参数字段 rusage（类型 syscallarg(struct）；系统调用参数字段 rusage（类型 syscallarg(struct） */
	syscallarg(struct rusage *) rusage;
};

/* 作用：4.3BSD 兼容 creat(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct compat_43_creat_args {
	/* path：路径名缓冲区 */
	syscallarg(char *) path;
	/* mode：模式/访问权限 */
	syscallarg(int) mode;
};

/* 作用：link(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct link_args {
	/* path：路径名缓冲区 */
	syscallarg(char *) path;
	/* link：任务链接字段 */
	syscallarg(char *) link;
};

/* 作用：unlink(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct unlink_args {
	/* path：路径名缓冲区 */
	syscallarg(char *) path;
};

/* 作用：chdir(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct chdir_args {
	/* path：路径名缓冲区 */
	syscallarg(char *) path;
};

/* 作用：fchdir(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct fchdir_args {
	/* fd：文件描述符 */
	syscallarg(int) fd;
};

/* 作用：mknod(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct mknod_args {
	/* path：路径名缓冲区 */
	syscallarg(char *) path;
	/* mode：模式/访问权限 */
	syscallarg(int) mode;
	/* dev：设备号 */
	syscallarg(int) dev;
};

/* 作用：chmod(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct chmod_args {
	/* path：路径名缓冲区 */
	syscallarg(char *) path;
	/* mode：模式/访问权限 */
	syscallarg(int) mode;
};

/* 作用：chown(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct chown_args {
	/* path：路径名缓冲区 */
	syscallarg(char *) path;
	/* uid：用户 ID */
	syscallarg(int) uid;
	/* gid：组 ID */
	syscallarg(int) gid;
};

/* 作用：obreak(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct obreak_args {
	/* nsize：系统调用参数字段 nsize（类型 syscallarg(char） */
	syscallarg(char *) nsize;
};

/* 作用：getfsstat(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct getfsstat_args {
	/* statfs/buf：系统调用参数字段 statfs（类型 syscallarg(struct）；数据缓冲区 */
	syscallarg(struct statfs *) buf;
	/* bufsize：系统调用参数字段 bufsize（类型 syscallarg(long)） */
	syscallarg(long) bufsize;
	/* flags：标志位集合 */
	syscallarg(int) flags;
};

/* 作用：4.3BSD 兼容 lseek(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct compat_43_lseek_args {
	/* fd：文件描述符 */
	syscallarg(int) fd;
	/* offset：对象内偏移 */
	syscallarg(long) offset;
	/* whence：系统调用参数字段 whence（类型 syscallarg(int)） */
	syscallarg(int) whence;
};

/* 作用：mount(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct mount_args {
	/* type：类型 */
	syscallarg(char *) type;
	/* path：路径名缓冲区 */
	syscallarg(char *) path;
	/* flags：标志位集合 */
	syscallarg(int) flags;
	/* caddr_t/data：系统调用参数字段 caddr_t（类型 syscallarg(caddr_t)）；数据区 */
	syscallarg(caddr_t) data;
};

/* 作用：unmount(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct unmount_args {
	/* path：路径名缓冲区 */
	syscallarg(char *) path;
	/* flags：标志位集合 */
	syscallarg(int) flags;
};

/* 作用：setuid(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct setuid_args {
	/* uid_t/uid：用户 ID：t；用户 ID */
	syscallarg(uid_t) uid;
};

/* 作用：ptrace(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct ptrace_args {
	/* req：系统调用参数字段 req（类型 syscallarg(int)） */
	syscallarg(int) req;
	/* pid_t/pid：进程 ID：t；进程 ID */
	syscallarg(pid_t) pid;
	/* caddr_t/addr：系统调用参数字段 caddr_t（类型 syscallarg(caddr_t)）；地址 */
	syscallarg(caddr_t) addr;
	/* data：数据区 */
	syscallarg(int) data;
};

/* 作用：recvmsg(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct recvmsg_args {
	/* s：套接字/文件描述符参数 */
	syscallarg(int) s;
	/* msghdr/msg：系统调用参数字段 msghdr（类型 syscallarg(struct）；系统调用参数字段 msg（类型 syscallarg(struct） */
	syscallarg(struct msghdr *) msg;
	/* flags：标志位集合 */
	syscallarg(int) flags;
};

/* 作用：sendmsg(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct sendmsg_args {
	/* s：套接字/文件描述符参数 */
	syscallarg(int) s;
	/* caddr_t/msg：系统调用参数字段 caddr_t（类型 syscallarg(caddr_t)）；系统调用参数字段 msg（类型 syscallarg(caddr_t)） */
	syscallarg(caddr_t) msg;
	/* flags：标志位集合 */
	syscallarg(int) flags;
};

/* 作用：recvfrom(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct recvfrom_args {
	/* s：套接字/文件描述符参数 */
	syscallarg(int) s;
	/* caddr_t/buf：系统调用参数字段 caddr_t（类型 syscallarg(caddr_t)）；数据缓冲区 */
	syscallarg(caddr_t) buf;
	/* size_t/len：对象/缓冲区大小：t；数据长度（字节） */
	syscallarg(size_t) len;
	/* flags：标志位集合 */
	syscallarg(int) flags;
	/* caddr_t/from：系统调用参数字段 caddr_t（类型 syscallarg(caddr_t)）；来源地址 */
	syscallarg(caddr_t) from;
	/* fromlenaddr：系统调用参数字段 fromlenaddr（类型 syscallarg(int） */
	syscallarg(int *) fromlenaddr;
};

/* 作用：accept(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct accept_args {
	/* s：套接字/文件描述符参数 */
	syscallarg(int) s;
	/* caddr_t/name：系统调用参数字段 caddr_t（类型 syscallarg(caddr_t)）；名称字符串 */
	syscallarg(caddr_t) name;
	/* anamelen：系统调用参数字段 anamelen（类型 syscallarg(int） */
	syscallarg(int *) anamelen;
};

/* 作用：getpeername(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct getpeername_args {
	/* fdes：系统调用参数字段 fdes（类型 syscallarg(int)） */
	syscallarg(int) fdes;
	/* caddr_t/asa：系统调用参数字段 caddr_t（类型 syscallarg(caddr_t)）；系统调用参数字段 asa（类型 syscallarg(caddr_t)） */
	syscallarg(caddr_t) asa;
	/* alen：地址长度 */
	syscallarg(int *) alen;
};

/* 作用：getsockname(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct getsockname_args {
	/* fdes：系统调用参数字段 fdes（类型 syscallarg(int)） */
	syscallarg(int) fdes;
	/* caddr_t/asa：系统调用参数字段 caddr_t（类型 syscallarg(caddr_t)）；系统调用参数字段 asa（类型 syscallarg(caddr_t)） */
	syscallarg(caddr_t) asa;
	/* alen：地址长度 */
	syscallarg(int *) alen;
};

/* 作用：access(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct access_args {
	/* path：路径名缓冲区 */
	syscallarg(char *) path;
	/* flags：标志位集合 */
	syscallarg(int) flags;
};

/* 作用：chflags(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct chflags_args {
	/* path：路径名缓冲区 */
	syscallarg(char *) path;
	/* flags：标志位集合 */
	syscallarg(int) flags;
};

/* 作用：fchflags(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct fchflags_args {
	/* fd：文件描述符 */
	syscallarg(int) fd;
	/* flags：标志位集合 */
	syscallarg(int) flags;
};

/* 作用：kill(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct kill_args {
	/* pid：进程 ID */
	syscallarg(int) pid;
	/* signum：系统调用参数字段 signum（类型 syscallarg(int)） */
	syscallarg(int) signum;
};

/* 作用：4.3BSD 兼容 stat(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct compat_43_stat_args {
	/* path：路径名缓冲区 */
	syscallarg(char *) path;
	/* ostat/ub：系统调用参数字段 ostat（类型 syscallarg(struct）；系统调用参数字段 ub（类型 syscallarg(struct） */
	syscallarg(struct ostat *) ub;
};

/* 作用：4.3BSD 兼容 lstat(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct compat_43_lstat_args {
	/* path：路径名缓冲区 */
	syscallarg(char *) path;
	/* ostat/ub：系统调用参数字段 ostat（类型 syscallarg(struct）；系统调用参数字段 ub（类型 syscallarg(struct） */
	syscallarg(struct ostat *) ub;
};

/* 作用：dup(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct dup_args {
	/* u_int/fd：系统调用参数字段 u_int（类型 syscallarg(u_int)）；文件描述符 */
	syscallarg(u_int) fd;
};

/* 作用：profil(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct profil_args {
	/* caddr_t/samples：系统调用参数字段 caddr_t（类型 syscallarg(caddr_t)）；系统调用参数字段 samples（类型 syscallarg(caddr_t)） */
	syscallarg(caddr_t) samples;
	/* u_int/size：系统调用参数字段 u_int（类型 syscallarg(u_int)）；对象/缓冲区大小 */
	syscallarg(u_int) size;
	/* u_int/offset：系统调用参数字段 u_int（类型 syscallarg(u_int)）；对象内偏移 */
	syscallarg(u_int) offset;
	/* u_int/scale：系统调用参数字段 u_int（类型 syscallarg(u_int)）；系统调用参数字段 scale（类型 syscallarg(u_int)） */
	syscallarg(u_int) scale;
};

/* 作用：ktrace(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct ktrace_args {
	/* fname：系统调用参数字段 fname（类型 syscallarg(char） */
	syscallarg(char *) fname;
	/* ops：系统调用参数字段 ops（类型 syscallarg(int)） */
	syscallarg(int) ops;
	/* facs：系统调用参数字段 facs（类型 syscallarg(int)） */
	syscallarg(int) facs;
	/* pid：进程 ID */
	syscallarg(int) pid;
};

/* 作用：sigaction(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct sigaction_args {
	/* signum：系统调用参数字段 signum（类型 syscallarg(int)） */
	syscallarg(int) signum;
	/* sigaction/nsa：系统调用参数字段 sigaction（类型 syscallarg(struct）；系统调用参数字段 nsa（类型 syscallarg(struct） */
	syscallarg(struct sigaction *) nsa;
	/* sigaction/osa：系统调用参数字段 sigaction（类型 syscallarg(struct）；系统调用参数字段 osa（类型 syscallarg(struct） */
	syscallarg(struct sigaction *) osa;
};

/* 作用：sigprocmask(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct sigprocmask_args {
	/* how：系统调用参数字段 how（类型 syscallarg(int)） */
	syscallarg(int) how;
	/* sigset_t/mask：系统调用参数字段 sigset_t（类型 syscallarg(sigset_t)）；位掩码 */
	syscallarg(sigset_t) mask;
};

/* 作用：getlogin(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct getlogin_args {
	/* namebuf：系统调用参数字段 namebuf（类型 syscallarg(char） */
	syscallarg(char *) namebuf;
	/* u_int/namelen：系统调用参数字段 u_int（类型 syscallarg(u_int)）；名称长度 */
	syscallarg(u_int) namelen;
};

/* 作用：setlogin(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct setlogin_args {
	/* namebuf：系统调用参数字段 namebuf（类型 syscallarg(char） */
	syscallarg(char *) namebuf;
};

/* 作用：acct(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct acct_args {
	/* path：路径名缓冲区 */
	syscallarg(char *) path;
};

/* 作用：sigaltstack(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct sigaltstack_args {
	/* sigaltstack/nss：系统调用参数字段 sigaltstack（类型 syscallarg(struct）；系统调用参数字段 nss（类型 syscallarg(struct） */
	syscallarg(struct sigaltstack *) nss;
	/* sigaltstack/oss：系统调用参数字段 sigaltstack（类型 syscallarg(struct）；系统调用参数字段 oss（类型 syscallarg(struct） */
	syscallarg(struct sigaltstack *) oss;
};

/* 作用：ioctl(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct ioctl_args {
	/* fd：文件描述符 */
	syscallarg(int) fd;
	/* u_long/com：u：超长名称计数；系统调用参数字段 com（类型 syscallarg(u_long)） */
	syscallarg(u_long) com;
	/* caddr_t/data：系统调用参数字段 caddr_t（类型 syscallarg(caddr_t)）；数据区 */
	syscallarg(caddr_t) data;
};

/* 作用：reboot(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct reboot_args {
	/* opt：选项 */
	syscallarg(int) opt;
};

/* 作用：revoke(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct revoke_args {
	/* path：路径名缓冲区 */
	syscallarg(char *) path;
};

/* 作用：symlink(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct symlink_args {
	/* path：路径名缓冲区 */
	syscallarg(char *) path;
	/* link：任务链接字段 */
	syscallarg(char *) link;
};

/* 作用：readlink(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct readlink_args {
	/* path：路径名缓冲区 */
	syscallarg(char *) path;
	/* buf：数据缓冲区 */
	syscallarg(char *) buf;
	/* count：计数 */
	syscallarg(int) count;
};

/* 作用：execve(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct execve_args {
	/* path：路径名缓冲区 */
	syscallarg(char *) path;
	/* argp：系统调用参数字段 argp（类型 syscallarg(char） */
	syscallarg(char **) argp;
	/* envp：系统调用参数字段 envp（类型 syscallarg(char） */
	syscallarg(char **) envp;
};

/* 作用：umask(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct umask_args {
	/* newmask：系统调用参数字段 newmask（类型 syscallarg(int)） */
	syscallarg(int) newmask;
};

/* 作用：chroot(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct chroot_args {
	/* path：路径名缓冲区 */
	syscallarg(char *) path;
};

/* 作用：4.3BSD 兼容 fstat(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct compat_43_fstat_args {
	/* fd：文件描述符 */
	syscallarg(int) fd;
	/* ostat/sb：系统调用参数字段 ostat（类型 syscallarg(struct）；套接字缓冲区 */
	syscallarg(struct ostat *) sb;
};

/* 作用：4.3BSD 兼容 getkerninfo(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct compat_43_getkerninfo_args {
	/* op：操作码 */
	syscallarg(int) op;
	/* where：系统调用参数字段 where（类型 syscallarg(char） */
	syscallarg(char *) where;
	/* size：对象/缓冲区大小 */
	syscallarg(int *) size;
	/* arg：参数 */
	syscallarg(int) arg;
};

/* 作用：msync(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct msync_args {
	/* caddr_t/addr：系统调用参数字段 caddr_t（类型 syscallarg(caddr_t)）；地址 */
	syscallarg(caddr_t) addr;
	/* len：数据长度（字节） */
	syscallarg(int) len;
};

/* 作用：sbrk(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct sbrk_args {
	/* incr：系统调用参数字段 incr（类型 syscallarg(int)） */
	syscallarg(int) incr;
};

/* 作用：sstk(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct sstk_args {
	/* incr：系统调用参数字段 incr（类型 syscallarg(int)） */
	syscallarg(int) incr;
};

/* 作用：4.3BSD 兼容 mmap(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct compat_43_mmap_args {
	/* caddr_t/addr：系统调用参数字段 caddr_t（类型 syscallarg(caddr_t)）；地址 */
	syscallarg(caddr_t) addr;
	/* len：数据长度（字节） */
	syscallarg(int) len;
	/* prot：系统调用参数字段 prot（类型 syscallarg(int)） */
	syscallarg(int) prot;
	/* flags：标志位集合 */
	syscallarg(int) flags;
	/* fd：文件描述符 */
	syscallarg(int) fd;
	/* pos：位置 */
	syscallarg(long) pos;
};

/* 作用：ovadvise(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct ovadvise_args {
	/* anom：系统调用参数字段 anom（类型 syscallarg(int)） */
	syscallarg(int) anom;
};

/* 作用：munmap(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct munmap_args {
	/* caddr_t/addr：系统调用参数字段 caddr_t（类型 syscallarg(caddr_t)）；地址 */
	syscallarg(caddr_t) addr;
	/* len：数据长度（字节） */
	syscallarg(int) len;
};

/* 作用：mprotect(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct mprotect_args {
	/* caddr_t/addr：系统调用参数字段 caddr_t（类型 syscallarg(caddr_t)）；地址 */
	syscallarg(caddr_t) addr;
	/* len：数据长度（字节） */
	syscallarg(int) len;
	/* prot：系统调用参数字段 prot（类型 syscallarg(int)） */
	syscallarg(int) prot;
};

/* 作用：madvise(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct madvise_args {
	/* caddr_t/addr：系统调用参数字段 caddr_t（类型 syscallarg(caddr_t)）；地址 */
	syscallarg(caddr_t) addr;
	/* len：数据长度（字节） */
	syscallarg(int) len;
	/* behav：系统调用参数字段 behav（类型 syscallarg(int)） */
	syscallarg(int) behav;
};

/* 作用：mincore(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct mincore_args {
	/* caddr_t/addr：系统调用参数字段 caddr_t（类型 syscallarg(caddr_t)）；地址 */
	syscallarg(caddr_t) addr;
	/* len：数据长度（字节） */
	syscallarg(int) len;
	/* vec：系统调用参数字段 vec（类型 syscallarg(char） */
	syscallarg(char *) vec;
};

/* 作用：getgroups(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct getgroups_args {
	/* u_int/gidsetsize：系统调用参数字段 u_int（类型 syscallarg(u_int)）；系统调用参数字段 gidsetsize（类型 syscallarg(u_int)） */
	syscallarg(u_int) gidsetsize;
	/* gid_t/gidset：组 ID：t；系统调用参数字段 gidset（类型 syscallarg(gid_t） */
	syscallarg(gid_t *) gidset;
};

/* 作用：setgroups(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct setgroups_args {
	/* u_int/gidsetsize：系统调用参数字段 u_int（类型 syscallarg(u_int)）；系统调用参数字段 gidsetsize（类型 syscallarg(u_int)） */
	syscallarg(u_int) gidsetsize;
	/* gid_t/gidset：组 ID：t；系统调用参数字段 gidset（类型 syscallarg(gid_t） */
	syscallarg(gid_t *) gidset;
};

/* 作用：setpgid(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct setpgid_args {
	/* pid：进程 ID */
	syscallarg(int) pid;
	/* pgid：进程组 ID */
	syscallarg(int) pgid;
};

/* 作用：setitimer(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct setitimer_args {
	/* u_int/which：系统调用参数字段 u_int（类型 syscallarg(u_int)）；选择项/资源类别 */
	syscallarg(u_int) which;
	/* itimerval/itv：系统调用参数字段 itimerval（类型 syscallarg(struct）；系统调用参数字段 itv（类型 syscallarg(struct） */
	syscallarg(struct itimerval *) itv;
	/* itimerval/oitv：系统调用参数字段 itimerval（类型 syscallarg(struct）；系统调用参数字段 oitv（类型 syscallarg(struct） */
	syscallarg(struct itimerval *) oitv;
};

/* 作用：swapon(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct swapon_args {
	/* name：名称字符串 */
	syscallarg(char *) name;
};

/* 作用：getitimer(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct getitimer_args {
	/* u_int/which：系统调用参数字段 u_int（类型 syscallarg(u_int)）；选择项/资源类别 */
	syscallarg(u_int) which;
	/* itimerval/itv：系统调用参数字段 itimerval（类型 syscallarg(struct）；系统调用参数字段 itv（类型 syscallarg(struct） */
	syscallarg(struct itimerval *) itv;
};

/* 作用：4.3BSD 兼容 gethostname(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct compat_43_gethostname_args {
	/* hostname：系统调用参数字段 hostname（类型 syscallarg(char） */
	syscallarg(char *) hostname;
	/* u_int/len：系统调用参数字段 u_int（类型 syscallarg(u_int)）；数据长度（字节） */
	syscallarg(u_int) len;
};

/* 作用：4.3BSD 兼容 sethostname(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct compat_43_sethostname_args {
	/* hostname：系统调用参数字段 hostname（类型 syscallarg(char） */
	syscallarg(char *) hostname;
	/* u_int/len：系统调用参数字段 u_int（类型 syscallarg(u_int)）；数据长度（字节） */
	syscallarg(u_int) len;
};

/* 作用：dup2(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct dup2_args {
	/* u_int/from：系统调用参数字段 u_int（类型 syscallarg(u_int)）；来源地址 */
	syscallarg(u_int) from;
	/* u_int/to：系统调用参数字段 u_int（类型 syscallarg(u_int)）；目标地址 */
	syscallarg(u_int) to;
};

/* 作用：fcntl(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct fcntl_args {
	/* fd：文件描述符 */
	syscallarg(int) fd;
	/* cmd：命令 */
	syscallarg(int) cmd;
	/* arg：参数 */
	syscallarg(void *) arg;
};

/* 作用：select(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct select_args {
	/* u_int/nd：系统调用参数字段 u_int（类型 syscallarg(u_int)）；系统调用参数字段 nd（类型 syscallarg(u_int)） */
	syscallarg(u_int) nd;
	/* fd_set/in：文件描述符：set；系统调用参数字段 in（类型 syscallarg(fd_set） */
	syscallarg(fd_set *) in;
	/* fd_set/ou：文件描述符：set；系统调用参数字段 ou（类型 syscallarg(fd_set） */
	syscallarg(fd_set *) ou;
	/* fd_set/ex：文件描述符：set；系统调用参数字段 ex（类型 syscallarg(fd_set） */
	syscallarg(fd_set *) ex;
	/* timeval/tv：系统调用参数字段 timeval（类型 syscallarg(struct）；系统调用参数字段 tv（类型 syscallarg(struct） */
	syscallarg(struct timeval *) tv;
};

/* 作用：fsync(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct fsync_args {
	/* fd：文件描述符 */
	syscallarg(int) fd;
};

/* 作用：setpriority(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct setpriority_args {
	/* which：选择项/资源类别 */
	syscallarg(int) which;
	/* who：系统调用参数字段 who（类型 syscallarg(int)） */
	syscallarg(int) who;
	/* prio：系统调用参数字段 prio（类型 syscallarg(int)） */
	syscallarg(int) prio;
};

/* 作用：socket(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct socket_args {
	/* domain：协议域 */
	syscallarg(int) domain;
	/* type：类型 */
	syscallarg(int) type;
	/* protocol：系统调用参数字段 protocol（类型 syscallarg(int)） */
	syscallarg(int) protocol;
};

/* 作用：connect(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct connect_args {
	/* s：套接字/文件描述符参数 */
	syscallarg(int) s;
	/* caddr_t/name：系统调用参数字段 caddr_t（类型 syscallarg(caddr_t)）；名称字符串 */
	syscallarg(caddr_t) name;
	/* namelen：名称长度 */
	syscallarg(int) namelen;
};

/* 作用：4.3BSD 兼容 accept(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct compat_43_accept_args {
	/* s：套接字/文件描述符参数 */
	syscallarg(int) s;
	/* caddr_t/name：系统调用参数字段 caddr_t（类型 syscallarg(caddr_t)）；名称字符串 */
	syscallarg(caddr_t) name;
	/* anamelen：系统调用参数字段 anamelen（类型 syscallarg(int） */
	syscallarg(int *) anamelen;
};

/* 作用：getpriority(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct getpriority_args {
	/* which：选择项/资源类别 */
	syscallarg(int) which;
	/* who：系统调用参数字段 who（类型 syscallarg(int)） */
	syscallarg(int) who;
};

/* 作用：4.3BSD 兼容 send(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct compat_43_send_args {
	/* s：套接字/文件描述符参数 */
	syscallarg(int) s;
	/* caddr_t/buf：系统调用参数字段 caddr_t（类型 syscallarg(caddr_t)）；数据缓冲区 */
	syscallarg(caddr_t) buf;
	/* len：数据长度（字节） */
	syscallarg(int) len;
	/* flags：标志位集合 */
	syscallarg(int) flags;
};

/* 作用：4.3BSD 兼容 recv(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct compat_43_recv_args {
	/* s：套接字/文件描述符参数 */
	syscallarg(int) s;
	/* caddr_t/buf：系统调用参数字段 caddr_t（类型 syscallarg(caddr_t)）；数据缓冲区 */
	syscallarg(caddr_t) buf;
	/* len：数据长度（字节） */
	syscallarg(int) len;
	/* flags：标志位集合 */
	syscallarg(int) flags;
};

/* 作用：sigreturn(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct sigreturn_args {
	/* sigcontext/sigcntxp：系统调用参数字段 sigcontext（类型 syscallarg(struct）；系统调用参数字段 sigcntxp（类型 syscallarg(struct） */
	syscallarg(struct sigcontext *) sigcntxp;
};

/* 作用：bind(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct bind_args {
	/* s：套接字/文件描述符参数 */
	syscallarg(int) s;
	/* caddr_t/name：系统调用参数字段 caddr_t（类型 syscallarg(caddr_t)）；名称字符串 */
	syscallarg(caddr_t) name;
	/* namelen：名称长度 */
	syscallarg(int) namelen;
};

/* 作用：setsockopt(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct setsockopt_args {
	/* s：套接字/文件描述符参数 */
	syscallarg(int) s;
	/* level：协议层/层级 */
	syscallarg(int) level;
	/* name：名称字符串 */
	syscallarg(int) name;
	/* caddr_t/val：系统调用参数字段 caddr_t（类型 syscallarg(caddr_t)）；数值 */
	syscallarg(caddr_t) val;
	/* valsize：系统调用参数字段 valsize（类型 syscallarg(int)） */
	syscallarg(int) valsize;
};

/* 作用：listen(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct listen_args {
	/* s：套接字/文件描述符参数 */
	syscallarg(int) s;
	/* backlog：系统调用参数字段 backlog（类型 syscallarg(int)） */
	syscallarg(int) backlog;
};

/* 作用：4.3BSD 兼容 sigvec(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct compat_43_sigvec_args {
	/* signum：系统调用参数字段 signum（类型 syscallarg(int)） */
	syscallarg(int) signum;
	/* sigvec/nsv：系统调用参数字段 sigvec（类型 syscallarg(struct）；系统调用参数字段 nsv（类型 syscallarg(struct） */
	syscallarg(struct sigvec *) nsv;
	/* sigvec/osv：系统调用参数字段 sigvec（类型 syscallarg(struct）；系统调用参数字段 osv（类型 syscallarg(struct） */
	syscallarg(struct sigvec *) osv;
};

/* 作用：4.3BSD 兼容 sigblock(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct compat_43_sigblock_args {
	/* mask：位掩码 */
	syscallarg(int) mask;
};

/* 作用：4.3BSD 兼容 sigsetmask(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct compat_43_sigsetmask_args {
	/* mask：位掩码 */
	syscallarg(int) mask;
};

/* 作用：sigsuspend(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct sigsuspend_args {
	/* mask：位掩码 */
	syscallarg(int) mask;
};

/* 作用：4.3BSD 兼容 sigstack(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct compat_43_sigstack_args {
	/* sigstack/nss：系统调用参数字段 sigstack（类型 syscallarg(struct）；系统调用参数字段 nss（类型 syscallarg(struct） */
	syscallarg(struct sigstack *) nss;
	/* sigstack/oss：系统调用参数字段 sigstack（类型 syscallarg(struct）；系统调用参数字段 oss（类型 syscallarg(struct） */
	syscallarg(struct sigstack *) oss;
};

/* 作用：4.3BSD 兼容 recvmsg(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct compat_43_recvmsg_args {
	/* s：套接字/文件描述符参数 */
	syscallarg(int) s;
	/* omsghdr/msg：系统调用参数字段 omsghdr（类型 syscallarg(struct）；系统调用参数字段 msg（类型 syscallarg(struct） */
	syscallarg(struct omsghdr *) msg;
	/* flags：标志位集合 */
	syscallarg(int) flags;
};

/* 作用：4.3BSD 兼容 sendmsg(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct compat_43_sendmsg_args {
	/* s：套接字/文件描述符参数 */
	syscallarg(int) s;
	/* caddr_t/msg：系统调用参数字段 caddr_t（类型 syscallarg(caddr_t)）；系统调用参数字段 msg（类型 syscallarg(caddr_t)） */
	syscallarg(caddr_t) msg;
	/* flags：标志位集合 */
	syscallarg(int) flags;
};

/* 作用：vtrace 跟踪系统调用参数 */
struct vtrace_args {
	/* request：系统调用参数字段 request（类型 syscallarg(int)） */
	syscallarg(int) request;
	/* value：数值 */
	syscallarg(int) value;
};

/* 作用：gettimeofday(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct gettimeofday_args {
	/* timeval/tp：系统调用参数字段 timeval（类型 syscallarg(struct）；终端指针 */
	syscallarg(struct timeval *) tp;
	/* timezone/tzp：系统调用参数字段 timezone（类型 syscallarg(struct）；系统调用参数字段 tzp（类型 syscallarg(struct） */
	syscallarg(struct timezone *) tzp;
};

/* 作用：getrusage(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct getrusage_args {
	/* who：系统调用参数字段 who（类型 syscallarg(int)） */
	syscallarg(int) who;
	/* rusage/rusage：系统调用参数字段 rusage（类型 syscallarg(struct）；系统调用参数字段 rusage（类型 syscallarg(struct） */
	syscallarg(struct rusage *) rusage;
};

/* 作用：getsockopt(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct getsockopt_args {
	/* s：套接字/文件描述符参数 */
	syscallarg(int) s;
	/* level：协议层/层级 */
	syscallarg(int) level;
	/* name：名称字符串 */
	syscallarg(int) name;
	/* caddr_t/val：系统调用参数字段 caddr_t（类型 syscallarg(caddr_t)）；数值 */
	syscallarg(caddr_t) val;
	/* avalsize：系统调用参数字段 avalsize（类型 syscallarg(int） */
	syscallarg(int *) avalsize;
};

/* 作用：resuba(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct resuba_args {
	/* value：数值 */
	syscallarg(int) value;
};

/* 作用：readv(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct readv_args {
	/* fd：文件描述符 */
	syscallarg(int) fd;
	/* iovec/iovp：系统调用参数字段 iovec（类型 syscallarg(struct）；系统调用参数字段 iovp（类型 syscallarg(struct） */
	syscallarg(struct iovec *) iovp;
	/* u_int/iovcnt：系统调用参数字段 u_int（类型 syscallarg(u_int)）；系统调用参数字段 iovcnt（类型 syscallarg(u_int)） */
	syscallarg(u_int) iovcnt;
};

/* 作用：writev(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct writev_args {
	/* fd：文件描述符 */
	syscallarg(int) fd;
	/* iovec/iovp：系统调用参数字段 iovec（类型 syscallarg(struct）；系统调用参数字段 iovp（类型 syscallarg(struct） */
	syscallarg(struct iovec *) iovp;
	/* u_int/iovcnt：系统调用参数字段 u_int（类型 syscallarg(u_int)）；系统调用参数字段 iovcnt（类型 syscallarg(u_int)） */
	syscallarg(u_int) iovcnt;
};

/* 作用：settimeofday(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct settimeofday_args {
	/* timeval/tv：系统调用参数字段 timeval（类型 syscallarg(struct）；系统调用参数字段 tv（类型 syscallarg(struct） */
	syscallarg(struct timeval *) tv;
	/* timezone/tzp：系统调用参数字段 timezone（类型 syscallarg(struct）；系统调用参数字段 tzp（类型 syscallarg(struct） */
	syscallarg(struct timezone *) tzp;
};

/* 作用：fchown(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct fchown_args {
	/* fd：文件描述符 */
	syscallarg(int) fd;
	/* uid：用户 ID */
	syscallarg(int) uid;
	/* gid：组 ID */
	syscallarg(int) gid;
};

/* 作用：fchmod(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct fchmod_args {
	/* fd：文件描述符 */
	syscallarg(int) fd;
	/* mode：模式/访问权限 */
	syscallarg(int) mode;
};

/* 作用：4.3BSD 兼容 recvfrom(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct compat_43_recvfrom_args {
	/* s：套接字/文件描述符参数 */
	syscallarg(int) s;
	/* caddr_t/buf：系统调用参数字段 caddr_t（类型 syscallarg(caddr_t)）；数据缓冲区 */
	syscallarg(caddr_t) buf;
	/* size_t/len：对象/缓冲区大小：t；数据长度（字节） */
	syscallarg(size_t) len;
	/* flags：标志位集合 */
	syscallarg(int) flags;
	/* caddr_t/from：系统调用参数字段 caddr_t（类型 syscallarg(caddr_t)）；来源地址 */
	syscallarg(caddr_t) from;
	/* fromlenaddr：系统调用参数字段 fromlenaddr（类型 syscallarg(int） */
	syscallarg(int *) fromlenaddr;
};

/* 作用：4.3BSD 兼容 setreuid(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct compat_43_setreuid_args {
	/* ruid：系统调用参数字段 ruid（类型 syscallarg(int)） */
	syscallarg(int) ruid;
	/* euid：有效用户 ID */
	syscallarg(int) euid;
};

/* 作用：4.3BSD 兼容 setregid(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct compat_43_setregid_args {
	/* rgid：系统调用参数字段 rgid（类型 syscallarg(int)） */
	syscallarg(int) rgid;
	/* egid：有效组 ID */
	syscallarg(int) egid;
};

/* 作用：rename(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct rename_args {
	/* from：来源地址 */
	syscallarg(char *) from;
	/* to：目标地址 */
	syscallarg(char *) to;
};

/* 作用：4.3BSD 兼容 truncate(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct compat_43_truncate_args {
	/* path：路径名缓冲区 */
	syscallarg(char *) path;
	/* length：长度 */
	syscallarg(long) length;
};

/* 作用：4.3BSD 兼容 ftruncate(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct compat_43_ftruncate_args {
	/* fd：文件描述符 */
	syscallarg(int) fd;
	/* length：长度 */
	syscallarg(long) length;
};

/* 作用：flock(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct flock_args {
	/* fd：文件描述符 */
	syscallarg(int) fd;
	/* how：系统调用参数字段 how（类型 syscallarg(int)） */
	syscallarg(int) how;
};

/* 作用：mkfifo(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct mkfifo_args {
	/* path：路径名缓冲区 */
	syscallarg(char *) path;
	/* mode：模式/访问权限 */
	syscallarg(int) mode;
};

/* 作用：sendto(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct sendto_args {
	/* s：套接字/文件描述符参数 */
	syscallarg(int) s;
	/* caddr_t/buf：系统调用参数字段 caddr_t（类型 syscallarg(caddr_t)）；数据缓冲区 */
	syscallarg(caddr_t) buf;
	/* size_t/len：对象/缓冲区大小：t；数据长度（字节） */
	syscallarg(size_t) len;
	/* flags：标志位集合 */
	syscallarg(int) flags;
	/* caddr_t/to：系统调用参数字段 caddr_t（类型 syscallarg(caddr_t)）；目标地址 */
	syscallarg(caddr_t) to;
	/* tolen：系统调用参数字段 tolen（类型 syscallarg(int)） */
	syscallarg(int) tolen;
};

/* 作用：shutdown(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct shutdown_args {
	/* s：套接字/文件描述符参数 */
	syscallarg(int) s;
	/* how：系统调用参数字段 how（类型 syscallarg(int)） */
	syscallarg(int) how;
};

/* 作用：socketpair(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct socketpair_args {
	/* domain：协议域 */
	syscallarg(int) domain;
	/* type：类型 */
	syscallarg(int) type;
	/* protocol：系统调用参数字段 protocol（类型 syscallarg(int)） */
	syscallarg(int) protocol;
	/* rsv：系统调用参数字段 rsv（类型 syscallarg(int） */
	syscallarg(int *) rsv;
};

/* 作用：mkdir(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct mkdir_args {
	/* path：路径名缓冲区 */
	syscallarg(char *) path;
	/* mode：模式/访问权限 */
	syscallarg(int) mode;
};

/* 作用：rmdir(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct rmdir_args {
	/* path：路径名缓冲区 */
	syscallarg(char *) path;
};

/* 作用：utimes(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct utimes_args {
	/* path：路径名缓冲区 */
	syscallarg(char *) path;
	/* timeval/tptr：系统调用参数字段 timeval（类型 syscallarg(struct）；系统调用参数字段 tptr（类型 syscallarg(struct） */
	syscallarg(struct timeval *) tptr;
};

/* 作用：adjtime(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct adjtime_args {
	/* timeval/delta：系统调用参数字段 timeval（类型 syscallarg(struct）；系统调用参数字段 delta（类型 syscallarg(struct） */
	syscallarg(struct timeval *) delta;
	/* timeval/olddelta：系统调用参数字段 timeval（类型 syscallarg(struct）；系统调用参数字段 olddelta（类型 syscallarg(struct） */
	syscallarg(struct timeval *) olddelta;
};

/* 作用：4.3BSD 兼容 getpeername(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct compat_43_getpeername_args {
	/* fdes：系统调用参数字段 fdes（类型 syscallarg(int)） */
	syscallarg(int) fdes;
	/* caddr_t/asa：系统调用参数字段 caddr_t（类型 syscallarg(caddr_t)）；系统调用参数字段 asa（类型 syscallarg(caddr_t)） */
	syscallarg(caddr_t) asa;
	/* alen：地址长度 */
	syscallarg(int *) alen;
};

/* 作用：4.3BSD 兼容 sethostid(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct compat_43_sethostid_args {
	/* int32_t/hostid：系统调用参数字段 int32_t（类型 syscallarg(int32_t)）；系统调用参数字段 hostid（类型 syscallarg(int32_t)） */
	syscallarg(int32_t) hostid;
};

/* 作用：4.3BSD 兼容 getrlimit(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct compat_43_getrlimit_args {
	/* u_int/which：系统调用参数字段 u_int（类型 syscallarg(u_int)）；选择项/资源类别 */
	syscallarg(u_int) which;
	/* ogetrlimit/rlp：系统调用参数字段 ogetrlimit（类型 syscallarg(struct）；系统调用参数字段 rlp（类型 syscallarg(struct） */
	syscallarg(struct ogetrlimit *) rlp;
};

/* 作用：4.3BSD 兼容 setrlimit(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct compat_43_setrlimit_args {
	/* u_int/which：系统调用参数字段 u_int（类型 syscallarg(u_int)）；选择项/资源类别 */
	syscallarg(u_int) which;
	/* ogetrlimit/rlp：系统调用参数字段 ogetrlimit（类型 syscallarg(struct）；系统调用参数字段 rlp（类型 syscallarg(struct） */
	syscallarg(struct ogetrlimit *) rlp;
};

/* 作用：4.3BSD 兼容 killpg(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct compat_43_killpg_args {
	/* pgid：进程组 ID */
	syscallarg(int) pgid;
	/* signum：系统调用参数字段 signum（类型 syscallarg(int)） */
	syscallarg(int) signum;
};

/* 作用：quotactl(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct quotactl_args {
	/* path：路径名缓冲区 */
	syscallarg(char *) path;
	/* cmd：命令 */
	syscallarg(int) cmd;
	/* uid：用户 ID */
	syscallarg(int) uid;
	/* caddr_t/arg：系统调用参数字段 caddr_t（类型 syscallarg(caddr_t)）；参数 */
	syscallarg(caddr_t) arg;
};

/* 作用：4.3BSD 兼容 getsockname(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct compat_43_getsockname_args {
	/* fdec：系统调用参数字段 fdec（类型 syscallarg(int)） */
	syscallarg(int) fdec;
	/* caddr_t/asa：系统调用参数字段 caddr_t（类型 syscallarg(caddr_t)）；系统调用参数字段 asa（类型 syscallarg(caddr_t)） */
	syscallarg(caddr_t) asa;
	/* alen：地址长度 */
	syscallarg(int *) alen;
};

/* 作用：nfssvc(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct nfssvc_args {
	/* flag：标志位 */
	syscallarg(int) flag;
	/* caddr_t/argp：系统调用参数字段 caddr_t（类型 syscallarg(caddr_t)）；系统调用参数字段 argp（类型 syscallarg(caddr_t)） */
	syscallarg(caddr_t) argp;
};

/* 作用：4.3BSD 兼容 getdirentries(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct compat_43_getdirentries_args {
	/* fd：文件描述符 */
	syscallarg(int) fd;
	/* buf：数据缓冲区 */
	syscallarg(char *) buf;
	/* u_int/count：系统调用参数字段 u_int（类型 syscallarg(u_int)）；计数 */
	syscallarg(u_int) count;
	/* basep：系统调用参数字段 basep（类型 syscallarg(long） */
	syscallarg(long *) basep;
};

/* 作用：statfs(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct statfs_args {
	/* path：路径名缓冲区 */
	syscallarg(char *) path;
	/* statfs/buf：系统调用参数字段 statfs（类型 syscallarg(struct）；数据缓冲区 */
	syscallarg(struct statfs *) buf;
};

/* 作用：fstatfs(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct fstatfs_args {
	/* fd：文件描述符 */
	syscallarg(int) fd;
	/* statfs/buf：系统调用参数字段 statfs（类型 syscallarg(struct）；数据缓冲区 */
	syscallarg(struct statfs *) buf;
};

/* 作用：getfh(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct getfh_args {
	/* fname：系统调用参数字段 fname（类型 syscallarg(char） */
	syscallarg(char *) fname;
	/* fhandle_t/fhp：系统调用参数字段 fhandle_t（类型 syscallarg(fhandle_t）；系统调用参数字段 fhp（类型 syscallarg(fhandle_t） */
	syscallarg(fhandle_t *) fhp;
};

/* 作用：4.3BSD 兼容 shmsys(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct compat_43_shmsys_args {
	/* which：选择项/资源类别 */
	syscallarg(int) which;
	/* a2：系统调用参数字段 a2（类型 syscallarg(int)） */
	syscallarg(int) a2;
	/* a3：系统调用参数字段 a3（类型 syscallarg(int)） */
	syscallarg(int) a3;
	/* a4：系统调用参数字段 a4（类型 syscallarg(int)） */
	syscallarg(int) a4;
};

/* 作用：setgid(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct setgid_args {
	/* gid_t/gid：组 ID：t；组 ID */
	syscallarg(gid_t) gid;
};

/* 作用：setegid(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct setegid_args {
	/* gid_t/egid：组 ID：t；有效组 ID */
	syscallarg(gid_t) egid;
};

/* 作用：seteuid(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct seteuid_args {
	/* uid_t/euid：用户 ID：t；有效用户 ID */
	syscallarg(uid_t) euid;
};

/* 作用：lfs_bmapv(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct lfs_bmapv_args {
	/* fsid_t/fsidp：系统调用参数字段 fsid_t（类型 syscallarg(fsid_t）；系统调用参数字段 fsidp（类型 syscallarg(fsid_t） */
	syscallarg(fsid_t *) fsidp;
	/* block_info/blkiov：系统调用参数字段 block_info（类型 syscallarg(struct）；系统调用参数字段 blkiov（类型 syscallarg(struct） */
	syscallarg(struct block_info *) blkiov;
	/* blkcnt：系统调用参数字段 blkcnt（类型 syscallarg(int)） */
	syscallarg(int) blkcnt;
};

/* 作用：lfs_markv(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct lfs_markv_args {
	/* fsid_t/fsidp：系统调用参数字段 fsid_t（类型 syscallarg(fsid_t）；系统调用参数字段 fsidp（类型 syscallarg(fsid_t） */
	syscallarg(fsid_t *) fsidp;
	/* block_info/blkiov：系统调用参数字段 block_info（类型 syscallarg(struct）；系统调用参数字段 blkiov（类型 syscallarg(struct） */
	syscallarg(struct block_info *) blkiov;
	/* blkcnt：系统调用参数字段 blkcnt（类型 syscallarg(int)） */
	syscallarg(int) blkcnt;
};

/* 作用：lfs_segclean(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct lfs_segclean_args {
	/* fsid_t/fsidp：系统调用参数字段 fsid_t（类型 syscallarg(fsid_t）；系统调用参数字段 fsidp（类型 syscallarg(fsid_t） */
	syscallarg(fsid_t *) fsidp;
	/* u_long/segment：u：超长名称计数；系统调用参数字段 segment（类型 syscallarg(u_long)） */
	syscallarg(u_long) segment;
};

/* 作用：lfs_segwait(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct lfs_segwait_args {
	/* fsid_t/fsidp：系统调用参数字段 fsid_t（类型 syscallarg(fsid_t）；系统调用参数字段 fsidp（类型 syscallarg(fsid_t） */
	syscallarg(fsid_t *) fsidp;
	/* timeval/tv：系统调用参数字段 timeval（类型 syscallarg(struct）；系统调用参数字段 tv（类型 syscallarg(struct） */
	syscallarg(struct timeval *) tv;
};

/* 作用：stat(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct stat_args {
	/* path：路径名缓冲区 */
	syscallarg(char *) path;
	/* stat/ub：系统调用参数字段 stat（类型 syscallarg(struct）；系统调用参数字段 ub（类型 syscallarg(struct） */
	syscallarg(struct stat *) ub;
};

/* 作用：fstat(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct fstat_args {
	/* fd：文件描述符 */
	syscallarg(int) fd;
	/* stat/sb：系统调用参数字段 stat（类型 syscallarg(struct）；套接字缓冲区 */
	syscallarg(struct stat *) sb;
};

/* 作用：lstat(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct lstat_args {
	/* path：路径名缓冲区 */
	syscallarg(char *) path;
	/* stat/ub：系统调用参数字段 stat（类型 syscallarg(struct）；系统调用参数字段 ub（类型 syscallarg(struct） */
	syscallarg(struct stat *) ub;
};

/* 作用：pathconf(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct pathconf_args {
	/* path：路径名缓冲区 */
	syscallarg(char *) path;
	/* name：名称字符串 */
	syscallarg(int) name;
};

/* 作用：fpathconf(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct fpathconf_args {
	/* fd：文件描述符 */
	syscallarg(int) fd;
	/* name：名称字符串 */
	syscallarg(int) name;
};

/* 作用：getrlimit(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct getrlimit_args {
	/* u_int/which：系统调用参数字段 u_int（类型 syscallarg(u_int)）；选择项/资源类别 */
	syscallarg(u_int) which;
	/* rlimit/rlp：系统调用参数字段 rlimit（类型 syscallarg(struct）；系统调用参数字段 rlp（类型 syscallarg(struct） */
	syscallarg(struct rlimit *) rlp;
};

/* 作用：setrlimit(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct setrlimit_args {
	/* u_int/which：系统调用参数字段 u_int（类型 syscallarg(u_int)）；选择项/资源类别 */
	syscallarg(u_int) which;
	/* rlimit/rlp：系统调用参数字段 rlimit（类型 syscallarg(struct）；系统调用参数字段 rlp（类型 syscallarg(struct） */
	syscallarg(struct rlimit *) rlp;
};

/* 作用：getdirentries(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct getdirentries_args {
	/* fd：文件描述符 */
	syscallarg(int) fd;
	/* buf：数据缓冲区 */
	syscallarg(char *) buf;
	/* u_int/count：系统调用参数字段 u_int（类型 syscallarg(u_int)）；计数 */
	syscallarg(u_int) count;
	/* basep：系统调用参数字段 basep（类型 syscallarg(long） */
	syscallarg(long *) basep;
};

/* 作用：mmap(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct mmap_args {
	/* caddr_t/addr：系统调用参数字段 caddr_t（类型 syscallarg(caddr_t)）；地址 */
	syscallarg(caddr_t) addr;
	/* size_t/len：对象/缓冲区大小：t；数据长度（字节） */
	syscallarg(size_t) len;
	/* prot：系统调用参数字段 prot（类型 syscallarg(int)） */
	syscallarg(int) prot;
	/* flags：标志位集合 */
	syscallarg(int) flags;
	/* fd：文件描述符 */
	syscallarg(int) fd;
	/* pad：系统调用参数字段 pad（类型 syscallarg(long)） */
	syscallarg(long) pad;
	/* off_t/pos：偏移量：t；位置 */
	syscallarg(off_t) pos;
};

/* 作用：lseek(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct lseek_args {
	/* fd：文件描述符 */
	syscallarg(int) fd;
	/* pad：系统调用参数字段 pad（类型 syscallarg(int)） */
	syscallarg(int) pad;
	/* off_t/offset：偏移量：t；对象内偏移 */
	syscallarg(off_t) offset;
	/* whence：系统调用参数字段 whence（类型 syscallarg(int)） */
	syscallarg(int) whence;
};

/* 作用：truncate(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct truncate_args {
	/* path：路径名缓冲区 */
	syscallarg(char *) path;
	/* pad：系统调用参数字段 pad（类型 syscallarg(int)） */
	syscallarg(int) pad;
	/* off_t/length：偏移量：t；长度 */
	syscallarg(off_t) length;
};

/* 作用：ftruncate(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct ftruncate_args {
	/* fd：文件描述符 */
	syscallarg(int) fd;
	/* pad：系统调用参数字段 pad（类型 syscallarg(int)） */
	syscallarg(int) pad;
	/* off_t/length：偏移量：t；长度 */
	syscallarg(off_t) length;
};

/* 作用：__sysctl(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct __sysctl_args {
	/* name：名称字符串 */
	syscallarg(int *) name;
	/* u_int/namelen：系统调用参数字段 u_int（类型 syscallarg(u_int)）；名称长度 */
	syscallarg(u_int) namelen;
	/* old：系统调用参数字段 old（类型 syscallarg(void） */
	syscallarg(void *) old;
	/* size_t/oldlenp：对象/缓冲区大小：t；系统调用参数字段 oldlenp（类型 syscallarg(size_t） */
	syscallarg(size_t *) oldlenp;
	/* new：系统调用参数字段 new（类型 syscallarg(void） */
	syscallarg(void *) new;
	/* size_t/newlen：对象/缓冲区大小：t；系统调用参数字段 newlen（类型 syscallarg(size_t)） */
	syscallarg(size_t) newlen;
};

/* 作用：mlock(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct mlock_args {
	/* caddr_t/addr：系统调用参数字段 caddr_t（类型 syscallarg(caddr_t)）；地址 */
	syscallarg(caddr_t) addr;
	/* size_t/len：对象/缓冲区大小：t；数据长度（字节） */
	syscallarg(size_t) len;
};

/* 作用：munlock(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct munlock_args {
	/* caddr_t/addr：系统调用参数字段 caddr_t（类型 syscallarg(caddr_t)）；地址 */
	syscallarg(caddr_t) addr;
	/* size_t/len：对象/缓冲区大小：t；数据长度（字节） */
	syscallarg(size_t) len;
};

/* 作用：undelete(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct undelete_args {
	/* path：路径名缓冲区 */
	syscallarg(char *) path;
};

/* 作用：shmat(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct shmat_args {
	/* shmid：系统调用参数字段 shmid（类型 syscallarg(int)） */
	syscallarg(int) shmid;
	/* shmaddr：系统调用参数字段 shmaddr（类型 syscallarg(void） */
	syscallarg(void *) shmaddr;
	/* shmflg：系统调用参数字段 shmflg（类型 syscallarg(int)） */
	syscallarg(int) shmflg;
};

/* 作用：shmctl(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct shmctl_args {
	/* shmid：系统调用参数字段 shmid（类型 syscallarg(int)） */
	syscallarg(int) shmid;
	/* cmd：命令 */
	syscallarg(int) cmd;
	/* shmid_ds/buf：shmid：数据段寄存器；数据缓冲区 */
	syscallarg(struct shmid_ds *) buf;
};

/* 作用：shmdt(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct shmdt_args {
	/* shmaddr：系统调用参数字段 shmaddr（类型 syscallarg(void） */
	syscallarg(void *) shmaddr;
};

/* 作用：shmget(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct shmget_args {
	/* key_t/key：系统调用参数字段 key_t（类型 syscallarg(key_t)）；系统调用参数字段 key（类型 syscallarg(key_t)） */
	syscallarg(key_t) key;
	/* size：对象/缓冲区大小 */
	syscallarg(int) size;
	/* shmflg：系统调用参数字段 shmflg（类型 syscallarg(int)） */
	syscallarg(int) shmflg;
};

#undef	syscallarg
