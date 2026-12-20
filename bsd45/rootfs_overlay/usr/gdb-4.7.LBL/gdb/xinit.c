/* Do not modify this file.  It is created automatically by "munch". */
void initialize_all_files () {
  {extern void _initialize_blockframe (); _initialize_blockframe ();}
  {extern void _initialize_breakpoint (); _initialize_breakpoint ();}
  {extern void _initialize_buildsym (); _initialize_buildsym ();}
  {extern void _initialize_c_exp (); _initialize_c_exp ();}
  {extern void _initialize_cmdparse (); _initialize_cmdparse ();}
  {extern void _initialize_command (); _initialize_command ();}
  {extern void _initialize_copying (); _initialize_copying ();}
  {extern void _initialize_core (); _initialize_core ();}
  {extern void _initialize_corelow (); _initialize_corelow ();}
  {extern void _initialize_dbxread (); _initialize_dbxread ();}
  {extern void _initialize_demangler (); _initialize_demangler ();}
  {extern void _initialize_elfread (); _initialize_elfread ();}
  {extern void _initialize_exec (); _initialize_exec ();}
  {extern void _initialize_infcmd (); _initialize_infcmd ();}
  {extern void _initialize_inflow (); _initialize_inflow ();}
  {extern void _initialize_infrun (); _initialize_infrun ();}
  {extern void _initialize_inftarg (); _initialize_inftarg ();}
  {extern void _initialize_language (); _initialize_language ();}
  {extern void _initialize_m2_exp (); _initialize_m2_exp ();}
  {extern void _initialize_maint_cmds (); _initialize_maint_cmds ();}
  {extern void _initialize_parse (); _initialize_parse ();}
  {extern void _initialize_printcmd (); _initialize_printcmd ();}
  {extern void _initialize_remote (); _initialize_remote ();}
  {extern void _initialize_sl (); _initialize_sl ();}
  {extern void _initialize_source (); _initialize_source ();}
  {extern void _initialize_stabsread (); _initialize_stabsread ();}
  {extern void _initialize_stack (); _initialize_stack ();}
  {extern void _initialize_symfile (); _initialize_symfile ();}
  {extern void _initialize_symtab (); _initialize_symtab ();}
  {extern void _initialize_targets (); _initialize_targets ();}
  {extern void _initialize_utils (); _initialize_utils ();}
  {extern void _initialize_valprint (); _initialize_valprint ();}
  {extern void _initialize_values (); _initialize_values ();}
}

/* BSD45 S577: the guest libc subset lacks routines gdb/readline/glob
 * reference.  Small ones are ported from 4.4BSD-Lite2; the network and
 * remote-serial entry points are stubs (local ptrace debugging never
 * calls them). */
#include <unistd.h>
#include <termios.h>

/* BSD45 S577: minimal termcap stubs (no libtermcap in the guest; gdb only
 * needs the symbols to link, readline falls back gracefully). */
int tgetent(char *bp, char *name) { return 0; }
char *tgetstr(char *id, char **area) { return 0; }
int tgetnum(char *id) { return -1; }
int tgetflag(char *id) { return 0; }
char *tgoto(char *cap, int col, int row) { static char buf[8]; buf[0]=0; return buf; }
int tputs(char *str, int affcnt, int (*outc)(int)) { return 0; }

/* BSD45 S577: guest libc has no ctype functions (only _ctype_ macros),
 * no tcflow and no pwd database iterator; supply minimal versions for
 * gdb/readline/glob. */
#undef isspace
#undef isdigit
#undef isprint
int isspace(int c) { return (c == ' ' || (c >= '\t' && c <= '\r')); }
int isdigit(int c) { return (c >= '0' && c <= '9'); }
int isprint(int c) { return (c >= 0x20 && c <= 0x7e); }
int tcflow(int fd, int action) { return 0; }
int setpwent(void) { return 0; }
void endpwent(void) {}
void *getpwent(void) { return 0; }

/* ported from 4.4BSD-Lite2 lib/libc/compat-43/setpgrp.c */
int setpgrp(pid_t pid, pid_t pgid) { return setpgid(pid, pgid); }

/* ported from 4.4BSD-Lite2 lib/libc/i386/gen/ldexp.c (portable C form) */
double ldexp(double value, int exp) {
  while (exp > 0) { value *= 2.0; exp--; }
  while (exp < 0) { value *= 0.5; exp++; }
  return value;
}

/* ported from 4.4BSD-Lite2 lib/libc/gen/termios.c */
void cfmakeraw(struct termios *t) {
  t->c_iflag &= ~(IGNBRK|BRKINT|PARMRK|ISTRIP|INLCR|IGNCR|ICRNL|IXON);
  t->c_oflag &= ~OPOST;
  t->c_lflag &= ~(ECHO|ECHONL|ICANON|ISIG|IEXTEN);
  t->c_cflag &= ~(CSIZE|PARENB);
  t->c_cflag |= CS8;
}
int cfsetspeed(struct termios *t, speed_t speed) {
  t->c_ispeed = t->c_ospeed = speed;
  return 0;
}

/* BSD45 S577: set_curproc() lives inside #ifdef KERNELDEBUG in
 * i386bsd-tdep.c; remote.c references it unconditionally. */
void set_curproc(void) {}

/* BSD45 S577: no select/socket support in the guest kernel/libc subset;
 * stubs satisfy the link for remote-sl/remote-fp. */
int select(int nfds, fd_set *r, fd_set *w, fd_set *e, struct timeval *tv) { return -1; }
int socket(int domain, int type, int protocol) { return -1; }
unsigned long inet_addr(const char *cp) { return 0xffffffffUL; }
void *gethostbyname(const char *name) { return (void *)0; }
int sendto(int s, const void *msg, int len, int flags, const void *to, int tolen) { return -1; }
int recvfrom(int s, void *buf, int len, int flags, void *from, int *fromlen) { return -1; }
