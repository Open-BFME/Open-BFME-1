// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
//
// Retail 0x0033DB00. No matched caller names this helper; the body is
// helper3398F0(name) + "/" + name. The joining method uses an address-derived name.

template <typename T>
struct StringHeader
{
	int ref_count;
	unsigned short length;
	unsigned short capacity;
	T data[1];
};

#include "../../../../Libraries/Source/string/StringBase.h"

class AsciiString : private StringBase<char>
{
public:
	AsciiString() : StringBase<char>() {}
	AsciiString(const AsciiString &other) : StringBase<char>(other) {}
	~AsciiString() {}

	const char *str() const { return m_data ? m_data->data : ""; }
	friend int getLengthAscii_LocalView(const AsciiString &s);
	friend void concatAscii_LocalView(AsciiString &s, const char *str, int len);
};

static __forceinline int getLengthAscii_LocalView(const AsciiString &s)
{
	return reinterpret_cast<const StringBase<char> *>(&s)->getLength();
}

static __forceinline void concatAscii_LocalView(AsciiString &s, const char *str, int len)
{
	static_cast<StringBase<char> &>(s).concat(str, len);
}

class BFMEScriptEngineFlagLookup
{
	AsciiString canonicalFlagName(const AsciiString &name);

public:
	AsciiString joinRva0033DB00(AsciiString name);
};

// ?joinRva0033DB00@BFMEScriptEngineFlagLookup@@QAE?AVAsciiString@@V2@@Z
AsciiString BFMEScriptEngineFlagLookup::joinRva0033DB00(AsciiString name)
{
	AsciiString canonical = canonicalFlagName(name);
	__declspec(align(4)) char slash = '/';
	concatAscii_LocalView(canonical, &slash, 1);
	concatAscii_LocalView(canonical, name.str(), getLengthAscii_LocalView(name));
	return canonical;
}
