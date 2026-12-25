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

// Nodes use the out-of-line destructor in the list clear operation at
// 0x0009F2F0. Only the constructor's temporary releases its buffer directly.
namespace _STL {
extern template void _List_base<UnicodeString, allocator<UnicodeString> >::clear();
}

inline UnicodeString::~UnicodeString()
{
    ((StringBase<wchar_t> *)this)->releaseBuffer();
}

// The list assignment has its own owner in UnicodeStringListAssign.cpp.
// Only the sized constructor is needed here.
template _STL::list<UnicodeString>::list(size_t);
