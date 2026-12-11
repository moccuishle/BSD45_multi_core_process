# Makefile - gas 1.38 (as) for BSD45/x86, i386 a.out objects in, ELF32 out
#
# This replaces the 4.4BSD-Lite2 BSD-make makefile (kept as Makefile.bsd);
# BSD45 has no bsd.prog.mk, and the <MACHINE> switch is fixed to i386.
#
#	CC	the C compiler driver (pcc based cc, or a wrapper around cpp+ccom)
#	AS	the assembler that turns ccom's output into an a.out object
#	LD	the linker that turns a.out objects into a BSD45 ELF32 executable
#
# In BSD45:
#	make
#	make CC=/usr/bin/cc AS=/usr/bin/as LD=/usr/bin/ld
#
# 中文：这是 gas 1.38 的 BSD45/x86 版 makefile，取代 4.4BSD-Lite2 里依赖
# bsd.prog.mk 的那份（原件保留为 Makefile.bsd），并把 <MACHINE> 固定为 i386。

CC	= cc
AS	= as
LD	= ld
AR	= ar

# -DNON_BROKEN_WORDS is what config/Makefile.i386 added for the i386 port;
# -DSIGTY / -Derror come from the 4.4BSD Makefile.
CFLAGS	= -O -I. -Iconfig -DSIGTY=void -Derror=as_fatal -DNON_BROKEN_WORDS
LDFLAGS	=
LIBS	= /usr/lib/libc.a
CRT	= /usr/lib/crt0.o

OBJS	= app.o append.o as.o atof-generic.o bignum-copy.o expr.o \
	  flonum-const.o flonum-copy.o flonum-mult.o frags.o hash.o \
	  hex-value.o input-file.o input-scrub.o messages.o obstack.o \
	  output-file.o read.o subsegs.o symbols.o version.o write.o \
	  xmalloc.o xrealloc.o i386.o atof-ieee.o

all: as

as: $(OBJS)
	$(LD) $(LDFLAGS) -o as $(CRT) $(OBJS) $(LIBS)

i386.o: config/i386.c
	$(CC) $(CFLAGS) -c -o i386.o config/i386.c

atof-ieee.o: config/atof-ieee.c
	$(CC) $(CFLAGS) -c -o atof-ieee.o config/atof-ieee.c

.c.o:
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJS) as

.PHONY: all clean
