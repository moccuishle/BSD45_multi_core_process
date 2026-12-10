/* Minimal machine/ansi.h stub for the MSYS2 host build of gcc-2.3.3.
   The 4.4BSD gstddef.h unconditionally includes this BSD header; on a
   Windows host we only need the include to succeed, and gstddef.h then
   defines ptrdiff_t/size_t/wchar_t itself (we deliberately do NOT define
   _ANSI_H_, so its _ANSI_H_ special-case block is skipped). */
#ifndef _MACHINE_ANSI_H_
#define _MACHINE_ANSI_H_
#endif
