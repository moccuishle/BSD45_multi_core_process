/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * uring.h - shared submission/completion ring ABI (os.md mechanism 5).
 *
 * One 4 KB page is mapped read/write into the submitting process and also
 * into the kernel.  Userspace writes SQEs and advances sq_tail; the kernel
 * consumes them, then writes CQEs and advances cq_tail.  Indices are free
 * running; the effective count is (tail - head) and the ring size is
 * URING_ENTRIES.
 * 一个 4 KB 页同时映射到提交进程和内核：用户写 SQE 并推进 sq_tail，内核
 * 消费后写 CQE 并推进 cq_tail。索引自由递增，有效数量为 tail-head，
 * 环大小为 URING_ENTRIES。
 */
#ifndef _URING_H_
#define _URING_H_

#define	URING_MAGIC	0x5552494e	/* "URIN" */
#define	URING_ENTRIES	8
#define	URING_OFF_HDR	0
#define	URING_OFF_SQ	64
#define	URING_OFF_CQ	(URING_OFF_SQ + URING_ENTRIES * 24)

/* 作用：io_uring 提交队列项 */
struct uring_sqe {
	/* sq_op：sq：操作码 */
	unsigned	sq_op;		/* 1 read, 2 write */
	/* sq_fd：sq：文件描述符 */
	unsigned	sq_fd;
	/* sq_off：sq：偏移量 */
	unsigned	sq_off;
	/* sq_len：sq：数据长度（字节） */
	unsigned	sq_len;
	/* sq_buf：sq：数据缓冲区 */
	unsigned	sq_buf;		/* user buffer VA */
	/* sq_user_data：sq：user：数据区 */
	unsigned	sq_user_data;
};

/* 作用：io_uring 完成队列项 */
struct uring_cqe {
	/* cq_user_data：cq：user：数据区 */
	unsigned	cq_user_data;
	/* cq_result：cq：结果 */
	int		cq_result;
	/* cq_flags：cq：标志位集合 */
	unsigned	cq_flags;
};

/* 作用：io_uring 共享环形缓冲区头部 */
struct uring_header {
	/* magic：魔数（格式标识） */
	unsigned	magic;
	/* entries：文件系统字段 entries（类型 unsigned） */
	unsigned	entries;
	/* sq_head：sq：链表头 */
	unsigned	sq_head;	/* kernel consumer */
	/* sq_tail：sq：链表尾 */
	unsigned	sq_tail;	/* user producer */
	/* cq_head：cq：链表头 */
	unsigned	cq_head;	/* user consumer */
	/* cq_tail：cq：链表尾 */
	unsigned	cq_tail;	/* kernel producer */
	/* sq_dropped：文件系统字段 sq_dropped（类型 unsigned） */
	unsigned	sq_dropped;
	/* cq_overflow：文件系统字段 cq_overflow（类型 unsigned） */
	unsigned	cq_overflow;
	/* flags：标志位集合 */
	unsigned	flags;
	/* pad：文件系统字段 pad（类型 unsigned） */
	unsigned	pad[7];
};

/* syscalls */
#define	SYS_URING_SETUP		463
#define	SYS_URING_ENTER		464
#define	SYS_URING_TEARDOWN	465

#endif /* !_URING_H_ */
