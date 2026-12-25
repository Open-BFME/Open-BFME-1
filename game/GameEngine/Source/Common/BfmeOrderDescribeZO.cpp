// cl: /DNDEBUG /MD /EHsc /O2 /Ob2
//
// Open-BFME5: the order description at retail 0x006756E0, 185 bytes.
// Sibling of 0x00674C30; the fields it reports are what differ.

#include "../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

//
// The format call used to be spelled through a TU-local stand-in pair
// (StringBaseNarrowZO/AsciiStringZO), which named retail's callee
// ?format@StringBaseNarrowZO@@QAAXVAsciiStringZO@@ZZ -- a name retail has no
// body for.  AsciiString::format (0x00888FF0, matched in
// game/Libraries/Source/WWVegas/WWLib/AsciiStringNative.cpp) is the real
// one, so it comes from ascii_string.h and is named through the real class.

class StringBaseNarrowZO
{
protected:
	StringBaseNarrowZO(void)
	{
		m_bfmeNarrowZO = 0;
	}

	StringBaseNarrowZO(const char *text);

	StringBaseNarrowZO(const StringBaseNarrowZO &other);

	~StringBaseNarrowZO(void);

	char *m_bfmeNarrowZO;
};

class AsciiStringZO : public StringBaseNarrowZO
{
public:
	AsciiStringZO(void)
	{
	}

	AsciiStringZO(const char *text) : StringBaseNarrowZO(text)
	{
	}

	AsciiStringZO(const AsciiStringZO &other) : StringBaseNarrowZO(other)
	{
	}

	~AsciiStringZO(void)
	{
	}

	const char *bfmeTextZO(void) const
	{
		return (m_bfmeNarrowZO != 0) ? m_bfmeNarrowZO + 8 : "";
	}
};

class BfmeOrderZO
{
public:
	AsciiStringZO bfmeNameZO(void);

	AsciiStringZO bfmeDescribeZO(void);

	char m_bfmePadZO[0x1c];
	int m_bfmeLeaveFrameZO;
	int m_bfmeLeavePlayerZO;
};

AsciiStringZO BfmeOrderZO::bfmeDescribeZO(void)
{
	AsciiStringZO text;

	((AsciiString &)text).format(AsciiString("%s, leavePlayer=%d playerLeaveFrame=%d"),
			bfmeNameZO().bfmeTextZO(), m_bfmeLeavePlayerZO, m_bfmeLeaveFrameZO);

	return text;
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:??0StringBaseNarrowZO@@IAE@ABV0@@Z=??0?$StringBase@D@@AAE@ABV0@@Z")
#pragma comment(linker, "/alternatename:??1StringBaseNarrowZO@@IAE@XZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?bfmeNameZO@BfmeOrderZO@@QAE?AVAsciiStringZO@@XZ=?getContentsAsAsciiString@NetCommandMsg@@UAE?AVAsciiString@@XZ")
