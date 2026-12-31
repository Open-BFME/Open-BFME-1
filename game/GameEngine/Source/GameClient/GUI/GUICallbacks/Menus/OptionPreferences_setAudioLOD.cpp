// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// OptionPreferences AudioLOD setter at retail RVA 0x00092810.

#include "../../../../../../Libraries/Source/string/StringBase.h"
#include "ascii_string.h"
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

#include <map>
#include <string.h>

typedef std::map<AsciiString, AsciiString> PreferenceMap;

class UserPreferences : public PreferenceMap
{
public:
	virtual ~UserPreferences();
};

extern "C" void __identifier("?bfmeGoEYC@@YGPBDH@Z")() throw(...);
class GameLODManager
{
public:
	__forceinline const char *getRva0007C4D0(int value)
	{
		union { void (*symbol)(); const char * (GameLODManager::*member)(int); } call;
		call.symbol = &__identifier("?bfmeGoEYC@@YGPBDH@Z");
		return (this->*call.member)(value);
	}
};

extern GameLODManager *TheGameLODManager;

class OptionPreferences : public UserPreferences
{
public:
	void setAudioLOD(int value);
};

void OptionPreferences::setAudioLOD(int value)
{
	AsciiString key("AudioLOD");
	const char *text = TheGameLODManager->getRva0007C4D0(value);
	AsciiString &slot = (*this)[key];
	((StringBase<char> *)&slot)->set(text, text ? (int)strlen(text) : 0);
}
