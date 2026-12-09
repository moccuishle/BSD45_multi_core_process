/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/* 作用：系统接口定义中使用的 cblock 结构，字段含义见各成员注释 */
struct cblock {
	/* cblock/c_next：系统接口定义字段 cblock（类型 struct）；c：指向下一个节点 */
	struct cblock *c_next;		/* next cblock in queue */
	/* c_quote/CBQSIZE：系统接口定义字段 c_quote（类型 char）；系统接口定义字段 CBQSIZE（类型 char） */
	char c_quote[CBQSIZE];		/* quoted characters */
	/* c_info/CBSIZE：系统接口定义字段 c_info（类型 char）；系统接口定义字段 CBSIZE（类型 char） */
	char c_info[CBSIZE];		/* characters */
};

#ifdef KERNEL
extern	struct cblock *cfree, *cfreelist;
extern	int cfreecount, nclist;
#endif
