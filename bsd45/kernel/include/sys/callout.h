/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/* 作用：定时调用项，记录到期时间、回调函数与参数 */
struct callout {
	/* callout/c_next：系统接口定义字段 callout（类型 struct）；c：指向下一个节点 */
	struct	callout *c_next;		/* next callout in queue */
	/* c_arg：c：参数 */
	void	*c_arg;				/* function argument */
	/* c_func：函数指针：c：函数指针（系统接口定义回调） */
	void	(*c_func) __P((void *));	/* function to call */
	/* c_time：c：时间戳 */
	int	c_time;				/* ticks to the event */
};

#ifdef KERNEL
struct	callout *callfree, *callout, calltodo;
int	ncallout;
#endif
