/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/* 作用：网络协议栈中使用的 tuba_cache 结构，字段含义见各成员注释 */
struct tuba_cache {
	/* radix_node/tc_nodes：网络协议栈字段 radix_node（类型 struct）；网络协议栈字段 tc_nodes（类型 struct） */
	struct	radix_node tc_nodes[2];		/* convenient lookup */
	/* tc_refcnt：tc：引用计数 */
	int	tc_refcnt;
	/* tc_time：tc：时间戳 */
	int	tc_time;			/* last looked up */
	/* tc_flags：tc：标志位集合 */
	int	tc_flags;
#define TCF_PERM	1
	int	tc_index;
	/* u_short/tc_sum：网络协议栈字段 u_short（类型 u_short）；网络协议栈字段 tc_sum（类型 u_short） */
	u_short	tc_sum;				/* cksum of nsap inc. length */
	/* u_short/tc_ssum：网络协议栈字段 u_short（类型 u_short）；网络协议栈字段 tc_ssum（类型 u_short） */
	u_short	tc_ssum;			/* swab(tc_sum) */
	/* sockaddr_iso/tc_siso：网络协议栈字段 sockaddr_iso（类型 struct）；网络协议栈字段 tc_siso（类型 struct） */
	struct	sockaddr_iso tc_siso;		/* for responding */
	/* iso_addr/tc_addr：iso：地址；tc：地址 */
	struct	iso_addr tc_addr;
};

#define ADDCARRY(x)  (x >= 65535 ? x -= 65535 : x)
#define REDUCE(a, b) { union { u_short s[2]; long l;} l_util; long x; \
	l_util.l = (b); x = l_util.s[0] + l_util.s[1]; ADDCARRY(x); \
	if (x == 0) x = 0xffff; a = x;}
#define SWAB(a, b) { union { u_char c[2]; u_short s;} s; u_char t; \
	s.s = (b); t = s.c[0]; s.c[0] = s.c[1]; s.c[1] = t; a = s.s;}

#ifdef KERNEL
extern	int	tuba_table_size;
extern	struct	tuba_cache **tuba_table;
extern	struct	radix_node_head *tuba_tree;
#endif
