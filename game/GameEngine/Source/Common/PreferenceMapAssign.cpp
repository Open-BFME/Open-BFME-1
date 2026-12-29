// cl: /DNDEBUG /DWIN32 /MD /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// The copy side of PreferenceMap, map<AsciiString, AsciiString>: the map's
// operator= (0x00567440), its tree's operator= (0x005672C0) and _M_copy
// (0x005671E0).  UserPreferences::operator= (0x00567460) calls them.
//
// The tree's operator= clears through _M_erase (0x0007D250), which destroys a
// pair of two strings, so the element type is not a number.
#define _STLP_NO_EXCEPTIONS 1
#include <map>
#include "ascii_string.h"

typedef _STL::pair<const AsciiString, AsciiString> PreferencePair;
typedef _STL::map<AsciiString, AsciiString> PreferenceMap;

namespace _STL
{
// Retail builds the pair through a call, 0x0007CD50.
template <>
void _Construct( PreferencePair *p, const PreferencePair &val );
}

// ?forcePreferenceMapAssign@@YAXAAV?$map@VAsciiString@@V1@U?$less@VAsciiString@@@_STL@@V?$allocator@U?$pair@$$CBVAsciiString@@V1@@_STL@@@3@@_STL@@ABV12@@Z absent-from-retail
void forcePreferenceMapAssign( PreferenceMap &out, const PreferenceMap &in )
{
	out = in;
}
