// cl: /DNDEBUG /MD /EHsc /O2 /Ob2 /Iinputs/reference/shims/stringinline
//
// Open-BFME5: the palantir resource-multiplier update at retail 0x00565A80,
// 232 bytes.  A multiplier of exactly one is shown as a blank; anything else
// is formatted, so the value arrives either from format or from the
// set/wcslen idiom.

extern "C" __declspec(dllimport) unsigned int wcslen(const unsigned short *text);

#include "StringInline.h"

// The format call used to be spelled through the TU-local stand-in
// UnicodeStringZC, naming retail's callee
// ?format@UnicodeStringZC@@QAAXVUnicodeStringZC@@ZZ -- a name retail has no
// body for.  UnicodeString::format (0x00889190, matched in
// game/Libraries/Source/WWVegas/WWLib/unicode_string.cpp) is the real one, so
// it comes from the by-value string model and is named through the real class.
// The stand-in class itself stays: it is the type this TU's store view takes.

class StringBaseNarrowZC
{
protected:
	StringBaseNarrowZC(const char *text);

	~StringBaseNarrowZC(void);

	char *m_bfmeNarrowZC;
};

class AsciiStringZC : public StringBaseNarrowZC
{
public:
	AsciiStringZC(const char *text) : StringBaseNarrowZC(text)
	{
	}

	~AsciiStringZC(void)
	{
	}
};

class StringBaseWideZC
{
public:
	void set(const unsigned short *text, int length);

protected:
	StringBaseWideZC(void)
	{
		m_bfmeWideZC = 0;
	}

	StringBaseWideZC(const unsigned short *text);

	StringBaseWideZC(const StringBaseWideZC &other);

	~StringBaseWideZC(void);

	unsigned short *m_bfmeWideZC;
};

class UnicodeStringZC : public StringBaseWideZC
{
public:
	UnicodeStringZC(void)
	{
	}

	UnicodeStringZC(const unsigned short *text) : StringBaseWideZC(text)
	{
	}

	UnicodeStringZC(const UnicodeStringZC &other);

	~UnicodeStringZC(void)
	{
	}
};

// TU-local view of the retail WindowManager; the global below is the real class.
class BfmePalantirZC
{
public:
	void bfmeStoreZC(const AsciiStringZC &key, const UnicodeStringZC &value);
};

class WindowManager;

// retail 0x012F19E8; the single definition is
// game/GameEngine/Source/GameClient/GUI/WindowManager.cpp
extern WindowManager *g_rva012F19E8WindowManager;

// ?bfmeMultiplierZC@@YADM@Z
char bfmeMultiplierZC(float multiplier)
{
	static AsciiStringZC s_bfmeKeyZC("APT:PalantirResourceMultiplier");

	UnicodeStringZC value;

	if (multiplier != 1.0f)
		((UnicodeString &)value).format((UnicodeString)L"x%g", multiplier);
	else
		value.set(L" ", wcslen(L" "));

	((BfmePalantirZC *)g_rva012F19E8WindowManager)->bfmeStoreZC(s_bfmeKeyZC, value);

	return 1;
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:??0StringBaseNarrowZC@@IAE@PBD@Z=??0?$StringBase@D@@AAE@PBD@Z")
#pragma comment(linker, "/alternatename:??1StringBaseNarrowZC@@IAE@XZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:??1StringBaseWideZC@@IAE@XZ=?releaseBuffer@?$StringBase@G@@AAEXXZ")
#pragma comment(linker, "/alternatename:?bfmeStoreZC@BfmePalantirZC@@QAEXABVAsciiStringZC@@ABVUnicodeStringZC@@@Z=?bfme_setAptText@WindowManager@@QAEXABVAsciiString@@ABVUnicodeString@@@Z")
#pragma comment(linker, "/alternatename:?set@StringBaseWideZC@@QAEXPBGH@Z=?set@?$StringBase@G@@QAEXPBGH@Z")
