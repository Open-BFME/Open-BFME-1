// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/GameEngine/Source/Common/System /Igame/GameEngine/Include /Igame/GameEngine/Include/Precompiled /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// The 133-byte sized-list body at retail 0x0009F630 constructs the
// list<UnicodeString> sentinel used by SkirmishPreferences::m_userNames.
// Its exception cleanup calls StringBase<wchar_t>::releaseBuffer at
// 0x008881D0, distinguishing this specialization from the narrow list body.

#include <wchar.h>
#include "../../../../../inputs/reference/shims/stringbaseunicode/Common/UnicodeString.h"
#include <list>

// Retail inlines ~UnicodeString at every scope exit and calls
// StringBase<unsigned short>::releaseBuffer (0x008881D0) directly, never
// the 0x0005EEA0 jmp body the out-of-line declaration would bind to.
inline UnicodeString::~UnicodeString() { ((StringBase<unsigned short> *)this)->releaseBuffer(); }

template class _STL::list<UnicodeString>;
