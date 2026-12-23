/*
 * kdb_sym.c - symbol lookup over the embedded table generated at build time.
 *
 * The table lives in kdb_symdata[] (fixed-size buffer patched by
 * tools/gen_kdb_syms.py after the kernel is linked):
 *   struct kdb_symhdr, then count * struct kdb_syment sorted by address,
 *   then a NUL-terminated name pool.
 */
#include "kdb.h"

#define KDB_SYM_MAX 96 * 1024

char kdb_symdata[KDB_SYM_MAX] = { 1 };

static const struct kdb_symhdr *
symhdr(void)
{
	const struct kdb_symhdr *h = (const struct kdb_symhdr *)kdb_symdata;

	if (h->magic != KDB_SYM_MAGIC)
		return (0);
	if (h->count > 20000 || h->stroff + h->strsize > KDB_SYM_MAX)
		return (0);
	return (h);
}

static const struct kdb_syment *
syment(const struct kdb_symhdr *h, unsigned i)
{

	return ((const struct kdb_syment *)(kdb_symdata + sizeof(*h)) + i);
}

static const char *
symname(const struct kdb_symhdr *h, const struct kdb_syment *e)
{

	return (kdb_symdata + h->stroff + e->nameoff);
}

unsigned
kdb_sym_count(void)
{
	const struct kdb_symhdr *h = symhdr();

	return (h ? h->count : 0);
}

char *
kdblookup(const char *name, unsigned *val)
{
	const struct kdb_symhdr *h = symhdr();
	const char *q = name;
	unsigned i;

	if (h == 0)
		return (0);
	if (q[0] == '_')
		q++;
	for (i = 0; i < h->count; i++) {
		const struct kdb_syment *e = syment(h, i);
		const char *n = symname(h, e);

		if (kdbstreq(n, q) || kdbstreq(n, name)) {
			if (val)
				*val = e->addr;
			return ((char *)n);
		}
	}
	return (0);
}

/*
 * Find the closest symbol <= val.  Returns val - sym.addr, or MAXINT.
 */
int
kdbfindsym(unsigned val, int type, const char **name, unsigned *addr)
{
	const struct kdb_symhdr *h = symhdr();
	unsigned lo, hi, mid, best;
	unsigned diff;
	const struct kdb_syment *e;

	if (name)
		*name = 0;
	if (addr)
		*addr = 0;
	if (type == KDB_NSYM || h == 0 || h->count == 0)
		return (KDB_MAXINT);
	/* binary search: last entry with addr <= val; table is sorted */
	lo = 0;
	hi = h->count;
	best = 0;
	while (lo < hi) {
		mid = lo + (hi - lo) / 2;
		e = syment(h, mid);
		if (e->addr <= val) {
			best = mid;
			lo = mid + 1;
		} else
			hi = mid;
	}
	e = syment(h, best);
	if (e->addr > val)
		return (KDB_MAXINT);
	/* among duplicates at the same address keep the first one */
	while (best > 0 && syment(h, best - 1)->addr == e->addr) {
		best--;
		e = syment(h, best);
	}
	diff = val - e->addr;
	if (name)
		*name = symname(h, e);
	if (addr)
		*addr = e->addr;
	return ((int)diff);
}

int
kdb_sym_is_text(unsigned v)
{
	const char *name;
	unsigned sa;
	int diff;

	diff = kdbfindsym(v, KDB_ISYM, &name, &sa);
	if (name == 0 || diff >= 0x20000)
		return (0);
	/* re-check type by scanning the entry again */
	{
		const struct kdb_symhdr *h = symhdr();
		unsigned i;

		for (i = 0; i < h->count; i++) {
			const struct kdb_syment *e = syment(h, i);

			if (e->addr == sa && kdbstreq(symname(h, e), name))
				return (e->type == 't' || e->type == 'T');
		}
	}
	return (0);
}

void
kdbpsymoff(unsigned v, int type, const char *s)
{
	const char *name;
	unsigned sa;
	int w;

	if (v != 0) {
		w = kdbfindsym(v, type, &name, &sa);
		if (name != 0 && w >= 0 && w < (int)kdbmaxoff) {
			kdbprintf("%s", name);
			if (w)
				kdbprintf("+%R", w);
			kdbprintf(s);	/* s is a format suffix (e.g. ":%16t") */
			return;
		}
	}
	kdbprintf("%R", v);
	kdbprintf(s);
}

void
kdbvalpr(unsigned v, int idsp)
{
	const char *name;
	unsigned sa;
	int d;

	d = kdbfindsym(v, idsp, &name, &sa);
	if (name == 0 || d < 0 || d >= (int)kdbmaxoff)
		return;
	kdbprintf("%s", name);
	if (d)
		kdbprintf("+%R", d);
}

void
kdb_symdump(void)
{
	const struct kdb_symhdr *h = symhdr();
	unsigned i;

	if (h == 0) {
		kdbprintf("no symbol table embedded\n");
		return;
	}
	for (i = 0; i < h->count; i++) {
		const struct kdb_syment *e = syment(h, i);

		if (e->type == 'D' || e->type == 'd' || e->type == 'B' ||
		    e->type == 'b')
			kdbprintf("%s:%12t%R\n", symname(h, e), kdbget(e->addr, KDB_DSP));
	}
}
