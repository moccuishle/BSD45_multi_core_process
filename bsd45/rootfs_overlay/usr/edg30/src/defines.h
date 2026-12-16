/******************************************************************************
*                                                             \  ___  /       *
*                                                               /   \         *
* Edison Design Group C++/C Front End                        - | \^/ | -      *
*                                                               \   /         *
* Proprietary information of Edison Design Group Inc.         /  | |  \       *
* Copyright 1999-2000 Edison Design Group Inc.                   [_]          *
*                                                                             *
******************************************************************************/
/*

defines.h -- Defines configuration parameters for a given version of the
             front end.

This is the version for BSD45 (4.4BSD-Lite2, i386, gcc 2.3.3, strict C89).
*/

#define __ANSIC__ 1
#ifndef COMPILE_MULTIPLE_SOURCE_FILES
#define COMPILE_MULTIPLE_SOURCE_FILES 1
#endif /* ifndef COMPILE_MULTIPLE_SOURCE_FILES */
#define TARG_ALIGNOF_DOUBLE 4
#define TARG_ALIGNOF_LONG_LONG 4
#define TARG_ALIGNOF_LONG_DOUBLE 4
#define TARG_SIZEOF_LONG_DOUBLE 12
#define TARG_JMP_BUF_NUM_ELEMENTS 10
#define C_GEN_BE_GENERATES_ANSI_C 1
/* S576/D: SSCLI/PAL WCHAR is 16-bit UCS-2 (unsigned short), and wide string
   literals must match it; the earlier 32-bit setting made L"*" a long* and
   broke every PAL/C++ default argument and array initializer. */
#define TARG_WCHAR_T_INT_KIND ((an_integer_kind)ik_unsigned_short)
#define TARG_SIZEOF_WCHAR_T 2
#define MAKE_ALL_FUNCTIONS_UNPROTOTYPED 0
#define DESIGNATED_INITIALIZER_ENABLING_POSSIBLE 1
#ifndef RUNTIME_USES_NAMESPACES
#define RUNTIME_USES_NAMESPACES 1
#endif /* ifndef RUNTIME_USES_NAMESPACES */
#define BUILTIN_VA_LIST_OVERRIDE_TYPE "__gnuc_va_list"
#define TARG_EXTERNAL_NAMES_GET_UNDERSCORE_ADDED 0
/* BSD45: removed, host_envir.h already defines it */

/* Settings needed in order for bit-field allocation to match gcc. */
#define TARG_BIT_FIELD_CONTAINER_SIZE (-1)
#define ALLOW_NON_INT_BIT_FIELD_BASE_TYPE_IN_GENERATED_C TRUE

/* BSD45: guest gcc 2.3.3 does accept `long long` (probe-24: compiles and runs),
   and the libc headers (int64_t, quad_t, off_t) need it in C++ mode. */
#define LONG_LONG_ALLOWED 1
#define INTEGER_VALUE_REPR_IS_A_HOST_INTEGER 1
#define TYPE_FOR_AN_INTEGER_VALUE unsigned long long
#define TYPE_FOR_A_SIGNED_INTEGER_VALUE long long
#define PRINTF_FORMAT_FOR_SIGNED_INTEGER_VALUE   "%qd"
#define PRINTF_FORMAT_FOR_UNSIGNED_INTEGER_VALUE "%qu"
#define PRINTF_FORMAT_FOR_HEX_INTEGER_VALUE      "%qx"
#define MAX_INTEGER_VALUE 9223372036854775807LL
#define MIN_INTEGER_VALUE (-MAX_INTEGER_VALUE-1)
#define MAX_UNSIGNED_INTEGER_VALUE 18446744073709551615ULL

/* BSD45: C++98 feature defaults for the C-generating back end (the upstream
   default is FALSE unless a C++-generating back end is used).  Without this
   every try/catch/throw and every throw() spec is rejected with
   "support for exception handling is disabled". */
#define DEFAULT_EXCEPTIONS_ENABLED TRUE

/* BSD45: host float math must use double + libc strtod().  The long double
   host path goes through sscanf("%Lf")/sprintf("%Le"), and BSD45 libc's
   long double formatting turns every literal like 0.0 into "floating
   constant is out of range". */
#define USE_LONG_DOUBLE_FOR_HOST_FP_VALUE 0
#define LONG_DOUBLE_AS_DOUBLE_IN_GENERATED_C FALSE


/******************************************************************************
*                                                             \  ___  /       *
*                                                               /   \         *
* Edison Design Group C++/C Front End                        - | \^/ | -      *
*                                                               \   /         *
* Proprietary information of Edison Design Group Inc.         /  | |  \       *
* Copyright 1999-2000 Edison Design Group Inc.                   [_]          *
*                                                                             *
******************************************************************************/

