// cl: /DNDEBUG /MD /EHsc /O2 /Ob2 /Iinputs/reference/shims/stringinline
//
// Open-BFME5: the second palantir property update at retail 0x00565BB0, 175 bytes.

#include "StringInline.h"

// The format call used to be spelled through the TU-local stand-in
// UnicodeStringZB, naming retail's callee
// ?format@UnicodeStringZB@@QAAXVUnicodeStringZB@@ZZ -- a name retail has no
// body for.  UnicodeString::format (0x00889190, matched in
// game/Libraries/Source/WWVegas/WWLib/unicode_string.cpp) is the real one, so
// it comes from unicode_string.h and is named through the real class.  The
// stand-in class itself stays: it is the type this TU's store view takes.

class StringBaseNarrowZB
{
protected:
	StringBaseNarrowZB(const char *text);

	~StringBaseNarrowZB(void);

	char *m_bfmeNarrowZB;
};

class AsciiStringZB : public StringBaseNarrowZB
{
public:
	AsciiStringZB(const char *text) : StringBaseNarrowZB(text)
	{
	}

	~AsciiStringZB(void)
	{
	}
};

class StringBaseWideZB
{
protected:
	StringBaseWideZB(void)
	{
		m_bfmeWideZB = 0;
	}

	StringBaseWideZB(const unsigned short *text);

	StringBaseWideZB(const StringBaseWideZB &other);

	~StringBaseWideZB(void);

	unsigned short *m_bfmeWideZB;
};

class UnicodeStringZB : public StringBaseWideZB
{
public:
	UnicodeStringZB(void)
	{
	}

	UnicodeStringZB(const unsigned short *text) : StringBaseWideZB(text)
	{
	}

	UnicodeStringZB(const UnicodeStringZB &other);

	~UnicodeStringZB(void)
	{
	}
};

class BfmePalantirZB
{
public:
	void bfmeStoreZB(const AsciiStringZB &key, const UnicodeStringZB &value);
};

// Retail's WindowManager global at 0x012F19E8, under the one linked-build
// spelling.  BfmePalantirZB above is this TU's view of the same object.
class WindowManager;
extern WindowManager *g_rva012F19E8WindowManager;

static inline BfmePalantirZB *bfmePalantirZBView(void)
{
	return (BfmePalantirZB *)g_rva012F19E8WindowManager;
}

// ?bfmePowerCapZB@@YAXH@Z
void bfmePowerCapZB(int cap)
{
	static AsciiStringZB s_bfmeKeyZB("APT:PlayerPowerCap");

	UnicodeStringZB value;

	UnicodeString &bfmeFmtZB = (UnicodeString &)value;

	bfmeFmtZB.format((UnicodeString)L"%d", cap);

	bfmePalantirZBView()->bfmeStoreZB(s_bfmeKeyZB, value);
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:??0StringBaseNarrowZB@@IAE@PBD@Z=??0?$StringBase@D@@AAE@PBD@Z")
#pragma comment(linker, "/alternatename:??1StringBaseNarrowZB@@IAE@XZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:??1StringBaseWideZB@@IAE@XZ=?releaseBuffer@?$StringBase@G@@AAEXXZ")
#pragma comment(linker, "/alternatename:?bfmeStoreZB@BfmePalantirZB@@QAEXABVAsciiStringZB@@ABVUnicodeStringZB@@@Z=?bfme_setAptText@WindowManager@@QAEXABVAsciiString@@ABVUnicodeString@@@Z")
