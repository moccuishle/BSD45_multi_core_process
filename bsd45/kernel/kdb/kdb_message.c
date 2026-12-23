/*
 * kdb_message.c - error message strings (from 4.3-Reno sys/kdb/kdb_message.c).
 */
#include "kdb.h"

const char *kdbBADCOM = "bad command";
const char *kdbBADSYM = "symbol not found";
const char *kdbBADLOC = "automatic variable not found";
const char *kdbNOCFN  = "c routine not found";
const char *kdbNOMATCH = "cannot locate value";
const char *kdbBADKET = "unexpected ')'";
const char *kdbNOADR  = "address expected";
const char *kdbBADVAR = "bad variable";
const char *kdbADWRAP = "address wrap around";
const char *kdbBADEQ  = "unexpected '='";
const char *kdbBADSYN = "syntax error";
const char *kdbNOEOR  = "newline expected";
const char *kdbNOBKPT = "no breakpoint set";
const char *kdbSZBKPT = "bkpt command too long";
const char *kdbEXBKPT = "too many breakpoints";
const char *kdbBADMOD = "bad modifier";
const char *kdbBADRAD = "invalid radix";
