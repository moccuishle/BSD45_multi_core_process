/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

#ifndef _ASSERT_H_
#define	_ASSERT_H_

#ifdef NDEBUG
#define	assert(expression)
#define	_assert(expression)
#else
#define	assert(expression) { \
	if (!(expression)) { \
		(void)fprintf(stderr, \
		    "assertion \"%s\" failed: file \"%s\", line %d\n", \
		    "expression", __FILE__, __LINE__); \
		exit(2); \
	} \
}
#define	_assert(expression)	assert(expression)
#endif

#endif /* !_ASSERT_H_ */
