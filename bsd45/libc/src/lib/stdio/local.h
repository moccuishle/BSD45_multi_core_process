/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * Information local to this implementation of stdio,
 * in particular, macros and private variables.
 */

extern int	__sflush __P((FILE *));
extern FILE	*__sfp __P((void));
extern int	__srefill __P((FILE *));
extern int	__sread __P((void *, char *, int));
extern int	__swrite __P((void *, char const *, int));
extern fpos_t	__sseek __P((void *, fpos_t, int));
extern int	__sclose __P((void *));
extern void	__sinit __P((void));
extern void	_cleanup __P((void));
extern void	(*__cleanup) __P((void));
extern void	__smakebuf __P((FILE *));
extern int	__swhatbuf __P((FILE *, size_t *, int *));
extern int	_fwalk __P((int (*)(FILE *)));
extern int	__swsetup __P((FILE *));
extern int	__sflags __P((const char *, int *));

extern int	__sdidinit;

/*
 * S438: stream lock.  Every public output entry point takes it, and the
 * internals they call (__sfvwrite, __swbuf) take it again - the lock is
 * recursive per thread, so that is legal and keeps the code free of a
 * parallel set of "unlocked" variants.
 * 中文：S438 流锁。每个公共输出入口都加锁，它们调用的内部函数
 * （__sfvwrite/__swbuf）会再加一次——该锁按线程可重入，所以合法，并且省掉了
 * 一整套平行的 "unlocked" 变体。
 */
extern void	_flockfile(FILE *);
extern void	_funlockfile(FILE *);

#define	FLOCKFILE(fp)	_flockfile(fp)
#define	FUNLOCKFILE(fp)	_funlockfile(fp)

/*
 * S438: the string streams (sprintf/snprintf/scanf families) build a FILE on
 * the stack and only initialise the fields they use.  Those fields now
 * include the stream lock, and an uninitialised lock is a live grenade: a
 * garbage _lock looks "held" and vfprintf() would spin on it forever.  They
 * clear it with three plain assignments (`f._lock = f._lockown =
 * f._lockdepth = 0;`) rather than a macro, because not every one of those
 * files includes this header.
 * 中文：字符串流（sprintf/snprintf/scanf 一族）在栈上构造 FILE，只初始化自己
 * 用到的字段。现在这些字段里多了流锁，而未初始化的锁是颗手榴弹：垃圾 _lock
 * 看起来"已被占用"，vfprintf 会在它上面永远自旋。它们用三句直接赋值清零
 * （`f._lock = f._lockown = f._lockdepth = 0;`），不用宏，因为那几个文件并非
 * 都包含本头文件。
 */

/*
 * Return true iff the given FILE cannot be written now.
 */
#define	cantwrite(fp) \
	((((fp)->_flags & __SWR) == 0 || (fp)->_bf._base == NULL) && \
	 __swsetup(fp))

/*
 * Test whether the given stdio file has an active ungetc buffer;
 * release such a buffer, without restoring ordinary unread data.
 */
#define	HASUB(fp) ((fp)->_ub._base != NULL)
#define	FREEUB(fp) { \
	if ((fp)->_ub._base != (fp)->_ubuf) \
		free((char *)(fp)->_ub._base); \
	(fp)->_ub._base = NULL; \
}

/*
 * test for an fgetln() buffer.
 */
#define	HASLB(fp) ((fp)->_lb._base != NULL)
#define	FREELB(fp) { \
	free((char *)(fp)->_lb._base); \
	(fp)->_lb._base = NULL; \
}
