/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/* must be at least 32 to guarantee ANSI conformance */
#define	ATEXIT_SIZE	32

struct atexit {
	struct atexit *next;		/* next in list */
	int ind;			/* next index in this table */
	void (*fns[ATEXIT_SIZE])();	/* the table itself */
};

extern struct atexit *__atexit;	/* points to head of LIFO stack */
