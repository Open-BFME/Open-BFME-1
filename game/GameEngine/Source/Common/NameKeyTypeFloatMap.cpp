// cl: /DNDEBUG /DWIN32 /MD /D_STLP_USE_STATIC_LIB
// stlport
// Open-BFME: map<NameKeyType, Real>'s _S_minimum (0x000CB210) and _S_maximum
// (0x000CB230), emitted through the tree copy that calls them.
//
// The copy itself has no known retail address: 0x005671E0, once credited to
// this map, copies map<AsciiString, AsciiString> (PreferenceMapAssign.cpp).
#define _STLP_NO_EXCEPTIONS 1
#include <map>

#include "../../Include/Common/ScalarTypes.h"



// enum base type 4: W4NameKeyType in the mangled name is an int-sized enum.
#include "../../Include/Common/NameKeyType.h"

namespace _STL
{
// Not inlined in this build: the pair is built through a call.
template <>
void _Construct(pair<const NameKeyType, Real> *p, const pair<const NameKeyType, Real> &val);
}

typedef _STL::map<NameKeyType, Real> BfmeNameKeyFloatMap;

void BfmeNameKeyTypeFloatMapAnchor(BfmeNameKeyFloatMap &out, const BfmeNameKeyFloatMap &in)
{
	out = in;
}
