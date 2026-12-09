/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * 4.3 COMPATIBILITY FILE
 *
 * User visible structures and constants related to terminal handling.
 */
#ifndef _SYS_TTYCHARS_H_
#define	_SYS_TTYCHARS_H_

/* 作用：系统接口定义中使用的 ttychars 结构，字段含义见各成员注释 */
struct ttychars {
	/* tc_erase：系统接口定义字段 tc_erase（类型 char） */
	char	tc_erase;	/* erase last character */
	/* tc_kill：系统接口定义字段 tc_kill（类型 char） */
	char	tc_kill;	/* erase entire line */
	/* tc_intrc：系统接口定义字段 tc_intrc（类型 char） */
	char	tc_intrc;	/* interrupt */
	/* tc_quitc：系统接口定义字段 tc_quitc（类型 char） */
	char	tc_quitc;	/* quit */
	/* tc_startc：系统接口定义字段 tc_startc（类型 char） */
	char	tc_startc;	/* start output */
	/* tc_stopc：系统接口定义字段 tc_stopc（类型 char） */
	char	tc_stopc;	/* stop output */
	/* tc_eofc：系统接口定义字段 tc_eofc（类型 char） */
	char	tc_eofc;	/* end-of-file */
	/* tc_brkc：系统接口定义字段 tc_brkc（类型 char） */
	char	tc_brkc;	/* input delimiter (like nl) */
	/* tc_suspc：系统接口定义字段 tc_suspc（类型 char） */
	char	tc_suspc;	/* stop process signal */
	/* tc_dsuspc：系统接口定义字段 tc_dsuspc（类型 char） */
	char	tc_dsuspc;	/* delayed stop process signal */
	/* tc_rprntc：系统接口定义字段 tc_rprntc（类型 char） */
	char	tc_rprntc;	/* reprint line */
	/* tc_flushc：系统接口定义字段 tc_flushc（类型 char） */
	char	tc_flushc;	/* flush output (toggles) */
	/* tc_werasc：系统接口定义字段 tc_werasc（类型 char） */
	char	tc_werasc;	/* word erase */
	/* tc_lnextc：系统接口定义字段 tc_lnextc（类型 char） */
	char	tc_lnextc;	/* literal next character */
};
#ifdef USE_OLD_TTY
#include <sys/ttydefaults.h>	/* to pick up character defaults */
#endif
#endif /* !_SYS_TTYCHARS_H_ */
