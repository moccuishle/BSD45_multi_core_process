/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * frame.h - VAX trap frame.
 */
#ifndef _MACHINE_FRAME_H_
#define _MACHINE_FRAME_H_

struct trapframe {
	unsigned	tf_psl;
	unsigned	tf_pc;
	unsigned	tf_sp;
	unsigned	tf_r0, tf_r1, tf_r2, tf_r3, tf_r4, tf_r5;
	unsigned	tf_r6, tf_r7, tf_r8, tf_r9, tf_r10, tf_r11;
	unsigned	tf_ap;
	unsigned	tf_fp;
};

struct intrframe {
	struct trapframe if_tf;
};

struct clockframe {
	struct trapframe cf_tf;
};

#endif /* _MACHINE_FRAME_H_ */
