/*
 * make.c - a make(1) for BSD45, written to bootstrap the SSCLI 2.0 port.
 *
 * Why a hand-written make instead of GNU make
 *   The guest is a 4.5BSD-era userland: a 1993 gcc 2.3.3 (C only), a libc built
 *   from 4.4BSD-Lite2 sources, no perl, no autoconf, no shell extensions.
 *   Dropping GNU make in means running its configure and a bootstrap chain the
 *   guest cannot run.  The SSCLI makefiles only need a well-behaved subset, so
 *   this file implements that subset directly against the BSD45 libc.
 *
 * Supported
 *   rules:       target: deps, several targets on the left, "|" order-only
 *   patterns:    %.o: %.c, old-style suffix rules (.c.o, .s.o, ...)
 *   variables:   = := += ?=, command-line VAR=VALUE, environment import,
 *                $(VAR:%.c=%.o) substitution references
 *   automatic:   $@ $< $^ $? $*, and $(@D) $(@F) $(<D) $(<F)
 *   directives:  include, -include, sinclude, ifeq/ifneq/ifdef/ifndef/else/
 *                endif, export, unexport, .PHONY, .SUFFIXES, .SILENT, .IGNORE
 *   functions:   subst patsubst strip findstring filter filter-out sort word
 *                wordlist words firstword lastword dir notdir suffix basename
 *                addprefix addsuffix wildcard foreach if call shell origin
 *                value info warning error
 *   flags:       -f -C -n -s -i -k -B -j N (parallel jobs; -j1 serial) -w -h -v
 *
 * Deliberately not supported (see README.md): $(eval), target-specific
 * variables, VPATH, double-colon rules, archive members.
 *
 * The Chinese notes for this port live in README.md next to this file: this
 * source stays pure ASCII so the 1993 guest compiler never has to look at a
 * multi-byte character.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>

#define MAXIF		32
#define MAXPARAM	10
#define MAXINCLUDE	24
#define MAXDEPTH	64
#define MAXDEPS		512
#define MAXGOALS	64
#define MAXJOBS		64	/* internal cap for a bare "-j" (unlimited) */

extern char **environ;

/* ---------------------------------------------------------------- options */

static int opt_dryrun;		/* -n */
static int opt_silent;		/* -s */
static int opt_ignore;		/* -i */
static int opt_keep;		/* -k */
static int opt_always;		/* -B */
static int opt_warnundef;	/* -w */
static int opt_verbose;		/* -v */
static int opt_jobs = 1;	/* -j: max simultaneous recipe jobs */
static const char *opt_makefile;
static int g_silent;		/* .SILENT */
static int g_ignore;		/* .IGNORE */
static int g_anyrun;
static int g_errs;

/* ------------------------------------------------------------- prototypes */

static char *expand(const char *s);
static char *var_value(const char *name);
static char *strip_copy(const char *s);
static char *fn_dir(const char *f);
static char *fn_notdir(const char *f);
static int glob_match(const char *p, const char *s);
static void run_makefile(const char *path);
static void make_exit(int code);

/* ------------------------------------------------------------------- util */

static void *
xmalloc(size_t n)
{
	void *p;

	p = malloc(n ? n : 1);
	if (p == NULL) {
		fprintf(stderr, "make: out of memory\n");
		make_exit(2);
	}
	return (p);
}

static void *
xrealloc(void *o, size_t n)
{
	void *p;

	p = realloc(o, n ? n : 1);
	if (p == NULL) {
		fprintf(stderr, "make: out of memory\n");
		make_exit(2);
	}
	return (p);
}

/*
 * Leave through fflush + _exit instead of exit(): the shipped BSD45 libc.a has
 * an internal naming split around the double-underscore helpers (lc_exit.o wants
 * __atexit while lc_atexit.o defines ___atexit), so anything that pulls exit()
 * fails to link.  Flushing the streams ourselves is all exit() would add here.
 */
static void
make_exit(int code)
{
	fflush(stdout);
	fflush(stderr);
	_exit(code);
}

static void
die(const char *msg)
{
	fprintf(stderr, "make: *** %s.  Stop.\n", msg);
	make_exit(2);
}

static char *
xstrndup(const char *s, int n)
{
	char *p;

	if (n < 0)
		n = 0;
	p = xmalloc((size_t)n + 1);
	memcpy(p, s, (size_t)n);
	p[n] = '\0';
	return (p);
}

static char *
xstrdup(const char *s)
{
	if (s == NULL)
		s = "";
	return (xstrndup(s, (int)strlen(s)));
}

typedef struct {
	char *p;
	int len;
	int cap;
} Buf;

static void
buf_init(Buf *b)
{
	b->cap = 128;
	b->len = 0;
	b->p = xmalloc((size_t)b->cap);
	b->p[0] = '\0';
}

static void
buf_need(Buf *b, int extra)
{
	if (b->len + extra + 1 > b->cap) {
		while (b->len + extra + 1 > b->cap)
			b->cap *= 2;
		b->p = xrealloc(b->p, (size_t)b->cap);
	}
}

static void
buf_addc(Buf *b, int c)
{
	buf_need(b, 1);
	b->p[b->len++] = (char)c;
	b->p[b->len] = '\0';
}

static void
buf_addlen(Buf *b, const char *s, int n)
{
	buf_need(b, n);
	memcpy(b->p + b->len, s, (size_t)n);
	b->len += n;
	b->p[b->len] = '\0';
}

static void
buf_add(Buf *b, const char *s)
{
	if (s != NULL)
		buf_addlen(b, s, (int)strlen(s));
}

static char *
buf_take(Buf *b)
{
	char *p;

	p = b->p;
	b->p = NULL;
	b->len = b->cap = 0;
	return (p);
}

static void
buf_drop(Buf *b)
{
	if (b->p != NULL)
		free(b->p);
	b->p = NULL;
	b->len = b->cap = 0;
}

/* ------------------------------------------------------------------ words */

typedef struct Words_tag {
	char **w;
	int n;
} Words;

static Words
words_split(const char *s)
{
	Words ws;
	Buf b;
	int i, inword;

	ws.n = 0;
	ws.w = NULL;
	inword = 0;
	if (s == NULL)
		return (ws);
	for (i = 0;; i++) {
		int c;

		c = (unsigned char)s[i];
		if (c == '\0' || isspace(c)) {
			if (inword) {
				ws.w = xrealloc(ws.w,
				    sizeof(char *) * (size_t)(ws.n + 1));
				ws.w[ws.n++] = buf_take(&b);
				inword = 0;
			}
			if (c == '\0')
				break;
			continue;
		}
		if (!inword) {
			buf_init(&b);
			inword = 1;
		}
		buf_addc(&b, c);
	}
	return (ws);
}

static void
words_free(Words *ws)
{
	int i;

	for (i = 0; i < ws->n; i++)
		free(ws->w[i]);
	if (ws->w != NULL)
		free(ws->w);
	ws->w = NULL;
	ws->n = 0;
}

static char *
words_join(Words *ws)
{
	Buf b;
	int i;

	buf_init(&b);
	for (i = 0; i < ws->n; i++) {
		if (i > 0)
			buf_addc(&b, ' ');
		buf_add(&b, ws->w[i]);
	}
	return (buf_take(&b));
}

static int
cmp_str(const void *a, const void *b)
{
	return (strcmp(*(char *const *)a, *(char *const *)b));
}

static void
sort_words(Words *ws)
{
	if (ws->n > 1)
		qsort(ws->w, (size_t)ws->n, sizeof(char *), cmp_str);
}

/* --------------------------------------------------------------- patterns */

static int
glob_match(const char *p, const char *s)
{
	while (*p != '\0') {
		if (*p == '*') {
			while (*p == '*')
				p++;
			if (*p == '\0')
				return (1);
			for (;;) {
				if (glob_match(p, s))
					return (1);
				if (*s == '\0')
					return (0);
				s++;
			}
		}
		if (*p == '?') {
			if (*s == '\0')
				return (0);
			p++;
			s++;
			continue;
		}
		if (*p == '[') {
			int neg, ok;

			p++;
			neg = 0;
			if (*p == '!' || *p == '^') {
				neg = 1;
				p++;
			}
			ok = 0;
			while (*p != '\0' && *p != ']') {
				if (p[1] == '-' && p[2] != ']' && p[2] != '\0') {
					if ((unsigned char)*s >= (unsigned char)p[0] &&
					    (unsigned char)*s <= (unsigned char)p[2])
						ok = 1;
					p += 3;
				} else {
					if (*s == *p)
						ok = 1;
					p++;
				}
			}
			if (*p == ']')
				p++;
			if (ok == neg)
				return (0);
			if (*s == '\0')
				return (0);
			s++;
			continue;
		}
		if (*p != *s)
			return (0);
		p++;
		s++;
	}
	return (*s == '\0');
}

static char *
pattern_stem(const char *pat, const char *name)
{
	const char *pct;
	int pre, suf, n;

	pct = strchr(pat, '%');
	if (pct == NULL) {
		if (strcmp(pat, name) == 0)
			return (xstrdup(""));
		return (NULL);
	}
	pre = (int)(pct - pat);
	suf = (int)strlen(pct + 1);
	n = (int)strlen(name);
	if (n < pre + suf)
		return (NULL);
	if (strncmp(pat, name, (size_t)pre) != 0)
		return (NULL);
	if (suf > 0 && strcmp(pct + 1, name + n - suf) != 0)
		return (NULL);
	return (xstrndup(name + pre, n - pre - suf));
}

static char *
pattern_fill(const char *pat, const char *stem)
{
	const char *pct;
	Buf b;

	buf_init(&b);
	pct = strchr(pat, '%');
	if (pct == NULL) {
		buf_add(&b, pat);
		return (buf_take(&b));
	}
	buf_addlen(&b, pat, (int)(pct - pat));
	buf_add(&b, stem);
	buf_add(&b, pct + 1);
	return (buf_take(&b));
}

/* ------------------------------------------------------------------ rules */

typedef struct Dep {
	char *name;
	int orderonly;
	struct Dep *next;
} Dep;

typedef struct Rule {
	char *target;
	Dep *deps;
	char **cmds;
	int ncmds;
	int phony;
	int silent;
	int ignore;
	struct Rule *next;
} Rule;

static Rule *rules;
static Rule *defgoal;
static char **suffixes;
static int nsuffix;

static Rule *
rule_find(const char *target)
{
	Rule *r;

	for (r = rules; r != NULL; r = r->next)
		if (strcmp(r->target, target) == 0)
			return (r);
	return (NULL);
}

static Rule *
rule_get(const char *target)
{
	Rule *r;

	r = rule_find(target);
	if (r != NULL)
		return (r);
	r = xmalloc(sizeof(*r));
	r->target = xstrdup(target);
	r->deps = NULL;
	r->cmds = NULL;
	r->ncmds = 0;
	r->phony = 0;
	r->silent = 0;
	r->ignore = 0;
	r->next = rules;
	rules = r;
	return (r);
}

static void
rule_dep(Rule *r, const char *name, int orderonly)
{
	Dep *d, *t;

	d = xmalloc(sizeof(*d));
	d->name = xstrdup(name);
	d->orderonly = orderonly;
	d->next = NULL;
	if (r->deps == NULL) {
		r->deps = d;
		return;
	}
	for (t = r->deps; t->next != NULL; t = t->next)
		;
	t->next = d;
}

static void
rule_cmd(Rule *r, const char *cmd)
{
	r->cmds = xrealloc(r->cmds, sizeof(char *) * (size_t)(r->ncmds + 1));
	r->cmds[r->ncmds++] = xstrdup(cmd);
}

/* -------------------------------------------------------------- variables */

typedef struct Var {
	char *name;
	char *value;
	int recursive;
	int fromcmd;
	int exported;		/* "export VAR" was seen (recorded, see README) */
	char *origin;
	struct Var *next;
} Var;

static Var *vars;

static Var *
var_find(const char *name)
{
	Var *v;

	for (v = vars; v != NULL; v = v->next)
		if (strcmp(v->name, name) == 0)
			return (v);
	return (NULL);
}

static void
var_set_origin(const char *name, const char *value, int recursive,
    const char *origin)
{
	Var *v;

	v = var_find(name);
	if (v == NULL) {
		v = xmalloc(sizeof(*v));
		v->name = xstrdup(name);
		v->value = xstrdup(value);
		v->recursive = recursive;
		v->fromcmd = (strcmp(origin, "command line") == 0);
		v->origin = xstrdup(origin);
		v->next = vars;
		vars = v;
		return;
	}
	free(v->value);
	v->value = xstrdup(value);
	v->recursive = recursive;
	if (v->origin != NULL)
		free(v->origin);
	v->origin = xstrdup(origin);
	v->fromcmd = (strcmp(origin, "command line") == 0);
}

static void
var_set(const char *name, const char *value, int recursive)
{
	var_set_origin(name, value, recursive, "file");
}

static void
var_unset(const char *name)
{
	Var *v, **pp;

	for (pp = &vars; (v = *pp) != NULL; pp = &v->next) {
		if (strcmp(v->name, name) == 0) {
			*pp = v->next;
			free(v->name);
			free(v->value);
			if (v->origin != NULL)
				free(v->origin);
			free(v);
			return;
		}
	}
}

/* automatic variables, live only while one recipe is expanded */
static char *auto_at;
static char *auto_lt;
static char *auto_caret;
static char *auto_query;
static char *auto_star;
static char *callparam[MAXPARAM];

static char *
var_value(const char *name)
{
	Var *v;

	if (name[0] != '\0' && name[1] == '\0') {
		switch (name[0]) {
		case '@': return (auto_at != NULL ? auto_at : "");
		case '<': return (auto_lt != NULL ? auto_lt : "");
		case '^': return (auto_caret != NULL ? auto_caret : "");
		case '?': return (auto_query != NULL ? auto_query : "");
		case '*': return (auto_star != NULL ? auto_star : "");
		case '%': return ("");
		}
		if (name[0] >= '0' && name[0] <= '9')
			return (callparam[name[0] - '0'] != NULL ?
			    callparam[name[0] - '0'] : "");
	}
	v = var_find(name);
	if (v == NULL) {
		if (opt_warnundef)
			fprintf(stderr, "make: warning: undefined variable `%s'\n",
			    name);
		return ("");
	}
	if (v->recursive)
		return (expand(v->value));
	return (v->value);
}

/* -------------------------------------------------------------- utilities */

static char *
strip_copy(const char *s)
{
	Words w;
	char *r;

	w = words_split(s);
	r = words_join(&w);
	words_free(&w);
	return (r);
}

static char *
fn_dir(const char *f)
{
	const char *s;

	s = strrchr(f, '/');
	if (s == NULL)
		return (xstrdup("./"));
	return (xstrndup(f, (int)(s - f) + 1));
}

static char *
fn_notdir(const char *f)
{
	const char *s;

	s = strrchr(f, '/');
	return (xstrdup(s != NULL ? s + 1 : f));
}

static char *
fn_suffix(const char *f)
{
	const char *dot, *slash;

	slash = strrchr(f, '/');
	dot = strrchr(f, '.');
	if (dot == NULL || (slash != NULL && dot < slash))
		return (xstrdup(""));
	return (xstrdup(dot));
}

static char *
fn_basename(const char *f)
{
	const char *dot, *slash;

	slash = strrchr(f, '/');
	dot = strrchr(f, '.');
	if (dot == NULL || (slash != NULL && dot < slash))
		return (xstrdup(f));
	return (xstrndup(f, (int)(dot - f)));
}

static char *
map_words(const char *text, char *(*fn)(const char *))
{
	Words w;
	char *r, *one;
	int i;

	w = words_split(text);
	for (i = 0; i < w.n; i++) {
		one = fn(w.w[i]);
		free(w.w[i]);
		w.w[i] = one;
	}
	r = words_join(&w);
	words_free(&w);
	return (r);
}

static char *
fn_wildcard(const char *pat)
{
	Words pats, out;
	int i;

	pats = words_split(pat);
	out.n = 0;
	out.w = NULL;
	for (i = 0; i < pats.n; i++) {
		char *dir, *base;
		DIR *d;
		struct dirent *de;
		struct stat st;

		dir = fn_dir(pats.w[i]);
		base = fn_notdir(pats.w[i]);
		if (strchr(base, '*') == NULL && strchr(base, '?') == NULL &&
		    strchr(base, '[') == NULL) {
			if (stat(pats.w[i], &st) == 0) {
				out.w = xrealloc(out.w,
				    sizeof(char *) * (size_t)(out.n + 1));
				out.w[out.n++] = xstrdup(pats.w[i]);
			}
			free(dir);
			free(base);
			continue;
		}
		d = opendir(dir);
		if (d != NULL) {
			Words cand;
			int j;

			cand.n = 0;
			cand.w = NULL;
			while ((de = readdir(d)) != NULL) {
				if (strcmp(de->d_name, ".") == 0 ||
				    strcmp(de->d_name, "..") == 0)
					continue;
				if (!glob_match(base, de->d_name))
					continue;
				cand.w = xrealloc(cand.w,
				    sizeof(char *) * (size_t)(cand.n + 1));
				cand.w[cand.n++] = xstrdup(de->d_name);
			}
			closedir(d);
			sort_words(&cand);
			for (j = 0; j < cand.n; j++) {
				Buf fb;
				char *full;

				buf_init(&fb);
				if (strcmp(dir, "./") != 0)
					buf_add(&fb, dir);
				buf_add(&fb, cand.w[j]);
				full = buf_take(&fb);
				out.w = xrealloc(out.w,
				    sizeof(char *) * (size_t)(out.n + 1));
				out.w[out.n++] = full;
				free(cand.w[j]);
			}
			if (cand.w != NULL)
				free(cand.w);
		}
		free(dir);
		free(base);
	}
	words_free(&pats);
	{
		char *r;

		r = words_join(&out);
		words_free(&out);
		return (r);
	}
}

/*
 * Run a shell command and capture its stdout.
 *
 * The guest libc subset has neither popen() nor system(); it offers fork(),
 * execve() and wait4().  So a command is run through sh -c, and when its output
 * is wanted, stdout is redirected to a temporary file that is read back.
 */
extern int wait4(pid_t pid, int *status, int options,
    struct rusage *rusage);

static int
run_shell(const char *cmd)
{
	pid_t pid;
	int status;
	char *av[4];

	fflush(stdout);
	fflush(stderr);
	pid = fork();
	if (pid < 0)
		return (-1);
	if (pid == 0) {
		av[0] = "sh";
		av[1] = "-c";
		av[2] = (char *)cmd;
		av[3] = NULL;
		execve("/bin/sh", av, environ);
		_exit(127);
	}
	if (wait4(pid, &status, 0, NULL) < 0)
		return (-1);
	return (status);
}

static char *
shell_capture(const char *cmd)
{
	char path[64];
	Buf c, b;
	FILE *f;
	int ch;
	char *raw, *stripped;

	sprintf(path, "/tmp/.make-sh-%d", (int)getpid());
	buf_init(&c);
	buf_add(&c, cmd);
	buf_add(&c, " > ");
	buf_add(&c, path);
	buf_add(&c, " 2>/dev/null");
	(void)run_shell(c.p);
	buf_drop(&c);
	f = fopen(path, "r");
	if (f == NULL)
		return (xstrdup(""));
	buf_init(&b);
	while ((ch = fgetc(f)) != EOF)
		buf_addc(&b, ch == '\n' ? ' ' : ch);
	fclose(f);
	unlink(path);
	raw = buf_take(&b);
	stripped = strip_copy(raw);
	free(raw);
	return (stripped);
}

/* -------------------------------------------------------------- functions */

static int
match_any(Words *pats, const char *word)
{
	int i;
	char *stem;

	for (i = 0; i < pats->n; i++) {
		if (strchr(pats->w[i], '%') != NULL) {
			stem = pattern_stem(pats->w[i], word);
			if (stem != NULL) {
				free(stem);
				return (1);
			}
		} else if (strcmp(pats->w[i], word) == 0)
			return (1);
	}
	return (0);
}

static int
is_func(const char *name)
{
	static const char *names[] = {
		"subst", "patsubst", "strip", "findstring", "filter",
		"filter-out", "sort", "word", "wordlist", "words",
		"firstword", "lastword", "dir", "notdir", "suffix", "basename",
		"addprefix", "addsuffix", "wildcard", "foreach", "if", "call",
		"shell", "origin", "value", "info", "warning", "error", NULL
	};
	int i;

	for (i = 0; names[i] != NULL; i++)
		if (strcmp(names[i], name) == 0)
			return (1);
	return (0);
}

static Words
split_args(const char *s)
{
	Words ws;
	Buf b;
	int depth, i;

	ws.n = 0;
	ws.w = NULL;
	buf_init(&b);
	depth = 0;
	for (i = 0;; i++) {
		int c;

		c = (unsigned char)s[i];
		if (c == '(' || c == '{')
			depth++;
		else if (c == ')' || c == '}')
			depth--;
		if ((c == ',' && depth == 0) || c == '\0') {
			ws.w = xrealloc(ws.w,
			    sizeof(char *) * (size_t)(ws.n + 1));
			ws.w[ws.n++] = buf_take(&b);
			if (c == '\0')
				break;
			buf_init(&b);
			continue;
		}
		buf_addc(&b, c);
	}
	return (ws);
}

static char *
func_call(const char *name, const char *args)
{
	Words a;
	char *a0, *a1, *a2, *r;

	a = split_args(args);
	a0 = expand(a.n > 0 ? a.w[0] : "");
	a1 = expand(a.n > 1 ? a.w[1] : "");
	a2 = expand(a.n > 2 ? a.w[2] : "");
	r = NULL;
	if (strcmp(name, "subst") == 0) {
		Buf b;
		int i, n;

		buf_init(&b);
		n = (int)strlen(a0);
		for (i = 0; a2[i] != '\0';) {
			if (n > 0 && strncmp(a2 + i, a0, (size_t)n) == 0) {
				buf_add(&b, a1);
				i += n;
			} else
				buf_addc(&b, a2[i++]);
		}
		r = buf_take(&b);
	} else if (strcmp(name, "patsubst") == 0) {
		Words pats, text, out;
		int i, j;

		pats = words_split(a0);
		text = words_split(a2);
		out.n = 0;
		out.w = NULL;
		for (i = 0; i < text.n; i++) {
			char *rep;

			rep = NULL;
			for (j = 0; j < pats.n && rep == NULL; j++) {
				char *stem;

				if (strchr(pats.w[j], '%') == NULL) {
					if (strcmp(pats.w[j], text.w[i]) == 0)
						rep = xstrdup(a1);
					continue;
				}
				stem = pattern_stem(pats.w[j], text.w[i]);
				if (stem != NULL) {
					rep = pattern_fill(a1, stem);
					free(stem);
				}
			}
			out.w = xrealloc(out.w,
			    sizeof(char *) * (size_t)(out.n + 1));
			out.w[out.n++] = rep != NULL ? rep : xstrdup(text.w[i]);
		}
		r = words_join(&out);
		words_free(&out);
		words_free(&pats);
		words_free(&text);
	} else if (strcmp(name, "strip") == 0) {
		r = strip_copy(a0);
	} else if (strcmp(name, "findstring") == 0) {
		r = xstrdup(strstr(a1, a0) != NULL ? a0 : "");
	} else if (strcmp(name, "filter") == 0 ||
	    strcmp(name, "filter-out") == 0) {
		int invert;
		Words pats, text, out;
		int i;

		invert = (name[6] == '-');
		pats = words_split(a0);
		text = words_split(a1);
		out.n = 0;
		out.w = NULL;
		for (i = 0; i < text.n; i++) {
			int m;

			m = match_any(&pats, text.w[i]);
			if (m != invert) {
				out.w = xrealloc(out.w,
				    sizeof(char *) * (size_t)(out.n + 1));
				out.w[out.n++] = xstrdup(text.w[i]);
			}
		}
		r = words_join(&out);
		words_free(&out);
		words_free(&pats);
		words_free(&text);
	} else if (strcmp(name, "sort") == 0) {
		Words w, out;
		int i, j;

		w = words_split(a0);
		sort_words(&w);
		out.n = 0;
		out.w = NULL;
		for (i = 0; i < w.n; i++) {
			int dup;

			dup = 0;
			for (j = 0; j < out.n; j++)
				if (strcmp(out.w[j], w.w[i]) == 0)
					dup = 1;
			if (!dup) {
				out.w = xrealloc(out.w,
				    sizeof(char *) * (size_t)(out.n + 1));
				out.w[out.n++] = xstrdup(w.w[i]);
			}
		}
		r = words_join(&out);
		words_free(&out);
		words_free(&w);
	} else if (strcmp(name, "word") == 0) {
		Words w;
		int n;

		n = atoi(a0);
		w = words_split(a1);
		r = xstrdup((n >= 1 && n <= w.n) ? w.w[n - 1] : "");
		words_free(&w);
	} else if (strcmp(name, "wordlist") == 0) {
		Words w, out;
		int s, e, i;

		s = atoi(a0);
		e = atoi(a1);
		w = words_split(a2);
		out.n = 0;
		out.w = NULL;
		for (i = s; i <= e && i <= w.n; i++) {
			if (i < 1)
				continue;
			out.w = xrealloc(out.w,
			    sizeof(char *) * (size_t)(out.n + 1));
			out.w[out.n++] = xstrdup(w.w[i - 1]);
		}
		r = words_join(&out);
		words_free(&out);
		words_free(&w);
	} else if (strcmp(name, "words") == 0) {
		Words w;
		char nb[32];

		w = words_split(a0);
		sprintf(nb, "%d", w.n);
		r = xstrdup(nb);
		words_free(&w);
	} else if (strcmp(name, "firstword") == 0 ||
	    strcmp(name, "lastword") == 0) {
		Words w;

		w = words_split(a0);
		if (w.n == 0)
			r = xstrdup("");
		else
			r = xstrdup(name[0] == 'l' ? w.w[w.n - 1] : w.w[0]);
		words_free(&w);
	} else if (strcmp(name, "dir") == 0) {
		r = map_words(a0, fn_dir);
	} else if (strcmp(name, "notdir") == 0) {
		r = map_words(a0, fn_notdir);
	} else if (strcmp(name, "suffix") == 0) {
		Words w, out;
		int i;

		w = words_split(a0);
		out.n = 0;
		out.w = NULL;
		for (i = 0; i < w.n; i++) {
			char *s;

			s = fn_suffix(w.w[i]);
			if (s[0] != '\0') {
				out.w = xrealloc(out.w,
				    sizeof(char *) * (size_t)(out.n + 1));
				out.w[out.n++] = s;
			} else
				free(s);
		}
		r = words_join(&out);
		words_free(&out);
		words_free(&w);
	} else if (strcmp(name, "basename") == 0) {
		r = map_words(a0, fn_basename);
	} else if (strcmp(name, "addprefix") == 0 ||
	    strcmp(name, "addsuffix") == 0) {
		Words w, out;
		int i, pre;

		pre = (name[3] == 'p');
		w = words_split(a1);
		out.n = 0;
		out.w = NULL;
		for (i = 0; i < w.n; i++) {
			Buf fb;

			buf_init(&fb);
			if (pre) {
				buf_add(&fb, a0);
				buf_add(&fb, w.w[i]);
			} else {
				buf_add(&fb, w.w[i]);
				buf_add(&fb, a0);
			}
			out.w = xrealloc(out.w,
			    sizeof(char *) * (size_t)(out.n + 1));
			out.w[out.n++] = buf_take(&fb);
		}
		r = words_join(&out);
		words_free(&out);
		words_free(&w);
	} else if (strcmp(name, "wildcard") == 0) {
		r = fn_wildcard(a0);
	} else if (strcmp(name, "shell") == 0) {
		r = shell_capture(a0);
	} else if (strcmp(name, "origin") == 0) {
		Var *v;

		if (a0[0] != '\0' && a0[1] == '\0' &&
		    strchr("@<^?*", a0[0]) != NULL)
			r = xstrdup("automatic");
		else {
			v = var_find(a0);
			r = xstrdup(v != NULL && v->origin != NULL ?
			    v->origin : "undefined");
		}
	} else if (strcmp(name, "value") == 0) {
		Var *v;

		v = var_find(a0);
		r = xstrdup(v != NULL ? v->value : "");
	} else if (strcmp(name, "info") == 0 || strcmp(name, "warning") == 0 ||
	    strcmp(name, "error") == 0) {
		char *msg;

		msg = expand(args);
		if (name[0] == 'e') {
			fprintf(stderr, "make: *** %s.  Stop.\n", msg);
			make_exit(2);
		}
		if (name[0] == 'w')
			fprintf(stderr, "%s\n", msg);
		else
			printf("%s\n", msg);
		free(msg);
		r = xstrdup("");
	} else {
		fprintf(stderr, "make: unsupported function `%s'\n", name);
		r = xstrdup("");
	}
	free(a0);
	free(a1);
	free(a2);
	words_free(&a);
	return (r);
}

/* --------------------------------------------------------------- expansion */

static char *
subst_ref(const char *inner)
{
	const char *colon, *eq;
	char *name, *from, *to, *val, *r;
	Var *v;

	colon = strchr(inner, ':');
	if (colon == NULL)
		return (NULL);
	eq = strchr(colon + 1, '=');
	if (eq == NULL)
		return (NULL);
	name = xstrndup(inner, (int)(colon - inner));
	from = xstrndup(colon + 1, (int)(eq - colon - 1));
	to = xstrdup(eq + 1);
	v = var_find(name);
	if (v == NULL) {
		free(name);
		free(from);
		free(to);
		return (xstrdup(""));
	}
	val = v->recursive ? expand(v->value) : xstrdup(v->value);
	{
		Words w, out, fs, ts;
		int i, j;

		w = words_split(val);
		fs = words_split(from);
		ts = words_split(to);
		out.n = 0;
		out.w = NULL;
		for (i = 0; i < w.n; i++) {
			char *rep;

			rep = NULL;
			for (j = 0; j < fs.n && rep == NULL; j++) {
				char *stem, *tgt;

				tgt = (j < ts.n) ? ts.w[j] : to;
				if (strchr(fs.w[j], '%') == NULL) {
					if (strcmp(fs.w[j], w.w[i]) == 0)
						rep = xstrdup(tgt);
					continue;
				}
				stem = pattern_stem(fs.w[j], w.w[i]);
				if (stem != NULL) {
					rep = pattern_fill(tgt, stem);
					free(stem);
				}
			}
			out.w = xrealloc(out.w,
			    sizeof(char *) * (size_t)(out.n + 1));
			out.w[out.n++] = rep != NULL ? rep : xstrdup(w.w[i]);
		}
		r = words_join(&out);
		words_free(&out);
		words_free(&w);
		words_free(&fs);
		words_free(&ts);
	}
	free(val);
	free(name);
	free(from);
	free(to);
	return (r);
}

static char *
filepart_ref(const char *inner)
{
	char nm[2], *val, *r;

	if (inner[0] == '\0' || inner[1] == '\0' || inner[2] != '\0')
		return (NULL);
	if (inner[1] != 'D' && inner[1] != 'F')
		return (NULL);
	if (strchr("@<^?*", inner[0]) == NULL)
		return (NULL);
	nm[0] = inner[0];
	nm[1] = '\0';
	val = xstrdup(var_value(nm));
	if (inner[1] == 'D')
		r = fn_dir(val);
	else
		r = fn_notdir(val);
	free(val);
	return (r);
}

static char *
expand_ref(const char *inner)
{
	int i;
	char *r;

	if (inner[0] == '\0')
		return (xstrdup(""));
	for (i = 0; inner[i] != '\0' &&
	    (isalnum((unsigned char)inner[i]) || inner[i] == '-' ||
	    inner[i] == '_'); i++)
		;
	if (i > 0 && (inner[i] == ' ' || inner[i] == '\t')) {
		char *fname, *args;

		fname = xstrndup(inner, i);
		if (is_func(fname)) {
			args = xstrdup(inner + i);
			while (*args == ' ' || *args == '\t') {
				char *t;

				t = xstrdup(args + 1);
				free(args);
				args = t;
			}
			if (strcmp(fname, "foreach") == 0) {
				Words a, lw;
				char *var, *list, *body;
				Buf out;
				int k;

				a = split_args(args);
				var = expand(a.w[0]);
				list = a.n > 1 ? expand(a.w[1]) : xstrdup("");
				body = xstrdup(a.n > 2 ? a.w[2] : "");
				lw = words_split(list);
				buf_init(&out);
				for (k = 0; k < lw.n; k++) {
					char *piece;

					var_set_origin(var, lw.w[k], 0,
					    "automatic");
					piece = expand(body);
					if (k > 0)
						buf_addc(&out, ' ');
					buf_add(&out, piece);
					free(piece);
				}
				var_unset(var);
				r = buf_take(&out);
				words_free(&lw);
				words_free(&a);
				free(var);
				free(list);
				free(body);
			} else if (strcmp(fname, "if") == 0) {
				Words a;
				char *cond, *cs;

				a = split_args(args);
				cond = expand(a.w[0]);
				cs = strip_copy(cond);
				if (cs[0] != '\0')
					r = a.n > 1 ? expand(a.w[1]) : xstrdup("");
				else
					r = a.n > 2 ? expand(a.w[2]) : xstrdup("");
				free(cs);
				free(cond);
				words_free(&a);
			} else if (strcmp(fname, "call") == 0) {
				Words a;
				char *fvar, *saved[MAXPARAM];
				int k;

				a = split_args(args);
				fvar = expand(a.w[0]);
				for (k = 0; k < MAXPARAM; k++)
					saved[k] = callparam[k];
				callparam[0] = fvar;
				for (k = 1; k < MAXPARAM; k++)
					callparam[k] = (k < a.n) ?
					    expand(a.w[k]) : xstrdup("");
				r = expand(var_value(fvar));
				for (k = 1; k < MAXPARAM; k++) {
					if (callparam[k] != NULL &&
					    callparam[k] != saved[k])
						free(callparam[k]);
					callparam[k] = saved[k];
				}
				words_free(&a);
				free(fvar);
			} else
				r = func_call(fname, args);
			free(fname);
			free(args);
			return (r);
		}
		free(fname);
	}
	if (inner[0] >= '0' && inner[0] <= '9' && inner[1] == '\0')
		return (xstrdup(callparam[inner[0] - '0'] != NULL ?
		    callparam[inner[0] - '0'] : ""));
	r = filepart_ref(inner);
	if (r != NULL)
		return (r);
	r = subst_ref(inner);
	if (r != NULL)
		return (r);
	if (strchr(inner, '$') == NULL)
		return (xstrdup(var_value(inner)));
	return (expand(inner));
}

static char *
expand(const char *s)
{
	Buf b;
	int i;

	buf_init(&b);
	if (s == NULL)
		return (buf_take(&b));
	for (i = 0; s[i] != '\0';) {
		int copen, cclose, depth, j;

		if (s[i] != '$') {
			buf_addc(&b, s[i++]);
			continue;
		}
		i++;
		if (s[i] == '\0') {
			buf_addc(&b, '$');
			break;
		}
		if (s[i] == '$') {
			buf_addc(&b, '$');
			i++;
			continue;
		}
		if (s[i] != '(' && s[i] != '{') {
			char nm[2];

			nm[0] = s[i];
			nm[1] = '\0';
			buf_add(&b, var_value(nm));
			i++;
			continue;
		}
		copen = s[i];
		cclose = (copen == '(') ? ')' : '}';
		depth = 1;
		j = i + 1;
		/*
		 * Count every parenthesis, including the ones that open a nested
		 * $(...).  Skipping "$(" without counting makes the inner close
		 * look like the outer one, which truncated "$(wildcard
		 * $(SRCDIR)/*.c)" to "/*.c)".
		 */
		while (s[j] != '\0') {
			if (s[j] == copen)
				depth++;
			else if (s[j] == cclose) {
				depth--;
				if (depth == 0)
					break;
			}
			j++;
		}
		if (s[j] == '\0') {
			buf_addc(&b, '$');
			buf_addc(&b, copen);
			i++;
			continue;
		}
		{
			char *inner, *res;

			inner = xstrndup(s + i + 1, j - i - 1);
			res = expand_ref(inner);
			buf_add(&b, res);
			free(res);
			free(inner);
		}
		i = j + 1;
	}
	return (buf_take(&b));
}

/* ----------------------------------------------------------------- parsing */

typedef struct {
	int active;
	int taken;
	int parent;
} Cond;

static Cond conds[MAXIF];
static int nconds;
static int include_depth;
static Rule *currule;

static int
cond_active(void)
{
	if (nconds == 0)
		return (1);
	return (conds[nconds - 1].active && conds[nconds - 1].parent);
}

static void
strip_comment(char *s)
{
	int i;

	for (i = 0; s[i] != '\0'; i++)
		if (s[i] == '#') {
			s[i] = '\0';
			return;
		}
}

static char *
trim_left(char *s)
{
	while (*s == ' ' || *s == '\t')
		s++;
	return (s);
}

static void
trim_right(char *s)
{
	int n;

	n = (int)strlen(s);
	while (n > 0 && (s[n - 1] == ' ' || s[n - 1] == '\t' ||
	    s[n - 1] == '\n' || s[n - 1] == '\r'))
		s[--n] = '\0';
}

static void
do_include(const char *names, int optional)
{
	Words w;
	int i;

	w = words_split(names);
	for (i = 0; i < w.n; i++) {
		struct stat st;

		if (stat(w.w[i], &st) != 0) {
			if (!optional)
				fprintf(stderr,
				    "make: %s: No such file or directory\n",
				    w.w[i]);
			continue;
		}
		run_makefile(w.w[i]);
	}
	words_free(&w);
}

/* "eq a,b" / "eq (a,b)" / "eq \"a\" \"b\"" -> two expanded strings */
static int
cond_args(char *p, char **left, char **right)
{
	char *s, *comma;
	int i, depth;

	s = trim_left(p);
	if (*s == '(') {
		s++;
		depth = 0;
		comma = NULL;
		for (i = 0; s[i] != '\0'; i++) {
			if (s[i] == '(')
				depth++;
			else if (s[i] == ')') {
				if (depth == 0) {
					s[i] = '\0';
					break;
				}
				depth--;
			} else if (s[i] == ',' && depth == 0 && comma == NULL)
				comma = s + i;
		}
		if (comma == NULL)
			return (-1);
		*comma = '\0';
		*left = strip_copy(expand(s));
		*right = strip_copy(expand(comma + 1));
		return (0);
	}
	comma = NULL;
	depth = 0;
	for (i = 0; s[i] != '\0'; i++) {
		if (s[i] == '(' || s[i] == '{')
			depth++;
		else if (s[i] == ')' || s[i] == '}')
			depth--;
		else if (s[i] == ',' && depth == 0) {
			comma = s + i;
			break;
		}
	}
	if (comma != NULL) {
		char *l, *r;

		*comma = '\0';
		l = strip_copy(expand(s));
		r = strip_copy(expand(comma + 1));
		*left = l;
		*right = r;
		return (0);
	}
	/* two whitespace separated (optionally quoted) words */
	{
		char *dup, *a, *b;
		int n;

		dup = xstrdup(s);
		a = trim_left(dup);
		trim_right(a);
		if (a[0] == '"' || a[0] == '\'') {
			int q;

			q = a[0];
			a++;
			for (n = 0; a[n] != '\0'; n++)
				if (a[n] == q) {
					a[n] = '\0';
					break;
				}
			b = trim_left(a + n + 1);
			if (b[0] == '"' || b[0] == '\'') {
				q = b[0];
				b++;
				for (n = 0; b[n] != '\0'; n++)
					if (b[n] == q) {
						b[n] = '\0';
						break;
					}
			}
			*left = strip_copy(a);
			*right = strip_copy(b);
			free(dup);
			return (0);
		}
		free(dup);
	}
	return (-1);
}

static void
do_cond(char *line)
{
	char *p, *kw;

	p = line;
	while (*p == ' ' || *p == '\t')
		p++;
	kw = p;
	while (*p != '\0' && !isspace((unsigned char)*p))
		p++;
	if (*p != '\0')
		*p++ = '\0';
	if (strcmp(kw, "ifdef") == 0 || strcmp(kw, "ifndef") == 0) {
		char *arg, *val;
		int ok, neg;
		Cond *c;

		if (nconds >= MAXIF)
			die("too many nested conditionals");
		arg = strip_copy(trim_left(p));
		val = xstrdup(var_value(arg));
		ok = (val[0] != '\0');
		neg = (strcmp(kw, "ifndef") == 0);
		if (neg)
			ok = !ok;
		free(val);
		free(arg);
		c = &conds[nconds];
		c->parent = (nconds > 0) ? (conds[nconds - 1].active &&
		    conds[nconds - 1].parent) : 1;
		c->active = ok;
		c->taken = ok;
		nconds++;
		return;
	}
	if (strcmp(kw, "ifeq") == 0 || strcmp(kw, "ifneq") == 0) {
		char *l, *r;
		int ok, neg;
		Cond *c;

		if (nconds >= MAXIF)
			die("too many nested conditionals");
		if (cond_args(p, &l, &r) != 0)
			die("malformed conditional");
		ok = (strcmp(l, r) == 0);
		free(l);
		free(r);
		neg = (strcmp(kw, "ifneq") == 0);
		if (neg)
			ok = !ok;
		c = &conds[nconds];
		c->parent = (nconds > 0) ? (conds[nconds - 1].active &&
		    conds[nconds - 1].parent) : 1;
		c->active = ok;
		c->taken = ok;
		nconds++;
		return;
	}
	if (strcmp(kw, "else") == 0) {
		Cond *c;

		if (nconds == 0)
			die("else without if");
		c = &conds[nconds - 1];
		c->active = c->taken ? 0 : 1;
		c->taken = 1;
		return;
	}
	if (strcmp(kw, "endif") == 0) {
		if (nconds == 0)
			die("endif without if");
		nconds--;
		return;
	}
}

static void
do_assign(char *line, char *eq, int op)
{
	char *name, *val;

	if (op > 0)
		name = strip_copy(xstrndup(line, (int)(eq - line) - 1));
	else
		name = strip_copy(xstrndup(line, (int)(eq - line)));
	val = xstrdup(eq + 1);
	{
		char *v, *opch;

		v = trim_left(val);
		trim_right(v);
		opch = (op > 0) ? (eq - 1) : eq;
		if (*opch == '+') {
			Var *old;

			old = var_find(name);
			if (old != NULL && !old->fromcmd) {
				Buf b;

				buf_init(&b);
				buf_add(&b, old->value);
				if (b.len > 0 && v[0] != '\0')
					buf_addc(&b, ' ');
				buf_add(&b, v);
				{
					char *joined;

					joined = buf_take(&b);
					var_set(name, joined, old->recursive);
					free(joined);
				}
				free(name);
				free(val);
				return;
			}
		}
		if (*opch == '?') {
			if (var_find(name) != NULL) {
				free(name);
				free(val);
				return;
			}
		}
		{
			Var *old;

			old = var_find(name);
			if (old != NULL && old->fromcmd) {
				free(name);
				free(val);
				return;
			}
		}
		if (*opch == ':') {
			char *e;

			e = expand(v);
			var_set(name, e, 0);
			free(e);
		} else
			var_set(name, v, 1);
	}
	free(name);
	free(val);
}

/* ".c.o" -> "%.o: %.c" */
static Rule *
suffix_rule(const char *target)
{
	char *dot, *from, *to, *pat, *dep;
	Rule *r;

	if (target[0] != '.')
		return (NULL);
	dot = strchr(target + 1, '.');
	if (dot == NULL || dot == target + 1 || dot[1] == '\0')
		return (NULL);
	if (strchr(dot + 1, '.') != NULL)
		return (NULL);
	from = xstrndup(target, (int)(dot - target));
	to = xstrdup(dot + 1);
	if (strcmp(from, ".c") != 0 && strcmp(from, ".s") != 0 &&
	    strcmp(from, ".S") != 0 && strcmp(from, ".y") != 0 &&
	    strcmp(from, ".l") != 0 && strcmp(from, ".cc") != 0 &&
	    strcmp(from, ".C") != 0) {
		/* unknown source suffix: still accept it, make does */
	}
	pat = xmalloc(strlen(to) + 8);
	sprintf(pat, "%%.%s", to);
	dep = xmalloc(strlen(from) + 8);
	sprintf(dep, "%%%s", from);
	r = rule_get(pat);
	rule_dep(r, dep, 0);
	free(pat);
	free(dep);
	free(from);
	free(to);
	return (r);
}

static void
do_rule(char *line, int colonpos)
{
	char *lhs, *rhs, *semi;
	Words tgts, deps;
	char *ds;
	int k, i;

	lhs = xstrndup(line, colonpos);
	rhs = xstrdup(line + colonpos + 1);
	if (rhs[0] == ':') {
		char *t;

		t = xstrdup(rhs + 1);
		free(rhs);
		rhs = t;
	}
	semi = NULL;
	{
		char *s;
		int depth;

		depth = 0;
		for (s = rhs; *s != '\0'; s++) {
			if (*s == '(' || *s == '{')
				depth++;
			else if (*s == ')' || *s == '}')
				depth--;
			else if (*s == ';' && depth == 0) {
				semi = s;
				break;
			}
		}
	}
	if (semi != NULL)
		*semi = '\0';
	ds = expand(rhs);
	tgts = words_split(expand(lhs));
	deps = words_split(ds);
	currule = NULL;
	for (k = 0; k < tgts.n; k++) {
		Rule *r;
		int j, orderonly;
		char *tn;

		tn = tgts.w[k];
		if (strcmp(tn, ".PHONY") == 0) {
			for (j = 0; j < deps.n; j++)
				rule_get(deps.w[j])->phony = 1;
			continue;
		}
		if (strcmp(tn, ".SUFFIXES") == 0) {
			for (j = 0; j < nsuffix; j++)
				free(suffixes[j]);
			if (suffixes != NULL)
				free(suffixes);
			suffixes = xmalloc(sizeof(char *) * (size_t)(deps.n + 1));
			for (j = 0; j < deps.n; j++)
				suffixes[j] = xstrdup(deps.w[j]);
			nsuffix = deps.n;
			continue;
		}
		if (strcmp(tn, ".SILENT") == 0) {
			if (deps.n == 0)
				g_silent = 1;
			for (j = 0; j < deps.n; j++)
				rule_get(deps.w[j])->silent = 1;
			continue;
		}
		if (strcmp(tn, ".IGNORE") == 0) {
			if (deps.n == 0)
				g_ignore = 1;
			for (j = 0; j < deps.n; j++)
				rule_get(deps.w[j])->ignore = 1;
			continue;
		}
		if (strcmp(tn, ".DEFAULT_GOAL") == 0 || strcmp(tn, ".DEFAULT") == 0)
			continue;
		r = suffix_rule(tn);
		if (r == NULL)
			r = rule_get(tn);
		orderonly = 0;
		for (j = 0; j < deps.n; j++) {
			if (strcmp(deps.w[j], "|") == 0) {
				orderonly = 1;
				continue;
			}
			rule_dep(r, deps.w[j], orderonly);
		}
		currule = r;
		if (defgoal == NULL && r->target[0] != '.' &&
		    strchr(r->target, '%') == NULL)
			defgoal = r;
	}
	if (semi != NULL) {
		char *cmd;

		cmd = trim_left(semi + 1);
		for (i = 0; i < tgts.n; i++) {
			Rule *r;

			r = rule_find(tgts.w[i]);
			if (r != NULL)
				rule_cmd(r, cmd);
		}
	}
	free(ds);
	words_free(&tgts);
	words_free(&deps);
	free(lhs);
	free(rhs);
}

static void
handle_line(char *line, const char *file)
{
	char *p;
	int i, depth, colonpos, eqpos;

	(void)file;
	if (line[0] == '\0')
		return;
	p = line;
	if (strncmp(p, "ifeq", 4) == 0 || strncmp(p, "ifneq", 5) == 0 ||
	    strncmp(p, "ifdef", 5) == 0 || strncmp(p, "ifndef", 6) == 0 ||
	    strcmp(p, "else") == 0 || strcmp(p, "endif") == 0) {
		do_cond(p);
		return;
	}
	if (!cond_active())
		return;
	if (strncmp(p, "include ", 8) == 0 ||
	    strncmp(p, "sinclude ", 9) == 0 ||
	    strncmp(p, "-include ", 9) == 0) {
		char *n;

		n = strrchr(p, ' ') + 1;
		{
			char *e;

			e = expand(trim_left(n));
			do_include(e, p[0] != 'i');
			free(e);
		}
		return;
	}
	if (strncmp(p, "export", 6) == 0 &&
	    (p[6] == '\0' || p[6] == ' ' || p[6] == '\t')) {
		char *a;

		a = trim_left(p + 6);
		if (*a != '\0') {
			char *nm;

			if (strchr(a, '=') != NULL) {
				char *eq;

				eq = strchr(a, '=');
				do_assign(a, eq, 0);
				nm = strip_copy(xstrndup(a, (int)(eq - a)));
			} else
				nm = strip_copy(a);
			{
				Var *v;

				for (v = vars; v != NULL; v = v->next)
					if (strcmp(v->name, nm) == 0)
						v->exported = 1;
			}
			free(nm);
		}
		return;
	}
	if (strncmp(p, "unexport", 8) == 0)
		return;
	if (strncmp(p, "define ", 7) == 0)
		return;		/* multi-line defines are not used by SSCLI */
	/*
	 * Find the first ':' and the first '=' at depth 0.  ':' does not count
	 * when it starts a ":=" assignment (that is an assignment, not a rule).
	 *
	 * The '=' test must not exclude a ':'/'+'/'?' in front of it: those are
	 * exactly the ":=", "+=" and "?=" assignment forms, and skipping them
	 * here left eqpos at -1, so every such line was reported as
	 * "missing separator".  do_assign() is told which form it is by looking
	 * at the same character.
	 */
	colonpos = -1;
	eqpos = -1;
	depth = 0;
	for (i = 0; p[i] != '\0'; i++) {
		if (p[i] == '(' || p[i] == '{')
			depth++;
		else if (p[i] == ')' || p[i] == '}')
			depth--;
		else if (depth == 0) {
			if (p[i] == ':' && p[i + 1] != '=' && colonpos < 0)
				colonpos = i;
			else if (p[i] == '=' && eqpos < 0)
				eqpos = i;
		}
	}
	if (colonpos >= 0 && (eqpos < 0 || colonpos < eqpos)) {
		do_rule(p, colonpos);
		return;
	}
	if (eqpos < 0) {
		fprintf(stderr, "make: missing separator: %s\n", p);
		return;
	}
	do_assign(p, p + eqpos,
	    (eqpos > 0 && (p[eqpos - 1] == ':' || p[eqpos - 1] == '?' ||
	    p[eqpos - 1] == '+')) ? 1 : 0);
}

static void
run_makefile(const char *path)
{
	FILE *f;
	char *line;
	int cap, len, line_recipe;

	if (include_depth >= MAXINCLUDE)
		die("makefile include nesting too deep");
	f = fopen(path, "r");
	if (f == NULL) {
		fprintf(stderr, "make: cannot open `%s': %s\n", path,
		    strerror(errno));
		make_exit(2);
	}
	include_depth++;
	cap = 1024;
	line = xmalloc((size_t)cap);
	len = 0;
	line[0] = '\0';
	line_recipe = 0;
	for (;;) {
		Buf raw;
		int c, cont;

		buf_init(&raw);
		for (;;) {
			c = fgetc(f);
			if (c == EOF || c == '\n')
				break;
			buf_addc(&raw, c);
		}
		if (c == EOF && raw.len == 0) {
			buf_drop(&raw);
			break;
		}
		{
			char *pl;

			pl = raw.p;
			while (raw.len > 0 && pl[raw.len - 1] == '\r')
				pl[--raw.len] = '\0';
			cont = 0;
			if (raw.len > 0 && pl[raw.len - 1] == '\\') {
				cont = 1;
				/* drop the backslash from the byte count too: leaving
				 * raw.len unchanged copied the NUL into line[], which cut
				 * the logical line short after the first physical line. */
				pl[--raw.len] = '\0';
			}
			if (len == 0)
				line_recipe = (raw.len > 0 && pl[0] == '\t');
			if (len + raw.len + 3 > cap) {
				while (cap < len + raw.len + 3)
					cap *= 2;
				line = xrealloc(line, (size_t)cap);
			}
			memcpy(line + len, raw.p, (size_t)raw.len);
			len += raw.len;
			line[len] = '\0';
			buf_drop(&raw);
			if (cont) {
				if (line_recipe) {
					line[len++] = '\\';
					line[len++] = '\n';
				} else
					line[len++] = ' ';
				line[len] = '\0';
				continue;
			}
		}
		if (line_recipe) {
			trim_right(line);
			if (cond_active() && currule != NULL && line[0] == '\t')
				rule_cmd(currule, line + 1);
		} else {
			char *p;

			strip_comment(line);
			p = trim_left(line);
			trim_right(p);
			handle_line(p, path);
		}
		len = 0;
		line[0] = '\0';
	}
	include_depth--;
	free(line);
	fclose(f);
}

/* ------------------------------------------------------------- job scheduler */

enum {
	J_PENDING = 0,	/* created, prerequisites not all finished yet */
	J_RUNNING,	/* recipe child forked, still alive */
	J_DONE,		/* finished successfully (or nothing to do) */
	J_FAILED,	/* recipe exited nonzero, non-ignored */
	J_SKIPPED	/* a prerequisite failed: this recipe must not run */
};

typedef struct Job {
	char *target;
	Rule *rule;		/* NULL: no rule, the file exists -> nothing to do */
	char *stem;		/* pattern-rule stem, NULL otherwise */
	char **deps;		/* non-order-only prerequisite names */
	int ndeps;
	char **odeps;		/* order-only prerequisite names */
	int nodeps;
	struct Job **depjobs;	/* edge to each prerequisite job */
	int ndepjobs;
	int exists;
	time_t tmt;
	int state;
	pid_t pid;
	int code;
} Job;

static Job **jobs;
static int njobs;
static int g_abort;	/* a non-ignored failure hit without -k: stop dispatching */

static char *buildstack[MAXDEPTH];
static int nbuild;

static Job *
job_find(const char *target)
{
	int i;

	for (i = 0; i < njobs; i++)
		if (strcmp(jobs[i]->target, target) == 0)
			return (jobs[i]);
	return (NULL);
}

static Job *
job_new(const char *target, Rule *r, char *stem, int exists, time_t tmt)
{
	Job *j;

	j = xmalloc(sizeof(*j));
	j->target = xstrdup(target);
	j->rule = r;
	j->stem = stem;
	j->deps = NULL;
	j->ndeps = 0;
	j->odeps = NULL;
	j->nodeps = 0;
	j->depjobs = NULL;
	j->ndepjobs = 0;
	j->exists = exists;
	j->tmt = tmt;
	j->state = J_PENDING;
	j->pid = 0;
	j->code = 0;
	jobs = xrealloc(jobs, sizeof(Job *) * (size_t)(njobs + 1));
	jobs[njobs++] = j;
	return (j);
}

/*
 * First pass: walk the dependency tree without running anything and record a
 * job per target.  Shared prerequisites are registered once and referenced
 * from every dependent job, so the second pass can dispatch up to opt_jobs
 * recipes at once.
 */
static Job *
build_graph(const char *target, const char *parent, int depth)
{
	Rule *r, *pr;
	char *stem;
	struct stat st;
	int exists, i;
	Job *j;
	Dep *d;

	if (depth > MAXDEPTH)
		die("dependency chain too deep");
	for (i = 0; i < nbuild; i++)
		if (strcmp(buildstack[i], target) == 0) {
			fprintf(stderr,
			    "make: Circular %s <- %s dependency dropped.\n",
			    target, parent != NULL ? parent : "?");
			return (NULL);
		}
	j = job_find(target);
	if (j != NULL)
		return (j);
	exists = (stat(target, &st) == 0);
	r = rule_find(target);
	stem = NULL;
	/* BSD45 S577: GNU make still searches the pattern/suffix rules when the
	 * explicit rule is only a dependency list (ncmds == 0), e.g. gdb's
	 * generated "blockframe.o : blockframe.c ..." lines.  Without this the
	 * implicit .c.o rule never fires. */
	if (r == NULL || (r->ncmds == 0 && strchr(r->target, '%') == NULL && !r->phony)) {
		Rule *orig = r;
		for (pr = rules; pr != NULL; pr = pr->next) {
			if (strchr(pr->target, '%') == NULL || pr->ncmds == 0)
				continue;
			stem = pattern_stem(pr->target, target);
			if (stem != NULL) {
				r = pr;
				break;
			}
		}
		if (r == orig) stem = NULL;
	}
	if (r == NULL && !exists) {
		fprintf(stderr, "make: *** No rule to make target `%s'", target);
		if (parent != NULL)
			fprintf(stderr, ", needed by `%s'", parent);
		fprintf(stderr, ".  Stop.\n");
		make_exit(2);
	}
	j = job_new(target, r, stem, exists,
	    exists ? st.st_mtime : (time_t)0);
	buildstack[nbuild++] = xstrdup(target);
	if (r != NULL) {
		for (d = r->deps; d != NULL; d = d->next) {
			char *nm;
			Job *dep;

			nm = (stem != NULL) ? pattern_fill(d->name, stem) :
			    xstrdup(d->name);
			dep = build_graph(nm, target, depth + 1);
			if (dep == NULL) {
				free(nm);
				continue;
			}
			if (d->orderonly) {
				j->odeps = xrealloc(j->odeps,
				    sizeof(char *) * (size_t)(j->nodeps + 1));
				j->odeps[j->nodeps++] = nm;
			} else {
				j->deps = xrealloc(j->deps,
				    sizeof(char *) * (size_t)(j->ndeps + 1));
				j->deps[j->ndeps++] = nm;
			}
			j->depjobs = xrealloc(j->depjobs,
			    sizeof(Job *) * (size_t)(j->ndepjobs + 1));
			j->depjobs[j->ndepjobs++] = dep;
		}
	}
	free(buildstack[--nbuild]);
	return (j);
}

/*
 * Join an array of strings with spaces.  Unlike words_join() this neither owns
 * nor frees the elements: the prerequisite names belong to the job's dep
 * lists, and freeing them here would leave $< and $^ pointing at recycled heap.
 */
static char *
join_strings(char **v, int n)
{
	Buf b;
	int i;

	buf_init(&b);
	for (i = 0; i < n; i++) {
		if (i > 0)
			buf_addc(&b, ' ');
		buf_add(&b, v[i]);
	}
	return (buf_take(&b));
}

/*
 * Run one job's recipe.  The recipe lines stay serial inside the job (a failing
 * line stops the recipe), exactly as before; the scheduler multiplexes whole
 * jobs, not individual commands.  In a parallel build this runs in a forked
 * child, so the automatic-variable globals here are private to that child.
 */
static int
run_recipe_job(Job *j)
{
	Rule *r = j->rule;
	char *caret, *query;
	int i, rc, nq;
	char *qsel[MAXDEPS];

	caret = join_strings(j->deps, j->ndeps);
	nq = 0;
	for (i = 0; i < j->ndeps; i++) {
		struct stat ds;

		if (j->exists && stat(j->deps[i], &ds) == 0 &&
		    ds.st_mtime <= j->tmt)
			continue;
		qsel[nq++] = j->deps[i];
	}
	query = join_strings(qsel, nq);
	auto_at = j->target;
	auto_lt = (j->ndeps > 0) ? j->deps[0] : "";
	auto_caret = caret;
	auto_query = query;
	auto_star = (j->stem != NULL) ? j->stem : "";
	rc = 0;
	for (i = 0; i < r->ncmds; i++) {
		char *cmd, *p;
		int silent, ignore, force;

		cmd = expand(r->cmds[i]);
		silent = opt_silent || g_silent || r->silent;
		ignore = opt_ignore || g_ignore || r->ignore;
		force = 0;
		p = cmd;
		for (;;) {
			if (*p == '@') {
				silent = 1;
				p++;
			} else if (*p == '-') {
				ignore = 1;
				p++;
			} else if (*p == '+') {
				force = 1;
				p++;
			} else
				break;
		}
		while (*p == ' ' || *p == '\t')
			p++;
		if (*p == '\0') {
			free(cmd);
			continue;
		}
		if (!silent) {
			printf("%s\n", p);
			fflush(stdout);
		}
		if (opt_dryrun && !force) {
			free(cmd);
			continue;
		}
		g_anyrun = 1;
		{
			int status;

			status = run_shell(p);
			if (status != 0) {
				int code;

				code = -1;
				if (WIFEXITED(status))
					code = WEXITSTATUS(status);
				else if (WIFSIGNALED(status))
					code = 128 + WTERMSIG(status);
				if (!ignore) {
					fprintf(stderr,
					    "make: *** [%s] Error %d\n",
					    j->target, code);
					rc = -1;
					free(cmd);
					break;
				}
				fprintf(stderr,
				    "make: [%s] Error %d (ignored)\n",
				    j->target, code);
			}
		}
		free(cmd);
	}
	auto_at = NULL;
	auto_lt = NULL;
	auto_caret = NULL;
	auto_query = NULL;
	auto_star = NULL;
	free(caret);
	free(query);
	return (rc);
}

static int
job_needs(Job *j)
{
	int i;

	if (j->rule == NULL)
		return (0);
	if (!j->exists || j->rule->phony || opt_always)
		return (1);
	for (i = 0; i < j->ndeps; i++) {
		struct stat ds;

		if (stat(j->deps[i], &ds) == 0 && ds.st_mtime > j->tmt)
			return (1);
	}
	return (0);
}

/* 1 ready, 0 waiting on prerequisites, -1 blocked by a failed/skipped dep */
static int
job_ready(Job *j)
{
	int i;

	if (j->state != J_PENDING)
		return (0);
	for (i = 0; i < j->ndepjobs; i++) {
		Job *d = j->depjobs[i];

		if (d->state == J_FAILED || d->state == J_SKIPPED)
			return (-1);
		if (d->state != J_DONE)
			return (0);
	}
	return (1);
}

static Job *
job_by_pid(pid_t pid)
{
	int i;

	for (i = 0; i < njobs; i++)
		if (jobs[i]->pid == pid)
			return (jobs[i]);
	return (NULL);
}

static void
dispatch_job(Job *j)
{
	pid_t pid;

	fflush(stdout);
	fflush(stderr);
	pid = fork();
	if (pid < 0) {
		fprintf(stderr, "make: fork: %s\n", strerror(errno));
		j->state = J_FAILED;
		j->code = 1;
		g_errs++;
		if (!opt_keep)
			g_abort = 1;
		return;
	}
	if (pid == 0) {
		int rc = run_recipe_job(j);

		_exit(rc != 0 ? 1 : 0);
	}
	j->pid = pid;
	j->state = J_RUNNING;
	g_anyrun = 1;
}

/*
 * Second pass: repeatedly dispatch ready jobs up to opt_jobs at once, reap a
 * child when one finishes, and mark dependents blocked once a prerequisite
 * failed.  Without -k the abort flag stops new dispatch; running jobs are
 * still reaped so no child is left a zombie.
 */
static void
scheduler(void)
{
	int running, i;

	running = 0;
	for (;;) {
		int progressed;

		progressed = 0;
		for (i = 0; i < njobs; i++) {
			Job *j = jobs[i];
			int rd;

			rd = job_ready(j);
			if (rd < 0) {
				j->state = J_SKIPPED;
				progressed = 1;
				continue;
			}
			if (rd == 0)
				continue;
			if (j->rule == NULL) {
				j->state = J_DONE;
				progressed = 1;
				continue;
			}
			if (j->rule->ncmds == 0 && !j->exists &&
			    !j->rule->phony) {
				/* GNU make: a rule without a recipe (e.g. the
				 * empty `.always.:` force target) is satisfied
				 * once its prerequisites are done. */
				j->state = J_DONE;
				progressed = 1;
				continue;
			}
			if (g_abort)
				continue;
			if (!job_needs(j)) {
				j->state = J_DONE;
				progressed = 1;
				continue;
			}
			if (opt_dryrun) {
				run_recipe_job(j);
				j->state = J_DONE;
				progressed = 1;
			} else if (running < opt_jobs) {
				dispatch_job(j);
				running++;
				progressed = 1;
			}
		}
		if (running == 0 && !progressed)
			break;
		if (running == 0)
			continue;
		for (;;) {
			pid_t pid;
			int status;
			Job *j;

			pid = wait4(-1, &status, 0, NULL);
			if (pid < 0) {
				running = 0;
				break;
			}
			j = job_by_pid(pid);
			if (j == NULL)
				continue;
			running--;
			if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
				j->state = J_DONE;
			} else {
				int code;

				code = -1;
				if (WIFEXITED(status))
					code = WEXITSTATUS(status);
				else if (WIFSIGNALED(status))
					code = 128 + WTERMSIG(status);
				j->state = J_FAILED;
				j->code = code;
				g_errs++;
				if (!opt_keep)
					g_abort = 1;
			}
			break;
		}
	}
}

/* -------------------------------------------------------------------- main */

static void
usage(void)
{
	printf("usage: make [-f makefile] [-C dir] [-nsiBkwv] [-j n] "
	    "[target ...] [VAR=VALUE ...]\n");
	printf("  BSD45 make: makefile subset sufficient for the SSCLI 2.0 "
	    "build\n");
	make_exit(0);
}

static void
import_env(void)
{
	char **e;

	for (e = environ; e != NULL && *e != NULL; e++) {
		char *eq, *nm;

		eq = strchr(*e, '=');
		if (eq == NULL)
			continue;
		nm = xstrndup(*e, (int)(eq - *e));
		if (var_find(nm) == NULL)
			var_set_origin(nm, eq + 1, 0, "environment");
		free(nm);
	}
}

int
main(int argc, char **argv)
{
	char *goals[MAXGOALS];
	int ngoals, i, argi, makefile_given;

	ngoals = 0;
	makefile_given = 0;
	var_set_origin("MAKE", "make", 0, "default");
	var_set_origin("SHELL", "/bin/sh", 0, "default");
	var_set_origin("CC", "cc", 0, "default");
	import_env();
	for (argi = 1; argi < argc; argi++) {
		char *a;

		a = argv[argi];
		if (a[0] == '-' && a[1] != '\0') {
			char *o;

			for (o = a + 1; *o != '\0'; o++) {
				switch (*o) {
				case 'f':
					if (o[1] != '\0') {
						opt_makefile = o + 1;
						o += strlen(o) - 1;
					} else if (argi + 1 < argc)
						opt_makefile = argv[++argi];
					makefile_given = 1;
					break;
				case 'C':
					if (o[1] != '\0') {
						if (chdir(o + 1) != 0) {
							fprintf(stderr,
							    "make: cannot cd `%s'\n",
							    o + 1);
							make_exit(2);
						}
						o += strlen(o) - 1;
					} else if (argi + 1 < argc) {
						if (chdir(argv[++argi]) != 0) {
							fprintf(stderr,
							    "make: cannot cd `%s'\n",
							    argv[argi]);
							make_exit(2);
						}
					}
					break;
				case 'n': opt_dryrun = 1; break;
				case 's': opt_silent = 1; break;
				case 'i': opt_ignore = 1; break;
				case 'k': opt_keep = 1; break;
				case 'B': opt_always = 1; break;
				case 'w': opt_warnundef = 1; break;
				case 'v': opt_verbose = 1; break;
				case 'h':
				case '?': usage(); break;
				case 'j': {
					char *end;
					long n;

					n = -1;
					if (isdigit((unsigned char)o[1])) {
						n = strtol(o + 1, &end, 10);
						o = end - 1;
					} else if (o[1] == '\0' && argi + 1 < argc &&
					    isdigit((unsigned char)argv[argi + 1][0])) {
						n = strtol(argv[++argi], &end, 10);
					}
					if (n <= 0)
						opt_jobs = MAXJOBS;
					else if (n > MAXJOBS)
						opt_jobs = MAXJOBS;
					else
						opt_jobs = (int)n;
					break;
				}
				default:
					fprintf(stderr,
					    "make: unknown option -%c\n", *o);
					break;
				}
			}
			continue;
		}
		{
			char *eq;

			eq = strchr(a, '=');
			if (eq != NULL && eq != a) {
				char *nm, *vl;

				nm = xstrndup(a, (int)(eq - a));
				vl = xstrdup(eq + 1);
				var_set_origin(nm, vl, 1, "command line");
				free(nm);
				free(vl);
				continue;
			}
		}
		if (ngoals < MAXGOALS)
			goals[ngoals++] = a;
	}
	if (opt_verbose)
		printf("BSD45 make - build engine for the SSCLI port\n");
	if (makefile_given) {
		if (opt_makefile == NULL)
			die("no makefile name after -f");
		run_makefile(opt_makefile);
	} else {
		struct stat st;
		int found;

		found = 0;
		if (stat("makefile", &st) == 0) {
			run_makefile("makefile");
			found = 1;
		} else if (stat("Makefile", &st) == 0) {
			run_makefile("Makefile");
			found = 1;
		} else if (stat("GNUmakefile", &st) == 0) {
			run_makefile("GNUmakefile");
			found = 1;
		}
		if (!found) {
			fprintf(stderr,
			    "make: *** No makefile found and no -f given.\n");
			make_exit(2);
		}
	}
	if (ngoals == 0) {
		if (defgoal == NULL) {
			fprintf(stderr, "make: *** No targets.  Stop.\n");
			make_exit(2);
		}
		goals[ngoals++] = defgoal->target;
	}
	for (i = 0; i < ngoals; i++) {
		Job *j;

		j = build_graph(goals[i], NULL, 0);
		(void)j;
	}
	scheduler();
	if (!g_anyrun)
		printf("make: Nothing to be done for `%s'.\n", goals[0]);
	if (g_errs)
		make_exit(2);
	return (0);
}