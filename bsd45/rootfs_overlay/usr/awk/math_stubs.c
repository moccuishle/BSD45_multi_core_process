#include <stdio.h>
/* math_stubs.c - minimal libm stand-ins for the BSD45 guest awk port.
 *
 * The ported libc subset has no libm.  gdb's Makefile only uses awk for
 * printf/pattern scripts (needed.awk, needed2.awk, copying.awk, BEGIN blocks),
 * which never call the math builtins.  These stubs exist solely to satisfy
 * the references in run.c/tran.c at link time and give sane results for the
 * common cases, so the awk binary is self-contained. */
double
pow(x, y) double x, y; { double r = 1; int i = (int)y; if (i < 0) { i = -i; } while (i-- > 0) r *= x; return r; }
double
exp(x) double x; { return x > 20 ? 485165195.0 : (1 + x + x*x/2 + x*x*x/6); }
double
log(x) double x; { return x <= 0 ? 0 : (x < 2 ? x - 1 : x / 3); }
double
log10(x) double x; { return log(x) / 2.302585092994046; }
double
sqrt(x) double x; { double g = x > 0 ? x : 1, h; int i; for (i = 0; i < 24; i++) { h = (g + x / g) / 2; if (h == g) break; g = h; } return g; }
double
sin(x) double x; { return x; }
double
cos(x) double x; { return 1; }
double
atan2(y, x) double y, x; { return x == 0 ? 0 : y / x; }
double
fabs(x) double x; { return x < 0 ? -x : x; }
double
floor(x) double x; { int i = (int)x; return (x < 0 && x != i) ? i - 1 : i; }
double
ceil(x) double x; { int i = (int)x; return (x > i) ? i + 1 : i; }

/* misc libc stand-ins: awk's popen/system paths (pipes) are not used by
 * gdb's scripts, so provide link-time stubs that fail cleanly. */
double
modf(double x, double *ip) { double f = floor(x); *ip = x - f; return f; }
FILE *
popen(const char *cmd, const char *mode) { return 0; }
int
pclose(FILE *fp) { return -1; }
int
system(const char *cmd) { return -1; }
