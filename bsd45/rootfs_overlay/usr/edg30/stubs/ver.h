/*
 * ver.h - S576 stub for the EDG/guest build of csharp/.
 *
 * csharp/sccomp/stdafx.h includes <verstamp.h>; when neither _WIN32 nor
 * WIN32 is defined (the guest build uses PLATFORM_UNIX) verstamp.h takes
 * the `#include <ver.h>` branch, and the PAL headers ship no ver.h, so
 * every sccomp TU stopped there with a catastrophic error.  The VER_*
 * macros verstamp.h defines afterwards are only consumed by Windows .rc
 * files (nothing in csharp/*.cpp uses them), so an existing, empty header
 * is enough for the include to resolve.
 */
#ifndef __VER_H_STUB__
#define __VER_H_STUB__
#endif
