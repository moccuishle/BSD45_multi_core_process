/*-
 * Copyright (c) 1992, 1993, 1994
 *	The Regents of the University of California.  All rights reserved.
 *
 * This code is derived from software contributed to Berkeley by
 * Kenneth Almquist.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. All advertising materials mentioning features or use of this software
 *    must display the following acknowledgement:
 *	This product includes software developed by the University of
 *	California, Berkeley and its contributors.
 * 4. Neither the name of the University nor the names of its contributors
 *    may be used to endorse or promote products derived from this software
 *    without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE REGENTS AND CONTRIBUTORS ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE REGENTS OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 */

/*
 * test(1) / [ ... ] as a shell builtin.
 *
 * The expression evaluator is the 4.4BSD-Lite2 usr/src/bin/test/test.c
 * operator-precedence parser (with its operator tables from operators.h),
 * moved into the shell.  The only behaviour change is the error path: the
 * original program used err()/errx(), which is fine for a standalone
 * program but would terminate the shell here, so a syntax error unwinds via
 * longjmp and leaves a status of 2 for that one command (POSIX 1003.2).
 *
 * The shell shipped without test/[ until S561: the builtin entry in
 * builtins.def had been commented out, and the root filesystem carries no
 * /bin/test, so every script that used [ ... ] failed with "[: not found".
 */

#include <sys/types.h>
#include <sys/stat.h>

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <setjmp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "shell.h"

#define	STACKSIZE	12
#define	NESTINCR	16

/* data types */
#define	STRING	0
#define	INTEGER	1
#define	BOOLEAN	2

#define	IS_BANG(s) ((s)[0] == '!' && (s)[1] == '\0')

/* operator ids (operators.h) */
#define	NOT		0
#define	ISBLOCK		1
#define	ISCHAR		2
#define	ISDIR		3
#define	ISEXIST		4
#define	ISFILE		5
#define	ISSETGID	6
#define	ISSYMLINK	7
#define	ISSTICKY	8
#define	STRLEN		9
#define	ISFIFO		10
#define	ISREAD		11
#define	ISSIZE		12
#define	ISTTY		13
#define	ISSETUID	14
#define	ISWRITE		15
#define	ISEXEC		16
#define	NULSTR		17

#define	FIRST_BINARY_OP	18
#define	OR1		18
#define	OR2		19
#define	AND1		20
#define	AND2		21
#define	STREQ		22
#define	STRNE		23
#define	EQ		24
#define	NE		25
#define	GT		26
#define	LT		27
#define	LE		28
#define	GE		29

#define	OP_INT		1
#define	OP_STRING	2
#define	OP_FILE		3

static const char *const t_unary_op[] = {
      "!",
      "-b",
      "-c",
      "-d",
      "-e",
      "-f",
      "-g",
      "-h",
      "-k",
      "-n",
      "-p",
      "-r",
      "-s",
      "-t",
      "-u",
      "-w",
      "-x",
      "-z",
      NULL
};

static const char *const t_binary_op[] = {
      "-o",
      "|",
      "-a",
      "&",
      "=",
      "!=",
      "-eq",
      "-ne",
      "-gt",
      "-lt",
      "-le",
      "-ge",
      NULL
};

static const char t_op_priority[] = {
      3,
      12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12,
      1, 1,
      2, 2,
      4, 4, 4, 4, 4, 4, 4, 4,
};

static const char t_op_argflag[] = {
      0,
      OP_FILE, OP_FILE, OP_FILE, OP_FILE, OP_FILE, OP_FILE, OP_FILE,
      OP_FILE, OP_STRING, OP_FILE, OP_FILE, OP_FILE, OP_INT, OP_FILE,
      OP_FILE, OP_FILE, OP_STRING,
      0, 0,
      0, 0,
      OP_STRING, OP_STRING,
      OP_INT, OP_INT, OP_INT, OP_INT, OP_INT, OP_INT,
};

struct t_value {
	int type;
	union {
		char *string;
		long num;
	} u;
};

struct t_operator {
	short op;
	short pri;
};

struct t_filestat {
	char *name;
	int rcode;
	struct stat stat;
};

static jmp_buf t_errjmp;
static int t_errstatus;

static int	t_expr_is_false(struct t_value *);
static void	t_expr_operator(int, struct t_value *, struct t_filestat *);
static void	t_get_int(char *, long *);
static int	t_lookup_op(char *, const char *const *);
static int	t_posix_binary_op(char **);
static int	t_posix_unary_op(char **);
static void	t_syntax(void);
static void	t_overflow(void);

static void
t_err(int status, const char *msg)
{
	fprintf(stderr, "test: %s\n", msg);
	t_errstatus = status;
	longjmp(t_errjmp, 1);
}

int
testcmd(int argc, char **argv)
{
	struct t_operator opstack[STACKSIZE];
	struct t_operator *opsp;
	struct t_value valstack[STACKSIZE + 1];
	struct t_value *valsp;
	struct t_filestat fs;
	char c, **ap, *opname, *p;
	int binary, nest, op, pri, ret_val, skipping;
	int ac = argc;

	if (setjmp(t_errjmp))
		return (t_errstatus);

	if (argv[0][0] == '[') {
		if (ac < 2 || strcmp(argv[--ac], "]") != 0)
			t_err(2, "] missing");
		argv[ac] = NULL;
	}
	ap = argv + 1;
	fs.name = NULL;

	switch (ac - 1) {
	case 0:				/* % test */
		return (1);
	case 1:				/* % test arg */
		return (argv[1] == NULL || *argv[1] == '\0') ? 1 : 0;
	case 2:				/* % test op arg */
		opname = argv[1];
		if (IS_BANG(opname))
			return (*argv[2] == '\0') ? 0 : 1;
		ret_val = t_posix_unary_op(&argv[1]);
		if (ret_val >= 0)
			return (ret_val);
		break;
	case 3:				/* % test arg1 op arg2 */
		if (IS_BANG(argv[1])) {
			ret_val = t_posix_unary_op(&argv[1]);
			if (ret_val >= 0)
				return (!ret_val);
		} else {
			ret_val = t_posix_binary_op(&argv[1]);
			if (ret_val >= 0)
				return (ret_val);
		}
		break;
	case 4:				/* % test ! arg1 op arg2 */
		if (IS_BANG(argv[1])) {
			ret_val = t_posix_binary_op(&argv[2]);
			if (ret_val >= 0)
				return (!ret_val);
		}
		break;
	}

	opsp = opstack + STACKSIZE;
	valsp = valstack;
	nest = skipping = 0;
	if (*ap == NULL) {
		valstack[0].type = BOOLEAN;
		valstack[0].u.num = 0;
		goto done;
	}
	for (;;) {
		opname = *ap++;
		if (opname == NULL)
			t_syntax();
		if (opname[0] == '(' && opname[1] == '\0') {
			nest += NESTINCR;
			continue;
		} else if (*ap && (op = t_lookup_op(opname, t_unary_op)) >= 0) {
			if (opsp == &opstack[0])
				t_overflow();
			--opsp;
			opsp->op = op;
			opsp->pri = t_op_priority[op] + nest;
			continue;
		} else {
			valsp->type = STRING;
			valsp->u.string = opname;
			valsp++;
		}
		for (;;) {
			opname = *ap++;
			if (opname == NULL) {
				if (nest != 0)
					t_syntax();
				pri = 0;
				break;
			}
			if (opname[0] != ')' || opname[1] != '\0') {
				if ((op = t_lookup_op(opname, t_binary_op)) < 0)
					t_syntax();
				op += FIRST_BINARY_OP;
				pri = t_op_priority[op] + nest;
				break;
			}
			if ((nest -= NESTINCR) < 0)
				t_syntax();
		}
		while (opsp < &opstack[STACKSIZE] && opsp->pri >= pri) {
			binary = opsp->op;
			for (;;) {
				valsp--;
				c = t_op_argflag[opsp->op];
				if (c == OP_INT) {
					if (valsp->type == STRING)
						t_get_int(valsp->u.string,
						    &valsp->u.num);
					valsp->type = INTEGER;
				} else if (c >= OP_STRING) {
					if (valsp->type == INTEGER) {
						if ((p = malloc(32)) == NULL)
							t_err(2, "out of memory");
						(void)sprintf(p,
						    "%d", (int)valsp->u.num);
						valsp->u.string = p;
					} else if (valsp->type == BOOLEAN) {
						if (valsp->u.num)
							valsp->u.string =
							    "true";
						else
							valsp->u.string = "";
					}
					valsp->type = STRING;
					if (c == OP_FILE && (fs.name == NULL ||
					    strcmp(fs.name, valsp->u.string))) {
						fs.name = valsp->u.string;
						fs.rcode = stat(valsp->u.string,
						    &fs.stat);
					}
				}
				if (binary < FIRST_BINARY_OP)
					break;
				binary = 0;
			}
			if (!skipping)
				t_expr_operator(opsp->op, valsp, &fs);
			else if (opsp->op == AND1 || opsp->op == OR1)
				skipping--;
			valsp++;		/* push value */
			opsp++;			/* pop operator */
		}
		if (opname == NULL)
			break;
		if (opsp == &opstack[0])
			t_overflow();
		if (op == AND1 || op == AND2) {
			op = AND1;
			if (skipping || t_expr_is_false(valsp - 1))
				skipping++;
		}
		if (op == OR1 || op == OR2) {
			op = OR1;
			if (skipping || !t_expr_is_false(valsp - 1))
				skipping++;
		}
		opsp--;
		opsp->op = op;
		opsp->pri = pri;
	}
done:
	return (t_expr_is_false(&valstack[0]));
}

static int
t_expr_is_false(struct t_value *val)
{
	if (val->type == STRING) {
		if (val->u.string[0] == '\0')
			return (1);
	} else {		/* INTEGER or BOOLEAN */
		if (val->u.num == 0)
			return (1);
	}
	return (0);
}

/*
 * Execute an operator.  Op is the operator.  Sp is the stack pointer;
 * sp[0] refers to the first operand, sp[1] refers to the second operand
 * (if any), and the result is placed in sp[0].  The operands are converted
 * to the type expected by the operator before t_expr_operator is called.
 * Fs is a pointer to a structure which holds the value of the last call
 * to stat, to avoid repeated stat calls on the same file.
 */
static void
t_expr_operator(int op, struct t_value *sp, struct t_filestat *fs)
{
	int i;

	switch (op) {
	case NOT:
		sp->u.num = t_expr_is_false(sp);
		sp->type = BOOLEAN;
		break;
	case ISEXIST:
		if (fs == NULL || fs->rcode == -1)
			goto false;
		else
			goto true;
	case ISREAD:
		i = S_IROTH;
		goto permission;
	case ISWRITE:
		i = S_IWOTH;
		goto permission;
	case ISEXEC:
		i = S_IXOTH;
permission:
		if (fs->stat.st_uid == geteuid())
			i <<= 6;
		else if (fs->stat.st_gid == getegid())
			i <<= 3;
		goto filebit;
	case ISFILE:
		i = S_IFREG;
		goto filetype;
	case ISDIR:
		i = S_IFDIR;
		goto filetype;
	case ISCHAR:
		i = S_IFCHR;
		goto filetype;
	case ISBLOCK:
		i = S_IFBLK;
		goto filetype;
	case ISSYMLINK:
		i = S_IFLNK;
		(void)lstat(sp->u.string, &fs->stat);
		goto filetype;
	case ISFIFO:
		i = S_IFIFO;
		goto filetype;
filetype:
		if ((fs->stat.st_mode & S_IFMT) == i && fs->rcode >= 0)
true:
			sp->u.num = 1;
		else
false:
			sp->u.num = 0;
		sp->type = BOOLEAN;
		break;
	case ISSETUID:
		i = S_ISUID;
		goto filebit;
	case ISSETGID:
		i = S_ISGID;
		goto filebit;
	case ISSTICKY:
		i = S_ISVTX;
filebit:
		if (fs->stat.st_mode & i && fs->rcode >= 0)
			goto true;
		goto false;
	case ISSIZE:
		sp->u.num = fs->rcode >= 0 ? fs->stat.st_size : 0L;
		sp->type = INTEGER;
		break;
	case ISTTY:
		sp->u.num = isatty(sp->u.num);
		sp->type = BOOLEAN;
		break;
	case NULSTR:
		if (sp->u.string[0] == '\0')
			goto true;
		goto false;
	case STRLEN:
		sp->u.num = strlen(sp->u.string);
		sp->type = INTEGER;
		break;
	case OR1:
	case AND1:
		*sp = *(sp + 1);
		break;
	case STREQ:
	case STRNE:
		i = 0;
		if (!strcmp(sp->u.string, (sp + 1)->u.string))
			i++;
		if (op == STRNE)
			i = 1 - i;
		sp->u.num = i;
		sp->type = BOOLEAN;
		break;
	case EQ:
		if (sp->u.num == (sp + 1)->u.num)
			goto true;
		goto false;
	case NE:
		if (sp->u.num != (sp + 1)->u.num)
			goto true;
		goto false;
	case GT:
		if (sp->u.num > (sp + 1)->u.num)
			goto true;
		goto false;
	case LT:
		if (sp->u.num < (sp + 1)->u.num)
			goto true;
		goto false;
	case LE:
		if (sp->u.num <= (sp + 1)->u.num)
			goto true;
		goto false;
	case GE:
		if (sp->u.num >= (sp + 1)->u.num)
			goto true;
		goto false;
	}
}

static int
t_lookup_op(char *name, const char *const *table)
{
	const char *const *tp;
	const char *p;
	char c;

	c = name[1];
	for (tp = table; (p = *tp) != NULL; tp++)
		if (p[1] == c && !strcmp(p, name))
			return (tp - table);
	return (-1);
}

static int
t_posix_unary_op(char **argv)
{
	struct t_filestat fs;
	struct t_value valp;
	int op, c;
	char *opname;

	opname = *argv;
	if ((op = t_lookup_op(opname, t_unary_op)) < 0)
		return (-1);
	c = t_op_argflag[op];
	opname = argv[1];
	valp.u.string = opname;
	if (c == OP_FILE) {
		fs.name = opname;
		fs.rcode = stat(opname, &fs.stat);
	} else if (c != OP_STRING)
		return (-1);

	t_expr_operator(op, &valp, &fs);
	return (valp.u.num == 0);
}

static int
t_posix_binary_op(char **argv)
{
	struct t_value v[2];
	int op, c;
	char *opname;

	opname = argv[1];
	if ((op = t_lookup_op(opname, t_binary_op)) < 0)
		return (-1);
	op += FIRST_BINARY_OP;
	c = t_op_argflag[op];

	if (c == OP_INT) {
		t_get_int(argv[0], &v[0].u.num);
		t_get_int(argv[2], &v[1].u.num);
	} else {
		v[0].u.string = argv[0];
		v[1].u.string = argv[2];
	}
	t_expr_operator(op, v, NULL);
	return (v[0].u.num == 0);
}

/*
 * Integer type checking.
 */
static void
t_get_int(char *v, long *lp)
{
	long val;
	char *ep;
	char msg[128];

	for (; *v && isspace(*v); ++v);
	if (isdigit((unsigned char)*v)) {
		errno = 0;
		val = strtol(v, &ep, 10);
		if (*ep != '\0') {
			(void)snprintf(msg, sizeof(msg),
			    "%s: trailing non-numeric characters", v);
			t_err(2, msg);
		}
		if (errno == ERANGE) {
			(void)snprintf(msg, sizeof(msg), "%s: overflow", v);
			t_err(2, msg);
		}
		*lp = val;
		return;
	}
	(void)snprintf(msg, sizeof(msg), "%s: expected integer", v);
	t_err(2, msg);
}

static void
t_syntax(void)
{
	t_err(2, "syntax error");
}

static void
t_overflow(void)
{
	t_err(2, "expression is too complex");
}
