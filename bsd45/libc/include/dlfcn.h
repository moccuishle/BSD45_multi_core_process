/*
 * dlfcn.h - dynamic loading, deliberately minimal.
 *
 * BSD45 has no shared libraries yet (the whole userland links statically), and
 * SSCLI is configured with HAVE_DYLIBS 0, so the PAL never calls dlopen().  A
 * couple of PAL translation units still include <dlfcn.h> unconditionally --
 * misc/fmtmessage.c does -- and without the header the whole file fails with
 * "dlfcn.h: No such file or directory".  These stubs keep such files compiling
 * and make an accidental call fail loudly instead of doing nothing.
 * 中文：dlfcn.h，故意做成最小实现。BSD45 还没有共享库（整个用户态是静态
 * 链接），SSCLI 也按 HAVE_DYLIBS 0 配置，PAL 根本不会调 dlopen()。但有几个
 * PAL 源文件无条件 include <dlfcn.h>（misc/fmtmessage.c 就是），没有这个头
 * 文件整个文件直接 "dlfcn.h: No such file or directory"。这些桩让这类文件能
 * 编过，同时让误调在运行时立刻失败而不是悄悄什么都不做。
 */
#ifndef _DLFCN_H_
#define	_DLFCN_H_

#define	RTLD_LAZY	1
#define	RTLD_NOW	2
#define	RTLD_GLOBAL	0x100
#define	RTLD_LOCAL	0

#ifdef __cplusplus
extern "C" {
#endif

void	*dlopen(const char *file, int mode);
int	 dlclose(void *handle);
void	*dlsym(void *handle, const char *name);
char	*dlerror(void);

#ifdef __cplusplus
}
#endif

#endif /* !_DLFCN_H_ */