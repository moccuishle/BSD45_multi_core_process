/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

#ifndef _SYS_UCRED_H_
#define	_SYS_UCRED_H_

/*
 * Credentials.
 */
/* 作用：用户凭证，供内核进行权限检查 */
struct ucred {
	/* u_short/cr_ref：系统接口定义字段 u_short（类型 u_short）；cr：引用计数 */
	u_short	cr_ref;			/* reference count */
	/* uid_t/cr_uid：用户 ID：t；cr：用户 ID */
	uid_t	cr_uid;			/* effective user id */
	/* cr_ngroups：系统接口定义字段 cr_ngroups（类型 short） */
	short	cr_ngroups;		/* number of groups */
	/* gid_t/cr_groups/NGROUPS：组 ID：t；系统接口定义字段 cr_groups（类型 gid_t）；系统接口定义字段 NGROUPS（类型 gid_t） */
	gid_t	cr_groups[NGROUPS];	/* groups */
};
#define cr_gid cr_groups[0]
#define NOCRED ((struct ucred *)0)	/* no credential available */
#define FSCRED ((struct ucred *)-1)	/* filesystem credential */

#ifdef KERNEL
#define	crhold(cr)	(cr)->cr_ref++

struct ucred	*crcopy __P((struct ucred *cr));
struct ucred	*crdup __P((struct ucred *cr));
void		crfree __P((struct ucred *cr));
struct ucred	*crget __P((void));
int		suser __P((struct ucred *cred, u_short *acflag));
#endif /* KERNEL */

#endif /* !_SYS_UCRED_H_ */
