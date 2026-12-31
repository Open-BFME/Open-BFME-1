// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib

#include "../../../../Include/Common/ScalarTypes.h"

class AsciiString;

#include "../../../../../Libraries/Source/string/StringBase.h"

#include "../../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

class Rva00204770BitFlagsParser
{
public:
	Bool parseToken(const char *token, Bool *foundNormal, Bool *foundAddOrSub);
};

class DeathStatusFlags
{
public:
	void parse(AsciiString description);

private:
	unsigned int m_words[3];
};

// ?parse@DeathStatusFlags@@QAEXVAsciiString@@@Z
// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in LuaScriptEngineParseObjectStatusEvent.cpp.
inline __declspec(noinline) void DeathStatusFlags::parse(AsciiString description)
{
	Bool foundNormal = false;
	Bool foundAddOrSub = false;
	AsciiString token;

	while (description.StringBase<char>::nextToken(&token, 0))
	{
		if (!reinterpret_cast<Rva00204770BitFlagsParser *>(this)->parseToken(
			token.str(), &foundNormal, &foundAddOrSub))
			break;
	}
}

// ?forceDeathStatusFlagsParse@@YAPAXXZ absent-from-retail
void *forceDeathStatusFlagsParse()
{
	void (DeathStatusFlags::*function)(AsciiString description) = &DeathStatusFlags::parse;
	return *(void **)&function;
}
