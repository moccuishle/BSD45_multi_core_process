/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * The dirent structure defines the format of directory entries returned by 
 * the getdirentries(2) system call.
 *
 * A directory entry has a struct dirent at the front of it, containing its
 * inode number, the length of the entry, and the length of the name
 * contained in the entry.  These are followed by the name padded to a 4
 * byte boundary with null bytes.  All names are guaranteed null terminated.
 * The maximum length of a name in a directory is MAXNAMLEN.
 */

/* 作用：系统接口定义中使用的 dirent 结构，字段含义见各成员注释 */
struct dirent {
	/* u_int32_t/d_fileno：系统接口定义字段 u_int32_t（类型 u_int32_t）；系统接口定义字段 d_fileno（类型 u_int32_t） */
	u_int32_t d_fileno;		/* file number of entry */
	/* u_int16_t/d_reclen：系统接口定义字段 u_int16_t（类型 u_int16_t）；系统接口定义字段 d_reclen（类型 u_int16_t） */
	u_int16_t d_reclen;		/* length of this record */
	/* u_int8_t/d_type：系统接口定义字段 u_int8_t（类型 u_int8_t）；d：类型 */
	u_int8_t  d_type; 		/* file type, see below */
	/* u_int8_t/d_namlen：系统接口定义字段 u_int8_t（类型 u_int8_t）；系统接口定义字段 d_namlen（类型 u_int8_t） */
	u_int8_t  d_namlen;		/* length of string in d_name */
#ifdef _POSIX_SOURCE
	char	d_name[255 + 1];	/* name must be no longer than this */
#else
#define	MAXNAMLEN	255
	char	d_name[MAXNAMLEN + 1];	/* name must be no longer than this */
#endif
};

/*
 * File types
 */
#define	DT_UNKNOWN	 0
#define	DT_FIFO		 1
#define	DT_CHR		 2
#define	DT_DIR		 4
#define	DT_BLK		 6
#define	DT_REG		 8
#define	DT_LNK		10
#define	DT_SOCK		12
#define	DT_WHT		14

/*
 * Convert between stat structure types and directory types.
 */
#define	IFTODT(mode)	(((mode) & 0170000) >> 12)
#define	DTTOIF(dirtype)	((dirtype) << 12)
