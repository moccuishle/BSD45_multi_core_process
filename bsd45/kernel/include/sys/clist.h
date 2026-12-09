/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

struct cblock {
	struct cblock *c_next;		/* next cblock in queue */
	char c_quote[CBQSIZE];		/* quoted characters */
	char c_info[CBSIZE];		/* characters */
};

#ifdef KERNEL
extern	struct cblock *cfree, *cfreelist;
extern	int cfreecount, nclist;
#endif
