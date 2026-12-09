/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

 /****************************************************************************
 *									    *
 *  Copyright (c) 1983, 1984 by						    *
 *  DIGITAL EQUIPMENT CORPORATION, Maynard, Massachusetts.		    *
 *  All rights reserved.						    *
 * 									    *
 *  This software is furnished on an as-is basis and may be used and copied *
 *  only with inclusion of the above copyright notice. This software or any *
 *  other copies thereof may be provided or otherwise made available to     *
 *  others only for non-commercial purposes.  No title to or ownership of   *
 *  the software is hereby transferred.					    *
 * 									    *
 *  The information in this software is  subject to change without notice   *
 *  and  should  not  be  construed as  a commitment by DIGITAL EQUIPMENT   *
 *  CORPORATION.							    *
 * 									    *
 *  DIGITAL assumes no responsibility for the use  or  reliability of its   *
 *  software on equipment which is not supplied by DIGITAL.		    *
 * 									    *
 *									    *
 ****************************************************************************/
/* 
 * vsio.h - VS100 I/O command definitions
 * 
 * Author:	Christopher A. Kent
 *		Digital Equipment Corporation
 *		Western Research Lab
 * Date:	Tue Jun 21 1983
 */

/* 
 * Possible ioctl calls
 */

#define	VSIOINIT	_IO('V', 0)		/* init the device */
#define	VSIOSTART	_IOW('V', 1, int)	/* start microcode */
#define	VSIOABORT	_IO('V', 2)		/* abort a command chain */
#define	VSIOPWRUP	_IO('V', 3)		/* power-up reset */
#define	VSIOGETVER	_IOR('V', 4, int)	/* get rom version */
#define	VSIOSYNC	_IO('V', 6)		/* synch with device */
#define	VSIOBBACTL	_IOW('V', 8, int)	/* control the BBA */
#define	VSIOFIBCTL	_IOW('V', 9, int)	/* lamp on/off */
#define	VSIOFIBRETRY	_IOW('V',10, int)	/* fiber retries */
#define	VSIOGETSTATS	_IOR('V',11, vsStats)	/* get statistics */
#define	VSIOGETIOA	_IOR('V',13, vsIoAddrAddr)/* get ioreg address */
#define	VSIOUSERWAIT	_IO('V', 15)	/* wait for user I/O completion */
#define VSIOWAITGO	_IOW('V', 16, caddr_t)	/* wait then go */


#define	VSIO_OFF	0		/* option off */
#define	VSIO_ON		1		/* option on */

#define	VS_FIB_FINITE	1		/* finite retries */
#define	VS_FIB_INFINITE	2		/* infinite retries */

/* 
 * Event queue entries
 */

/* 作用：系统接口定义中使用的 _vs_event 结构，字段含义见各成员注释 */
typedef struct	_vs_event{
	/* u_short/vse_x：系统接口定义字段 u_short（类型 u_short）；vse：X 坐标 */
	u_short	vse_x;		/* x position */
	/* u_short/vse_y：系统接口定义字段 u_short（类型 u_short）；vse：Y 坐标 */
	u_short	vse_y;		/* y position */
	/* u_short/vse_time：系统接口定义字段 u_short（类型 u_short）；vse：时间戳 */
	u_short	vse_time;	/* 10 millisecond units (button only) */
	/* vse_type：vse：类型 */
	char	vse_type;	/* button or motion? */
	/* u_char/vse_key：系统接口定义字段 u_char（类型 u_char）；系统接口定义字段 vse_key（类型 u_char） */
	u_char	vse_key;	/* the key (button only) */
	/* vse_direction：系统接口定义字段 vse_direction（类型 char） */
	char	vse_direction;	/* which direction (button only) */
	/* vse_device：系统接口定义字段 vse_device（类型 char） */
	char	vse_device;	/* which device (button only) */
}vsEvent;

#define	VSE_BUTTON	0		/* button moved */
#define	VSE_MMOTION	1		/* mouse moved */
#define	VSE_TMOTION	2		/* tablet moved */

#define	VSE_KBTUP	0		/* up */
#define	VSE_KBTDOWN	1		/* down */

#define	VSE_MOUSE	1		/* mouse */
#define	VSE_DKB		2		/* main keyboard */
#define	VSE_TABLET	3		/* graphics tablet */
#define	VSE_AUX		4		/* auxiliary */
#define	VSE_CONSOLE	5		/* console */

/* 作用：系统接口定义中使用的 _vsStats 结构，字段含义见各成员注释 */
typedef struct _vsStats{
	/* errors：系统接口定义字段 errors（类型 int） */
	int	errors;			/* count errors */
	/* unsolIntr：系统接口定义字段 unsolIntr（类型 int） */
	int	unsolIntr;		/* count unsolicited interrupts */
	/* overruns：系统接口定义字段 overruns（类型 int） */
	int	overruns;		/* event queue overruns */
	/* flashes：系统接口定义字段 flashes（类型 int） */
	int	flashes;		/* flashes on fiber link */
	/* ignites：系统接口定义字段 ignites（类型 int） */
	int	ignites;		/* times turned on */
	/* douses：系统接口定义字段 douses（类型 int） */
	int	douses;			/* times turned off */
	/* linkErrors：系统接口定义字段 linkErrors（类型 int） */
	int	linkErrors;		/* link errors */
}vsStats;

/* 作用：系统接口定义中使用的 _vs_cursor 结构，字段含义见各成员注释 */
typedef struct _vs_cursor{
	/* x：X 坐标 */
	short x;
	/* y：Y 坐标 */
	short y;
}vsCursor;

/* 作用：系统接口定义中使用的 _vs_box 结构，字段含义见各成员注释 */
typedef struct _vs_box {
	/* bottom：系统接口定义字段 bottom（类型 short） */
	short bottom;
	/* right：系统接口定义字段 right（类型 short） */
	short right;
	/* left：系统接口定义字段 left（类型 short） */
	short left;
	/* top：系统接口定义字段 top（类型 short） */
	short top;
}vsBox;

/* 作用：系统接口定义中使用的 _vsIoAddr 结构，字段含义见各成员注释 */
typedef struct _vsIoAddr {
	/* ioreg：系统接口定义字段 ioreg（类型 short） */
	short	 *ioreg;
	/* status：状态 */
	short	 status;
	/* caddr_t/obuff：系统接口定义字段 caddr_t（类型 caddr_t）；系统接口定义字段 obuff（类型 caddr_t） */
	caddr_t  obuff;
	/* obufflen：系统接口定义字段 obufflen（类型 int） */
	int	 obufflen;
	/* reloc：系统接口定义字段 reloc（类型 int） */
	int	 reloc;
	/* vsEvent/ibuff：系统接口定义字段 vsEvent（类型 vsEvent）；系统接口定义字段 ibuff（类型 vsEvent） */
	vsEvent  *ibuff;
	/* iqsize：系统接口定义字段 iqsize（类型 int） */
	int	 iqsize;		/* may assume power of 2 */
	/* ihead：系统接口定义字段 ihead（类型 int） */
	int	 ihead;			/* atomic write */
	/* itail：系统接口定义字段 itail（类型 int） */
	int	 itail;			/* atomic read */
	/* vsCursor/mouse：系统接口定义字段 vsCursor（类型 vsCursor）；系统接口定义字段 mouse（类型 vsCursor） */
	vsCursor mouse;			/* atomic read/write */
	/* vsBox/mbox：系统接口定义字段 vsBox（类型 vsBox）；系统接口定义字段 mbox（类型 vsBox） */
	vsBox	 mbox;			/* atomic read/write */
} vsIoAddr;
typedef vsIoAddr *vsIoAddrAddr;
