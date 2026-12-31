// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/stringbaseunicode /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Igame/Libraries/Source/WWVegas/WWLib /D_STLP_NO_EXCEPTIONS
// stlport

// Open-BFME: TWIN lane. 0x000870F0 is a byte-twin (relocations masked) of the
// landed 0x000871D0 / 0x0009FBB0 "prefs[key] = UnicodeStringToQuotedPrintable(val);"
// bodies in Gen000871D0StartingSuppliesSetters.cpp (tools/twin_scan.py); the only
// differing relocation is the key literal, read out of retail .rdata at 0x0107C730:
// "UserName". The ILT thunk 0x00031575 to this body is pinned as
// LanLobbyUserNamePrefs::setUserName, so the owner keeps that name. The shim
// include order (stringbaseunicode, campaignmanagerascii ahead of the reference
// tree) is what makes the by-value UnicodeString shape match; see the twin.

#define Matrix4x4 Matrix4  // BFME renamed it
#define _BFME_RETAIL_TREE_INSERT_LAYOUT
#define ASCIISTRING_H
#include "ascii_string.h"
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include <functional>

namespace _STL
{
template <> struct less<AsciiString>
{
	bool operator()(const AsciiString &left, const AsciiString &right) const
	{
		return left.compare(right) < 0;
	}
};
}

#include "Common/GameSpyMiscPreferences.h"
#include "Common/UserPreferences.h"
#include "Common/LadderPreferences.h"
#include "Common/Player.h"
#include "Common/PlayerTemplate.h"
#include "Common/Registry.h"
#include "Common/QuickmatchPreferences.h"
#include "Common/CustomMatchPreferences.h"
#include "Common/IgnorePreferences.h"
#include "Common/QuotedPrintable.h"

// Retail releases the wide argument directly through StringBase at 0x008881D0.
inline UnicodeString::~UnicodeString()
{
	reinterpret_cast<StringBase<unsigned short> *>(this)->releaseBuffer();
}

class LanLobbyUserNamePrefs : public UserPreferences
{
public:
	void setUserName( UnicodeString val );		///< key "UserName"
};

// retail 0x000870F0
void LanLobbyUserNamePrefs::setUserName( UnicodeString val )
{
	(*this)["UserName"] = UnicodeStringToQuotedPrintable(val);
}
