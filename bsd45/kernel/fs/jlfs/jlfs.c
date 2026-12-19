/*
 * jlfs.c - writable 4.4BSD-Lite2 FFS (UFS1) filesystem for BSD45.
 *
 * Read side is derived from fs/ffs/ffs.c (same on-disk format as
 * hdd/mkffs.py).  On top of that this file adds persistent writes for all
 * seven vnodeops: write / create / remove / mkdir / rmdir / truncate /
 * rename.  Allocation uses a cylinder-group bitmap; a legacy image without
 * a bitmap has one rebuilt by scanning the inode table on first mount.
 *
 * Layout constants MUST match hdd/mkffs.py and fs/ffs/ffs.c.
 */
#include <sys/param.h>
#include <sys/systm.h>
#include <sys/types.h>
#include <sys/malloc.h>
#include <machine/kva.h>	/* S576: KVA_JLFS_CG */

#include "ata.h"
#include "vfs.h"
#include "jlfs.h"

extern void *kern_table_alloc(unsigned long va, unsigned size);

extern void bcopy(const void *, void *, unsigned);
extern void bzero(void *, unsigned);
extern int strcmp(const char *, const char *);
extern int bcmp(const void *, const void *, unsigned);
extern struct vnode *vn_alloc(void);

#define SECSZ       512
#define SBYTE       8192
#define FS_MAGIC    0x011954
#define INOSIZE     128
#define NDADDR      12
#define NIADDR      3
#define IFMT        0170000
#define IFDIR       0040000
#define IFREG       0100000
#define MAXNAMLEN   255
#define DIRSIZ(n)   (((n) + 8 + 3) & ~3)
/* ????????????????????3 ? = 12 KiB?? 600 ???
 * ???????? 4 KiB?? 204 ???gcc-2.3.3 ???? 301 ??5920 B?
 * / config 346 ??6564 B?????
 *
 * ??????????????? .bss ?? atdevbase?glue.c ?????
 * ?atdevbase..+1MB??? KVA_SCRATCH_BASE ??? panic??????? KB?
 * ???????????? 4 KiB ??????? 7 ? = 28 KiB??????
 * ?????? 12 KiB ?? BSS ??? 4 KiB???????????????
 * ?????????? load ??????????/?????????
 * ??????????????????? */
#define JLFS_DIRBUF 12288

static unsigned char jlfs_dirbuf[JLFS_DIRBUF];
static unsigned char jlfs_dirbuf2[JLFS_DIRBUF];

/* offsets inside struct fs */
#define FS_IBLKNO   16
#define FS_DBLKNO   20
#define FS_SIZE     36
#define FS_BSIZE    48
#define FS_FSIZE    52
#define FS_FRAG     56
#define FS_FSBTODB  100
#define FS_NINDIR   116
#define FS_INOPB    120
#define FS_IPG      184
#define FS_CSADDR   152
#define FS_CSSIZE   156
#define FS_MAGICOFF 1372

/* offsets inside the cylinder-group block */
#define CG_MAGIC    0x4a4c4653
#define CG_MAGICOFF 0
#define CG_INOMAP   64
/* CG_FRAGMAP is no longer a constant: it follows the inode bitmap, whose size
 * scales with fs_ipg.  f_fragmap is computed at mount time (128 for legacy
 * 128-inode images). */

/* decoded superblock */
static unsigned f_bsize, f_fsize, f_frag, f_iblkno, f_dblkno;
static unsigned f_ipg, f_inopb, f_nindir, f_fsbtodb, f_size, f_csaddr;
static unsigned f_fragmap, f_cgsize;
static int f_mounted;
/* One CG block holds the inode bitmap (ipg bits) and the fragment bitmap
 * (fs_size bits).  It used to be a 17,920-byte static array, sized for the
 * 64 MiB install image (16,384-byte fragment bitmap), and anything bigger was
 * refused at mount:
 *
 *     cgsize = 64 + ipg/8 + fs_size/4096
 *
 * A 64 MiB cap cannot carry the SSCLI 2.0 tree (122 MB) plus a build tree, so
 * the bitmap has to grow - but *not* in .bss: the note above explains that
 * kernel .bss decides atdevbase, and the layout guard in glue.c panics as soon
 * as the 1 MB device window reaches KVA_SCRATCH_BASE, with only tens of KB of
 * slack.  Growing this array to 512 KiB statically did exactly that
 * ("panic: device window .. overlaps scratch .." on the next boot).
 *
 * So the bitmap is allocated from the kernel heap at mount time and sized to
 * the geometry read from the superblock.  JLFS_CGMAX is the largest geometry
 * accepted, which bounds the allocation: 2 GiB of image needs 512 KiB of
 * bitmap.
 */
/* ????? CG ??? inode ???ipg ????????fs_size ??????? 17,920
 * ????????? 64 MiB ????????? 16,384 ?????????????
 * ?????
 *     cgsize = 64 + ipg/8 + fs_size/4096
 * 64 MiB ????? SSCLI 2.0 ? 122 MB ????????????????**??**??
 * .bss ????????????? .bss ?? atdevbase??? 1 MB ??????
 * KVA_SCRATCH_BASE?glue.c ??????? panic??????? KB???????
 * 512 KiB ?????????????? "panic: device window .. overlaps scratch .."??
 * ??????????????????????????JLFS_CGMAX ?????????
 * ?????????????2 GiB ???? 512 KiB ??? */
#define	JLFS_CGMAX	524288

static unsigned char *f_cg;

static struct vnode jlfs_rootv;

static int jlfs_inode(unsigned ino, unsigned char din[INOSIZE]);
static int cg_flush(void);
static void cg_rebuild(void);
static void cg_mark_dirty(unsigned off, unsigned len);

/*
 * S475: the cylinder group is ~67 KiB on the 256 MiB image (131 sectors,
 * cgsize = 64 + inode bitmap + one bit per 512-byte fragment).  cg_flush()
 * used to write the *whole* block on every single block/inode allocation,
 * so writing one 4 KiB block of a .o file also wrote 67 KiB of bitmap:
 * 16x write amplification on the ATA PIO path, with ata_lock held across
 * all 131 sector transfers.  Other CPUs spinning for ata_lock while holding
 * the BKL produced "spin: lock 0xfe1a1bb0 stuck" and 3 billion spin
 * iterations in a 4-CPU make -j4.
 *
 * The bitmap is already cached in f_cg.  Track which 512-byte sectors were
 * actually modified and flush only those: an allocation touches one byte of
 * the fragment bitmap, so the steady-state flush is one sector, not 131.
 * The on-disk bitmap stays up to date after every alloc/free, so there is no
 * deferred-durability window.
 */
static unsigned char cg_dirty_bits[JLFS_CGMAX / (SECSZ * 8)];

static void
cg_mark_dirty(unsigned off, unsigned len)
{
    unsigned s, e, ns = f_cgsize / SECSZ;

    if (len == 0)
        return;
    s = off / SECSZ;
    e = (off + len - 1) / SECSZ;
    for (; s <= e && s < ns; s++)
        cg_dirty_bits[s >> 3] |= (1u << (s & 7));
}

/* ---------- little-endian helpers ---------- */
static unsigned
le32(const unsigned char *p)
{
    return ((unsigned)p[0]) | ((unsigned)p[1] << 8) |
        ((unsigned)p[2] << 16) | ((unsigned)p[3] << 24);
}
static unsigned
le16(const unsigned char *p)
{
    return ((unsigned)p[0]) | ((unsigned)p[1] << 8);
}
static void
le32put(unsigned char *p, unsigned v)
{
    p[0] = v & 0xff; p[1] = (v >> 8) & 0xff;
    p[2] = (v >> 16) & 0xff; p[3] = (v >> 24) & 0xff;
}
static void
le16put(unsigned char *p, unsigned v)
{
    p[0] = v & 0xff; p[1] = (v >> 8) & 0xff;
}

/* ---------- raw sector I/O ---------- */
static int
jlfs_readsector(unsigned sec, void *buf)
{
    int r, try;
    for (try = 0; try < 4; try++) {
        r = ata_read(sec, 1, buf);
        if (r == 0) return (0);
    }
    return (-1);
}
static int
jlfs_writesector(unsigned sec, const void *buf)
{
    int r, try;
    for (try = 0; try < 4; try++) {
        r = ata_write(sec, 1, buf);
        if (r == 0) return (0);
    }
    return (-1);
}
static unsigned
frag_to_sec(unsigned frag)
{
    return (frag << f_fsbtodb);
}

/* ---------- indirect block helpers ---------- */
/*
 * One f_bsize metadata block holds f_nindir 32-bit entries spread over
 * f_bsize/SECSZ sectors.  indir_get() returns 0 both for a hole and for an
 * I/O error, which is what every caller wants: no usable block.
 */
static unsigned
indir_get(unsigned blk, unsigned idx)
{
    unsigned char secbuf[SECSZ];
    unsigned sec, pos;

    if (blk == 0 || f_nindir == 0 || idx >= f_nindir)
        return (0);
    sec = frag_to_sec(blk) + (idx * 4) / SECSZ;
    pos = (idx * 4) % SECSZ;
    if (jlfs_readsector(sec, secbuf) < 0)
        return (0);
    return (le32(secbuf + pos));
}

static int
indir_set(unsigned blk, unsigned idx, unsigned val)
{
    unsigned char secbuf[SECSZ];
    unsigned sec, pos;

    if (blk == 0 || idx >= f_nindir)
        return (-1);
    sec = frag_to_sec(blk) + (idx * 4) / SECSZ;
    pos = (idx * 4) % SECSZ;
    if (jlfs_readsector(sec, secbuf) < 0)
        return (-1);
    le32put(secbuf + pos, val);
    return (jlfs_writesector(sec, secbuf));
}

/* Write f_bsize zero bytes to a freshly allocated metadata block. */
static int
block_zero(unsigned blk)
{
    static unsigned char zero[4096];

    if (f_bsize == 0 || f_bsize > sizeof(zero))
        return (-1);
    bzero(zero, f_bsize);
    return (ata_write(frag_to_sec(blk), f_bsize / SECSZ, zero) == 0 ? 0 : -1);
}

/* ---------- root vnode helpers ---------- */
struct vnode *
jlfs_root(void) { return (&jlfs_rootv); }
int
jlfs_is_root(struct vnode *vp) { return (vp == &jlfs_rootv); }

/* ------------------------------------------------------------------ */
/* mount                                                               */
/* ------------------------------------------------------------------ */
int
jlfs_mount(void)
{
    unsigned char sb[2048];
    unsigned cssize;
    int r;

    if (ata_present() == 0) {
        printf("jlfs: no ATA disk\n");
        return (-1);
    }
    r = ata_read(SBYTE / SECSZ, 4, sb);
    if (r < 0 || le32(sb + FS_MAGICOFF) != FS_MAGIC) {
        printf("jlfs: no FFS superblock\n");
        return (-1);
    }
    f_bsize  = le32(sb + FS_BSIZE);
    f_fsize  = le32(sb + FS_FSIZE);
    f_frag   = le32(sb + FS_FRAG);
    f_iblkno = le32(sb + FS_IBLKNO);
    f_dblkno = le32(sb + FS_DBLKNO);
    f_inopb  = le32(sb + FS_INOPB);
    f_nindir = le32(sb + FS_NINDIR);
    f_fsbtodb= le32(sb + FS_FSBTODB);
    f_ipg    = le32(sb + FS_IPG);
    f_size   = le32(sb + FS_SIZE);
    f_csaddr = le32(sb + FS_CSADDR);
    cssize   = le32(sb + FS_CSSIZE);
    if (f_bsize == 0 || f_fsize == 0 || f_inopb == 0 || f_ipg == 0 ||
        f_frag == 0 || f_csaddr == 0) {
        printf("jlfs: bad geometry\n");
        return (-1);
    }
    /*
     * CG layout: 64-byte header, inode bitmap ((ipg+7)/8), then the fragment
     * bitmap ((fs_size+7)/8).  Legacy 128-inode images used offset 128; for
     * those the computed offset is 80 and gets clamped back to 128.
     */
    f_fragmap = CG_INOMAP + (f_ipg + 7) / 8;
    f_fragmap = (f_fragmap + 7) & ~7u;
    if (f_fragmap < 128)
        f_fragmap = 128;
    f_cgsize = f_fragmap + (f_size + 7) / 8;
    f_cgsize = (f_cgsize + SECSZ - 1) & ~(SECSZ - 1);
    if (cssize > f_cgsize)
        f_cgsize = (cssize + SECSZ - 1) & ~(SECSZ - 1);
    if (f_cgsize > JLFS_CGMAX) {
        printf("jlfs: cg too large (%u bytes)\n", f_cgsize);
        return (-1);
    }
    /*
     * Allocated, not static: see the JLFS_CGMAX note above.  Mount runs once
     * per boot and never unmounts, so the block is kept for the kernel's
     * lifetime and never freed.
     * S576: never from malloc() - the kernel heap is a 256 KiB .bss arena
     * (stubs.c), which cannot hold the ~395 KiB bitmap of a 1.5 GiB image.
     * Map it at KVA_JLFS_CG from the bump allocator instead; the window sits
     * outside the image, so .bss/atdevbase do not move.
     */
    if (f_cg == 0) {
        f_cg = (unsigned char *)kern_table_alloc(KVA_JLFS_CG,
            (unsigned long)f_cgsize);
        if (f_cg == 0) {
            printf("jlfs: cannot allocate %u-byte cg block\n", f_cgsize);
            return (-1);
        }
    }
    /* load the cylinder-group block; if no JLFS bitmap, reconstruct it */
    if (ata_read(frag_to_sec(f_csaddr), f_cgsize / SECSZ, f_cg) < 0) {
        printf("jlfs: cg read failed\n");
        return (-1);
    }
    if (le32(f_cg + CG_MAGICOFF) != CG_MAGIC) {
        printf("jlfs: rebuilding allocation bitmap\n");
        cg_rebuild();
    }
    printf("jlfs: mounted bsize %d fsize %d frag %d ipg %d\n",
        f_bsize, f_fsize, f_frag, f_ipg);
    f_mounted = 1;
    return (0);
}

int
jlfs_mounted(void) { return (f_mounted); }

/* ------------------------------------------------------------------ */
/* inode / block I/O                                                   */
/* ------------------------------------------------------------------ */
static int
jlfs_inode(unsigned ino, unsigned char din[INOSIZE])
{
    unsigned frag, sec, off;
    /*
     * SMP: local, not static.  read(2) drops the BKL and fills the page
     * cache from several CPUs at once, so two jlfs_inode() calls really do
     * run concurrently; a shared sector buffer lets one CPU's ata_read()
     * overwrite the other's sector between the read and the bcopy, handing
     * back another inode's dinode ("No such file or directory" storm).
     */
    unsigned char secbuf[SECSZ];

    if (ino == 0 || ino > f_ipg)
        return (-1);
    /* inode table is laid out from frag f_iblkno in 4 KiB blocks of
     * f_inopb inodes, so each inode block spans f_frag fragments.  The
     * old code omitted the * f_frag factor: with ipg=128 that only read
     * the first block (inodes 1..32) correctly, which is why every image
     * with more than 32 inodes saw the wrong dinode. */
    frag = f_iblkno + ((ino - 1) / f_inopb) * f_frag;
    off  = ((ino - 1) % f_inopb) * INOSIZE;
    sec  = frag_to_sec(frag) + off / SECSZ;
    off %= SECSZ;
    if (jlfs_readsector(sec, secbuf) < 0)
        return (-1);
    bcopy(secbuf + off, din, INOSIZE);
    return (0);
}

/* write a 128-byte dinode back to its sector (read-modify-write, since the
 * dinode never crosses a 512-byte sector boundary) */
static int
jlfs_putinode(unsigned ino, const unsigned char din[INOSIZE])
{
    unsigned frag, sec, off;
    unsigned char buf[SECSZ];

    if (ino == 0 || ino > f_ipg)
        return (-1);
    frag = f_iblkno + ((ino - 1) / f_inopb) * f_frag;
    off  = ((ino - 1) % f_inopb) * INOSIZE;
    sec  = frag_to_sec(frag) + off / SECSZ;
    off %= SECSZ;
    if (jlfs_readsector(sec, buf) < 0)
        return (-1);
    bcopy(din, buf + off, INOSIZE);
    return (jlfs_writesector(sec, buf));
}

static unsigned
jlfs_lbn_to_frag(const unsigned char din[INOSIZE], unsigned lbn)
{
    unsigned idx;

    if (lbn < NDADDR)
        return (le32(din + 40 + lbn * 4));
    idx = lbn - NDADDR;
    if (idx < f_nindir)
        return (indir_get(le32(din + 88), idx));
    idx -= f_nindir;
    /* di_ib[1]: double indirect, f_nindir single-indirect blocks. */
    if (f_nindir == 0 || idx / f_nindir >= f_nindir)
        return (0);
    {
        unsigned sub = indir_get(le32(din + 92), idx / f_nindir);

        if (sub == 0)
            return (0);
        return (indir_get(sub, idx % f_nindir));
    }
}

static int
jlfs_readfile(const unsigned char din[INOSIZE], unsigned off, void *buf,
    unsigned len)
{
    unsigned size = le32(din + 8);
    unsigned char *out = buf;
    unsigned done = 0;

    if (off >= size)
        return (0);
    if (len > size - off)
        len = size - off;
    while (done < len) {
        unsigned lbn = (off + done) / f_bsize;
        unsigned boff = (off + done) % f_bsize;
        unsigned db, sec;
        unsigned char secbuf[SECSZ];
        unsigned chunk = f_bsize - boff;

        db = jlfs_lbn_to_frag(din, lbn);
        if (db == 0)
            return (-1);
        sec = frag_to_sec(db) + boff / SECSZ;
        while (chunk > 0 && done < len) {
            unsigned n = SECSZ - (boff % SECSZ);
            if (n > chunk) n = chunk;
            if (n > len - done) n = len - done;
            if (jlfs_readsector(sec, secbuf) < 0)
                return (-1);
            bcopy(secbuf + (boff % SECSZ), out + done, n);
            done += n; boff += n; chunk -= n; sec++;
        }
    }
    return ((int)done);
}

/* ------------------------------------------------------------------ */
/* bitmap management                                                   */
/* ------------------------------------------------------------------ */
static int
cg_flush(void)
{
    unsigned s, ns;
    int r = 0;

    if (f_cg == 0)
        return (-1);
    ns = f_cgsize / SECSZ;
    for (s = 0; s < ns; s++) {
        if (!(cg_dirty_bits[s >> 3] & (1u << (s & 7))))
            continue;
        cg_dirty_bits[s >> 3] &= ~(1u << (s & 7));
        if (ata_write(frag_to_sec(f_csaddr) + s, 1, f_cg + s * SECSZ) != 0) {
            cg_dirty_bits[s >> 3] |= (1u << (s & 7));
            r = -1;
        }
    }
    return (r);
}

static void
cg_rebuild(void)
{
    unsigned ino, i;
    bzero(f_cg, f_cgsize);
    le32put(f_cg + CG_MAGICOFF, CG_MAGIC);
    for (i = 0; i < f_dblkno; i++)
        f_cg[f_fragmap + i / 8] |= (1u << (i % 8));
    f_cg[CG_INOMAP] |= (1u << 0);   /* inode 1 reserved */
    for (ino = 2; ino <= f_ipg; ino++) {
        unsigned char din[INOSIZE];
        unsigned mode;
        if (jlfs_inode(ino, din) < 0)
            continue;
        mode = le16(din);
        if ((mode & IFMT) == 0)
            continue;
        f_cg[CG_INOMAP + (ino - 1) / 8] |= (1u << ((ino - 1) % 8));
        for (i = 0; i < NDADDR; i++) {
            unsigned frag = le32(din + 40 + i * 4);
            if (frag >= f_dblkno && frag < f_size)
                f_cg[f_fragmap + frag / 8] |= (1u << (frag % 8));
        }
        {
            unsigned indir = le32(din + 88);
            if (indir >= f_dblkno && indir < f_size) {
                f_cg[f_fragmap + indir / 8] |= (1u << (indir % 8));
                for (i = 0; i < f_nindir; i++) {
                    unsigned frag = indir_get(indir, i);
                    if (frag >= f_dblkno && frag < f_size)
                        f_cg[f_fragmap + frag / 8] |= (1u << (frag % 8));
                }
            }
        }
        {
            unsigned dindir = le32(din + 92);
            if (dindir >= f_dblkno && dindir < f_size) {
                f_cg[f_fragmap + dindir / 8] |= (1u << (dindir % 8));
                for (i = 0; i < f_nindir; i++) {
                    unsigned sub = indir_get(dindir, i);
                    unsigned j;
                    if (sub < f_dblkno || sub >= f_size)
                        continue;
                    f_cg[f_fragmap + sub / 8] |= (1u << (sub % 8));
                    for (j = 0; j < f_nindir; j++) {
                        unsigned frag = indir_get(sub, j);
                        if (frag >= f_dblkno && frag < f_size)
                            f_cg[f_fragmap + frag / 8] |= (1u << (frag % 8));
                    }
                }
            }
        }
    }
    cg_mark_dirty(0, f_cgsize);
    cg_flush();
}

static unsigned
cg_alloc_inode(void)
{
    unsigned ino;
    for (ino = 2; ino <= f_ipg; ino++) {
        unsigned char *b = &f_cg[CG_INOMAP + (ino - 1) / 8];
        unsigned mask = 1u << ((ino - 1) % 8);
        if ((*b & mask) == 0) {
            *b |= mask;
            cg_mark_dirty(CG_INOMAP + (ino - 1) / 8, 1);
            cg_flush();
            return (ino);
        }
    }
    return (0);
}

static void
cg_free_inode(unsigned ino)
{
    f_cg[CG_INOMAP + (ino - 1) / 8] &= ~(1u << ((ino - 1) % 8));
    cg_mark_dirty(CG_INOMAP + (ino - 1) / 8, 1);
    cg_flush();
}

static unsigned
cg_alloc_block(void)
{
    unsigned frag, i;
    for (frag = f_dblkno; frag + f_frag <= f_size; frag += f_frag) {
        int ok = 1;
        for (i = 0; i < f_frag; i++)
            if (f_cg[f_fragmap + (frag + i) / 8] & (1u << ((frag + i) % 8))) {
                ok = 0;
                break;
            }
        if (ok) {
            for (i = 0; i < f_frag; i++)
                f_cg[f_fragmap + (frag + i) / 8] |= (1u << ((frag + i) % 8));
            cg_mark_dirty(f_fragmap + frag / 8,
                ((frag + f_frag - 1) / 8) - (frag / 8) + 1);
            cg_flush();
            return (frag);
        }
    }
    return (0);
}

static void
cg_free_block(unsigned frag)
{
    unsigned i;
    if (frag == 0) return;
    for (i = 0; i < f_frag; i++)
        f_cg[f_fragmap + (frag + i) / 8] &= ~(1u << ((frag + i) % 8));
    cg_mark_dirty(f_fragmap + frag / 8,
        ((frag + f_frag - 1) / 8) - (frag / 8) + 1);
    cg_flush();
}

/* ------------------------------------------------------------------ */
/* file write: grow di_db[] then single- and double-indirect blocks      */
/* ------------------------------------------------------------------ */

/* set the fragment for logical block lbn in din, allocating direct,
 * single-indirect or double-indirect blocks as needed.  Returns the
 * fragment address on success, 0 on failure. */
static unsigned
jlfs_map_frag(unsigned char din[INOSIZE], unsigned lbn)
{
    unsigned frag;

    if (lbn < NDADDR) {
        frag = le32(din + 40 + lbn * 4);
        if (frag == 0) {
            frag = cg_alloc_block();
            if (frag == 0) return (0);
            le32put(din + 40 + lbn * 4, frag);
        }
        return (frag);
    }
    {
        unsigned idx = lbn - NDADDR;
        unsigned indir, f;

        if (idx < f_nindir) {
            indir = le32(din + 88);
            if (indir == 0) {
                indir = cg_alloc_block();
                if (indir == 0) return (0);
                if (block_zero(indir) < 0) {
                    cg_free_block(indir);
                    return (0);
                }
                le32put(din + 88, indir);
            }
            f = indir_get(indir, idx);
            if (f == 0) {
                f = cg_alloc_block();
                if (f == 0) return (0);
                if (indir_set(indir, idx, f) < 0) {
                    cg_free_block(f);
                    return (0);
                }
            }
            return (f);
        }
        idx -= f_nindir;
        /* di_ib[1]: double indirect. */
        if (f_nindir == 0 || idx / f_nindir >= f_nindir)
            return (0);
        {
            unsigned dindir = le32(din + 92);
            unsigned si = idx / f_nindir;
            unsigned ei = idx % f_nindir;
            unsigned sub;

            if (dindir == 0) {
                dindir = cg_alloc_block();
                if (dindir == 0) return (0);
                if (block_zero(dindir) < 0) {
                    cg_free_block(dindir);
                    return (0);
                }
                le32put(din + 92, dindir);
            }
            sub = indir_get(dindir, si);
            if (sub == 0) {
                sub = cg_alloc_block();
                if (sub == 0) return (0);
                if (block_zero(sub) < 0) {
                    cg_free_block(sub);
                    return (0);
                }
                if (indir_set(dindir, si, sub) < 0) {
                    cg_free_block(sub);
                    return (0);
                }
            }
            f = indir_get(sub, ei);
            if (f == 0) {
                f = cg_alloc_block();
                if (f == 0) return (0);
                if (indir_set(sub, ei, f) < 0) {
                    cg_free_block(f);
                    return (0);
                }
            }
            return (f);
        }
    }
}

/* write [off,off+len) into a regular file, growing it.  din is updated
 * (block map + di_size + di_blocks) but NOT written back by this function. */
static int
jlfs_writefile(unsigned char din[INOSIZE], unsigned off, const void *buf,
    unsigned len)
{
    const unsigned char *in = buf;
    unsigned size = le32(din + 8);
    unsigned done = 0;

    while (done < len) {
        unsigned lbn = (off + done) / f_bsize;
        unsigned boff = (off + done) % f_bsize;
        unsigned frag, sec;
        unsigned char secbuf[SECSZ];
        unsigned chunk = f_bsize - boff;

        frag = jlfs_map_frag(din, lbn);
        if (frag == 0) return (-1);
        sec = frag_to_sec(frag) + boff / SECSZ;
        while (chunk > 0 && done < len) {
            unsigned n = SECSZ - (boff % SECSZ);
            if (n > chunk) n = chunk;
            if (n > len - done) n = len - done;
            /* read-modify-write only when the write does not cover the
             * whole sector; a full-sector store replaces it outright and
             * saves one ATA PIO read per sector (as/cc1 write .o files in
             * large aligned chunks). */
            if (n != SECSZ || (boff % SECSZ) != 0) {
                if (jlfs_readsector(sec, secbuf) < 0) return (-1);
            }
            bcopy(in + done, secbuf + (boff % SECSZ), n);
            if (jlfs_writesector(sec, secbuf) < 0) return (-1);
            done += n; boff += n; chunk -= n; sec++;
        }
    }
    if (off + len > size)
        le32put(din + 8, off + len);
    return ((int)done);
}

/* free all data + indirect blocks referenced by din, reset size/map */
static void
jlfs_freefile(unsigned char din[INOSIZE])
{
    unsigned i;
    for (i = 0; i < NDADDR; i++) {
        cg_free_block(le32(din + 40 + i * 4));
        le32put(din + 40 + i * 4, 0);
    }
    {
        unsigned indir = le32(din + 88);
        if (indir) {
            for (i = 0; i < f_nindir; i++)
                cg_free_block(indir_get(indir, i));
            cg_free_block(indir);
            le32put(din + 88, 0);
        }
    }
    {
        unsigned dindir = le32(din + 92);
        if (dindir) {
            for (i = 0; i < f_nindir; i++) {
                unsigned sub = indir_get(dindir, i);
                unsigned j;
                if (sub == 0)
                    continue;
                for (j = 0; j < f_nindir; j++)
                    cg_free_block(indir_get(sub, j));
                cg_free_block(sub);
            }
            cg_free_block(dindir);
            le32put(din + 92, 0);
        }
    }
    le32put(din + 8, 0);        /* di_size = 0 */
    le32put(din + 104, 0);      /* di_blocks = 0 */
}

/* ------------------------------------------------------------------ */
/* directory helpers                                                   */
/* ------------------------------------------------------------------ */

/* Compare one directory record's name against a C string.  DIRSIZ() rounds
 * 8+namlen up to 4 bytes, so for namlen % 4 == 0 there is no padding byte
 * and the stored name is not NUL-terminated; strcmp() would then run into
 * the next record's di_ino and report a mismatch.  Every comparison goes
 * through the stored namlen instead. */
static int
jlfs_nameeq(const unsigned char *nm, unsigned namlen, const char *name)
{
    unsigned n = strlen(name);

    return (namlen == n && bcmp((const char *)nm, name, n) == 0);
}

/* find `name` in dinode din; fill *inop. 0 on found, -ENOENT / -EIO. */
static int
jlfs_dirlookup(const unsigned char din[INOSIZE], const char *name,
    unsigned *inop)
{
    unsigned size = le32(din + 8);
    unsigned char *dirbuf = jlfs_dirbuf;
    unsigned pos;

    if (size > JLFS_DIRBUF || jlfs_readfile(din, 0, dirbuf, size) < 0)
        return (-EIO);
    for (pos = 0; pos + 8 <= size; ) {
        unsigned ino = le32(dirbuf + pos);
        unsigned reclen = le16(dirbuf + pos + 4);
        unsigned namlen = dirbuf[pos + 7];
        if (reclen < 8 || pos + reclen > size)
            return (-EIO);
        if (ino && namlen && namlen <= MAXNAMLEN &&
            jlfs_nameeq(dirbuf + pos + 8, namlen, name)) {
            *inop = ino;
            return (0);
        }
        pos += reclen;
    }
    return (-ENOENT);
}

/* read all entries of directory dinode into dirbuf; return byte size. */
static int
jlfs_dirload(const unsigned char din[INOSIZE], unsigned char *dirbuf,
    unsigned *sizep)
{
    unsigned size = le32(din + 8);
    if (size > JLFS_DIRBUF)
        return (-1);
    if (size == 0) {
        *sizep = 0;
        return (0);
    }
    if (jlfs_readfile(din, 0, dirbuf, size) < 0)
        return (-1);
    *sizep = size;
    return (0);
}

/* store dirbuf[0..size) as the directory data (grows to multiple blocks) */
static int
jlfs_dirstore(unsigned char din[INOSIZE], const unsigned char *dirbuf,
    unsigned size)
{
    unsigned frag = le32(din + 40);
    if (frag == 0) {
        frag = cg_alloc_block();
        if (frag == 0) return (-1);
        le32put(din + 40, frag);
        le32put(din + 104, f_frag);
    }
    if (jlfs_writefile(din, 0, dirbuf, size) < 0)
        return (-1);
    /* writefile only ever grows di_size; when an entry is removed the
     * directory shrinks, and a stale di_size would leave the old records
     * readable past the (moved) directory end - producing duplicate names
     * and lookups that hit a freed inode.  Force the exact size. */
    le32put(din + 8, size);
    return (0);
}

/* append an entry (ino, dtype, name) to directory dinode din */
static int
jlfs_diradd(unsigned char din[INOSIZE], unsigned ino, unsigned char dtype,
    const char *name)
{
    unsigned char *dirbuf = jlfs_dirbuf;
    unsigned size, namlen, reclen;

    if (jlfs_dirload(din, dirbuf, &size) < 0)
        return (-EIO);
    namlen = strlen(name);
    if (namlen == 0 || namlen > MAXNAMLEN)
        return (-ENAMETOOLONG);
    reclen = DIRSIZ(namlen);
    if (size + reclen > JLFS_DIRBUF)
        return (-ENOSPC);
    le32put(dirbuf + size, ino);
    le16put(dirbuf + size + 4, reclen);
    dirbuf[size + 6] = dtype;
    dirbuf[size + 7] = namlen;
    bcopy(name, dirbuf + size + 8, namlen);
    bzero(dirbuf + size + 8 + namlen, reclen - 8 - namlen);
    if (jlfs_dirstore(din, dirbuf, size + reclen) < 0)
        return (-EIO);
    return (0);
}

/* remove entry `name` from directory dinode din, compacting the records
 * after it.  The old code also extended the previous record's reclen to
 * cover the removed one and then moved the tail into that same spot: the
 * extension and the move disagree, so the *next* record ended up inside
 * the previous record (rm b made c unreachable) and the stale di_size kept
 * the moved records readable past the end (duplicate names).  Moving the
 * tail left and shrinking the directory by exactly `reclen` keeps the
 * record chain consistent. */
static int
jlfs_dirremove(unsigned char din[INOSIZE], const char *name)
{
    unsigned char *dirbuf = jlfs_dirbuf;
    unsigned size, pos;

    if (jlfs_dirload(din, dirbuf, &size) < 0)
        return (-EIO);
    for (pos = 0; pos + 8 <= size; ) {
        unsigned reclen = le16(dirbuf + pos + 4);
        unsigned namlen = dirbuf[pos + 7];
        if (reclen < 8 || pos + reclen > size)
            return (-EIO);
        if (namlen && jlfs_nameeq(dirbuf + pos + 8, namlen, name)) {
            bcopy(dirbuf + pos + reclen, dirbuf + pos,
                size - pos - reclen);
            size -= reclen;
            bzero(dirbuf + size, reclen);
            if (jlfs_dirstore(din, dirbuf, size) < 0)
                return (-EIO);
            return (0);
        }
        pos += reclen;
    }
    return (-ENOENT);
}

/* rename an entry in place: if the new name fits in the old record's name
 * field, overwrite it; else rebuild the whole directory. */
static int
jlfs_dirrename(unsigned char din[INOSIZE], const char *old, const char *new)
{
    unsigned char *dirbuf = jlfs_dirbuf, *tmp = jlfs_dirbuf2;
    unsigned size, pos;

    if (jlfs_dirload(din, dirbuf, &size) < 0)
        return (-EIO);
    for (pos = 0; pos + 8 <= size; ) {
        unsigned reclen = le16(dirbuf + pos + 4);
        unsigned namlen = dirbuf[pos + 7];
        if (reclen < 8 || pos + reclen > size)
            return (-EIO);
        if (namlen && jlfs_nameeq(dirbuf + pos + 8, namlen, old)) {
            unsigned nn = strlen(new);
            if (nn == 0 || nn > MAXNAMLEN)
                return (-ENAMETOOLONG);
            if (nn + 8 <= reclen) {
                bzero(dirbuf + pos + 8, reclen - 8);
                bcopy(new, dirbuf + pos + 8, nn);
                dirbuf[pos + 7] = nn;
            } else {
                /* rebuild into tmp with a larger record */
                unsigned o = 0, npos = 0;
                while (o < size) {
                    unsigned rl = le16(dirbuf + o + 4);
                    unsigned nl = dirbuf[o + 7];
                    const char *nm = (const char *)dirbuf + o + 8;
                    if (nl && jlfs_nameeq((const unsigned char *)nm, nl, old)) nm = new, nl = nn;
                    {
                        unsigned nr = DIRSIZ(nl);
                        le32put(tmp + npos, le32(dirbuf + o));
                        le16put(tmp + npos + 4, nr);
                        tmp[npos + 6] = dirbuf[o + 6];
                        tmp[npos + 7] = nl;
                        bcopy(nm, tmp + npos + 8, nl);
                        bzero(tmp + npos + 8 + nl, nr - 8 - nl);
                        npos += nr;
                    }
                    o += rl;
                }
                bcopy(tmp, dirbuf, npos);
                size = npos;
            }
            if (jlfs_dirstore(din, dirbuf, size) < 0)
                return (-EIO);
            return (0);
        }
        pos += reclen;
    }
    return (-ENOENT);
}

/* test whether a directory is empty (only "." and ".." entries) */
static int
jlfs_dirempty(const unsigned char din[INOSIZE])
{
    unsigned char *dirbuf = jlfs_dirbuf;
    unsigned size, pos;
    if (jlfs_dirload(din, dirbuf, &size) < 0)
        return (0);
    for (pos = 0; pos + 8 <= size; ) {
        unsigned reclen = le16(dirbuf + pos + 4);
        unsigned namlen = dirbuf[pos + 7];
        if (reclen < 8 || pos + reclen > size)
            return (0);
        if (namlen == 1 && dirbuf[pos + 8] == '.') { pos += reclen; continue; }
        if (namlen == 2 && dirbuf[pos + 8] == '.' && dirbuf[pos + 9] == '.') {
            pos += reclen; continue;
        }
        if (namlen) return (0);
        pos += reclen;
    }
    return (1);
}

/* ------------------------------------------------------------------ */
/* read-side vnodeops (from ffs.c)                                     */
/* ------------------------------------------------------------------ */
static void
jlfs_statino(unsigned ino, int *type, unsigned *size)
{
    unsigned char din[INOSIZE];
    if (jlfs_inode(ino, din) < 0) {
        *type = VREG; *size = 0; return;
    }
    *type = (le16(din) & IFMT) == IFDIR ? VDIR : VREG;
    *size = le32(din + 8);
}

static int
jlfs_lookup_op(struct vnode *dv, const char *name, struct vnode **vpp)
{
    unsigned char din[INOSIZE];
    unsigned ino, size;
    int type;

    if (dv->type != VDIR) return (-ENOTDIR);
    if (jlfs_inode(dv->lba, din) < 0) return (-EIO);
    if (jlfs_dirlookup(din, name, &ino) < 0) return (-ENOENT);
    jlfs_statino(ino, &type, &size);
    {
        struct vnode *vp = vn_alloc();
        if (vp == 0) return (-ENOMEM);
        vp->type = type;
        vp->ops = dv->ops;
        vp->lba = ino;
        vp->size = size;
        vp->v_key = 0;              /* mutable: key on v_id so writes purge */
        *vpp = vp;
    }
    return (0);
}

static int
jlfs_getattr_op(struct vnode *vp, unsigned *mode, unsigned *size)
{
    unsigned char din[INOSIZE];
    if (jlfs_inode(vp->lba, din) < 0) return (-EIO);
    *mode = le16(din);
    *size = le32(din + 8);
    return (0);
}

static int
jlfs_readraw_op(struct vnode *vp, unsigned off, void *buf, unsigned len)
{
    unsigned char din[INOSIZE];
    if (vp->type == VDIR) return (-EISDIR);
    if (jlfs_inode(vp->lba, din) < 0) return (-EIO);
    { int rv = jlfs_readfile(din, off, buf, len); return (rv < 0 ? -EIO : rv); }
}

static int
jlfs_read_op(struct vnode *vp, unsigned off, void *buf, unsigned len)
{
    if (vp->type == VDIR) return (-EISDIR);
    return (pagecache_read(vp, off, buf, len));
}

static int
jlfs_readdir_op(struct vnode *vp, unsigned *cookie, char *name, int *isdir)
{
    unsigned char din[INOSIZE];
    unsigned char *dirbuf = jlfs_dirbuf;
    unsigned size, pos = *cookie;

    if (vp->type != VDIR) return (-ENOTDIR);
    if (jlfs_inode(vp->lba, din) < 0) return (-EIO);
    size = le32(din + 8);
    if (size == 0 || size > JLFS_DIRBUF ||
        jlfs_readfile(din, 0, dirbuf, size) < 0)
        return (-EIO);
    while (pos + 8 <= size) {
        unsigned ino = le32(dirbuf + pos);
        unsigned reclen = le16(dirbuf + pos + 4);
        unsigned namlen = dirbuf[pos + 7];
        if (reclen < 8 || pos + reclen > size) return (-EIO);
        pos += reclen;
        *cookie = pos;
        if (ino == 0 || namlen == 0 || namlen > MAXNAMLEN) continue;
        bcopy(dirbuf + pos - reclen + 8, name, namlen);
        name[namlen] = 0;
        {
            int t; unsigned s;
            jlfs_statino(ino, &t, &s);
            *isdir = (t == VDIR);
        }
        return (0);
    }
    return (1);
}

/* ------------------------------------------------------------------ */
/* write-side vnodeops                                                 */
/* ------------------------------------------------------------------ */

static int
jlfs_write_op(struct vnode *vp, unsigned off, const void *buf, unsigned len)
{
    unsigned char din[INOSIZE];
    int n;

    if (vp->type == VDIR) return (-EISDIR);
    if (jlfs_inode(vp->lba, din) < 0) return (-EIO);
    n = jlfs_writefile(din, off, buf, len);
    if (n < 0) return (-EIO);
    if (jlfs_putinode(vp->lba, din) < 0) return (-EIO);
    vp->size = le32(din + 8);
    pagecache_purge_vp(vp);
    return (n);
}

static int
jlfs_create_op(struct vnode *dv, const char *name, struct vnode **vpp)
{
    unsigned char din[INOSIZE], ddin[INOSIZE];
    unsigned ino;
    struct vnode *vp;
    int rv;

    if (dv->type != VDIR) return (-ENOTDIR);
    if (jlfs_inode(dv->lba, ddin) < 0) return (-EIO);
    if (jlfs_dirlookup(ddin, name, &ino) == 0) return (-EEXIST);
    ino = cg_alloc_inode();
    if (ino == 0) return (-ENOSPC);
    bzero(din, INOSIZE);
    le16put(din, IFREG | 0644);
    le16put(din + 2, 1);            /* di_nlink */
    le32put(din + 8, 0);            /* di_size */
    le32put(din + 108, 1);          /* di_gen */
    if (jlfs_putinode(ino, din) < 0) { cg_free_inode(ino); return (-EIO); }
    rv = jlfs_diradd(ddin, ino, 8 /* DT_REG */, name);
    if (rv < 0) {
        cg_free_inode(ino);
        bzero(din, INOSIZE);
        jlfs_putinode(ino, din);
        return (rv);
    }
    if (jlfs_putinode(dv->lba, ddin) < 0) return (-EIO);
    vp = vn_alloc();
    if (vp == 0) return (-ENOMEM);
    vp->type = VREG; vp->ops = &jlfs_vnodeops; vp->lba = ino;
    vp->size = 0; vp->v_key = 0;
    *vpp = vp;
    return (0);
}

static int
jlfs_remove_op(struct vnode *dv, const char *name)
{
    unsigned char din[INOSIZE], ddin[INOSIZE];
    unsigned ino;

    if (dv->type != VDIR) return (-ENOTDIR);
    if (jlfs_inode(dv->lba, ddin) < 0) return (-EIO);
    if (jlfs_dirlookup(ddin, name, &ino) < 0) return (-ENOENT);
    if (jlfs_inode(ino, din) < 0) return (-EIO);
    if ((le16(din) & IFMT) == IFDIR) return (-EISDIR);
    jlfs_freefile(din);
    bzero(din, INOSIZE);
    jlfs_putinode(ino, din);
    cg_free_inode(ino);
    if (jlfs_dirremove(ddin, name) < 0) return (-EIO);
    if (jlfs_putinode(dv->lba, ddin) < 0) return (-EIO);
    return (0);
}

static int
jlfs_mkdir_op(struct vnode *dv, const char *name)
{
    unsigned char din[INOSIZE], ddin[INOSIZE], dirbuf[SECSZ];
    unsigned ino, frag, namlen;

    if (dv->type != VDIR) return (-ENOTDIR);
    if (jlfs_inode(dv->lba, ddin) < 0) return (-EIO);
    if (jlfs_dirlookup(ddin, name, &ino) == 0) return (-EEXIST);
    ino = cg_alloc_inode();
    if (ino == 0) return (-ENOSPC);
    frag = cg_alloc_block();
    if (frag == 0) { cg_free_inode(ino); return (-ENOSPC); }

    bzero(dirbuf, SECSZ);
    /* "." */
    le32put(dirbuf, ino); le16put(dirbuf + 4, DIRSIZ(1));
    dirbuf[6] = 4; dirbuf[7] = 1; dirbuf[8] = '.';
    /* ".." */
    le32put(dirbuf + DIRSIZ(1), dv->lba);
    le16put(dirbuf + DIRSIZ(1) + 4, DIRSIZ(2));
    dirbuf[DIRSIZ(1) + 6] = 4; dirbuf[DIRSIZ(1) + 7] = 2;
    dirbuf[DIRSIZ(1) + 8] = '.'; dirbuf[DIRSIZ(1) + 9] = '.';
    if (jlfs_writesector(frag_to_sec(frag), dirbuf) < 0) {
        cg_free_block(frag); cg_free_inode(ino); return (-EIO);
    }
    bzero(din, INOSIZE);
    le16put(din, IFDIR | 0755);
    le16put(din + 2, 2);            /* di_nlink: "." + parent ref */
    le32put(din + 8, DIRSIZ(1) + DIRSIZ(2));
    le32put(din + 40, frag);        /* di_db[0] */
    le32put(din + 104, f_frag);
    le32put(din + 108, 1);
    if (jlfs_putinode(ino, din) < 0) {
        cg_free_block(frag); cg_free_inode(ino); return (-EIO);
    }
    namlen = strlen(name);
    if (jlfs_diradd(ddin, ino, 4 /* DT_DIR */, name) < 0 || namlen == 0) {
        cg_free_block(frag); cg_free_inode(ino);
        bzero(din, INOSIZE); jlfs_putinode(ino, din);
        return (-EIO);
    }
    if (jlfs_putinode(dv->lba, ddin) < 0) return (-EIO);
    return (0);
}

static int
jlfs_rmdir_op(struct vnode *dv, const char *name)
{
    unsigned char din[INOSIZE], ddin[INOSIZE];
    unsigned ino, frag;

    if (dv->type != VDIR) return (-ENOTDIR);
    if (jlfs_inode(dv->lba, ddin) < 0) return (-EIO);
    if (jlfs_dirlookup(ddin, name, &ino) < 0) return (-ENOENT);
    if (jlfs_inode(ino, din) < 0) return (-EIO);
    if ((le16(din) & IFMT) != IFDIR) return (-ENOTDIR);
    if (!jlfs_dirempty(din)) return (-ENOTEMPTY);
    frag = le32(din + 40);
    cg_free_block(frag);
    bzero(din, INOSIZE);
    jlfs_putinode(ino, din);
    cg_free_inode(ino);
    if (jlfs_dirremove(ddin, name) < 0) return (-EIO);
    if (jlfs_putinode(dv->lba, ddin) < 0) return (-EIO);
    return (0);
}

static int
jlfs_truncate_op(struct vnode *vp)
{
    unsigned char din[INOSIZE];
    if (vp->type == VDIR) return (-EISDIR);
    if (jlfs_inode(vp->lba, din) < 0) return (-EIO);
    jlfs_freefile(din);
    if (jlfs_putinode(vp->lba, din) < 0) return (-EIO);
    vp->size = 0;
    pagecache_purge_vp(vp);
    return (0);
}

static int
jlfs_rename_op(struct vnode *dv, const char *old, const char *new)
{
    unsigned char ddin[INOSIZE];
    unsigned ino;

    if (dv->type != VDIR) return (-ENOTDIR);
    if (jlfs_inode(dv->lba, ddin) < 0) return (-EIO);
    if (jlfs_dirlookup(ddin, old, &ino) < 0) return (-ENOENT);
    if (jlfs_dirlookup(ddin, new, &ino) == 0) {
        unsigned char ndin[INOSIZE];
        if (jlfs_inode(ino, ndin) < 0) return (-EIO);
        if ((le16(ndin) & IFMT) == IFDIR) return (-EISDIR);
        /* POSIX rename replaces an existing regular file (PAL's
         * CREATE_ALWAYS creates a temp file and renames it over the
         * target, e.g. csc overwriting hello.exe). */
        jlfs_freefile(ndin);
        bzero(ndin, INOSIZE);
        if (jlfs_putinode(ino, ndin) < 0) return (-EIO);
        cg_free_inode(ino);
        if (jlfs_dirremove(ddin, new) < 0) return (-EIO);
        if (jlfs_putinode(dv->lba, ddin) < 0) return (-EIO);
    }
    if (jlfs_dirrename(ddin, old, new) < 0) return (-EIO);
    if (jlfs_putinode(dv->lba, ddin) < 0) return (-EIO);
    return (0);
}

struct vnodeops jlfs_vnodeops = {
    jlfs_lookup_op, jlfs_getattr_op, jlfs_read_op, jlfs_write_op,
    jlfs_readdir_op, jlfs_create_op, jlfs_remove_op,
    jlfs_mkdir_op, jlfs_rmdir_op, jlfs_truncate_op,
    jlfs_rename_op, jlfs_readraw_op
};
