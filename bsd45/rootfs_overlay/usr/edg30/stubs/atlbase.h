/*
 * atlbase.h - S576 compatibility header for the EDG/guest build of csharp/.
 *
 * csharp/inc/uniapi.h does #include "atlbase.h" unless UNIAPI_NOATL is
 * defined.  The PAL headers (palrt/inc) ship ATL's smart pointers in atl.h
 * and a stripped-down CComBSTR in ccombstr.h (already pulled in by
 * rotor_palrt.h), but no atlbase.h at all, so every wave3 TU stopped in
 * uniapi.h before reaching its own first line.
 *
 * Wave3 compiles with -DUNIAPI_NOATL: the ATL-only inline helpers in
 * uniapi.h (W_AddTrailingSlash family, W_GetDlgItemText) need
 * CComBSTR::operator[], which the PAL's ccombstr.h does not have, and no
 * csharp source uses them.  This header is kept for sources that name
 * atlbase.h directly and maps ATL::CComBSTR onto the PAL class.
 */
#ifndef __ATLBASE_COMPAT_H__
#define __ATLBASE_COMPAT_H__

#include "atl.h"
#ifndef __CCOMBSTR_H__
#include "ccombstr.h"
#endif

namespace ATL {
using ::CComBSTR;
}

#endif /* __ATLBASE_COMPAT_H__ */
