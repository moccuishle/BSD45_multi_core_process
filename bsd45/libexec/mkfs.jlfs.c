/*
 * mkfs.jlfs - create an empty JLFS (4.4BSD-Lite2 UFS1) filesystem from inside
 * the BSD45 guest.
 *
 * 中文：mkfs.jlfs —— 客户机内把一个空白 JLFS（4.4BSD-Lite2 UFS1）文件系统
 * 写到裸盘上。它是宿主 hdd/mkjlfs.ps1 的客机版，布局逐字节一致：
 *
 *	superblock @ 8192	(struct fs, fs_magic at +1372)
 *	cylinder group @ frag 24 (native JLFS bitmap: cg_rebuild() image)
 *	inode table  @ frag 64
 *	root dir     @ frag dblkno
 *
 * so "mkfs.jlfs -s N -i IPG" in the guest produces exactly the image
 * "mkjlfs.ps1 -o out -size N -ipg IPG" produces on the host (no files), which
 * is what the S566 test compares byte for byte.
 * 中文：所以客户机里 “mkfs.jlfs -s N -i IPG” 与宿主 “mkjlfs.ps1 -size N
 * -ipg IPG” 对同一尺寸、同一 ipg 产出的空文件系统镜像逐字节相同（S566 用
 * 这一点做客观校验）。
 *
 * The raw disk is /dev/wd0c: a byte-addressed view of the primary ATA master
 * (see kernel/sys/kern_syscall.c, FD_WD).  Its size is whatever
 * lseek(fd, 0, SEEK_END) reports, so -s is only needed to make a filesystem
 * smaller than the disk.  Writes must be 512-byte aligned, which the kernel
 * enforces.
 * 中文：裸盘设备是 /dev/wd0c —— 主 ATA 主盘的按字节寻址视图（见
 * kernel/sys/kern_syscall.c 的 FD_WD）。尺寸取 lseek(fd, 0, SEEK_END)，-s
 * 只用于建比整盘小的文件系统；读写按 512 对齐，由内核检查。
 *
 * usage: mkfs.jlfs [-s bytes] [-i ipg] [device]
 */
#include <sys/types.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define	DEV_BSIZE	512
#define	BSIZE		4096
#define	FSIZE		512
#define	FRAG		8		/* BSIZE / FSIZE */
#define	BSHIFT		12
#define	FSHIFT		9
#define	FRAGSHIFT	3

#define	INOSIZE		128
#define	INOPB		(BSIZE / INOSIZE)	/* 32 */
#define	NINDIR		(BSIZE / 4)		/* 1024 */

#define	IFMT		0170000
#define	IFDIR		0040000
#define	IFREG		0100000

#define	FS_MAGIC	0x011954
#define	CG_MAGIC	0x4a4c4653
#define	CG_INOMAP	64

#define	DT_DIR		4

/* layout, in fragments (1 frag = 1 512-byte device sector here) */
#define	IBLKNO		64
#define	CSADDR		24
#define	SBLOCK		8192		/* byte offset of the superblock */
#define	SBSIZE		8192

/* The guest kernel keeps its cylinder-group block in a 17920-byte buffer
 * (kernel/fs/jlfs/jlfs.c, f_cg); refuse anything it could not mount. */
#define	CG_MAX		17920

static unsigned char sb[SBSIZE];
static unsigned char cg[CG_MAX];
static unsigned char dirblk[BSIZE];
static unsigned char sec[DEV_BSIZE];

static void
w16(unsigned char *p, int off, unsigned v)
{

	p[off] = v & 0xff;
	p[off + 1] = (v >> 8) & 0xff;
}

static void
w32(unsigned char *p, int off, unsigned v)
{

	p[off] = v & 0xff;
	p[off + 1] = (v >> 8) & 0xff;
	p[off + 2] = (v >> 16) & 0xff;
	p[off + 3] = (v >> 24) & 0xff;
}

static void
w64(unsigned char *p, int off, unsigned hi, unsigned lo)
{

	w32(p, off, lo);
	w32(p, off + 4, hi);
}

/* pwrite() without pwrite(): the guest libc only has lseek + write. */
static int
put(int fd, long off, const void *buf, int len)
{
	const char *p = buf;
	int n;

	if (lseek(fd, (off_t)off, SEEK_SET) != (off_t)off)
		return (-1);
	while (len > 0) {
		n = write(fd, p, len);
		if (n <= 0)
			return (-1);
		p += n;
		len -= n;
	}
	return (0);
}

static int
zap(int fd, long from, long to)
{
	static const char zero[BSIZE];
	long off;
	int len;

	for (off = from; off < to; off += len) {
		len = (int)((to - off > BSIZE) ? BSIZE : to - off);
		if (put(fd, off, zero, len) < 0)
			return (-1);
	}
	return (0);
}

/*
 * One struct direct: ino(4) reclen(2) type(1) namlen(1) name, padded to a
 * 4-byte boundary.  Identical to dirent() in hdd/mkjlfs.ps1.
 */
static int
mkdirent(unsigned char *p, unsigned ino, int type, const char *name)
{
	int namlen = strlen(name);
	int reclen = (8 + namlen + 1 + 3) & ~3;

	w32(p, 0, ino);
	w16(p, 4, reclen);
	p[6] = type;
	p[7] = namlen;
	memcpy(p + 8, name, namlen);
	return (reclen);
}

/* struct dinode, i386 explicit offsets (hdd/mkjlfs.ps1 Build-Dinode). */
static void
mkdinode(unsigned char *p, int mode, int nlink, unsigned size, unsigned blocks,
    unsigned db0)
{

	memset(p, 0, INOSIZE);
	w16(p, 0, mode);
	w16(p, 2, nlink);
	w64(p, 8, 0, size);		/* di_size */
	w32(p, 40, db0);		/* di_db[0] */
	w32(p, 104, blocks);		/* di_blocks */
	w32(p, 108, 1);			/* di_gen */
}

/* struct fs fields, same offsets and values as Build-Superblock. */
static void
mksuper(unsigned totalfrags, unsigned ipg, unsigned iblkno, unsigned dblkno,
    unsigned cgsize, unsigned ndir, unsigned nifree)
{
	unsigned ncg = 1;

	memset(sb, 0, sizeof(sb));
	w32(sb, 0, 0);
	w32(sb, 4, 0);
	w32(sb, 8, SBLOCK / DEV_BSIZE);		/* fs_sblkno 16 */
	w32(sb, 12, SBLOCK / DEV_BSIZE + SBSIZE / BSIZE);	/* fs_cblkno 18 */
	w32(sb, 16, iblkno);			/* fs_iblkno */
	w32(sb, 20, dblkno);			/* fs_dblkno */
	w32(sb, 36, totalfrags);		/* fs_size */
	w32(sb, 40, totalfrags);		/* fs_dsize */
	w32(sb, 44, ncg);			/* fs_ncg */
	w32(sb, 48, BSIZE);			/* fs_bsize */
	w32(sb, 52, FSIZE);			/* fs_fsize */
	w32(sb, 56, FRAG);			/* fs_frag */
	w32(sb, 72, ~(BSIZE - 1));		/* fs_bmask */
	w32(sb, 76, ~(FSIZE - 1));		/* fs_fmask */
	w32(sb, 80, BSHIFT);			/* fs_bshift */
	w32(sb, 84, FSHIFT);			/* fs_fshift */
	w32(sb, 96, FRAGSHIFT);			/* fs_fragshift */
	w32(sb, 100, 0);			/* fs_fsbtodb */
	w32(sb, 104, SBSIZE);			/* fs_sbsize */
	w32(sb, 116, NINDIR);			/* fs_nindir */
	w32(sb, 120, INOPB);			/* fs_inopb */
	w32(sb, 124, 1);
	w32(sb, 152, CSADDR);			/* fs_csaddr */
	w32(sb, 156, cgsize);			/* fs_cssize */
	w32(sb, 160, cgsize);			/* fs_cgsize */
	w32(sb, 184, ipg);			/* fs_ipg */
	w32(sb, 188, totalfrags);		/* fs_fpg */
	/* fs_cstotal @192: ndir, total frags, nifree, total frags */
	w32(sb, 192, ndir);
	w32(sb, 196, totalfrags);
	w32(sb, 200, nifree);
	w32(sb, 204, totalfrags);
	sb[208] = 0;				/* fs_fmod */
	sb[209] = 1;				/* fs_clean */
	sb[210] = 0;				/* fs_ronly */
	sb[211] = 0;				/* fs_flags */
	sb[212] = '/';				/* fs_fsmnt */
	w32(sb, 1316, 0);			/* fs_contigsumsize */
	w32(sb, 1320, 0);			/* fs_maxsymlinklen */
	w32(sb, 1324, 2);			/* fs_inodefmt */
	w64(sb, 1328, 0x7fffffff, 0xffffffff);	/* fs_maxfilesize */
	w64(sb, 1336, 0xffffffff, ~(BSIZE - 1));/* fs_qbmask */
	w64(sb, 1344, 0xffffffff, ~(FSIZE - 1));/* fs_qfmask */
	w32(sb, 1372, FS_MAGIC);		/* fs_magic */
}

static void
usage(void)
{

	fprintf(stderr, "usage: mkfs.jlfs [-s bytes] [-i ipg] [device]\n");
}

int
main(int argc, char **argv)
{
	const char *dev = "/dev/wd0c";
	long size = -1;
	int ipg = 128;
	int fd, i;
	unsigned totalfrags, fpg, inodefrags, dblkno, fragmap, cgsize;
	unsigned f;

	for (i = 1; i < argc; i++) {
		if (strcmp(argv[i], "-s") == 0 && i + 1 < argc) {
			size = atol(argv[++i]);
			continue;
		}
		if (strcmp(argv[i], "-i") == 0 && i + 1 < argc) {
			ipg = atoi(argv[++i]);
			continue;
		}
		if (argv[i][0] == '-' && argv[i][1] != '\0') {
			usage();
			return (2);
		}
		dev = argv[i];
	}

	fd = open(dev, O_RDWR);
	if (fd < 0) {
		fprintf(stderr, "mkfs.jlfs: %s: %s\n", dev, strerror(errno));
		return (1);
	}
	if (size < 0)
		size = lseek(fd, (off_t)0, SEEK_END);
	if (size <= 0 || (size % FSIZE) != 0) {
		fprintf(stderr, "mkfs.jlfs: bad size %ld (must be a multiple of %d)\n",
		    size, FSIZE);
		return (1);
	}
	if (lseek(fd, (off_t)0, SEEK_END) < (off_t)size) {
		fprintf(stderr, "mkfs.jlfs: %s is smaller than %ld bytes\n", dev,
		    size);
		return (1);
	}
	if (ipg <= 0 || (ipg % INOPB) != 0) {
		fprintf(stderr, "mkfs.jlfs: ipg must be a multiple of %d\n", INOPB);
		return (1);
	}

	totalfrags = size / FSIZE;
	fpg = totalfrags;

	/* The 4.4BSD-Lite2 layout mkjlfs.ps1 writes: inode table at frag 64,
	 * one 4 KiB block of inodes per INOPB inodes, data starts right after. */
	inodefrags = (ipg / INOPB) * FRAG;
	dblkno = IBLKNO + inodefrags;

	/* Cylinder group block: 64-byte header, inode bitmap ((ipg+7)/8), then
	 * the fragment bitmap ((fs_size+7)/8), 512-byte aligned.  The bitmap
	 * offset is clamped to 128 so 128-inode images keep the historic view
	 * (see jlfs_mount()). */
	fragmap = CG_INOMAP + (ipg + 7) / 8;
	fragmap = (fragmap + 7) & ~7u;
	if (fragmap < 128)
		fragmap = 128;
	cgsize = fragmap + (totalfrags + 7) / 8;
	cgsize = (cgsize + DEV_BSIZE - 1) & ~(DEV_BSIZE - 1);
	if (cgsize > CG_MAX) {
		fprintf(stderr, "mkfs.jlfs: cylinder group %u bytes > %d\n", cgsize,
		    CG_MAX);
		return (1);
	}
	if ((unsigned long)CSADDR * DEV_BSIZE + cgsize >
	    (unsigned long)IBLKNO * DEV_BSIZE) {
		fprintf(stderr, "mkfs.jlfs: cg (%u bytes) does not fit before "
		    "frag %d\n", cgsize, IBLKNO);
		return (1);
	}
	if (totalfrags < dblkno + FRAG) {
		fprintf(stderr, "mkfs.jlfs: %ld bytes is too small for ipg %d\n",
		    size, ipg);
		return (1);
	}

	/* 1. wipe superblock + cylinder group + inode table */
	if (zap(fd, 0, (long)dblkno * DEV_BSIZE) < 0)
		goto ioerr;

	/* 2. superblock at 8192, then the cylinder group at frag 24: the cg
	 * overlaps the unused tail of the 8 KiB superblock area, exactly like
	 * mkjlfs.ps1 (which copies the superblock first, the cg second). */
	mksuper(totalfrags, (unsigned)ipg, IBLKNO, dblkno, cgsize, 1,
	    (unsigned)ipg - 1);
	if (put(fd, SBLOCK, sb, SBSIZE) < 0)
		goto ioerr;

	memset(cg, 0, cgsize);
	w32(cg, 0, CG_MAGIC);
	for (f = 0; f < dblkno; f++)		/* boot area, sb, cg, inodes */
		cg[fragmap + f / 8] |= 1u << (f % 8);
	cg[CG_INOMAP] |= 1u << 0;		/* inode 1 reserved */
	cg[CG_INOMAP + (2 - 1) / 8] |= 1u << ((2 - 1) % 8);	/* root dir */
	cg[fragmap + dblkno / 8] |= 1u << (dblkno % 8);	/* its data block */
	if (put(fd, (long)CSADDR * DEV_BSIZE, cg, (int)cgsize) < 0)
		goto ioerr;

	/* 3. inode 2 = root directory (hdd/mkjlfs.ps1: mode 040755, nlink 2,
	 * one 4 KiB block of directory data at frag dblkno) */
	memset(sec, 0, sizeof(sec));
	mkdinode(sec + ((2 - 1) % INOPB) * INOSIZE, IFDIR | 0755, 2, 12, FRAG,
	    dblkno);
	if (put(fd, (long)IBLKNO * DEV_BSIZE, sec, DEV_BSIZE) < 0)
		goto ioerr;

	/* 4. the root directory itself.  mkjlfs.ps1 only gives "/" a single "."
	 * entry (its '..' insert is skipped for the root), so the dir is 12
	 * bytes; do the same to keep the image byte-identical. */
	memset(dirblk, 0, sizeof(dirblk));
	mkdirent(dirblk, 2, DT_DIR, ".");
	if (put(fd, (long)dblkno * DEV_BSIZE, dirblk, BSIZE) < 0)
		goto ioerr;

	/* 5. read one superblock sector back: the raw WRITE path is new, so prove
	 * that what the kernel stored is what we built.  Sector 18 holds the
	 * bytes at SBLOCK+1024, which the cylinder group does not overlap. */
	if (lseek(fd, (off_t)(SBLOCK + 1024), SEEK_SET) != (off_t)(SBLOCK + 1024) ||
	    read(fd, sec, DEV_BSIZE) != DEV_BSIZE) {
		fprintf(stderr, "mkfs.jlfs: %s: read-back failed: %s\n", dev,
		    strerror(errno));
		return (1);
	}
	if (memcmp(sec, sb + 1024, DEV_BSIZE) != 0) {
		fprintf(stderr, "mkfs.jlfs: %s: superblock read-back mismatch\n",
		    dev);
		return (1);
	}

	close(fd);
	printf("JLFS image: %s (%ld bytes)\n", dev, size);
	printf("  superblock @%d  magic=0x%06x  bsize=%d fsize=%d\n", SBLOCK,
	    FS_MAGIC, BSIZE, FSIZE);
	printf("  inodes: 1/%d  inode_table@frag%d  data@frag%u\n", ipg, IBLKNO,
	    dblkno);
	printf("  verified: superblock read-back matches\n");
	return (0);

ioerr:
	fprintf(stderr, "mkfs.jlfs: %s: write failed: %s\n", dev,
	    strerror(errno));
	return (1);
}
