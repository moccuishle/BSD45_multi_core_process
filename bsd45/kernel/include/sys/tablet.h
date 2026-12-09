/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

#ifndef _SYS_TABLET_H_
#define	_SYS_TABLET_H_

 * Tablet line discipline.
 */
#include <sys/ioctl.h>

/*
 * Reads on the tablet return one of the following structures, depending on
 * the underlying tablet type.  The first two are defined such that a read of
 * sizeof (gtcopos) on a non-gtco tablet will return meaningful info.  The
 * in-proximity bit is simulated where the tablet does not directly provide
 * the information.
 */
/* 作用：系统接口定义中使用的 tbpos 结构，字段含义见各成员注释 */
struct	tbpos {
	/* int32_t/xpos/ypos：系统接口定义字段 int32_t（类型 int32_t）；系统接口定义字段 xpos（类型 int32_t）；系统接口定义字段 ypos（类型 int32_t） */
	int32_t	xpos, ypos;	/* raw x-y coordinates */
	/* int16_t/status：系统接口定义字段 int16_t（类型 int16_t）；状态 */
	int16_t	status;		/* buttons/pen down */
#define	TBINPROX	0100000		/* pen in proximity of tablet */
	int16_t	scount;		/* sample count */
};

/* 作用：系统接口定义中使用的 gtcopos 结构，字段含义见各成员注释 */
struct	gtcopos {
	/* int32_t/xpos/ypos：系统接口定义字段 int32_t（类型 int32_t）；系统接口定义字段 xpos（类型 int32_t）；系统接口定义字段 ypos（类型 int32_t） */
	int32_t	xpos, ypos;	/* raw x-y coordinates */
	/* int16_t/status：系统接口定义字段 int16_t（类型 int16_t）；状态 */
	int16_t	status;		/* as above */
	/* int16_t/scount：系统接口定义字段 int16_t（类型 int16_t）；系统接口定义字段 scount（类型 int16_t） */
	int16_t	scount;		/* sample count */
	/* int16_t/xtilt/ytilt：系统接口定义字段 int16_t（类型 int16_t）；系统接口定义字段 xtilt（类型 int16_t）；系统接口定义字段 ytilt（类型 int16_t） */
	int16_t	xtilt, ytilt;	/* raw tilt */
	/* int16_t/pressure：系统接口定义字段 int16_t（类型 int16_t）；系统接口定义字段 pressure（类型 int16_t） */
	int16_t	pressure;
	/* int16_t/pad：系统接口定义字段 int16_t（类型 int16_t）；系统接口定义字段 pad（类型 int16_t） */
	int16_t	pad;		/* pad to longword boundary */
};

/* 作用：系统接口定义中使用的 polpos 结构，字段含义见各成员注释 */
struct	polpos {
	/* int16_t/p_x/p_y/p_z：系统接口定义字段 int16_t（类型 int16_t）；指针：X 坐标；指针：Y 坐标；指针：压缩槽 */
	int16_t	p_x, p_y, p_z;	/* raw 3-space coordinates */
	/* int16_t/p_azi/p_pit/p_rol：系统接口定义字段 int16_t（类型 int16_t）；指针：azi；指针：pit；指针：rol */
	int16_t	p_azi, p_pit, p_rol;	/* azimuth, pitch, and roll */
	/* int16_t/p_stat：系统接口定义字段 int16_t（类型 int16_t）；指针：stat */
	int16_t	p_stat;		/* status, as above */
	/* p_key：指针：key */
	char	p_key;		/* calculator input keyboard */
};

#define BIOSMODE	_IOW('b', 1, int)	/* set mode bit(s) */
#define BIOGMODE	_IOR('b', 2, int)	/* get mode bit(s) */
#define	TBMODE		0xfff0		/* mode bits: */
#define		TBPOINT		0x0010		/* single point */
#define		TBRUN		0x0000		/* runs contin. */
#define		TBSTOP		0x0020		/* shut-up */
#define		TBGO		0x0000		/* ~TBSTOP */
#define	TBTYPE		0x000f		/* tablet type: */
#define		TBUNUSED	0x0
#define		TBHITACHI	0x1		/* hitachi tablet */
#define		TBTIGER		0x2		/* hitachi tiger */
#define		TBGTCO		0x3		/* gtco */
#define		TBPOL		0x4		/* polhemus 3space */
#define		TBHDG		0x5		/* hdg-1111b, low res */
#define		TBHDGHIRES	0x6		/* hdg-1111b, high res */
#define		TBDIGI		0x7		/* gtco digi-pad, low res */
#define		TBDIGIHIRES	0x8		/* gtco digi-pad, high res */
#define BIOSTYPE	_IOW('b', 3, int)	/* set tablet type */
#define BIOGTYPE	_IOR('b', 4, int)	/* get tablet type*/

#endif /* !_SYS_TABLET_H_ */
